#include "someipserverclientsettingwindow.h"
#include "ui_someipserverclientsettingwindow.h"
#include "ethernetmsgdisplaydialog.h"
#include "appsingleton.h"
#include "arxmlserviceinfo.h"
#include "fielddelegate.h"
#include "fieldmodel.h"
#include "methodmodel.h"
#include "methoddelegate.h"
#include "eventgroupmodel.h"
#include "dysomeip.h"
#include "SettingsManager.h"
#include "instanceproperties.h"
#include "fieldproperties.h"
#include "requiredinstanceeventgroupiddialog.h"
#include "pythonhandlercontrol.h"
#include <QFileDialog>
#include <QFileInfo>
#include <QClipboard>

#include <QStandardItemModel>
#include <QMessageBox>
#include <QTreeWidgetItem>
#include <QHeaderView>
#include <QDebug>
#include <QTimer>
#include <QMenu>


typedef vector<uint16_t> VecUint16;
typedef shared_ptr<VecUint16> PVecUint16;

#define FILE_NAME_ROLE Qt::UserRole + 3
#define ITEM_FUNCTION_ROLE Qt::UserRole + 2

SomeipServerClientSettingWindow::SomeipServerClientSettingWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::SomeipServerClientSettingWindow)
{
    ui->setupUi(this);
    qRegisterMetaType<ElementValue>("ElementValue");
    qRegisterMetaType<RawDataType>("RawDataType");
    ui->serviceView->setHeaderHidden(true);
    ui->serviceView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    p_ServiceModel = new QStandardItemModel(this);
    ui->serviceView->setModel(p_ServiceModel);
    // setPropertiesView
    p_PropertiesModel = new QStandardItemModel(this);
    p_PropertiesModel->setHorizontalHeaderLabels(QStringList() << "Name" << "Value");
    ui->propertiesView->setModel(p_PropertiesModel);
    QTimer::singleShot(100, [=]() {
        ui->propertiesView->setColumnWidth(0, ui->propertiesView->width() / 2);
    });
    ui->propertiesView->header()->setStretchLastSection(true);
    // set Table View
    p_TraceModel = new SomeipTraceModel(this);
    ui->tableView->setModel(p_TraceModel);
    ui->tableView->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->tableView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setColumnWidth(SomeipTraceModel::Name, 200);
    ui->tableView->setColumnWidth(SomeipTraceModel::Direction, 140);
    ui->tableView->setColumnWidth(SomeipTraceModel::Status, 200);
    QHeaderView *header = ui->tableView->horizontalHeader();
    header->setDefaultAlignment(Qt::AlignLeft);
    ui->pb_Apply->setEnabled(true);

    p_FieldModel = new FieldModel(ui->propertiesView);
    // 修改的field数据带有vector类型时调用该槽函数
    connect(p_FieldModel, &FieldModel::updateVectorData, this, &SomeipServerClientSettingWindow::onUpdateVectorData);
    p_MethodModel = new MethodModel(ui->propertiesView);
    connect(p_MethodModel, &MethodModel::updateVectorData, this, &SomeipServerClientSettingWindow::onUpdateVectorDataMethod);
    p_EventGrpModel = new EventGroupModel(ui->propertiesView);

    p_TopInstanceItem = new QStandardItem("Eth");
    p_ServiceModel->appendRow(p_TopInstanceItem);
    ui->serviceView->expand(p_TopInstanceItem->index());

    p_instanceMenu = new QMenu(this);
    p_fieldMenu = new QMenu(this);
    p_methodMenu = new QMenu(this);
    ui->serviceView->setContextMenuPolicy(Qt::CustomContextMenu);
    someIpManger=SomeIpManager::Instance();
    connect(someIpManger, &SomeIpManager::sigRecvFieldValue, this, &SomeipServerClientSettingWindow::onSigRecvFieldValue);
    connect(someIpManger, &SomeIpManager::sigRecvMethodValue, this, &SomeipServerClientSettingWindow::onSigRecvMethodValue);
    connect(someIpManger, &SomeIpManager::updataMethodOutValueItem, this, &SomeipServerClientSettingWindow::onUpdateMethodOutValueItem);
    connect(this, &SomeipServerClientSettingWindow::updateVectorSize, someIpManger, &SomeIpManager::updateVectorSize);
    auto &pythonHandler = AppSingleton<PythonHandlerControl>::instance();
    m_pythonHandler = &pythonHandler;

}

SomeipServerClientSettingWindow::~SomeipServerClientSettingWindow()
{
    delete ui;
}

void SomeipServerClientSettingWindow::addCallProcess(const QString &name, Direction_ENUM direction, const QString &status, const QString &data)
{
    pSTD st;
    st.reset(new SomeipTraceData{name,direction,status,data});
    p_TraceModel->appendData(std::move(st));
}

/// @date: 2025.07.03 change by wtf
/// @brief: 用于保存项目时获取当前项目已经配置的实例信息
void SomeipServerClientSettingWindow::getInstanceList(QList<QMap<QString, QVariant>> &result)
{
    for(auto &instancePair : m_InstanceList)
    {
        QMap<QString, QVariant> mp;
        auto fileName{instancePair.second};
        auto instanceName{instancePair.first};
        // 获取这个实例在当前someip使用场景的实际角色，是server还是client
        auto instanceRole = someIpManger->getInstanceRole(fileName, instanceName);
        QString instanceRoleStr;
        if(instanceRole == 0)
        {
            instanceRoleStr = "UnKnow";
        }
        else if(instanceRole == 1)
        {
            instanceRoleStr = "Server";
        }
        else
        {
            instanceRoleStr = "Client";
        }
        mp.insert("fileName", fileName);
        mp.insert("instanceName", instanceName);
        mp.insert("instanceRole", instanceRoleStr);
        // 如果是client要存储要请求的eventGroupId
        if(instanceRole == Client)
        {
            QStringList eventGroupIds;
            someIpManger->getInstanceUsingEventGroupIds(fileName, instanceName, eventGroupIds);
                mp.insert("egrpIds", eventGroupIds);
        }
        auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
        if(interface == nullptr) return;
        // 获取绑定的python脚本
        QString pythonPath;
        if(m_pythonHandler->getInstanceBindPython(interface->serviceInterfaceId, pythonPath))
        {
            mp.insert("pythonFilePython", pythonPath);
        }
        QMap<QString, QString> fieldDataMap;
        auto fields = interface->field;
        for(auto &field : *fields)
        {
            auto serviceId = interface->serviceInterfaceId;
            FieldValue fValue;
            auto ret = someIpManger->readFieldValue(serviceId, field->shortName.data(), &fValue);
            RawDataType rawData;
            if(!ret)
            {
                rawData.resize(fValue.len);
                memcpy(rawData.data(), fValue.value, fValue.len);
            }
            else
            {
                someIpManger->makeRawData(rawData, field->Cpp);
            }
            fieldDataMap.insert(field->shortName.data(), vectorToHexString(rawData));
        }
        mp.insert("FieldData", QVariant::fromValue(fieldDataMap));
        QMap<quint16, QString> methodDataMap;
        auto methods = interface->method;
        for(auto &method : *methods)
        {
            FieldValue fieldInValue, fieldOutValue;
            RawDataType fieldInRawData;
            char returnCode;
            auto serviceId = interface->serviceInterfaceId;
            auto ret = someIpManger->readLastMethodCallInfo(serviceId, method->methodId, fieldInValue, fieldOutValue, returnCode);
            if(!ret)
            {
                fieldInRawData.resize(fieldInValue.len);
                memcpy(fieldInRawData.data(), fieldInValue.value, fieldInRawData.size());
            }
            methodDataMap.insert(method->methodId, vectorToHexString(fieldInRawData));
        }
        mp.insert("MethodData", QVariant::fromValue(methodDataMap));
        result.push_back(mp);
    }

}

/// @date: 2025.07.03 change by wtf
/// @brief: 用于加载项目时使用，将上次项目保存的项目发送到someip服务当中
void SomeipServerClientSettingWindow::loadConfigInstance(const QList<QMap<QString, QVariant>> &mpList,const QString& proPath)
{
    for(auto &mp : mpList)
    {
        int ret=1;
        auto fileName{mp["fileName"].toString()};
        auto intsanceName{mp["instanceName"].toString()};
        auto pythonFilePath{mp["pythonPath"].toString()};
        auto role{mp["instanceRole"].toString()};
        auto eventIds{mp["egrpIds"].toStringList()};
        auto roleInArxml = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, intsanceName);
        auto instanceRoleEnum = convertTypeStrToEnum(role);
        QStandardItem *item = new QStandardItem(intsanceName);
        item->setData(fileName, FILE_NAME_ROLE);
        p_TopInstanceItem->appendRow(item);
        auto inif = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(fileName, intsanceName);
        auto fields = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoStrByIName(fileName, inif);
        auto methods = AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoStrByIName(fileName, inif);
        auto eventGrps = AppSingleton<ArxmlServiceInfo>::instance().getEventGroupStrByIName(fileName, inif);
        for(auto& field : fields)
        {
            QStandardItem *fieldItem = new QStandardItem(field);
            fieldItem->setData("field", ITEM_FUNCTION_ROLE);
            fieldItem->setIcon(QIcon(":/resource/someip/field.svg"));
            item->appendRow(fieldItem);
        }
        for(auto& method : methods)
        {
            QStandardItem *methodItem = new QStandardItem(method);
            methodItem->setData("method", ITEM_FUNCTION_ROLE);
            methodItem->setIcon(QIcon(":/resource/someip/function.svg"));
            item->appendRow(methodItem);
        }
        ui->serviceView->expand(item->index());
        if(roleInArxml == REQUIRED_INSTANCE)
        {
            auto requiredInstance = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName, intsanceName);
            if(requiredInstance==nullptr) continue;
            if(instanceRoleEnum == InstanceRole::Server)
            {
                ret=someIpManger->configInstance(winId(), fileName, requiredInstance, instanceRoleEnum);
                if(!ret)
                {
                    item->setIcon(QIcon(":/resource/someip/offerservice.svg"));
                }
            }
            else if(instanceRoleEnum == InstanceRole::Client)
            {
                if(eventIds.size() == 0) return;
                else if(eventIds.size() == 1)
                {
                    ret=someIpManger->configInstance(winId(), fileName, requiredInstance, instanceRoleEnum, EventGroupMode::SingleGroup, eventIds[0].toUInt());
                }
                else if(eventIds.size() > 1)
                {
                    ret=someIpManger->configInstance(winId(), fileName, requiredInstance, instanceRoleEnum, EventGroupMode::AllGroup);
                }
                if(!ret)
                {
                    item->setIcon(QIcon(":/resource/someip/customerservice.svg"));
                }
            }
            else
            {
                ret=someIpManger->configInstance(winId(), fileName, requiredInstance, InstanceRole::Server);
                if(!ret)
                {
                    item->setIcon(QIcon(":/resource/someip/offerservice.svg"));
                }
            }
        }
        else if(roleInArxml == PROVIDED_INSTANCE)
        {
            auto provideInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, intsanceName);
            if(provideInstance==nullptr)
                continue;
            if(instanceRoleEnum == InstanceRole::Server)
            {
                someIpManger->configInstance(winId(), fileName, provideInstance, instanceRoleEnum);
            }
            else if(instanceRoleEnum == InstanceRole::Client)
            {
                if(eventIds.size() == 0) return;
                else if(eventIds.size() == 1)
                {
                    ret=someIpManger->configInstance(winId(), fileName, provideInstance, instanceRoleEnum, EventGroupMode::SingleGroup, eventIds[0].toUInt());
                }
                else if(eventIds.size() > 1)
                {
                    ret=someIpManger->configInstance(winId(), fileName, provideInstance, instanceRoleEnum, EventGroupMode::AllGroup);
                }
                if(!ret)
                {
                    item->setIcon(QIcon(":/resource/someip/customerservice.svg"));
                }
            }
            else
            {
                ret=someIpManger->configInstance(winId(), fileName, provideInstance, InstanceRole::Server);
                if(!ret)
                {
                    item->setIcon(QIcon(":/resource/someip/offerservice.svg"));
                }
            }
        }
        else return;
        auto service = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, intsanceName);
        if(service == nullptr) return;
        auto fieldDataMap = mp["FieldData"].value<QMap<QString, QString>>();
        for(auto fieldIt = fieldDataMap.begin(); fieldIt != fieldDataMap.end(); fieldIt++)
        {
            auto fieldName = fieldIt.key();
            auto fieldData = fieldIt.value();
            FieldValue fieldValue;
            fieldValue.value = hexStringToVector(fieldData).data();
            fieldValue.len = hexStringToVector(fieldData).size();
            someIpManger->setFielValue(service->serviceInterfaceId, fieldName.toStdString().data(), &fieldValue);
        }
        if(instanceRoleEnum == InstanceRole::Client)
        {
            auto methodDataMap = mp["MethodData"].value<QMap<quint16, QString>>();
            for(auto methodIt = methodDataMap.begin(); methodIt != methodDataMap.end(); methodIt++)
            {
                auto methodId = methodIt.key();
                auto methodData = methodIt.value();
                FieldValue fieldValue;
                fieldValue.value = hexStringToVector(methodData).data();
                fieldValue.len = hexStringToVector(methodData).size();
                someIpManger->callServiceMethodByDll(service->serviceInterfaceId, methodId, &fieldValue, true);
            }
        }
        QList<QPair<QString, quint16>> funcPairList;
        for(auto &interfaceMethod : *service->method)
        {
            funcPairList.append({interfaceMethod->shortName.data(), interfaceMethod->methodId});
        }
        if(instanceRoleEnum == InstanceRole::Server)
        {
//            if(!m_pythonHandler->configPythonHandler(service->serviceInterfaceId, QFileInfo(pythonFilePath).absolutePath(), QFileInfo(pythonFilePath).baseName(), funcPairList))
//            {
                // 如果没有配置成功，可能是新电脑上存储的python路径中找不到该python文件，在项目路径下再找一次
                QString pyPath=QString("%1/%2").arg(QFileInfo(proPath).path())
                        .arg(QFileInfo(pythonFilePath).fileName());
                m_pythonHandler->configPythonHandler(service->serviceInterfaceId, QFileInfo(pyPath).absolutePath(), QFileInfo(pyPath).baseName(), funcPairList);
//            }
        }
        m_InstanceList.append({intsanceName,fileName});
    }
}

/// @date: 2025.07.03 change by wtf
/// @brief: 当field类型变量含有vector类型元素时，更改vector大小该槽函数会响应
void SomeipServerClientSettingWindow::onUpdateVectorData()
{
    if(p_FieldModel==nullptr||p_FieldModel->getRootItem()==nullptr||p_FieldModel->getRootItem()->child(0)==nullptr) return;
    auto fieldInfo = p_FieldModel->getRootItem()->child(0)->getFieldInfo();
    if(fieldInfo == nullptr) return;
    if(p_CurrentClickItem == nullptr) return;
    auto fieldName = p_CurrentClickItem->text();
    if(p_CurrentClickItem->parent() == nullptr) return;
    auto fileName = p_CurrentClickItem->parent()->data(FILE_NAME_ROLE).toString();
    FieldRawDataType rawData;
    p_FieldModel->getRootItem()->child(0)->getRawData(rawData);
    p_FieldModel->removeAllData();
    bool flag;
    p_FieldModel->appendData(fieldInfo, rawData, flag);
    p_FieldModel->expandAllItemsExt(rawData, flag);
    ui->propertiesView->expandAll();
    emit updateVectorSize(fileName, fieldName);
}

void SomeipServerClientSettingWindow::onUpdateVectorDataMethod()
{
    if(p_MethodModel==nullptr||p_MethodModel->getRootItem()==nullptr||p_MethodModel->getRootItem()->child(0)==nullptr) return;
    auto methodInfo = p_MethodModel->getRootItem()->child(0)->getMethodInfoPtr();
    if(methodInfo == nullptr) return;
    if(p_CurrentClickItem == nullptr) return;
    FieldRawDataType rawData;
    p_MethodModel->getParameterInData(rawData);
    p_MethodModel->removeAllData();
    p_MethodModel->appendData(methodInfo);
    p_MethodModel->fillInputNodeByData(rawData);
    ui->propertiesView->expandAll();
}

/// @date: 2025.07.03 change by wtf
/// @brief: 当someip服务中某个field数据被改变并且该field具有notifier方法时调用该槽函数
void SomeipServerClientSettingWindow::onSigRecvFieldValue(ServiceId serviceId, MethodId method, const QString &fieldName, const QByteArray &bytes)
{
    Q_UNUSED(serviceId);
    Q_UNUSED(method);
    if(p_CurrentClickItem == nullptr) return;
    auto currentFieldName = p_CurrentClickItem->text();
    // 如果被更改的field数据与当前所处field页面名称不同不做刷新，在下一次打开该field页面时会读取历史field数据，对field数据进行显示
    if(currentFieldName != fieldName) return;
    auto fileNameItem = p_CurrentClickItem->parent();
    if(fileNameItem == nullptr) return;
    auto fileName = fileNameItem->data(FILE_NAME_ROLE).toString();
    auto filedInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fileName, fieldName);
    if(filedInfo==nullptr) return;
    p_FieldModel->removeAllData();
    RawDataType rawData;
    QString showInfo;
    rawData.resize(bytes.length());
    memcpy(rawData.data(), bytes.data(), bytes.length());
    getTraceData(rawData, showInfo);
    if(!buildItemsByRawData(rawData, filedInfo))
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Success", showInfo);
    }
    else
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Fail", showInfo);
    }
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::onSigRecvMethodValue(ServiceId serviceId, MethodId method, const QByteArray &bytes, char returnCode)
{
    Q_UNUSED(serviceId);
    if(p_CurrentClickItem == nullptr) return;
    auto currentMethodName = p_CurrentClickItem->text();
    if(p_MethodModel==nullptr||p_MethodModel->getRootItem()==nullptr||p_MethodModel->getRootItem()->child(0)==nullptr) return;
    auto methodInfo = p_MethodModel->getRootItem()->child(0)->getMethodInfoPtr();
    if(methodInfo == nullptr) return;
    if(methodInfo->methodId != method) return;
    FieldRawDataType rawData;
    rawData.resize(bytes.size());
    memcpy(rawData.data(), bytes.data(), rawData.size());
    QString showData;
    getTraceData(rawData, showData);
    p_MethodModel->fillOutputNodeByData(rawData);
    addCallProcess(methodInfo->shortName.data(), Direction_ENUM::Method_Response, QString::number(returnCode), showData);
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::onUpdateMethodOutValueItem(ServiceId serviceId, MethodId method, RawDataType inData, RawDataType outData)
{
    if(p_CurrentClickItem == nullptr) return;
    if(p_MethodModel==nullptr||p_MethodModel->getRootItem()==nullptr||p_MethodModel->getRootItem()->child(0)==nullptr) return;
    auto methodInfo = p_MethodModel->getRootItem()->child(0)->getMethodInfoPtr();
    if(methodInfo == nullptr) return;
    auto instanceItem = p_CurrentClickItem->parent();
    if(instanceItem == nullptr) return;
    auto fileName = instanceItem->data(FILE_NAME_ROLE).toString();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceItem->text());
    if(interface == nullptr) return;
    if(interface->serviceInterfaceId != serviceId || methodInfo->methodId != method) return;
    auto serviceRole = someIpManger->getInstanceRole(fileName, instanceItem->text());
    if(serviceRole != Server) return;
    QString inShowString, outShowString;
    getTraceData(inData, inShowString);
    getTraceData(outData, outShowString);
    addCallProcess(methodInfo->shortName.data(), Direction_ENUM::Method_Call, "Success", inShowString);
    addCallProcess(methodInfo->shortName.data(), Direction_ENUM::Method_Response, "Success", outShowString);
    p_MethodModel->removeAllData();
    p_MethodModel->appendData(methodInfo);
    p_MethodModel->fillInputNodeByData(inData);
    p_MethodModel->fillOutputNodeByData(outData);
     ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::on_serviceView_clicked(const QModelIndex &index)
{
    int nIndex = getNodeLevel(index);
    QStandardItem *item = p_ServiceModel->itemFromIndex(index);
    if(item==nullptr)
        return;
    ui->lb_Vlan->clear();
    clearModelData(p_PropertiesModel);
    if(nIndex == 0) return;
    switch (nIndex)
    {
    case 1:
    {
        QString fileNm = item->data(FILE_NAME_ROLE).toString();
        QString vlanId = AppSingleton<ArxmlServiceInfo>::instance().getVlanIdStrByInstanceNm(fileNm, item->text());
        ui->lb_Vlan->setText(vlanId);
        break;
    }
    case 2:
    {
        p_CurrentClickItem = item;
        QStandardItem *itemParent = item->parent();
        if(itemParent==nullptr) return;
        QString fileNm = itemParent->data(FILE_NAME_ROLE).toString();
        if(item->data(ITEM_FUNCTION_ROLE) == "field")
        {
            auto instanceRole = someIpManger->getInstanceRole(fileNm, itemParent->text());
            if(instanceRole==InstanceRole::Client)
            {
                ui->buttonStackWidget->setCurrentIndex(1);
                auto fieldInfo=AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fileNm, item->text());
                if(fieldInfo==nullptr) return;
                ui->pb_Get->setEnabled(ArxmlServiceInfo::isFieldHasGetting(fieldInfo->hasGetSetNotifier));
                ui->pb_Set->setEnabled(ArxmlServiceInfo::isFieldHasSetting(fieldInfo->hasGetSetNotifier));

            }
            else
                ui->buttonStackWidget->setCurrentIndex(0);
            showFiledInfo(item->text());
        }
        else if(item->data(ITEM_FUNCTION_ROLE) == "method")
        {
            ui->buttonStackWidget->setCurrentIndex(2);
            auto instanceRole = someIpManger->getInstanceRole(fileNm, itemParent->text());
            ui->methodCall->setEnabled(instanceRole==InstanceRole::Client);
            showMethodInfo(item->text());
        }
        QString vlanId = AppSingleton<ArxmlServiceInfo>::instance().getVlanIdStrByInstanceNm(fileNm, itemParent->text());

        ui->lb_Vlan->setText(vlanId);
        break;
    }
    default:
        return;
    }
}

int SomeipServerClientSettingWindow::getNodeLevel(const QModelIndex &index)
{
    int level = 0;
    QModelIndex current = index;
    while (current.isValid())
    {
        current = current.parent();
        ++level;
    }
    return level - 1;
}

void SomeipServerClientSettingWindow::showFiledInfo(const QString &fieldName)
{
    if(p_CurrentClickItem == nullptr) return;
    ui->propertiesView->setModel(p_FieldModel);
    FieldRawDataType rawData;
    FieldDelegate *delegate = new FieldDelegate(this);
    auto instanceItem = p_CurrentClickItem->parent();
    if(instanceItem==nullptr) return;
    QString fileNm = instanceItem->data(FILE_NAME_ROLE).toString();
    ui->propertiesView->setItemDelegate(delegate);
    auto filedInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fileNm, fieldName);
    if(filedInfo==nullptr)
        return;
    auto cppType = AppSingleton<ArxmlServiceInfo>::instance().getCppTypeByFieldName(fileNm, fieldName);
    if(cppType==nullptr)
        return;
    auto instanceNm = instanceItem->text();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface==nullptr) return;
    auto serviceId = interface->serviceInterfaceId;
    auto cpp = filedInfo->Cpp;
    FieldValue fieldValue;
    int ret = someIpManger->readFieldValue(serviceId, fieldName.toLatin1().data(), &fieldValue);
    p_FieldModel->removeAllData();
    if(ret != 0)
    {
        p_FieldModel->appendData(filedInfo);
        p_FieldModel->expandAllItems();
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Fail", "");
    }
    else
    {
        QString showInfo;
        rawData.resize(fieldValue.len);
        memcpy(rawData.data(), fieldValue.value, fieldValue.len);
        getTraceData(rawData, showInfo);
        if(!buildItemsByRawData(rawData, filedInfo))
        {
            addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Success", showInfo);
        }
        else
        {
            addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Fail", showInfo);
        }
    }
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::showMethodInfo(const QString &methodName)
{
    if(p_CurrentClickItem == nullptr) return;
    ui->propertiesView->setModel(p_MethodModel);
    MethodDelegate *delegate = new MethodDelegate(this);
    auto instanceItem = p_CurrentClickItem->parent();
    if(instanceItem==nullptr)
        return;
    QString fileNm = instanceItem->data(FILE_NAME_ROLE).toString();
    auto instanceName = instanceItem->text();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceName);
    if(interface == nullptr) return;
    ui->propertiesView->setItemDelegate(delegate);
    auto methodInfo = AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoByName(fileNm, methodName);
    if(methodInfo == nullptr) return;
    auto instanceRole = someIpManger->getInstanceRole(fileNm, instanceName);
    if(instanceRole == Server)
    {
        p_MethodModel->setEditEnable(false);
    }
    else
    {
        p_MethodModel->setEditEnable(true);
    }
    p_MethodModel->removeAllData();
    p_MethodModel->appendData(methodInfo);
    FieldValue fieldInValue;
    FieldValue fieldOutValue;
    RawDataType fieldInRawData;
    RawDataType fieldOutRawData;
    char returnCode;
    auto ret = someIpManger->readLastMethodCallInfo(interface->serviceInterfaceId, methodInfo->methodId, fieldInValue, fieldOutValue, returnCode);
    if(!ret)
    {
        fieldInRawData.resize(fieldInValue.len);
        memcpy(fieldInRawData.data(), fieldInValue.value, fieldInRawData.size());
        fieldOutRawData.resize(fieldOutValue.len);
        memcpy(fieldOutRawData.data(), fieldOutValue.value, fieldOutRawData.size());
        p_MethodModel->fillInputNodeByData(fieldInRawData);
        p_MethodModel->fillOutputNodeByData(fieldOutRawData);
    }
    else
    {
        p_MethodModel->fillInputNode();
    }
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::clearModelData(QStandardItemModel *model)
{
    while (model->rowCount() > 0)
    {
        model->removeRow(0);
    }
}

bool SomeipServerClientSettingWindow::addInstanceItem(const QPair<QString, QString> instanceList)
{
    QString instanceName = instanceList.first;
    QString fileName = instanceList.second;
    QStandardItem *item = new QStandardItem(instanceName);
    item->setData(fileName, FILE_NAME_ROLE);
    p_TopInstanceItem->appendRow(item);
    auto inif = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(fileName, instanceName);
    auto fields = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoStrByIName(fileName, inif);
    auto methods = AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoStrByIName(fileName, inif);
    auto eventGrps = AppSingleton<ArxmlServiceInfo>::instance().getEventGroupStrByIName(fileName, inif);
    for(auto& field : fields)
    {
        QStandardItem *fieldItem = new QStandardItem(field);
        fieldItem->setData("field", ITEM_FUNCTION_ROLE);
        fieldItem->setIcon(QIcon(":/resource/someip/field.svg"));
        item->appendRow(fieldItem);
    }
    for(auto& method : methods)
    {
        QStandardItem *methodItem = new QStandardItem(method);
        methodItem->setData("method", ITEM_FUNCTION_ROLE);
        methodItem->setIcon(QIcon(":/resource/someip/function.svg"));
        item->appendRow(methodItem);
    }
    ui->serviceView->expand(item->index());
    bool flag=configInstance(item, nullptr);
    return flag==true?true:false;
}

void SomeipServerClientSettingWindow::expandInstanceItem(QStandardItem *item)
{
    if(item->hasChildren())
    {
        for(int row = 0; row < item->rowCount(); ++row)
        {
            QStandardItem *child = item->child(row, 0);
            if (child) ui->serviceView->expand(child->index());
        }
    }
}

bool SomeipServerClientSettingWindow::configInstance(QStandardItem *item, QStandardItem *curItem)
{
    int ret=0;
    QString insName = item->text();
    QString fileName = item->data(FILE_NAME_ROLE).toString();
    auto type = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, insName);
    auto interfaceInfomation = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, insName);
    auto fldx = interfaceInfomation->field;
    int fdSz = fldx->size();
    vector<ServiceField> fields;
    vector<RawDataType> rawDatas;
    fields.resize(fdSz);
    rawDatas.resize(fdSz);
    int index = 0;
    for(auto& fd : *fldx)
    {
        auto status = fd->hasGetSetNotifier;
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasGetting(status))
        {
            fields[index].fieldFunction.getter=fd->getting->methodId;
        }
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasSetting(status))
        {
            fields[index].fieldFunction.setter=fd->setting->methodId;
        }
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(status))
        {
            fields[index].fieldFunction.notify=fd->notifier->eventId;
        }
        fields[index].fieldName=fd->shortName.c_str();
        setFileInfoValue(fields[index], fd->Cpp, rawDatas[index]);
        index++;
    }
    if(type == REQUIRED_INSTANCE)
    {
        auto providedInstance = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName, insName);
        ret=someIpManger->configInstance(winId(), fileName, providedInstance, Server);
        if(!ret)
            item->setIcon(QIcon(":/resource/someip/offerservice.svg"));
    }
    else if(type == PROVIDED_INSTANCE)
    {
        auto requiredInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, insName);
        ret=someIpManger->configInstance(winId(), fileName, requiredInstance, Client, AllGroup);
        if(!ret)
            item->setIcon(QIcon(":/resource/someip/customerservice.svg"));
    }
    return ret==0?true:false;
}

void SomeipServerClientSettingWindow::removeInstance(const QString &fileNm, const QString &instanceNm)
{
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface == nullptr) return;
    auto serviceId = interface->serviceInterfaceId;
    auto role = someIpManger->getInstanceRole(fileNm, instanceNm);
    if(role == Server)
    {
        someIpManger->rmOfferService(winId(), serviceId);
    }
    else
    {
        someIpManger->rmRequiredService(winId(), serviceId);
    }
    if(m_InstanceList.contains({instanceNm, fileNm}))
    {
        m_InstanceList.removeOne({instanceNm, fileNm});
    }
    m_pythonHandler->removePythonHandler(serviceId);
}

void SomeipServerClientSettingWindow::getTraceData(RawByteArray &rawData, QString &showInfo)
{
    showInfo.clear();
    for(size_t i = 0; i < rawData.size(); ++i)
    {
        showInfo += QString("%1").arg(static_cast<unsigned char>(rawData[i]), 2, 16, QChar('0'));
        if (i < rawData.size() - 1)
        {
            showInfo += " ";
        }
    }
}

void SomeipServerClientSettingWindow::makeRawDataByElementValue(RawByteArray &rawData, std::shared_ptr<Cpp> cppType, ElementValue value)
{
    auto category = cppType->categry;
    if(category == TYPE_REFERENCE)
    {
        auto dataType = cppType->type;
        switch (dataType)
        {
        case bool_type:
        {
            bool tmpVal = value.value();
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(bool));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = value.value();
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(uint8_t));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = value.value();
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(int8_t));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = value.value();
            rawData.resize(2);
            memcpy(rawData.data(), &tmpVal, sizeof(uint16_t));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = value.value();
            rawData.resize(2);
            memcpy(rawData.data(), &tmpVal, sizeof(int16_t));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = value.value();
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(uint32_t));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = value.value();
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(int32_t));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = value.value();
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(uint64_t));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = value.value();
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(int64_t));
            break;
        }
        case float_type:
        {
            float tmpVal = value.value();
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(float));
            break;
        }
        case double_type:
        {
            double tmpVal = value.value();
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(double));
            break;
        }
        default:
        {
            break;
        }
        }
    }
    else
    {
        rawData.resize(value.getTypeLen());
        if(category == STRING)
        {
            memcpy(rawData.data(), value.Data.stringData, value.getTypeLen());
        }
        else
        {
            memcpy(rawData.data(), value.Data.complexData, value.getTypeLen());
        }
    }
}

void SomeipServerClientSettingWindow::setFileInfoValue(ServiceField &serviceField, std::shared_ptr<Cpp> cpp, RawDataType &rawData)
{
    if(cpp == nullptr) return;
    int ret = someIpManger->makeRawData(rawData, cpp);
    if(ret == -1)
    {
        return;
    }
    serviceField.fieldValue.value = rawData.data();
    serviceField.fieldValue.len = rawData.size();
}

/// @date: 2025.05.07 change by wtf
/// @brief: 根据接收到的报文，创建节点，false代表成功
bool SomeipServerClientSettingWindow::buildItemsByRawData(RawDataType &rawData, std::shared_ptr<FieldInfo> fieldInfo)
{
    bool errorFlag = false;
    p_FieldModel->appendData(fieldInfo, rawData, errorFlag);
    p_FieldModel->expandAllItemsExt(rawData ,errorFlag);
    if(errorFlag)
    {
        p_FieldModel->removeAllData();
        p_FieldModel->appendData(fieldInfo);
        p_FieldModel->expandAllItems();
    }
    return errorFlag;
}

InstanceRole SomeipServerClientSettingWindow::convertTypeStrToEnum(const QString &typeName)
{
    if(typeName == "Server")
        return InstanceRole::Server;
    else if(typeName == "Client")
        return InstanceRole::Client;
    else
        return InstanceRole::UnKnown;
}

QString SomeipServerClientSettingWindow::vectorToHexString(const std::vector<char>& data)
{
    QString hexString;
    for (char c : data)
    {
        hexString.append(QString("%1").arg(static_cast<uchar>(c), 2, 16, QChar('0')).toUpper());
    }
    return hexString;
}

vector<char> SomeipServerClientSettingWindow::hexStringToVector(const QString &hexString)
{
    vector<char> result;

    // 确保十六进制字符串长度为偶数
    if (hexString.length() % 2 != 0)
    {
        return result;
    }

    // 处理每两个字符（一个字节）
    for (int i = 0; i < hexString.length(); i += 2) {
        bool ok;
        char byte = static_cast<char>(hexString.mid(i, 2).toUShort(&ok, 16));
        if (!ok) {
            return vector<char>(); // 转换失败时返回空向量
        }
        result.push_back(byte);
    }

    return result;
}

void SomeipServerClientSettingWindow::on_pb_Apply_clicked()
{
    RawByteArray rawData;
    auto topItem = p_FieldModel->getRootItem()->child(0);
    if(topItem==nullptr)
        return;
    auto filedInfo = topItem->getFieldInfo();
    if(filedInfo == nullptr) return;
    if(p_CurrentClickItem == nullptr) return;
    auto instanceNm = p_CurrentClickItem->parent()->text();
    auto fileNm = p_CurrentClickItem->parent()->data(FILE_NAME_ROLE).toString();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface == nullptr) return;
    auto serviceId = interface->serviceInterfaceId;
    auto cpp = filedInfo->Cpp;
    int ret = 0;
    topItem->getRawData(rawData);
    FieldValue fieldValue;
    fieldValue.value = rawData.data();
    fieldValue.len = rawData.size();
    ret = someIpManger->setFielValue(serviceId, filedInfo->shortName.data(), &fieldValue);
    QString showData;
    getTraceData(rawData, showData);
    if(ret == 0)
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Tx, "Success", showData);
    }
    else
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Tx, "Fail", showData);
    }
}

void SomeipServerClientSettingWindow::on_pb_Get_clicked()
{
    auto topItem = p_FieldModel->getRootItem()->child(0);
    if(topItem==nullptr)
        return;
    auto filedInfo = topItem->getFieldInfo();
    auto cpp = filedInfo->Cpp;
    if(p_CurrentClickItem == nullptr) return;
    auto instanceNm = p_CurrentClickItem->parent()->text();
    auto fileNm = p_CurrentClickItem->parent()->data(FILE_NAME_ROLE).toString();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface == nullptr) return;
    auto serviceId = interface->serviceInterfaceId;
    /// @date: 2025.05.07 change by wtf
    /// @brief: 点击get按钮调用get方法，调用get方法后会立即发送一条someip数据，然后在回调函数中对界面进行更新
    someIpManger->callServiceMethodByDll(serviceId, filedInfo->getting->methodId, nullptr, true);
}

void SomeipServerClientSettingWindow::on_pb_Set_clicked()
{
    RawByteArray rawData;
    auto topItem = p_FieldModel->getRootItem()->child(0);
    if(topItem==nullptr)
        return;
    auto filedInfo = topItem->getFieldInfo();
    if(filedInfo == nullptr) return;
    if(p_CurrentClickItem == nullptr) return;
    auto instanceNm = p_CurrentClickItem->parent()->text();
    auto fileNm = p_CurrentClickItem->parent()->data(FILE_NAME_ROLE).toString();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface == nullptr) return;
    auto serviceId = interface->serviceInterfaceId;
    auto cpp = filedInfo->Cpp;
    if(cpp==nullptr)
        return;
    int ret = 0;
    topItem->getRawData(rawData);
    FieldValue fieldValue;
    fieldValue.value = rawData.data();
    fieldValue.len = rawData.size();
    ret = someIpManger->setFielValue(serviceId, filedInfo->shortName.data(), &fieldValue);
    QString showData;
    getTraceData(rawData, showData);
    if(ret == 0)
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Tx, "Success", showData);
    }
    else
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Tx, "Fail", showData);
    }
}

void SomeipServerClientSettingWindow::on_pushButton_clicked()
{
    auto selResults = AppSingleton<EthernetMsgDisplayDialog>::instance().getSelectResult();
    bool flag=true;
    QStringList eciList;
    for(auto& result : selResults)
    {
        if(m_InstanceList.contains(result))
        {
            continue;
        }
        if(addInstanceItem(result)==false)
        {
            flag=false;
            eciList.append(result.first);
        }
        m_InstanceList.append(result);
    }
    if(!flag)
    {
        QString waringInfo="Instance Config Error{";
        for(int i=0;i<eciList.size();i++)
        {
            auto eci=eciList[i];
            waringInfo.append(eci+",");
            if(i!=(eciList.size()-1))
            {
                waringInfo.append(",");
            }
        }
        waringInfo.append("}");
        waringInfo.remove(waringInfo.size()-1);
        QMessageBox::warning(this,"waring",waringInfo);
    }
}

void SomeipServerClientSettingWindow::on_serviceView_customContextMenuRequested(const QPoint &pos)
{
    auto index = ui->serviceView->indexAt(pos);
    if(!index.isValid()) return;
    auto item = p_ServiceModel->itemFromIndex(index);
    if(item == nullptr) return;
    int nodeLevel = getNodeLevel(index);
    if(nodeLevel == 1)
    {
        QAction actRemove;
        actRemove.setText(tr("Remove instance"));
        connect(&actRemove, &QAction::triggered, [=](){
            int row = item->row();
            QString instanceNm = item->text();
            QString fileNm = item->data(FILE_NAME_ROLE).toString();
            removeInstance(fileNm, instanceNm);
            auto parentItem = item->parent();
            if(parentItem != nullptr)
            {
                parentItem->removeRow(row);
            }
            ui->serviceView->reset();
            ui->serviceView->expandAll();
        });
        p_instanceMenu->addAction(&actRemove);
        QAction actProperties;
        actProperties.setText(tr("Properties"));
        connect(&actProperties, &QAction::triggered, [=](){
            QString instanceNm = item->text();
            QString fileNm = item->data(FILE_NAME_ROLE).toString();
            InstanceProperties instanceProperties(fileNm, instanceNm);
            instanceProperties.exec();
        });
        p_instanceMenu->addAction(&actProperties);
        auto fileName = item->data(FILE_NAME_ROLE).toString();
        auto instanceName = item->text();
        auto instanceRole = someIpManger->getInstanceRole(fileName, instanceName);
        QAction actSetAsProvider;
        actSetAsProvider.setText(tr("Set this Instance as Provider"));
        connect(&actSetAsProvider, &QAction::triggered, [=](){
            int ret=0;
            auto instanceName = item->text();
            auto fileName = item->data(FILE_NAME_ROLE).toString();
            auto insType = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, instanceName);
            auto service = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
            if(insType == REQUIRED_INSTANCE)
            {
                auto requiredInstance = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName, instanceName);
                if(requiredInstance==nullptr)
                    return;
                someIpManger->rmOfferService(winId(), service->serviceInterfaceId);
                ret=someIpManger->configInstance(winId(), fileName, requiredInstance, InstanceRole::Server);
            }
            else
            {
                auto providedInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, instanceName);
                if(providedInstance==nullptr)
                    return;
                someIpManger->rmRequiredService(winId(), service->serviceInterfaceId);
                ret=someIpManger->configInstance(winId(), fileName, providedInstance, InstanceRole::Server);
            }
            if(!ret)
                item->setIcon(QIcon(":/resource/someip/offerservice.svg"));
            else
                QMessageBox::warning(this,tr("Waring"),tr("Instance Config Error"));
        });
        QAction actSetAsRequired;
        actSetAsRequired.setText(tr("Set this Instance as Required"));
        connect(&actSetAsRequired, &QAction::triggered, [=](){
            auto instanceName = item->text();
            auto fileName = item->data(FILE_NAME_ROLE).toString();
            auto insType = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, instanceName);
            auto service = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
            auto egrps = service->eventGroup;
            QList<QString> egrpIdStr;
            for(auto &event : *egrps)
            {
                egrpIdStr.append(QString("%1(0x%2)").arg(event->shortName.data()).arg(event->eventGroupId));
            }
            RequiredInstanceEventGroupIdDialog dialog(egrpIdStr, this);
            QString selEventGrpStr;
            auto ret = dialog.getComboxStr(selEventGrpStr);
            if(ret == -1) return;
            if(insType == REQUIRED_INSTANCE)
            {
                auto requiredInstance = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName, instanceName);
                if(requiredInstance==nullptr)
                    return;
                someIpManger->rmOfferService(winId(), service->serviceInterfaceId);
                if(selEventGrpStr == "All EventGroup")
                {
                    ret=someIpManger->configInstance(winId(), fileName, requiredInstance, InstanceRole::Client, EventGroupMode::AllGroup);
                }
                else
                {
                    auto leftIndex = selEventGrpStr.indexOf("(");
                    int len = selEventGrpStr.size() - leftIndex - 2;
                    selEventGrpStr = selEventGrpStr.mid(leftIndex + 1, len);
                    bool ok;
                    ret=someIpManger->configInstance(winId(), fileName, requiredInstance, InstanceRole::Client, EventGroupMode::SingleGroup, selEventGrpStr.toUInt(&ok, 16));
                }
            }
            else
            {
                auto providedInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, instanceName);
                if(providedInstance==nullptr)
                    return;
                someIpManger->rmRequiredService(winId(), service->serviceInterfaceId);
                if(selEventGrpStr == "All EventGroup")
                {
                    ret=someIpManger->configInstance(winId(), fileName, providedInstance, InstanceRole::Client, EventGroupMode::AllGroup);
                }
                else
                {
                    auto leftIndex = selEventGrpStr.indexOf("(");
                    int len = selEventGrpStr.size() - leftIndex - 2;
                    selEventGrpStr = selEventGrpStr.mid(leftIndex + 1, len);
                    bool ok;
                    ret=someIpManger->configInstance(winId(), fileName, providedInstance, InstanceRole::Client, EventGroupMode::SingleGroup, selEventGrpStr.toUInt(&ok, 16));
                }
            }
            if(!ret)
                item->setIcon(QIcon(":/resource/someip/customerservice.svg"));
            else
                QMessageBox::warning(this,tr("Waring"),tr("Instance Config Error"));
        });
        QAction actLoadPythonFile;
        actLoadPythonFile.setCheckable(true);
        auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
        if(interface == nullptr) return;
        auto serviceId = interface->serviceInterfaceId;
        if(m_pythonHandler->getInstancePythonLoadStatus(serviceId))
        {
            actLoadPythonFile.setChecked(true);
        }
        actLoadPythonFile.setText(tr("Load python file"));
        connect(&actLoadPythonFile, &QAction::triggered, [=](){
            QString pyFileName{QFileDialog::getOpenFileName(this, tr("select python file"), QDir::currentPath(), "*.py")};
            auto instanceName = item->text();
            auto fileName = item->data(FILE_NAME_ROLE).toString();
            auto service = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
            if(service == nullptr) return;
            auto serviceId = service->serviceInterfaceId;
            QList<QPair<QString, quint16>> funcPairList;
            for(auto &method : *service->method)
            {
                funcPairList.append({method->shortName.data(), method->methodId});
            }
            bool configFlag = m_pythonHandler->configPythonHandler(serviceId, QFileInfo(pyFileName).absolutePath(), QFileInfo(pyFileName).baseName(), funcPairList);
            if(!configFlag)
            {

            }
        });
        if(instanceRole == Client)
        {
            p_instanceMenu->addAction(&actSetAsProvider);
        }
        else if(instanceRole == Server)
        {
            p_instanceMenu->addAction(&actSetAsRequired);
            p_instanceMenu->addAction(&actLoadPythonFile);
        }
        else
        {
            p_instanceMenu->addAction(&actSetAsProvider);
            p_instanceMenu->addAction(&actSetAsRequired);
        }
        auto globalPoint = ui->serviceView->viewport()->mapToGlobal(pos);
        p_instanceMenu->move(globalPoint);
        p_instanceMenu->exec();
    }
    else if(nodeLevel == 2)
    {
        if(item->data(ITEM_FUNCTION_ROLE) == "field")
        {
            QAction fieldProperty;
            fieldProperty.setText(tr("Properties"));
            connect(&fieldProperty, &QAction::triggered, [=](){
                QString fieldName = item->text();
                auto parentItem = item->parent();
                if(parentItem == nullptr) return;
                QString fileNm = parentItem->data(FILE_NAME_ROLE).toString();
                FieldProperties fieldProperties(fileNm, fieldName);
                fieldProperties.exec();
            });
            p_fieldMenu->addAction(&fieldProperty);
            auto globalPoint = ui->serviceView->viewport()->mapToGlobal(pos);
            p_fieldMenu->move(globalPoint);
            p_fieldMenu->exec();
        }
        else if(item->data(ITEM_FUNCTION_ROLE) == "method")
        {
            QAction methodCopy;
            methodCopy.setText("Copy Text");
            connect(&methodCopy, &QAction::triggered, [=](){
                QString copyText = item->text();

                // 复制到剪贴板
                QClipboard *clipboard = QApplication::clipboard();
                clipboard->setText(copyText);
            });
            p_methodMenu->addAction(&methodCopy);
            auto globalPoint = ui->serviceView->viewport()->mapToGlobal(pos);
            p_methodMenu->move(globalPoint);
            p_methodMenu->exec();
        }
    }


}

void SomeipServerClientSettingWindow::on_pushButton_2_clicked()
{
    p_TraceModel->clearData();
}

void SomeipServerClientSettingWindow::on_methodCall_clicked()
{
    RawByteArray rawData;
    if(p_CurrentClickItem == nullptr) return;
    if(p_MethodModel==nullptr||p_MethodModel->getRootItem()==nullptr)
        return;
    auto topItem = p_MethodModel->getRootItem()->child(0);
    if(topItem==nullptr)
        return;
    auto methodInfo = topItem->getMethodInfoPtr();
    if(methodInfo == nullptr) return;
    auto instanceNm = p_CurrentClickItem->parent()->text();
    auto fileNm = p_CurrentClickItem->parent()->data(FILE_NAME_ROLE).toString();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface == nullptr) return;
    p_MethodModel->getParameterInData(rawData);
    auto serviceId = interface->serviceInterfaceId;
    auto fieldValue = FieldValue();
    fieldValue.value = rawData.data();
    fieldValue.len = rawData.size();
    auto ret = someIpManger->callServiceMethodByDll(serviceId, methodInfo->methodId, &fieldValue, true);
    if(!ret)
    {
        QString showData;
        getTraceData(rawData, showData);
        addCallProcess(methodInfo->shortName.data(), Direction_ENUM::Method_Call, "Success", showData);
    }
    else
    {
        addCallProcess(methodInfo->shortName.data(), Direction_ENUM::Method_Call, "Failed", "");
    }
}
