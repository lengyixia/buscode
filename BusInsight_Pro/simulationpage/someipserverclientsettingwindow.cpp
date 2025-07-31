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
#include "instanceproperties.h"
#include "fieldproperties.h"
#include "requiredinstanceeventgroupiddialog.h"
#include "pythonhandlercontrol.h"
#include "dysomeip.h"
#include "SettingsManager.h"
#include "someiphelp.h"
#include "someipoffersubscriptinfo.h"

#include <QFileDialog>
#include <QFileInfo>
#include <QClipboard>
#include <QStandardItemModel>
#include <QMessageBox>
#include <QTreeWidgetItem>
#include <QHeaderView>
#include <QTimer>
#include <QMenu>
#include <QSize>
#include <QSplitter>
#include <QToolBar>


typedef vector<uint16_t> VecUint16;
typedef shared_ptr<VecUint16> PVecUint16;

#define FILE_NAME_ROLE Qt::UserRole + 3
#define ITEM_FUNCTION_ROLE Qt::UserRole + 2

//SomeipServerClientSettingWindow::SomeipServerClientSettingWindow(int &configStatus,QWidget *parent) :
//    QMainWindow(parent),
//    ui(new Ui::SomeipServerClientSettingWindow)
//{
//    ui->setupUi(this);
//    initToolBar();
//    qRegisterMetaType<ElementValue>("ElementValue");
//    qRegisterMetaType<RawDataType>("RawDataType");
//    ui->serviceView->setHeaderHidden(true);
//    ui->serviceView->setEditTriggers(QAbstractItemView::NoEditTriggers);
//    p_ServiceModel = new QStandardItemModel(this);
//    ui->serviceView->setModel(p_ServiceModel);
//    // setPropertiesView
//    p_PropertiesModel = new QStandardItemModel(this);
//    p_PropertiesModel->setHorizontalHeaderLabels(QStringList() << "Name" << "Value");
//    ui->propertiesView->setModel(p_PropertiesModel);
//    ui->propertiesView->setColumnWidth(0, ui->propertiesView->width() / 2);
//    ui->propertiesView->header()->setStretchLastSection(true);
//    // set Table View
//    p_TraceModel = new SomeipTraceModel(this);
//    ui->tableView->setModel(p_TraceModel);
//    ui->tableView->setContextMenuPolicy(Qt::CustomContextMenu);
//    ui->tableView->setSelectionMode(QAbstractItemView::ExtendedSelection);
//    ui->tableView->horizontalHeader()->setStretchLastSection(true);
//    ui->tableView->setColumnWidth(SomeipTraceModel::Name, 200);
//    ui->tableView->setColumnWidth(SomeipTraceModel::Direction, 140);
//    ui->tableView->setColumnWidth(SomeipTraceModel::Status, 200);
//    QHeaderView *header = ui->tableView->horizontalHeader();
//    header->setDefaultAlignment(Qt::AlignLeft);
//    ui->pb_Apply->setEnabled(true);

//    p_FieldModel = new FieldModel(ui->propertiesView);
//    // 修改的field数据带有vector类型时调用该槽函数
//    connect(p_FieldModel, &FieldModel::updateVectorData, this, &SomeipServerClientSettingWindow::onUpdateVectorData);
//    p_MethodModel = new MethodModel(ui->propertiesView);
//    connect(p_MethodModel, &MethodModel::updateVectorData, this, &SomeipServerClientSettingWindow::onUpdateVectorDataMethod);

//    p_TopInstanceItem = new QStandardItem("Eth");
//    p_ServiceModel->appendRow(p_TopInstanceItem);
//    ui->serviceView->expand(p_TopInstanceItem->index());

//    p_instanceMenu = new QMenu(this);
//    p_fieldMenu = new QMenu(this);
//    p_methodMenu = new QMenu(this);
//    ui->serviceView->setContextMenuPolicy(Qt::CustomContextMenu);
//    configStatus=SomeIpManager::WillStartSomeIP();
//    someIpManger=SomeIpManager::Instance();
//    connect(someIpManger,&SomeIpManager::sigRecvFieldValue,this,&SomeipServerClientSettingWindow::onSigRecvFieldValue);
//    connect(someIpManger,&SomeIpManager::sigRecvMethodValue,this,&SomeipServerClientSettingWindow::onSigRecvMethodValue);
//    connect(someIpManger,&SomeIpManager::updataMethodOutValueItem,this,&SomeipServerClientSettingWindow::onUpdateMethodOutValueItem);
//    connect(this, &SomeipServerClientSettingWindow::updateVectorSize, someIpManger, &SomeIpManager::updateVectorSize);
//    auto &pythonHandler = AppSingleton<PythonHandlerControl>::instance();
//    m_pythonHandler = &pythonHandler;

//}

SomeipServerClientSettingWindow::SomeipServerClientSettingWindow(int &configStatus,QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::SomeipServerClientSettingWindow)
{
    ui->setupUi(this);
    initWindow();
    initToolBar();
    configStatus=someIpManger->WillStartSomeIP();
    // 设置服务订阅状态发生改变时用于通知的回调函数
    auto stateChangeFunc=std::bind(&SomeipServerClientSettingWindow::SubscripteStateCallback,this,std::placeholders::_1
                                   ,std::placeholders::_2,std::placeholders::_3,std::placeholders::_4);
    setSubscripteStateCallbackObj(stateChangeFunc);
}

SomeipServerClientSettingWindow::~SomeipServerClientSettingWindow()
{
    delete ui;
}

void SomeipServerClientSettingWindow::addCallProcess(const QString &name, Direction_ENUM direction, const QString &status, const RawByteArray &rawData)
{
    pSTD st;
    if(rawData.size()==0)
    {
        st.reset(new SomeipTraceData{name,direction,status,""});
    }
    else
    {
        QString showInfo;
        getTraceData(rawData,showInfo);
        st.reset(new SomeipTraceData{name,direction,status,showInfo});
    }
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
            RawDataType fieldInRawData,fieldOutRawData;
            char returnCode;
            auto serviceId = interface->serviceInterfaceId;
            someIpManger->readLastMethodCallInfo(serviceId,method->methodId,fieldInRawData,fieldOutRawData,returnCode);
            methodDataMap.insert(method->methodId, vectorToHexString(fieldInRawData));
        }
        mp.insert("MethodData", QVariant::fromValue(methodDataMap));
        result.push_back(mp);
    }

}

/// @date: 2025.07.03 change by wtf
/// @brief: 用于加载项目时使用，将上次项目保存的项目发送到someip服务当中
void SomeipServerClientSettingWindow::loadConfigInstance(const QList<QMap<QString, QVariant>> &mpList)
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
           m_pythonHandler->configPythonHandler(service->serviceInterfaceId, QFileInfo(pythonFilePath).absolutePath(), QFileInfo(pythonFilePath).baseName(), funcPairList);
        }
        m_InstanceList.append({intsanceName,fileName});
    }
}

void SomeipServerClientSettingWindow::addInstance(const QString &instanceName,int role)
{
    QString fileName=AppSingleton<ArxmlServiceInfo>::instance().getFileNameByInstanceName(instanceName);
    if(m_InstanceList.contains({instanceName,fileName}))
    {
        QMessageBox::warning(this,tr("Warning"),tr("This instance is already existing."));
        return;
    }
    m_InstanceList.push_back({instanceName,fileName});
    QStandardItem *item=new QStandardItem(instanceName);
    item->setData(fileName,FILE_NAME_ROLE);
    p_TopInstanceItem->appendRow(item);
    auto inif=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(fileName,instanceName);
    auto fields=AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoStrByIName(fileName,inif);
    auto methods=AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoStrByIName(fileName,inif);
    auto eventGrps=AppSingleton<ArxmlServiceInfo>::instance().getEventGroupStrByIName(fileName,inif);
    for(auto& field:fields)
    {
        QStandardItem *fieldItem=new QStandardItem(field);
        fieldItem->setData("field",ITEM_FUNCTION_ROLE);
        fieldItem->setIcon(QIcon(":/resource/someip/field_off.svg"));
        item->appendRow(fieldItem);
    }
    for(auto& method:methods)
    {
        QStandardItem *methodItem=new QStandardItem(method);
        methodItem->setData("method",ITEM_FUNCTION_ROLE);
        methodItem->setIcon(QIcon(":/resource/someip/function.svg"));
        item->appendRow(methodItem);
    }
    ui->serviceView->expand(item->index());
    auto type = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, instanceName);
    auto interfaceInfomation = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
    if(type == REQUIRED_INSTANCE)
    {
        auto providedInstance = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName, instanceName);
        if(role==0)
        {
            int ret=someIpManger->configInstance(winId(), fileName, providedInstance, Client, AllGroup);
            if(!ret)
                item->setIcon(QIcon(":/resource/someip/offerservice_off.svg"));
        }
        else
        {
            int ret=someIpManger->configInstance(winId(), fileName, providedInstance, Server);
            if(!ret)
                item->setIcon(QIcon(":/resource/someip/offerservice_off.svg"));
        }
    }
    else if(type == PROVIDED_INSTANCE)
    {
        auto requiredInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, instanceName);
        if(role==0)
        {
            int ret=someIpManger->configInstance(winId(), fileName, requiredInstance, Client, AllGroup);
            if(!ret)
                item->setIcon(QIcon(":/resource/someip/customerservice_off.svg"));
        }
        else
        {
            int ret=someIpManger->configInstance(winId(), fileName, requiredInstance, Server);
            if(!ret)
                item->setIcon(QIcon(":/resource/someip/customerservice_off.svg"));
        }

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
    emit someIpManger->updateVectorSize(fileName,fieldName);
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
        addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Rx,"Success",rawData);
    else
        addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Rx,"Fail",RawDataType());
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
    addCallProcess(methodInfo->shortName.data(), Direction_ENUM::Method_Response, QString::number(returnCode),rawData);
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
    addCallProcess(methodInfo->shortName.data(),Direction_ENUM::Method_Call,"Success",inData);
    addCallProcess(methodInfo->shortName.data(),Direction_ENUM::Method_Response,"Success",outData);
    p_MethodModel->removeAllData();
    p_MethodModel->appendData(methodInfo);
    p_MethodModel->fillInputNodeByData(inData);
    p_MethodModel->fillOutputNodeByData(outData);
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::SubscripteStateCallback(const SubscriptState *offersState, int offersStateNumber, const SubscriptState *requiresState, int requiresNumber)
{
    for(int i=0;i<offersStateNumber;i++)
    {
        SubscriptState state=offersState[i];
        auto serviceId=state.serviceId;
        auto isSubscript=state.state;
        auto instanceItem=getInstanceItemByServiceId(serviceId);
        if(!instanceItem)
            continue;
        if(isSubscript)
        {
            instanceItem->setIcon(QIcon(":/resource/someip/offerservice_on.svg"));
            auto eventGrpIdCount=state.groupIdNumber;
            auto eventGrpIds=state.groupId;
            QStringList fieldList;
            for(int index=0;index<eventGrpIdCount;index++)
            {
                auto egrpId=eventGrpIds[index];
                fieldList.append(AppSingleton<ArxmlServiceInfo>::instance().getFieldListByEventGroupId(serviceId,egrpId));
            }
            auto fieldCount=instanceItem->rowCount();
            for(int row=0;row<fieldCount;row++)
            {
                auto fieldItem=instanceItem->child(row);
                if(fieldList.contains(fieldItem->text()))
                    fieldItem->setIcon(QIcon(":/resource/someip/field_on.svg"));
                else
                    fieldItem->setIcon(QIcon(":/resource/someip/field_off.svg"));
            }
        }
        else
        {
            instanceItem->setIcon(QIcon(":/resource/someip/offerservice_off.svg"));
            auto fieldCount=instanceItem->rowCount();
            for(int row=0;row<fieldCount;row++)
            {
                auto fieldItem=instanceItem->child(row);
                fieldItem->setIcon(QIcon(":/resource/someip/field_off.svg"));
            }
        }
    }
    for(int i=0;i<requiresNumber;i++)
    {
        SubscriptState state=requiresState[i];
        auto serviceId=state.serviceId;
        auto isSubscript=state.state;
        auto instanceItem=getInstanceItemByServiceId(serviceId);
        if(!instanceItem)
            continue;
        if(isSubscript)
        {
            instanceItem->setIcon(QIcon(":/resource/someip/customerservice_on.svg"));
            auto eventGrpIdCount=state.groupIdNumber;
            auto eventGrpIds=state.groupId;
            QStringList fieldList;
            for(int index=0;index<eventGrpIdCount;index++)
            {
                auto egrpId=eventGrpIds[index];
                fieldList.append(AppSingleton<ArxmlServiceInfo>::instance().getFieldListByEventGroupId(serviceId,egrpId));
            }
            auto fieldCount=instanceItem->rowCount();
            for(int row=0;row<fieldCount;row++)
            {
                auto fieldItem=instanceItem->child(row);
                if(fieldList.contains(fieldItem->text()))
                    fieldItem->setIcon(QIcon(":/resource/someip/field_on.svg"));
                else
                    fieldItem->setIcon(QIcon(":/resource/someip/field_off.svg"));
            }
        }
        else
        {
            instanceItem->setIcon(QIcon(":/resource/someip/customerservice_off.svg"));
            auto fieldCount=instanceItem->rowCount();
            for(int row=0;row<fieldCount;row++)
            {
                auto fieldItem=instanceItem->child(row);
                fieldItem->setIcon(QIcon(":/resource/someip/field_off.svg"));
            }
        }

    }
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
    if(p_CurrentClickItem == nullptr)
        return;
    ui->propertiesView->setModel(p_FieldModel);
    ui->propertiesView->setItemDelegate(p_fieldDelegate);

    auto instanceItem=p_CurrentClickItem->parent();
    if(instanceItem==nullptr)
        return;

    QString fileName=instanceItem->data(FILE_NAME_ROLE).toString();
    auto filedInfo=AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fileName,fieldName);
    if(filedInfo==nullptr)
        return;

    auto instanceName=instanceItem->text();
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(interface==nullptr) return;

    auto serviceId=interface->serviceInterfaceId;
    auto cpp=filedInfo->Cpp;
    FieldValue fieldValue;
    int ret = someIpManger->readFieldValue(serviceId,fieldName.toLatin1().data(),&fieldValue);
    p_FieldModel->removeAllData();
    if(ret!=0)
    {
        p_FieldModel->appendData(filedInfo);
        p_FieldModel->expandAllItems();
        addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Rx,"Fail",RawDataType());
    }
    else
    {
        RawDataType rawData;
        rawData.resize(fieldValue.len);
        memcpy(rawData.data(),fieldValue.value,fieldValue.len);
        if(!buildItemsByRawData(rawData, filedInfo))
            addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Rx,"Success",rawData);
        else
            addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Rx,"Fail",rawData);
    }
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::showMethodInfo(const QString &methodName)
{
    if(p_CurrentClickItem==nullptr)
        return;

    ui->propertiesView->setModel(p_MethodModel);
    ui->propertiesView->setItemDelegate(p_methodDelegate);

    auto instanceItem=p_CurrentClickItem->parent();
    if(instanceItem==nullptr)
        return;

    QString fileName=instanceItem->data(FILE_NAME_ROLE).toString();
    auto instanceName=instanceItem->text();
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(interface==nullptr)
        return;

    auto methodInfo=AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoByName(fileName,methodName);
    if(methodInfo==nullptr)
        return;

    auto instanceRole = someIpManger->getInstanceRole(fileName,instanceName);
    p_MethodModel->setEditEnable(instanceRole==Server?false:true);

    p_MethodModel->removeAllData();
    p_MethodModel->appendData(methodInfo);

    RawDataType fieldInRawData;
    RawDataType fieldOutRawData;
    char returnCode;
    auto ret=someIpManger->readLastMethodCallInfo(interface->serviceInterfaceId,methodInfo->methodId,fieldInRawData,fieldOutRawData,returnCode);
    if(!ret)
    {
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
    while(model->rowCount()>0)
    {
        model->removeRow(0);
    }
}

bool SomeipServerClientSettingWindow::addInstanceItem(const QPair<QString, QString> instanceList)
{
    QString instanceName=instanceList.first;
    QString fileName=instanceList.second;
    QStandardItem *item=new QStandardItem(instanceName);
    item->setData(fileName,FILE_NAME_ROLE);
    p_TopInstanceItem->appendRow(item);
    auto inif=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(fileName,instanceName);
    auto fields=AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoStrByIName(fileName,inif);
    auto methods=AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoStrByIName(fileName,inif);
    auto eventGrps=AppSingleton<ArxmlServiceInfo>::instance().getEventGroupStrByIName(fileName,inif);
    for(auto& field:fields)
    {
        QStandardItem *fieldItem=new QStandardItem(field);
        fieldItem->setData("field",ITEM_FUNCTION_ROLE);
        fieldItem->setIcon(QIcon(":/resource/someip/field_off.svg"));
        item->appendRow(fieldItem);
    }
    for(auto& method:methods)
    {
        QStandardItem *methodItem=new QStandardItem(method);
        methodItem->setData("method",ITEM_FUNCTION_ROLE);
        methodItem->setIcon(QIcon(":/resource/someip/function.svg"));
        item->appendRow(methodItem);
    }
    ui->serviceView->expand(item->index());
    bool flag=configInstance(item);
    return flag;
}

bool SomeipServerClientSettingWindow::configInstance(QStandardItem *item)
{
    int ret=0;
    QString insName=item->text();
    QString fileName=item->data(FILE_NAME_ROLE).toString();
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
            item->setIcon(QIcon(":/resource/someip/offerservice_off.svg"));
    }
    else if(type == PROVIDED_INSTANCE)
    {
        auto requiredInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, insName);
        ret=someIpManger->configInstance(winId(), fileName, requiredInstance, Client, AllGroup);
        if(!ret)
            item->setIcon(QIcon(":/resource/someip/customerservice_off.svg"));
    }
    return ret==0?true:false;
}

void SomeipServerClientSettingWindow::removeInstance(const QString &fileNm, const QString &instanceNm)
{
    auto service=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm,instanceNm);
    if(!service)
        return;
    auto serviceId=service->serviceInterfaceId;
    auto role=someIpManger->getInstanceRole(fileNm,instanceNm);
    if(role==Server)
        someIpManger->rmOfferService(winId(),serviceId);
    else
        someIpManger->rmRequiredService(winId(),serviceId);
    if(m_InstanceList.contains({instanceNm,fileNm}))
        m_InstanceList.removeOne({instanceNm,fileNm});
    m_pythonHandler->removePythonHandler(serviceId);
}

void SomeipServerClientSettingWindow::getTraceData(const RawByteArray &rawData, QString &showInfo)
{
    showInfo.clear();
    for(size_t i=0;i<rawData.size();++i)
    {
        showInfo+=QString("%1").arg(static_cast<unsigned char>(rawData[i]),2,16,QChar('0'));
        if (i<rawData.size()-1)
        {
            showInfo+=" ";
        }
    }
}

void SomeipServerClientSettingWindow::setFileInfoValue(ServiceField &serviceField, std::shared_ptr<Cpp> cpp, RawDataType &rawData)
{
    if(cpp==nullptr)
        return;
    int ret=someIpManger->makeRawData(rawData, cpp);
    if(ret==-1)
        return;
    serviceField.fieldValue.value=rawData.data();
    serviceField.fieldValue.len=rawData.size();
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

QStandardItem *SomeipServerClientSettingWindow::getInstanceItemByServiceId(ServiceId serviceid)
{
    auto instanceCount=p_TopInstanceItem->rowCount();
    for(int i=0;i<instanceCount;i++)
    {
        auto instanceItem=p_TopInstanceItem->child(i);
        auto instanceName=instanceItem->text();
        auto fileName=instanceItem->data(FILE_NAME_ROLE).toString();
        auto service=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
        if(!service)
            continue;
        if(service->serviceInterfaceId==serviceid)
            return instanceItem;
    }
    return nullptr;
}

QStandardItem *SomeipServerClientSettingWindow::getFieldItemByFieldName(QStandardItem *instanceItem, const QString &fieldName)
{
    auto fieldCount=instanceItem->rowCount();
    for(int i=0;i<fieldCount;i++)
    {
        auto fieldItem=instanceItem->child(i);
        auto tfieldName=instanceItem->text();
        if(tfieldName==fieldName)
            return fieldItem;
    }
    return nullptr;
}

void SomeipServerClientSettingWindow::on_pb_Apply_clicked()
{
    if(p_CurrentClickItem==nullptr)
        return;

    auto topItem=p_FieldModel->getRootItem()->child(0);
    if(topItem==nullptr)
        return;

    auto filedInfo=topItem->getFieldInfo();
    if(filedInfo==nullptr)
        return;

    auto instanceItem=p_CurrentClickItem->parent();
    if(instanceItem==nullptr)
        return;

    auto instanceName=instanceItem->text();
    auto fileName=instanceItem->data(FILE_NAME_ROLE).toString();
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(interface==nullptr)
        return;
    auto serviceId=interface->serviceInterfaceId;

    RawByteArray rawData;
    topItem->getRawData(rawData);
    FieldValue fieldValue;
    fieldValue.value=rawData.data();
    fieldValue.len=rawData.size();
    int ret=someIpManger->setFielValue(serviceId,filedInfo->shortName.data(),&fieldValue);
    if(ret==0)
    {
        addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Tx,"Success",rawData);
        static QByteArray fieldBytes(rawData.data(),rawData.size());
        emit someIpManger->sigUpDateFieldData(0,0,filedInfo->shortName.data(),fieldBytes);
    }
    else
    {
        addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Tx,"Fail",rawData);
    }
}

void SomeipServerClientSettingWindow::on_pb_Get_clicked()
{
    if(p_CurrentClickItem==nullptr)
        return;

    auto topItem=p_FieldModel->getRootItem()->child(0);
    if(topItem==nullptr)
        return;

    auto fieldInfo=topItem->getFieldInfo();
    if(fieldInfo==nullptr)
        return;

    auto instanceItem=p_CurrentClickItem->parent();
    if(instanceItem==nullptr)
        return;

    auto instanceName=instanceItem->text();
    auto fileName=instanceItem->data(FILE_NAME_ROLE).toString();
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(interface==nullptr)
        return;

    auto serviceId=interface->serviceInterfaceId;
    /// @date: 2025.05.07 change by wtf
    /// @brief: 点击get按钮调用get方法，调用get方法后会立即发送一条someip数据，然后在回调函数中对界面进行更新
    someIpManger->callServiceMethodByDll(serviceId,fieldInfo->getting->methodId,nullptr,true);
}

void SomeipServerClientSettingWindow::on_pb_Set_clicked()
{
    if(p_CurrentClickItem==nullptr)
        return;
    auto topItem=p_FieldModel->getRootItem()->child(0);
    if(topItem==nullptr)
        return;
    auto filedInfo=topItem->getFieldInfo();
    if(filedInfo==nullptr)
        return;
    auto instanceItem=p_CurrentClickItem->parent();
    if(instanceItem==nullptr)
        return;

    auto instanceName=instanceItem->text();
    auto fileName=instanceItem->data(FILE_NAME_ROLE).toString();
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(interface==nullptr)
        return;

    auto serviceId=interface->serviceInterfaceId;
    RawByteArray rawData;
    topItem->getRawData(rawData);
    FieldValue fieldValue;
    fieldValue.value=rawData.data();
    fieldValue.len=rawData.size();
    int ret=someIpManger->setFielValue(serviceId,filedInfo->shortName.data(),&fieldValue);
    if(ret==0)
    {
        addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Tx,"Success",rawData);
        static QByteArray bytesData;
        bytesData.clear();
        bytesData.resize(fieldValue.len);
        memcpy(bytesData.data(),fieldValue.value,fieldValue.len);
        emit someIpManger->sigUpDateFieldData(0,0,filedInfo->shortName.data(),bytesData);
    }
    else
    {
        addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Tx,"Fail",rawData);
    }
}

void SomeipServerClientSettingWindow::onAddInstance()
{
    auto selResults=AppSingleton<EthernetMsgDisplayDialog>::instance().getSelectResult();
    bool flag=true;
    QStringList eciList;
    for(auto& result:selResults)
    {
        if(m_InstanceList.contains(result))
            continue;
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

void SomeipServerClientSettingWindow::onClearAllInstance()
{
    while(p_TopInstanceItem->rowCount())
    {
        auto rowItems=p_TopInstanceItem->takeRow(0);
        if(rowItems.size()==0)
            continue;
        auto instanceItem=rowItems[0];
        if(instanceItem==nullptr)
            continue;
        auto fileName=instanceItem->data(FILE_NAME_ROLE).toString();
        auto instanceName=instanceItem->text();
        removeInstance(fileName,instanceName);
        delete instanceItem;
    }
}

void SomeipServerClientSettingWindow::onSettings()
{
    SomeipOfferSubscriptInfo dialog;
    dialog.exec();
}

void SomeipServerClientSettingWindow::on_serviceView_customContextMenuRequested(const QPoint &pos)
{
    auto index=ui->serviceView->indexAt(pos);
    if(!index.isValid())
        return;
    auto item=p_ServiceModel->itemFromIndex(index);
    if(item==nullptr)
        return;
    int nodeLevel=getNodeLevel(index);
    if(nodeLevel==1)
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
    if(p_CurrentClickItem==nullptr)
        return;

    auto topItem=p_MethodModel->getRootItem()->child(0);
    if(topItem==nullptr)
        return;

    auto methodInfo=topItem->getMethodInfoPtr();
    if(methodInfo==nullptr)
        return;

    auto instanceItem=p_CurrentClickItem->parent();
    if(!instanceItem)
        return;

    auto instanceName=instanceItem->text();
    auto fileName=instanceItem->data(FILE_NAME_ROLE).toString();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(!interface)
        return;

    RawDataType rawData;
    p_MethodModel->getParameterInData(rawData);
    auto serviceId=interface->serviceInterfaceId;
    FieldValue fieldValue;
    fieldValue.value=rawData.data();
    fieldValue.len=rawData.size();
    auto ret=someIpManger->callServiceMethodByDll(serviceId,methodInfo->methodId,&fieldValue,true);
    if(!ret)
    {
        addCallProcess(methodInfo->shortName.data(),Direction_ENUM::Method_Call,"Success",rawData);
    }
    else
    {
        addCallProcess(methodInfo->shortName.data(),Direction_ENUM::Method_Call,"Failed",RawDataType());
    }
}

void SomeipServerClientSettingWindow::initToolBar()
{
    const int iconSize=qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar=new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(iconSize,iconSize));
    ui->verticalLayout_3->insertWidget(0,toolBar);
    // 添加服务实例
    m_addAct=toolBar->addAction(QIcon(":/resource/monitorpage/addSignal.png"),tr("Add Instance"));
    connect(m_addAct,&QAction::triggered,this,&SomeipServerClientSettingWindow::onAddInstance);
    // 删除所有服务实例
    m_clearAct=toolBar->addAction(QIcon(":/resource/monitorpage/deleteAllSignal.png"),tr("Delete All Instance"));
    connect(m_clearAct,&QAction::triggered,this,&SomeipServerClientSettingWindow::onClearAllInstance);
    // 显示当前someip中的Offer以及Subscribe消息
    m_settings=toolBar->addAction(QIcon(":/resource/someip/someipinfo.svg"),tr("Show Someip Network Info"));
    connect(m_settings,&QAction::triggered,this,&SomeipServerClientSettingWindow::onSettings);
}

void SomeipServerClientSettingWindow::initWindow()
{
    qRegisterMetaType<ElementValue>("ElementValue");
    qRegisterMetaType<RawDataType>("RawDataType");

    p_ServiceModel=new QStandardItemModel(this);
    ui->serviceView->setModel(p_ServiceModel);
    ui->serviceView->setContextMenuPolicy(Qt::CustomContextMenu);

    p_PropertiesModel=new QStandardItemModel(this);
    p_PropertiesModel->setHorizontalHeaderLabels(QStringList()<<"Name"<<"Value");
    ui->propertiesView->setModel(p_PropertiesModel);
    ui->propertiesView->setColumnWidth(0,230);
    ui->propertiesView->header()->setStretchLastSection(true);

    p_TraceModel=new SomeipTraceModel(this);
    ui->tableView->setModel(p_TraceModel);
    ui->tableView->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->tableView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setColumnWidth(SomeipTraceModel::Name,200);
    ui->tableView->setColumnWidth(SomeipTraceModel::Direction,140);
    ui->tableView->setColumnWidth(SomeipTraceModel::Status,200);

    QHeaderView *header=ui->tableView->horizontalHeader();
    header->setDefaultAlignment(Qt::AlignLeft);
    ui->pb_Apply->setEnabled(true);

    p_FieldModel=new FieldModel(ui->propertiesView);
    p_fieldDelegate=new FieldDelegate(p_FieldModel);
    // 修改的field数据带有vector类型时调用该槽函数
    connect(p_FieldModel,&FieldModel::updateVectorData,this,&SomeipServerClientSettingWindow::onUpdateVectorData);

    p_MethodModel=new MethodModel(ui->propertiesView);
    p_methodDelegate=new MethodDelegate(p_MethodModel);
    connect(p_MethodModel,&MethodModel::updateVectorData,this,&SomeipServerClientSettingWindow::onUpdateVectorDataMethod);

    p_TopInstanceItem=new QStandardItem("Eth");
    p_ServiceModel->appendRow(p_TopInstanceItem);

    p_instanceMenu=new QMenu(this);
    p_fieldMenu=new QMenu(this);
    p_methodMenu=new QMenu(this);

    someIpManger=SomeIpManager::Instance();
    connect(someIpManger,&SomeIpManager::sigRecvFieldValue,this,&SomeipServerClientSettingWindow::onSigRecvFieldValue);
    connect(someIpManger,&SomeIpManager::sigRecvMethodValue,this,&SomeipServerClientSettingWindow::onSigRecvMethodValue);
    connect(someIpManger,&SomeIpManager::updataMethodOutValueItem,this,&SomeipServerClientSettingWindow::onUpdateMethodOutValueItem);

    auto &pythonHandler=AppSingleton<PythonHandlerControl>::instance();
    m_pythonHandler=&pythonHandler;

    // 对界面service view与右侧显示field值的控件添加分割线
    QSplitter *splitter1=new QSplitter(Qt::Horizontal,this);
    splitter1->addWidget(ui->serviceView);
    splitter1->addWidget(ui->widget);
    splitter1->setOrientation(Qt::Horizontal);
    splitter1->setStretchFactor(0,1);
    splitter1->setStretchFactor(1,3);
    splitter1->setSizes({250,730});
    ui->serviceView->setMinimumWidth(40);
    ui->widget->setMinimumWidth(60);
    splitter1->setCollapsible(0,false);
    splitter1->setCollapsible(1,false);
    ui->horizontalLayout_5->insertWidget(1,splitter1);

    QSplitter *splitter2=new QSplitter(Qt::Vertical,this);
    splitter2->addWidget(ui->widget_2);
    splitter2->addWidget(ui->tableView);
    splitter2->setSizes({360,240});
    splitter2->setCollapsible(0,false);
    splitter2->setCollapsible(1,false);
    ui->verticalLayout_2->insertWidget(1,splitter2);
    ui->widget_2->setMinimumHeight(60);
    ui->tableView->setMinimumWidth(40);

    ui->serviceView->expand(p_TopInstanceItem->index());
}
