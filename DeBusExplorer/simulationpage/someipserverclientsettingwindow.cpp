#include "someipserverclientsettingwindow.h"
#include "ui_someipserverclientsettingwindow.h"
#include "ethernetmsgdisplaydialog.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"
#include "fielddelegate.h"
#include "fieldmodel.h"
#include "methodmodel.h"
#include "methoddelegate.h"
#include "instanceproperties.h"
#include "fieldproperties.h"
#include "requiredinstanceeventgroupiddialog.h"
#include "pythonhandlercontrol.h"
#include "Debus_Someip.h"
#include "settingsmanager.h"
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

#define FILE_NAME_ROLE Qt::UserRole + 1
#define ITEM_FUNCTION_ROLE Qt::UserRole + 2 // 区分是FIELD、INSTANCE、METHOD节点，对于不同的节点有不同显示
#define INSTANCE_NAME_ROLE Qt::UserRole + 3 // field、method节点使用该userrole存储instance名称

enum EnumItemRole
{
    Field_ITEM = 1, INSTANCE_ITEM, METHOD_ITEM
};

SomeipServerClientSettingWindow::SomeipServerClientSettingWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::SomeipServerClientSettingWindow)
{
    ui->setupUi(this);
    initWindow();
    initToolBar();
}

SomeipServerClientSettingWindow::~SomeipServerClientSettingWindow()
{
    delete ui;
}

QList<RequiredInstanceInfoPair> SomeipServerClientSettingWindow::getRequiredInstanceParamit()
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    QList<RequiredInstanceInfoPair> result;
    for (auto &instancePair: m_InstanceList)
    {
        auto arxmlfilePath{instancePair.second};
        auto instanceName{instancePair.first};
        auto roleinNetwork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
        auto interfacePtr{arxmlServiceInfo.getInterfaceByInsName(arxmlfilePath, instanceName)};
        if (!interfacePtr) continue;
        auto fieldNames{arxmlServiceInfo.getFieldInfoStrByIName(arxmlfilePath, interfacePtr->shortName.data())};
        if (roleinNetwork == Client)
        {
            QList<EventId> eventids{someIpManger->getRequiredServiceSubscribedEventGroup(interfacePtr->serviceInterfaceId)};
            result.push_back({QString("%1.%2").arg(instanceName).arg(arxmlfilePath), eventids});
        }
    }
    return result;
}

QList<ServiceInstancePythonInfoPait> SomeipServerClientSettingWindow::getOfferInstancePythonParamit()
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    QList<ServiceInstancePythonInfoPait> result;
    for (auto &instancePair: m_InstanceList)
    {
        auto arxmlfilePath{instancePair.second};
        auto instanceName{instancePair.first};

        auto roleinNetwork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
        auto interfacePtr{arxmlServiceInfo.getInterfaceByInsName(arxmlfilePath, instanceName)};
        if (!interfacePtr) continue;

        auto fieldNames{arxmlServiceInfo.getFieldInfoStrByIName(arxmlfilePath, interfacePtr->shortName.data())};
        if (roleinNetwork == Server)
        {
            QString pythonPath;
            if(m_pythonHandler->getInstanceBindPython(interfacePtr->serviceInterfaceId, pythonPath))
            {
                result.push_back({QString("%1.%2").arg(instanceName).arg(arxmlfilePath), pythonPath + ".py"});
            }
        }
    }
    return result;
}

void SomeipServerClientSettingWindow::configRequiredInstanceParamit(const QList<RequiredInstanceInfoPair> &instanceInfo)
{
    for (auto &info: instanceInfo)
    {
        int ret{0};
        auto instanceAndFile{info.first};
        auto eventIds{info.second};
        auto tmpList{instanceAndFile.split(".")};
        if (tmpList.size() < 2) continue;
        auto instanceName{tmpList[0]};
        tmpList.pop_front();
        auto arxmlfilePath{tmpList.join(".")};
        addInstanceItemAsClient({instanceName, arxmlfilePath}, eventIds);
    }
}

void SomeipServerClientSettingWindow::configOfferInstanceDataParamit(const QList<ServiceInstanceInfoPair> &instanceInfo)
{
    for (auto &info: instanceInfo)
    {
        auto instanceAndFile{info.first};
        auto fieldData{info.second};
        auto tmpList{instanceAndFile.split(".")};
        if (tmpList.size() < 2) continue;
        auto instanceName{tmpList[0]};
        tmpList.pop_front();
        auto arxmlfilePath{tmpList.join(".")};
        auto dataInfo{info.second};
        addInstanceItemAsService({instanceName, arxmlfilePath}, dataInfo);
    }

}

void SomeipServerClientSettingWindow::configOfferInstancePythonParamit(const QList<ServiceInstancePythonInfoPait> &instanceInfo)
{
    for (auto &scriptInfo: instanceInfo)
    {
        auto instanceAndFile{scriptInfo.first};
        auto scriptPath{scriptInfo.second};
        auto tmpList{instanceAndFile.split(".")};
        if (tmpList.size() < 2) continue;
        auto instanceName{tmpList[0]};
        tmpList.pop_front();
        auto arxmlfilePath{tmpList.join(".")};
        bindPythonScript(arxmlfilePath, instanceName, scriptPath);
    }
}

QList<ServiceInstanceInfoPair> SomeipServerClientSettingWindow::getOfferInstanceDataParamit()
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    QList<ServiceInstanceInfoPair> result;
    for (auto &instancePair: m_InstanceList)
    {
        auto arxmlfilePath{instancePair.second};
        auto instanceName{instancePair.first};
        auto roleinNetwork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
        auto interfacePtr{arxmlServiceInfo.getInterfaceByInsName(arxmlfilePath, instanceName)};
        if (!interfacePtr) continue;
        auto fieldNames{arxmlServiceInfo.getFieldInfoStrByIName(arxmlfilePath, interfacePtr->shortName.data())};
        if (roleinNetwork == Server)
        {
            QList<QPair<QString, QByteArray>> dataArray; // 存储instance中所有field的rawdata
            for (auto field: fieldNames)
            {
                FieldValue value;
                if (!someIpManger->readServiceFieldValue(interfacePtr->serviceInterfaceId, field, &value))
                {
                    QByteArray bytearray{value.value, (int)value.len};
                    dataArray.append({field, bytearray});
                }
            }
            result.push_back({QString("%1.%2").arg(instanceName).arg(arxmlfilePath), dataArray});
        }
    }
    return result;
}

void SomeipServerClientSettingWindow::onSigRecvFieldValue(ServiceId serviceId, MethodId method, const QString &fieldName, const QByteArray &bytes,int status)
{
    addCallProcess(fieldName, Direction_ENUM::Rx, "Success", bytes);

    if (!p_CurrentClickItem) return;
    auto currentFieldName{p_CurrentClickItem->text()};
    QString arxmlfilePath{p_CurrentClickItem->data(FILE_NAME_ROLE).toString()};
    QString instanceName{p_CurrentClickItem->data(INSTANCE_NAME_ROLE).toString()};

    CharVector rawdatainArxml;
    if (!isFieldDataChanged(serviceId, method, bytes))
        return;
    // 根据传过来的数据尝试构建cpp结构体，如果构建失败在Trace中显示
    // 如果传过来数据的Field与当前页面Field不同，则不对树结构进行刷新，在下一次切换到Field时会读取raw重新构建树结构

    if (currentFieldName != fieldName) return;
    ui->label->setText(QString("%1: %2").arg(fieldName).arg(status == 0? "Success": "Error"));
    // 清空fieldmodel准备重新根据数据重建model
    p_FieldModel->removeAllData();
    // 根据rawdata更新fieldinfo对应的cpp


    p_FieldModel->appendData(arxmlfilePath, fieldName);
    ui->propertiesView->expandAll();

}

void SomeipServerClientSettingWindow::onsubscripteStateChange(const QList<SubscriptState> &offersState, const QList<SubscriptState> &requiredState)
{
    for(auto &state:offersState)
    {
        auto serviceId=state.serviceId;
        auto isSubscript=state.state;
        auto instanceItem=getInstanceItemByServiceId(serviceId);
        if(!instanceItem)
            continue;
        if(isSubscript)
        {
            instanceItem->setIcon(QIcon(":/resource/images/simulationpage/offerservice_on.svg"));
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
                    fieldItem->setIcon(QIcon(":/resource/images/simulationpage/field_on.svg"));
                else
                {
                    if(fieldItem->data(ITEM_FUNCTION_ROLE).toUInt()==Field_ITEM)
                        fieldItem->setIcon(QIcon(":/resource/images/simulationpage/field_off.svg"));
                }
            }
        }
        else
        {
            instanceItem->setIcon(QIcon(":/resource/images/simulationpage/offerservice_off.svg"));
            auto fieldCount=instanceItem->rowCount();
            for(int row=0;row<fieldCount;row++)
            {
                auto fieldItem=instanceItem->child(row);
                if(fieldItem->data(ITEM_FUNCTION_ROLE).toUInt()==Field_ITEM)
                    fieldItem->setIcon(QIcon(":/resource/images/simulationpage/field_off.svg"));
            }
        }
    }
    for(auto &state:requiredState)
    {
        auto serviceId=state.serviceId;
        auto isSubscript=state.state;
        auto instanceItem=getInstanceItemByServiceId(serviceId);
        if(!instanceItem)
            continue;
        if(isSubscript)
        {
            instanceItem->setIcon(QIcon(":/resource/images/simulationpage/customerservice_on.svg"));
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
                    fieldItem->setIcon(QIcon(":/resource/images/simulationpage/field_on.svg"));
                else
                {
                    if(fieldItem->data(ITEM_FUNCTION_ROLE).toUInt()==Field_ITEM)
                        fieldItem->setIcon(QIcon(":/resource/images/simulationpage/field_off.svg"));
                }
            }
        }
        else
        {
            instanceItem->setIcon(QIcon(":/resource/images/simulationpage/customerservice_off.svg"));
            auto fieldCount=instanceItem->rowCount();
            for(int row=0;row<fieldCount;row++)
            {
                auto fieldItem=instanceItem->child(row);
                if(fieldItem->data(ITEM_FUNCTION_ROLE).toUInt()==Field_ITEM)
                    fieldItem->setIcon(QIcon(":/resource/images/simulationpage/field_off.svg"));
            }
        }

    }
}

void SomeipServerClientSettingWindow::onSigRecvMethodValue(ServiceId serviceId, MethodId method, const QByteArray &bytes, char returnCode)
{
    addCallProcess(QString::number(method), Direction_ENUM::Method_Response, QString::number(returnCode), bytes);
    Q_UNUSED(serviceId);
    if (!p_CurrentClickItem) return;
    auto &arxmlService{AppSingleton<ArxmlServiceInfo>::instance()};
    auto instanceName{p_CurrentClickItem->data(INSTANCE_NAME_ROLE).toString()};
    auto methodName{p_CurrentClickItem->text()};
    auto arxmlfilePath{p_CurrentClickItem->data(FILE_NAME_ROLE).toString()};
    auto methodPtr{arxmlService.getMethodInfoByName(arxmlfilePath, methodName)};
    if (!isMethodDataChanged(serviceId, method, bytes))
        return;
    someIpManger->rebuildMethodOutArgument(arxmlfilePath, instanceName, methodName, bytes);
    if (methodPtr->methodId != method) return;
    p_MethodModel->removeAllData();
    p_MethodModel->appendData(arxmlfilePath, methodName);
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::onupdataMethodOutValueItem(ServiceId serviceId, MethodId methodId, CharVector inData, CharVector outData)
{
    QByteArray byteArrayIn{inData.data(), (int)inData.size()};
    QByteArray byteArrayOut{outData.data(), (int)outData.size()};
    addCallProcess(QString::number(methodId), Direction_ENUM::Method_Call, "Success", byteArrayIn);
    addCallProcess(QString::number(methodId), Direction_ENUM::Method_Response, "Success", byteArrayOut);
    if (!p_CurrentClickItem) return;
    auto &arxmlService{AppSingleton<ArxmlServiceInfo>::instance()};
    auto methodName{p_CurrentClickItem->text()};
    auto arxmlfilePath{p_CurrentClickItem->data(FILE_NAME_ROLE).toString()};
    auto methodPtr{arxmlService.getMethodInfoByName(arxmlfilePath, methodName)};
    if (methodPtr->methodId != methodId) return;
    auto instanceName{p_CurrentClickItem->data(INSTANCE_NAME_ROLE).toString()};

    someIpManger->rebuildMethodOutArgument(arxmlfilePath, instanceName, methodName, byteArrayOut);
    someIpManger->rebuildMethodInArgument(arxmlfilePath, instanceName, methodName, byteArrayIn);
    p_MethodModel->removeAllData();
    p_MethodModel->appendData(arxmlfilePath, methodName);
    ui->propertiesView->expandAll();

}

void SomeipServerClientSettingWindow::on_serviceView_clicked(const QModelIndex &index)
{
    QStandardItem *item{p_ServiceModel->itemFromIndex(index)};
    if (!item) return;
    ui->lb_Vlan->clear();
    auto itemrole{item->data(ITEM_FUNCTION_ROLE).toUInt()};
    if (itemrole == Field_ITEM)
    {
        p_CurrentClickItem = item;
        QString arxmlfilePath{item->data(FILE_NAME_ROLE).toString()};
        QString instanceName{item->data(INSTANCE_NAME_ROLE).toString()};
        QString fieldName{item->text()};
        auto roleinNetwork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
        if (roleinNetwork == InstanceRole::Client)
        {
            ui->buttonStackWidget->setCurrentIndex(1);
            auto fieldInfo{AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(arxmlfilePath, fieldName)};
            if (!fieldInfo) return;
            ui->pb_Get->setEnabled(ArxmlServiceInfo::isFieldHasGetting(fieldInfo->hasGetSetNotifier));
            ui->pb_Set->setEnabled(ArxmlServiceInfo::isFieldHasSetting(fieldInfo->hasGetSetNotifier));
        }
        else
        {
            ui->buttonStackWidget->setCurrentIndex(0);
        }
        switchToFieldPage(fieldName);
    }
    else if (itemrole == INSTANCE_ITEM)
    {
        QString arxmlfilePath{item->data(FILE_NAME_ROLE).toString()};
        QString vlanId{AppSingleton<ArxmlServiceInfo>::instance().getVlanIdStrByInstanceNm(arxmlfilePath, item->text())};
        ui->lb_Vlan->setText(vlanId);
    }
    else if(itemrole == METHOD_ITEM)
    {
        p_CurrentClickItem = item;
        QString arxmlfilePath{item->data(FILE_NAME_ROLE).toString()};
        QString instanceName{item->data(INSTANCE_NAME_ROLE).toString()};
        auto methodName{item->text()};
        ui->buttonStackWidget->setCurrentIndex(2);
        auto instanceRole{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
        ui->pb_methodCall->setEnabled(instanceRole==InstanceRole::Client);
        switchToMethodPage(methodName);
    }
}

void SomeipServerClientSettingWindow::onAddInstance()
{
    // 弹出信号选择框，选择结果以<instancename, filename>形式返回
    auto selectResults{AppSingleton<EthernetMsgDisplayDialog>::instance().getSelectResult()};
    bool flag{true};
    QString errorInstanceList;
    for (const auto &selectResult: selectResults)
    {
        if (m_InstanceList.contains(selectResult))
            continue;
        if (!addInstanceItem(selectResult))
        {
            flag = true;
            errorInstanceList.append(selectResult.first);
            continue;
        }
    }
}

void SomeipServerClientSettingWindow::onClearAllInstance()
{
    if(QMessageBox::Yes==QMessageBox::question(this,tr("Confirmation"),tr("Are you sure you want to delete?")))
    {
        while(p_TopInstanceItem->rowCount())
        {
            auto rowItems{p_TopInstanceItem->takeRow(0)};
            if (rowItems.isEmpty())
                continue;
            auto instanceItem{rowItems[0]};
            if (!instanceItem)
                continue;
            auto arxmlfilePath{instanceItem->data(FILE_NAME_ROLE).toString()};
            auto instanceName{instanceItem->text()};
            removeInstance(arxmlfilePath, instanceName);
            delete instanceItem;
        }
    }
}

void SomeipServerClientSettingWindow::onSubscriptInfoSettings()
{
    SomeipOfferSubscriptInfo dialog;
    dialog.exec();
}

bool SomeipServerClientSettingWindow::addInstanceItem(const QPair<QString, QString> selectResult)
{
    QString instanceName{selectResult.first};
    QString arxmlfilePath{selectResult.second};
    QStandardItem *instanceItem{new QStandardItem(instanceName)};
    instanceItem->setData(arxmlfilePath, FILE_NAME_ROLE);
    instanceItem->setData(INSTANCE_ITEM, ITEM_FUNCTION_ROLE);
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto interfacePtr{arxmlServiceInfo.getInterfaceByInsName(arxmlfilePath, instanceName)};
    if (!interfacePtr) return false;
    auto interfaceName{arxmlServiceInfo.getInterfaceStrByInsName(arxmlfilePath, instanceName)};
    auto fieldNames{arxmlServiceInfo.getFieldInfoStrByIName(arxmlfilePath, interfaceName)};
    auto methodNames{arxmlServiceInfo.getMethodInfoStrByIName(arxmlfilePath, interfaceName)};

    for (const auto &fieldName: fieldNames)
    {
        QStandardItem *fieldItem{new QStandardItem(fieldName)};
        fieldItem->setData(arxmlfilePath, FILE_NAME_ROLE);
        fieldItem->setData(instanceName, INSTANCE_NAME_ROLE);
        fieldItem->setData(Field_ITEM, ITEM_FUNCTION_ROLE);
        fieldItem->setIcon(QIcon(":/resource/images/simulationpage/field_off.svg"));
        instanceItem->appendRow(fieldItem);
    }

    for(const auto &methodName: methodNames)
    {
        QStandardItem *methodItem{new QStandardItem(methodName)};
        methodItem->setData(arxmlfilePath, FILE_NAME_ROLE);
        methodItem->setData(instanceName, INSTANCE_NAME_ROLE);
        methodItem->setData(METHOD_ITEM, ITEM_FUNCTION_ROLE);
        methodItem->setIcon(QIcon(":/resource/images/simulationpage/function_.svg"));
        instanceItem->appendRow(methodItem);
    }
    bool flag{configInstance(instanceItem)};
    if(flag)
    {
        p_TopInstanceItem->appendRow(instanceItem);
        m_instanceMap.insert(interfacePtr->serviceInterfaceId, instanceItem);
        auto roleinNetWork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
        if (roleinNetWork == Server)
            instanceItem->setIcon(QIcon(":/resource/images/simulationpage/offerservice_off.svg"));
        else
            instanceItem->setIcon(QIcon(":/resource/images/simulationpage/customerservice_off.svg"));
        m_InstanceList.append(selectResult);
    }
    else
        delete instanceItem;
    return flag;
}

bool SomeipServerClientSettingWindow::configInstance(QStandardItem *item)
{
    if (!someIpManger) return false;
    auto instanceName{item->text()};
    auto arxmlfilePath{item->data(FILE_NAME_ROLE).toString()};
    auto isInstanceExisting{someIpManger->isInstanceExisting(arxmlfilePath, instanceName)};
    bool ret{false};
    if (isInstanceExisting)
    {
        auto roleInNetwork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
        if (roleInNetwork == Server)
        {
            ret=someIpManger->addOfferService(winId(), arxmlfilePath, instanceName);
        }
        else
        {
            EventGroupInfoForSuscript script;
            ret=someIpManger->addRequiredService(winId(), arxmlfilePath, instanceName, script);
        }
        return ret? false: true;
    }
    else
    {
        ret=someIpManger->configInstanceArxmlDefault(winId(), arxmlfilePath, instanceName);
    }
    return ret;
}

void SomeipServerClientSettingWindow::removeInstance(const QString &arxmlfilePath, const QString &instanceName)
{
    m_InstanceList.removeAll({instanceName, arxmlfilePath});
    auto interfacePtr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)};
    if (!interfacePtr) return;
    m_instanceMap.remove(interfacePtr->serviceInterfaceId);
    someIpManger->removeInstanceInNetwork(winId(), arxmlfilePath, instanceName);
}

bool SomeipServerClientSettingWindow::isFieldDataChanged(ServiceId serviceid, MethodId methodid, const QByteArray &data)
{
    QString key{QString("%1.%2").arg(serviceid).arg(methodid)};
    if (data.isEmpty())
    {
        return false;
    }
    if (m_fielddataMap.contains(key))
    {
        if (m_fielddataMap[key] != data)
        {
            m_fielddataMap[key] = data;
            return true;
        }
        else
            return false;
    }
    else
    {
        m_fielddataMap[key] = data;
        return true;
    }
    return true;
}

bool SomeipServerClientSettingWindow::isMethodDataChanged(ServiceId serviceid, MethodId methodid, const QByteArray &data)
{
    QString key{QString("%1.%2").arg(serviceid).arg(methodid)};
    if (data.isEmpty())
    {
        return false;
    }
    if (m_methoddataMap.contains(key))
    {
        if (m_methoddataMap[key] != data)
        {
            m_methoddataMap[key] = data;
            return true;
        }
        else
            return false;
    }
    else
    {
        m_methoddataMap[key] = data;
        return true;
    }
    return true;
}

QStandardItem *SomeipServerClientSettingWindow::getInstanceItemByServiceId(ServiceId serviceid)
{
    if (m_instanceMap.contains(serviceid))
        return m_instanceMap[serviceid];
    return nullptr;
}

void SomeipServerClientSettingWindow::bindPythonScript(const QString &arxmlfilePath, const QString &instanceName, const QString &pythonPath)
{
    auto interfacePtr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)};
    if (!interfacePtr) return;
    auto serviceId{interfacePtr->serviceInterfaceId};
    QList<QPair<QString, quint16>> funcPairList;
    for(auto &method: interfacePtr->method)
    {
        funcPairList.append({method->shortName.data(), method->methodId});
    }
    m_pythonHandler->configPythonHandler(serviceId, QFileInfo(pythonPath).absolutePath(), QFileInfo(pythonPath).baseName(), funcPairList);
}

void SomeipServerClientSettingWindow::addInstanceItemAsService(const QPair<QString, QString> &infoPair, const QList<QPair<QString, QByteArray>> &dataInfo)
{
    if (m_InstanceList.contains(infoPair)) return;
    auto instanceName{infoPair.first};
    auto arxmlfilePath{infoPair.second};
    QStandardItem *instanceItem{new QStandardItem(instanceName)};
    instanceItem->setData(arxmlfilePath, FILE_NAME_ROLE);
    instanceItem->setData(INSTANCE_ITEM, ITEM_FUNCTION_ROLE);
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto interfacePtr{arxmlServiceInfo.getInterfaceByInsName(arxmlfilePath, instanceName)};
    if (!interfacePtr) return;
    auto interfaceName{arxmlServiceInfo.getInterfaceStrByInsName(arxmlfilePath, instanceName)};
    auto fieldNames{arxmlServiceInfo.getFieldInfoStrByIName(arxmlfilePath, interfaceName)};
    auto methodNames{arxmlServiceInfo.getMethodInfoStrByIName(arxmlfilePath, interfaceName)};

    for (const auto &fieldName: fieldNames)
    {
        QStandardItem *fieldItem{new QStandardItem(fieldName)};
        fieldItem->setData(arxmlfilePath, FILE_NAME_ROLE);
        fieldItem->setData(instanceName, INSTANCE_NAME_ROLE);
        fieldItem->setData(Field_ITEM, ITEM_FUNCTION_ROLE);
        fieldItem->setIcon(QIcon(":/resource/images/simulationpage/field_off.svg"));
        instanceItem->appendRow(fieldItem);
    }

    for(const auto &methodName: methodNames)
    {
        QStandardItem *methodItem{new QStandardItem(methodName)};
        methodItem->setData(arxmlfilePath, FILE_NAME_ROLE);
        methodItem->setData(instanceName, INSTANCE_NAME_ROLE);
        methodItem->setData(METHOD_ITEM, ITEM_FUNCTION_ROLE);
        methodItem->setIcon(QIcon(":/resource/images/simulationpage/function_.svg"));
        instanceItem->appendRow(methodItem);
    }
    if (someIpManger->isInstanceExisting(arxmlfilePath, instanceName))
    {
        auto roleinNetwork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
        if (roleinNetwork == Server)
            someIpManger->addOfferService(winId(), arxmlfilePath, instanceName);
        else
            return;
    }
    else
    {
        if (!someIpManger->configInstanceToServer(winId(), arxmlfilePath, instanceName))
            return;
    }

    for (const auto &dataPair: dataInfo)
    {
        QString fieldName{dataPair.first};
        QByteArray data{dataPair.second};
        FieldValue value;
        value.value = data.data();
        value.len = data.length();
        someIpManger->modifyFieldInfoByRawData(arxmlfilePath, fieldName, data);
        someIpManger->setServiceFieldValue(interfacePtr->serviceInterfaceId, fieldName, &value);
    }
        instanceItem->setIcon(QIcon(":/resource/images/simulationpage/customerservice_off.svg"));
    p_TopInstanceItem->appendRow(instanceItem);
    m_InstanceList.append(infoPair);
    m_instanceMap.insert(interfacePtr->serviceInterfaceId, instanceItem);
}

void SomeipServerClientSettingWindow::addInstanceItemAsClient(const QPair<QString, QString> &infoPair, QList<EventId> eventList)
{
    if (m_InstanceList.contains(infoPair)) return;
    auto instanceName{infoPair.first};
    auto arxmlfilePath{infoPair.second};
    QStandardItem *instanceItem{new QStandardItem(instanceName)};
    instanceItem->setData(arxmlfilePath, FILE_NAME_ROLE);
    instanceItem->setData(INSTANCE_ITEM, ITEM_FUNCTION_ROLE);
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto interfacePtr{arxmlServiceInfo.getInterfaceByInsName(arxmlfilePath, instanceName)};
    if (!interfacePtr) return;
    auto interfaceName{arxmlServiceInfo.getInterfaceStrByInsName(arxmlfilePath, instanceName)};
    auto fieldNames{arxmlServiceInfo.getFieldInfoStrByIName(arxmlfilePath, interfaceName)};
    auto methodNames{arxmlServiceInfo.getMethodInfoStrByIName(arxmlfilePath, interfaceName)};

    for (const auto &fieldName: fieldNames)
    {
        QStandardItem *fieldItem{new QStandardItem(fieldName)};
        fieldItem->setData(arxmlfilePath, FILE_NAME_ROLE);
        fieldItem->setData(instanceName, INSTANCE_NAME_ROLE);
        fieldItem->setData(Field_ITEM, ITEM_FUNCTION_ROLE);
        fieldItem->setIcon(QIcon(":/resource/images/simulationpage/field_off.svg"));
        instanceItem->appendRow(fieldItem);
    }

    for(const auto &methodName: methodNames)
    {
        QStandardItem *methodItem{new QStandardItem(methodName)};
        methodItem->setData(arxmlfilePath, FILE_NAME_ROLE);
        methodItem->setData(instanceName, INSTANCE_NAME_ROLE);
        methodItem->setData(METHOD_ITEM, ITEM_FUNCTION_ROLE);
        methodItem->setIcon(QIcon(":/resource/images/simulationpage/function_.svg"));
        instanceItem->appendRow(methodItem);
    }
    if (someIpManger->isInstanceExisting(arxmlfilePath, instanceName))
    {
        auto roleinNetwork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
        EventGroupInfoForSuscript script;
        if (roleinNetwork == Client)
            someIpManger->addRequiredService(winId(), arxmlfilePath, instanceName, script);
        else
            return;
    }
    else
    {
        if (eventList.size() > 1)
        {
            if (!someIpManger->configInstanceToClient(winId(), arxmlfilePath, instanceName, EventGroupMode::AllGroup))
                return;
        }
        else if (eventList.size() == 1)
        {
            if (!someIpManger->configInstanceToClient(winId(), arxmlfilePath, instanceName, EventGroupMode::SingleGroup, eventList[0]))
                return;
        }
    }
    instanceItem->setIcon(QIcon(":/resource/images/simulationpage/customerservice_off.svg"));
    p_TopInstanceItem->appendRow(instanceItem);
    m_InstanceList.append(infoPair);
    m_instanceMap.insert(interfacePtr->serviceInterfaceId, instanceItem);
}

void SomeipServerClientSettingWindow::initToolBar()
{
    const int iconSize=qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar=new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(iconSize,iconSize));
    ui->verticalLayout_3->insertWidget(0,toolBar);
    // 添加服务实例
    m_addAct=toolBar->addAction(QIcon(":/resource/images/monitorpage/addSignal.png"),tr("Add Instance"));
    connect(m_addAct,&QAction::triggered,this,&SomeipServerClientSettingWindow::onAddInstance);
    // 删除所有服务实例
    m_clearAct=toolBar->addAction(QIcon(":/resource/images/monitorpage/deleteAllSignal.png"),tr("Delete All Instance"));
    connect(m_clearAct,&QAction::triggered,this,&SomeipServerClientSettingWindow::onClearAllInstance);
    // 显示当前someip中的Offer以及Subscribe消息
    m_settings=toolBar->addAction(QIcon(":/resource/images/simulationpage/someipinfo.svg"),tr("Show Someip Network Info"));
    connect(m_settings,&QAction::triggered,this,&SomeipServerClientSettingWindow::onSubscriptInfoSettings);
}

void SomeipServerClientSettingWindow::initWindow()
{
    qRegisterMetaType<ElementValue>("ElementValue");
    qRegisterMetaType<CharVector>("CharVector");
    qRegisterMetaType<QList<SubscriptState>>("QList<SubscriptState>");

    // 左侧导航栏
    p_ServiceModel = new QStandardItemModel(this);
    ui->serviceView->setModel(p_ServiceModel);
    ui->serviceView->setContextMenuPolicy(Qt::CustomContextMenu); // 右键菜单
    ui->serviceView->setEditTriggers(QAbstractItemView::NoEditTriggers); // 不可编辑

    // 右上方节点树
    p_PropertiesModel = new QStandardItemModel(this);
    p_PropertiesModel->setHorizontalHeaderLabels(QStringList()<<"Name"<<"Value");
    ui->propertiesView->setModel(p_PropertiesModel);
    ui->propertiesView->setColumnWidth(0,230);
    ui->propertiesView->header()->setStretchLastSection(true);

    // 右下方trace
    p_TraceModel = new SomeipTraceModel(ui->tableView, this);
    ui->tableView->setModel(p_TraceModel);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setColumnWidth(SomeipTraceModel::Name,200);
    ui->tableView->setColumnWidth(SomeipTraceModel::Direction,140);
    ui->tableView->setColumnWidth(SomeipTraceModel::Status,200);

    ui->pb_Apply->setEnabled(true);

    p_FieldModel = new FieldModel(ui->propertiesView);
    p_fieldDelegate = new FieldDelegate(p_FieldModel);

    p_MethodModel = new MethodModel(ui->propertiesView);
    p_methodDelegate = new MethodDelegate(p_MethodModel);

    p_TopInstanceItem = new QStandardItem("Eth");
    p_ServiceModel->appendRow(p_TopInstanceItem);

    p_instanceMenu = new QMenu(this);
    p_fieldMenu = new QMenu(this);
    p_methodMenu = new QMenu(this);

    someIpManger = SomeIpManager::Instance();
    // 绑定信号与槽
    connect(someIpManger, &SomeIpManager::sigRecvFieldValue, this, &SomeipServerClientSettingWindow::onSigRecvFieldValue);
    connect(someIpManger,&SomeIpManager::sigsubscripteStateChange,this,&SomeipServerClientSettingWindow::onsubscripteStateChange);
    connect(someIpManger, &SomeIpManager::sigRecvMethodValue, this, &SomeipServerClientSettingWindow::onSigRecvMethodValue);
    connect(someIpManger, &SomeIpManager::updataMethodOutValueItem, this, &SomeipServerClientSettingWindow::onupdataMethodOutValueItem);
    auto &pythonHandler{AppSingleton<PythonHandlerControl>::instance()};
    m_pythonHandler = &pythonHandler;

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

void SomeipServerClientSettingWindow::switchToFieldPage(const QString &fieldName)
{
    if (!p_CurrentClickItem)
        return;
    p_FieldModel->removeAllData();
    ui->propertiesView->setModel(p_FieldModel);
    ui->propertiesView->setItemDelegate(p_fieldDelegate);
    QString arxmlfilePath{p_CurrentClickItem->data(FILE_NAME_ROLE).toString()};
    auto fieldInfo{AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(arxmlfilePath, fieldName)};
    if (!fieldInfo)
        return;
    auto instanceName{p_CurrentClickItem->data(INSTANCE_NAME_ROLE).toString()};
    auto interfacePtr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)};
    if (!interfacePtr) return;
    FieldValue value;
    someIpManger->readServiceFieldValue(interfacePtr->serviceInterfaceId, fieldName, &value);
//    auto ret{someIpManger->modifyFieldInfoByRawdataIgnoreVectorSize(arxmlfilePath, fieldName, QByteArray(value.value, value.len))};
//    ui->label->setText(QString("%1: %2").arg(fieldName).arg(ret == 0? "Success": "Error"));
    p_FieldModel->appendData(arxmlfilePath, fieldName);
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::switchToMethodPage(const QString &methodName)
{
    if (!p_CurrentClickItem)
        return;
    auto arxmlfilePath{p_CurrentClickItem->data(FILE_NAME_ROLE).toString()};
    auto instanceName{p_CurrentClickItem->data(INSTANCE_NAME_ROLE).toString()};
    auto roleinNetwork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};
    if (roleinNetwork == Client)
    {
        p_MethodModel->setEditEnable(true); // Client可以更改内容
    }
    else
    {
        p_MethodModel->setEditEnable(false); // Client可以更改内容
    }
    auto interfacePtr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)};
    if (!interfacePtr) return;
    auto methodInfo{AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoByName(arxmlfilePath, methodName)};
    if (!methodInfo) return;
    QByteArray indata, outdata;
    char returnCode;

    if(!someIpManger->readLastMethodCallInfo(interfacePtr->serviceInterfaceId, methodInfo->methodId, indata, outdata, returnCode))
    {
        someIpManger->rebuildMethodInArgument(arxmlfilePath, instanceName, methodName, indata);
        someIpManger->rebuildMethodOutArgument(arxmlfilePath, instanceName, methodName, outdata);
    }
    p_MethodModel->removeAllData();
    ui->propertiesView->setModel(p_MethodModel);
    ui->propertiesView->setItemDelegate(p_methodDelegate);
    p_MethodModel->appendData(arxmlfilePath, methodName);
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::on_pb_clearTrace_clicked()
{
    p_TraceModel->clearData();
}

void SomeipServerClientSettingWindow::on_pb_methodCall_clicked()
{
    if (!p_CurrentClickItem) return;
    auto instanceName{p_CurrentClickItem->data(INSTANCE_NAME_ROLE).toString()};
    auto arxmlfilePath{p_CurrentClickItem->data(FILE_NAME_ROLE).toString()};
    auto methodName{p_CurrentClickItem->text()};
    CharVector rawdata; // 要发送的报文
    someIpManger->makeMethodArgDataArrayFromDb(arxmlfilePath, instanceName, methodName, rawdata);
    auto methodInfo{AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoByName(arxmlfilePath, methodName)};
    if (!methodInfo)
        return;
    auto interfaceptr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)}; // 此步主要目的是获取serviceid，后续如果有更方便获取serviceid方式，可以替换该逻辑
    if (!interfaceptr)
    {
        QMessageBox::warning(this,tr("Waring"),tr("Failed to retrieve the Service."));
        return;
    }
    FieldValue value;
    value.value = rawdata.data();
    value.len = rawdata.size();
    someIpManger->callServiceMethod(interfaceptr->serviceInterfaceId, methodInfo->methodId, &value, true);
}

void SomeipServerClientSettingWindow::on_pb_Get_clicked()
{
    if (!p_CurrentClickItem) return;
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto instanceName{p_CurrentClickItem->data(INSTANCE_NAME_ROLE).toString()};
    auto arxmlfilePath{p_CurrentClickItem->data(FILE_NAME_ROLE).toString()};
    auto fieldName{p_CurrentClickItem->text()};
    auto fieldInfo{arxmlServiceInfo.getFieldInfoByName(arxmlfilePath, fieldName)}; // 获取fieldInfo的主要目的是获取其get方法id，后续有更便捷方式可替换
    if (!fieldInfo)
    {
        QMessageBox::warning(this,tr("Waring"),tr("Failed to retrieve the Field."));
        return;
    }
    auto interfaceptr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)}; // 此步主要目的是获取serviceid，后续如果有更方便获取serviceid方式，可以替换该逻辑
    if (!interfaceptr)
    {
        QMessageBox::warning(this,tr("Waring"),tr("Failed to retrieve the Service."));
        return;
    }
    if (arxmlServiceInfo.isFieldHasNotifier(fieldInfo->hasGetSetNotifier))
    {
        m_fielddataMap.remove(QString("%1.%2").arg(interfaceptr->serviceInterfaceId).arg(fieldInfo->notifier->eventId));
    }
    // 调用get方法，服务端会返回field的rawdata通过回调函数
    someIpManger->callServiceMethod(interfaceptr->serviceInterfaceId, fieldInfo->getting->methodId, nullptr, true);

}

void SomeipServerClientSettingWindow::on_pb_Set_clicked()
{
    if (!p_CurrentClickItem) return;
    auto instanceName{p_CurrentClickItem->data(INSTANCE_NAME_ROLE).toString()};
    auto arxmlfilePath{p_CurrentClickItem->data(FILE_NAME_ROLE).toString()};
    auto fieldName{p_CurrentClickItem->text()};
    CharVector rawdata; // 要发送的报文
    someIpManger->makeRawdatafromDatabase(arxmlfilePath, instanceName, fieldName, rawdata);
    if (!rawdata.size()) // rawdata size为0表明构建rawdata失败，需要检查构建报文逻辑，或更改节点内容时是否对cpp结构体进行了对应更改
    {
        QMessageBox::warning(this,tr("Waring"),tr("Failed to construct the rawdata."));
        return;
    }
    FieldValue value;
    value.value = rawdata.data();
    value.len = rawdata.size();
    auto interfaceptr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)}; // 此步主要目的是获取serviceid，后续如果有更方便获取serviceid方式，可以替换该逻辑
    if (!interfaceptr)
    {
        QMessageBox::warning(this,tr("Waring"),tr("Failed to retrieve the Service."));
        return;
    }
    auto ret{someIpManger->setServiceFieldValue(interfaceptr->serviceInterfaceId, fieldName, &value)};
    if (ret)
    {
        QMessageBox::warning(this,tr("Waring"),tr("Failed to invoke the set method."));
        return;
    }
    // trace窗口相关逻辑
    addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Tx,"Success",QByteArray(rawdata.data(), rawdata.size()));
}

void SomeipServerClientSettingWindow::on_pb_Apply_clicked()
{
    if (!p_CurrentClickItem) return;
    auto instanceName{p_CurrentClickItem->data(INSTANCE_NAME_ROLE).toString()};
    auto arxmlfilePath{p_CurrentClickItem->data(FILE_NAME_ROLE).toString()};
    auto fieldName{p_CurrentClickItem->text()};
    CharVector rawdata; // 要发送的报文
    someIpManger->makeRawdatafromDatabase(arxmlfilePath, instanceName, fieldName, rawdata);
    if (!rawdata.size()) // rawdata size为0表明构建rawdata失败，需要检查构建报文逻辑，或更改节点内容时是否对cpp结构体进行了对应更改
    {
        QMessageBox::warning(this,tr("Waring"),tr("Failed to construct the rawdata."));
        return;
    }
    FieldValue value;
    value.value = rawdata.data();
    value.len = rawdata.size();
    auto interfaceptr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)}; // 此步主要目的是获取serviceid，后续如果有更方便获取serviceid方式，可以替换该逻辑
    if (!interfaceptr)
    {
        QMessageBox::warning(this,tr("Waring"),tr("Failed to retrieve the Service."));
        return;
    }
    auto ret{someIpManger->setServiceFieldValue(interfaceptr->serviceInterfaceId, fieldName, &value)};
    if (ret)
    {
        QMessageBox::warning(this,tr("Waring"),tr("Failed to invoke the apply method."));
        return;
    }
    emit someIpManger->sigUpDateFieldData(interfaceptr->serviceInterfaceId, 0, fieldName,0);
    addCallProcess(p_CurrentClickItem->text(),Direction_ENUM::Tx,"Success",QByteArray(rawdata.data(), rawdata.size()));
}

void SomeipServerClientSettingWindow::on_serviceView_customContextMenuRequested(const QPoint &pos)
{
    auto index{ui->serviceView->indexAt(pos)};
    if (!index.isValid()) return;
    auto item{p_ServiceModel->itemFromIndex(index)};
    if (!item) return;
    auto nodetype{item->data(ITEM_FUNCTION_ROLE).toUInt()};
    if (nodetype == INSTANCE_ITEM)
    {
        QString instanceName{item->text()};
        QString arxmlfilePath{item->data(FILE_NAME_ROLE).toString()};
        QAction actRemove(tr("Remove instance"));
        connect(&actRemove,&QAction::triggered,[=](){
            int row{item->row()};
            removeInstance(arxmlfilePath, instanceName);
            auto instanceItem{item->parent()};
            if (instanceItem)
            {
                instanceItem->removeRow(row);
                if(p_CurrentClickItem == item)
                    p_CurrentClickItem = nullptr;
            }
            ui->serviceView->update();
        });
        p_instanceMenu->addAction(&actRemove);

        QAction actProperties(tr("Properties"));
        connect(&actProperties,&QAction::triggered,[=](){
            InstanceProperties instanceProperties(arxmlfilePath, instanceName);
            instanceProperties.exec();
        });
        p_instanceMenu->addAction(&actProperties);

        auto roleinNetwork{someIpManger->getInstanceRole(arxmlfilePath, instanceName)};

        QAction actSetAsProvider(tr("Switch to Provider role"));
        connect(&actSetAsProvider,&QAction::triggered,[=](){
            int ret{someIpManger->switchInstanceToServer(winId(), arxmlfilePath, instanceName)};
            if(!ret)
            {
                QMessageBox::warning(this,tr("Waring"),tr("Failed to switch instance role."));
                return;
            }
            item->setIcon(QIcon(":/resource/images/simulationpage/offerservice_off.svg"));
            if (!p_CurrentClickItem) return;
            auto roleinTree{p_CurrentClickItem->data(ITEM_FUNCTION_ROLE)};
            if (roleinTree == METHOD_ITEM)
                switchToMethodPage(p_CurrentClickItem->text());
            else if(roleinTree == Field_ITEM)
                switchToFieldPage(p_CurrentClickItem->text());
        });

        QAction actSetAsRequired(tr("Switch to Required role"));
        connect(&actSetAsRequired,&QAction::triggered,[=](){
            auto service=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName);
            auto egrps=service->eventGroup;
            QList<QString> egrpIdStr;
            for(auto &event : egrps)
            {
                egrpIdStr.append(QString("%1(0x%2)").arg(event->shortName.data()).arg(event->eventGroupId));
            }
            RequiredInstanceEventGroupIdDialog dialog(egrpIdStr,this);
            QString selEventGrpStr;
            auto ret=dialog.getComboxStr(selEventGrpStr);
            if(ret==-1)
                return;

            if(selEventGrpStr=="All EventGroup")
                ret=someIpManger->switchInstanceTClient(winId(),arxmlfilePath,instanceName,EventGroupMode::AllGroup);
            else
            {
                auto leftIndex=selEventGrpStr.indexOf("(");
                int len=selEventGrpStr.size()-leftIndex-2;
                selEventGrpStr=selEventGrpStr.mid(leftIndex+1,len);
                ret=someIpManger->switchInstanceTClient(winId(),arxmlfilePath,instanceName,EventGroupMode::SingleGroup,selEventGrpStr.toUInt(nullptr, 16));
            }
            if(!ret)
            {
                QMessageBox::warning(this,tr("Waring"),tr("Failed to switch instance role."));
                return;
            }
            item->setIcon(QIcon(":/resource/images/simulationpage/customerservice_off.svg"));
            if (!p_CurrentClickItem) return;
            auto roleinTree{p_CurrentClickItem->data(ITEM_FUNCTION_ROLE)};
            if (roleinTree == METHOD_ITEM)
                switchToMethodPage(p_CurrentClickItem->text());
            else if(roleinTree == Field_ITEM)
                switchToFieldPage(p_CurrentClickItem->text());
        });

        QAction actLoadPythonFile(tr("Binding Python Scripts"));
        actLoadPythonFile.setCheckable(true);
        auto interfacePtr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)};
        if (!interfacePtr) return;
        if (m_pythonHandler->getInstancePythonLoadStatus(interfacePtr->serviceInterfaceId))
        {
            actLoadPythonFile.setChecked(true);
        }
        connect (&actLoadPythonFile, &QAction::triggered, [=](){
            QString pyFileName{QFileDialog::getOpenFileName(this,tr("select python file"),QDir::currentPath(),"*.py")};
            auto instanceName=item->text();
            auto fileName=item->data(FILE_NAME_ROLE).toString();
            auto service=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
            if(service==nullptr) return;
            auto serviceId=service->serviceInterfaceId;
            QList<QPair<QString,quint16>> funcPairList;
            for(auto &method:service->method)
            {
                funcPairList.append({method->shortName.data(),method->methodId});
            }
            m_pythonHandler->configPythonHandler(serviceId,QFileInfo(pyFileName).absolutePath(),QFileInfo(pyFileName).baseName(),funcPairList);
        });

        if(roleinNetwork == Client)
        {
            p_instanceMenu->addAction(&actSetAsProvider);
        }
        else if(roleinNetwork == Server)
        {
            p_instanceMenu->addAction(&actSetAsRequired);
            p_instanceMenu->addAction(&actLoadPythonFile);
        }
        else
        {
            p_instanceMenu->addAction(&actSetAsProvider);
            p_instanceMenu->addAction(&actSetAsRequired);
        }
        auto globalPoint{ui->serviceView->viewport()->mapToGlobal(pos)};
        p_instanceMenu->move(globalPoint);
        p_instanceMenu->exec();
    }
    else if (nodetype == Field_ITEM)
    {
        QAction fieldDetails{tr("Details")};
        connect (&fieldDetails, &QAction::triggered, [=](){
            QString fieldName{item->text()};
            QString arxmlfilePath{item->data(FILE_NAME_ROLE).toString()};
            FieldProperties fieldProperties(arxmlfilePath, fieldName);
            fieldProperties.exec();
        });
        p_fieldMenu->addAction(&fieldDetails);
        auto globalPoint=ui->serviceView->viewport()->mapToGlobal(pos);
        p_fieldMenu->move(globalPoint);
        p_fieldMenu->exec();
    }
    else if (nodetype == METHOD_ITEM)
    {
        QAction copyPath{tr("Copy")};
        connect (&copyPath, &QAction::triggered, [=](){
            QString copyText{item->text()};
            QClipboard *clipboard{QApplication::clipboard()};
            clipboard->setText(copyText);
        });
        p_methodMenu->addAction(&copyPath);
        auto globalPoint = ui->serviceView->viewport()->mapToGlobal(pos);
        p_methodMenu->move(globalPoint);
        p_methodMenu->exec();
    }
}

void SomeipServerClientSettingWindow::addCallProcess(const QString &name, Direction_ENUM direction, const QString &status, const QByteArray &rawData)
{
    pSTD st;
    if(rawData.size()==0)
    {
        st.reset(new SomeipTraceData{name,direction,status,""});
    }
    else
    {
        QString showInfo{rawData.toHex().toUpper()};
        st.reset(new SomeipTraceData{name,direction,status,showInfo});
    }
    p_TraceModel->appendData(std::move(st));
    p_TraceModel->updateUi();
}
