#include "someipmanager.h"
#include "SettingsManager.h"
#include "Debus_Someip.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"
#include "pythonhandlercontrol.h"
#include "Debus_Common_CPP.h"
#include "projectobject.h"
#include "someiphelp.h"
#include "someipinterfacesettingdialog.h"
#include <QMessageBox>

using namespace std;
SomeIpManager* SomeIpManager::self=nullptr;
QMutex SomeIpManager::mutex;

SomeIpManager::SomeIpManager(QObject *parent)
    : QObject{parent}
{
    qRegisterMetaType<ElementValue*>("ElementValue*");
    qRegisterMetaType<ServiceId>("ServiceId");
    qRegisterMetaType<MethodId>("MethodId");
}

void SomeIpManager::serviceFieldValueMethodCallRespCallBack(ServiceId serviceId, MethodId methodId, const FieldValue *value, char returncode, const char *fieldName)
{
    QByteArray bytes(value->value, value->len);

    if (!QString::fromStdString(fieldName).isEmpty())
    {
        QString arxmlfilePath;
        if (ServiceIdOfFileName.contains(serviceId))
        {
            arxmlfilePath = ServiceIdOfFileName[serviceId];
        }
        auto ret{modifyFieldInfoByRawdataIgnoreVectorSize(arxmlfilePath, fieldName, bytes)};
        emit sigRecvFieldValue(serviceId, methodId, QString(fieldName), bytes, ret);
    }
    else
    {
        emit sigRecvMethodValue(serviceId, methodId, bytes, returncode);
    }
}

int SomeIpManager::someIpInit()
{
    auto set=SettingsManager::instance()->getSettings();
    set->beginGroup(SomeIpGroup);
    initResult=libSomeIpInit(set->value("ClientId").toInt(),set->value("InterfaceForSomeIp").toString().toLatin1().data(),set->value("UDPPortForSomeIpSd",30490).toInt());
    set->endGroup();
    qDebug() << "someip initResult" << initResult;
    return initResult;
}

bool SomeIpManager::WillStartSomeIP()
{
    auto settingManager{SettingsManager::instance()->getSettings()};
    settingManager->beginGroup(SomeIpGroup);
    QString interfaceIp=settingManager->value("InterfaceForSomeIp").toString();
    settingManager->endGroup();
    if(interfaceIp.isEmpty() || interfaceIp == "0.0.0.0")
    {
        SomeIpInterfaceSettingDialog dialog(nullptr);
        dialog.exec();
        settingManager=SettingsManager::instance()->getSettings();
    }
    settingManager->beginGroup(SomeIpGroup);
    int result=libStartSomeIp(
                  settingManager->value("UdpPortForTransdata").toInt(),
                  settingManager->value("TcpServerPort").toInt());
    if(!result)
    {
        auto fieldAndMethodValueFunc{bind(&SomeIpManager::serviceFieldValueMethodCallRespCallBack, this,
                                               placeholders::_1, placeholders::_2, placeholders::_3,
                                               placeholders::_4, placeholders::_5)};
        ::setServiceFieldValueMethodCallRespCallBackObj(fieldAndMethodValueFunc);

        // 注册Trace窗口使用到的回调函数，SOMEIP报文通过该回调函数传递至Trace界面
        auto traceUsingFunc{bind(&SomeIpManager::ethernetRawDataCallBack, this, placeholders::_1)};
        ::setSomeIpRawDataCallbackObj(traceUsingFunc);

        auto traceUsingFuncFromSDk{bind(&SomeIpManager::ethernetRawDataCallBackFromSDK, this, placeholders::_1)};
        ::SetEthRawDataCallBackObj(traceUsingFuncFromSDk);

        // 设置服务订阅状态发生改变时用于通知的回调函数
        auto stateChangeFunc{bind(&SomeIpManager::SubscripteStateCallback, this, placeholders::_1,
                                  placeholders::_2, placeholders::_3, placeholders::_4)};
        ::setSubscripteStateCallbackObj(stateChangeFunc);
    }
    settingManager->endGroup();
    return !result? true: false;
}

void SomeIpManager::WillStopSomeIP()
{
    if(self)
        ::libStopSomeIp();
}

void SomeIpManager::removeAllServiceInstance()
{
    for (const auto &instancePair: m_instancePair)
    {
        auto instanceName{instancePair.first};
        auto arxmlfilePath{instancePair.second};
        auto roleInNetwork{getInstanceRole(arxmlfilePath, instanceName)};
        auto interfacePtr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(arxmlfilePath, instanceName)};
        if (!interfacePtr) continue;
        if (roleInNetwork == Server)
            ::removeOfferService(interfacePtr->serviceInterfaceId);
        else
            ::removeRequiredService(interfacePtr->serviceInterfaceId);

    }
    m_serverList.clear();
    m_clientList.clear();
    OfferedServiceInfo.clear();
    RequiredServiceInfo.clear();
    m_instancePair.clear();
    ServiceIdOfFileName.clear();
}

int SomeIpManager::changeSomeIpSDInterface(const QString &faceIp, int port)
{
    return 0;
}

int SomeIpManager::addOfferService(WindowId winid, const QString &filePath, const QString &instanceName, const EndPoint *GateWayMappedipAddr)
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto arxmlhandle{arxmlServiceInfo.getArxmlFileByFName(filePath)};
    auto interface{arxmlServiceInfo.getInterfaceByInsName(filePath, instanceName)};
    if (!interface)
        return 1;
    ServiceIdOfFileName.insert(interface->serviceInterfaceId,filePath);
    auto &vec{OfferedServiceInfo[interface->serviceInterfaceId]};
    if (vec.contains(winid)) // 该窗口已经配置过该instance
        return 0;
    if (m_serverList.contains(interface->serviceInterfaceId))
    {
        vec.push_back(winid);
        return 0;
    }
    auto ret{::addOfferServiceFromDatabase((ARXMLHANDLE)arxmlhandle, instanceName.toStdString().data(), GateWayMappedipAddr)};
    if (!ret)
        vec.append(winid); // 没有配置将窗口id加入到vector中
    auto methodIdList{interface->method};
    for (auto method: methodIdList)
    {
        setServiceMethodCallRun(interface->serviceInterfaceId, method->methodId);
    }
    return ret;
}

int SomeIpManager::removeOfferService(WindowId winid, ServiceId id)
{
    auto& vec{OfferedServiceInfo[id]};
    vec.removeAll(winid);

    if(vec.empty()) // 所有配置过该示例的窗口都移除了该实例，则在SDK中删除该实例
    {
        OfferedServiceInfo.remove(id);
        m_serverList.removeAll(id);
        return ::removeOfferService(id);
    }
    return 0;
}

int SomeIpManager::addRequiredService(WindowId winid, const QString &filePath, const QString &instanceName, EventGroupInfoForSuscript groupToSubcript, const EndPoint *GateWayMappedipAddr)
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto arxmlhandle{arxmlServiceInfo.getArxmlFileByFName(filePath.toStdString().data())};
    auto interface{arxmlServiceInfo.getInterfaceByInsName(filePath, instanceName)};
    ServiceIdOfFileName.insert(interface->serviceInterfaceId,filePath);
    auto& vec=RequiredServiceInfo[interface->serviceInterfaceId];
    if(vec.contains(winid))
        return 0;
    if (m_clientList.contains(interface->serviceInterfaceId))
    {
        vec.push_back(winid);
        return 0;
    }
    auto ret{::addRequiredServiceFromDatabase((ARXMLHANDLE)arxmlhandle, instanceName.toStdString().data(), groupToSubcript, GateWayMappedipAddr)};
    if (!ret)
        vec.append(winid);
    return ret;
}

int SomeIpManager::removeRequiredService(WindowId winid, ServiceId id)
{
    auto& vec{RequiredServiceInfo[id]};
    vec.removeAll(winid);

    if(vec.empty()) // 所有配置过该示例的窗口都移除了该实例，则在SDK中删除该实例
    {
        RequiredServiceInfo.remove(id);
        m_clientList.removeAll(id);
        return ::removeRequiredService(id);
    }
    return 0;
}

int SomeIpManager::readServiceFieldValue(ServiceId id, const QString fieldName, FieldValue *value)
{
    return ::readServiceFieldValue(id, fieldName.toStdString().data(), value);
}

int SomeIpManager::setServiceFieldValue(ServiceId id, const QString fieldName, const FieldValue *value)
{
    return ::setServiceFieldValue(id, fieldName.toStdString().data(), value);
}

bool SomeIpManager::configInstanceArxmlDefault(WindowId Winid, const QString fileName, const QString instanceName)
{
    if(AppSingleton<ProjectObject>::instance().isRunning())
        SomeIpManager::Instance()->WillStartSomeIP();
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto roleinArxml{arxmlServiceInfo.getInstanceType(fileName, instanceName)};
    if (roleinArxml == PROVIDED_INSTANCE)
    {
        if (configInstanceToClient(Winid, fileName, instanceName))
        {
            m_instancePair.push_back({instanceName, fileName});
            return true;
        }
    }
    else if(roleinArxml == REQUIRED_INSTANCE)
    {
        if (configInstanceToServer(Winid, fileName, instanceName))
        {
            m_instancePair.push_back({instanceName, fileName});
            return true;
        }
    }
    return false;
}


bool SomeIpManager::configInstanceToServer(WindowId Winid, const QString fileName, const QString instanceName)
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto settingManager{SettingsManager::instance()->getSettings()};
    settingManager->beginGroup(SomeIpGroup);
    bool useMap{settingManager->value("EnableOptionMap", true).toBool()};
    settingManager->endGroup();
    int ret{0};
    if(useMap)
    {
        std::shared_ptr<Endpoint> endpoint;
        auto roleinArxml{arxmlServiceInfo.getInstanceType(fileName, instanceName)};
        if (roleinArxml == REQUIRED_INSTANCE)
        {
            auto instancePtr{arxmlServiceInfo.getRequiredInstanceByRIName(fileName, instanceName)};
            if (!instancePtr)
                return false;
            endpoint = instancePtr->unicastEndpoint;
        }
        else if (roleinArxml == PROVIDED_INSTANCE)
        {
            auto instancePtr{arxmlServiceInfo.getProvidedInstanceByPIName(fileName, instanceName)};
            if (!instancePtr)
                return false;
            endpoint = instancePtr->unicastEndpoint;
        }
        auto tmpString{QString::fromStdString(endpoint->address)};
        auto lastindex{tmpString.lastIndexOf('.')};
        tmpString.remove(lastindex + 1, tmpString.size());
        tmpString.append("1");
        EndPoint gatewayEndpoint;
        QByteArray arr{tmpString.toLatin1()};
        gatewayEndpoint.IpString = arr.data();
        gatewayEndpoint.family = IpV4;
        QString ptcol;
        ret = addOfferService(Winid, fileName, instanceName, &gatewayEndpoint);
    }
    else
    {
        ret = addOfferService(Winid, fileName, instanceName);
    }
    auto interfacePtr{arxmlServiceInfo.getInterfaceByInsName(fileName, instanceName)};
    if (!interfacePtr)
        return false;
    vector<uint16_t> methodVec;
    auto methods{interfacePtr->method};
    if(!ret)
    {
        if(!m_serverList.contains(interfacePtr->serviceInterfaceId))
        {
            m_serverList.append(interfacePtr->serviceInterfaceId);
            m_clientList.removeAll(interfacePtr->serviceInterfaceId);
        }
        return true;
    }
    return false;
}

bool SomeIpManager::configInstanceToClient(WindowId Winid, const QString fileName, const QString instanceName, EventGroupMode mode, EventGroupId id)
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto settingManager{SettingsManager::instance()->getSettings()};
    settingManager->beginGroup(SomeIpGroup);
    bool useMap{settingManager->value("EnableOptionMap", true).toBool()};
    settingManager->endGroup();
    auto interfacePtr{arxmlServiceInfo.getInterfaceByInsName(fileName, instanceName)};
    if (!interfacePtr)
        return false;
    auto eventGroupInfo{interfacePtr->eventGroup};
    vector<uint16_t> eventGrpVec;
    if (mode == AllGroup)
    {
        for (const auto &eventGroup: eventGroupInfo)
        {
            eventGrpVec.push_back(eventGroup->eventGroupId);
        }
    }
    else
    {
        eventGrpVec.push_back(id);
    }
    EventGroupInfoForSuscript suscriptEventGroup;
    suscriptEventGroup.initialData = true;
    suscriptEventGroup.subscritptWhenFound = true;
    suscriptEventGroup.eventGroupId = eventGrpVec.data();
    suscriptEventGroup.eventGroupNum = eventGrpVec.size();
    int ret{0};
    if(useMap)
    {
        std::shared_ptr<Endpoint> endpoint;
        auto roleinArxml{arxmlServiceInfo.getInstanceType(fileName, instanceName)};
        if (roleinArxml == REQUIRED_INSTANCE)
        {
            auto instancePtr{arxmlServiceInfo.getRequiredInstanceByRIName(fileName, instanceName)};
            if (!instancePtr)
                return false;
            suscriptEventGroup.ttl = instancePtr->sd->endpoint->ttl;
            suscriptEventGroup.isReliable = instancePtr->protocol == "UDP"? false: true;
            endpoint = instancePtr->unicastEndpoint;
        }
        else if (roleinArxml == PROVIDED_INSTANCE)
        {
            auto instancePtr{arxmlServiceInfo.getProvidedInstanceByPIName(fileName, instanceName)};
            if (!instancePtr)
                return false;
            suscriptEventGroup.ttl = instancePtr->sd->endpoint->ttl;
            suscriptEventGroup.isReliable = instancePtr->protocol == "UDP"? false: true;
            endpoint = instancePtr->unicastEndpoint;
        }
        auto tmpString{QString::fromStdString(endpoint->address)};
        auto lastindex{tmpString.lastIndexOf('.')};
        tmpString.remove(lastindex + 1, tmpString.size());
        tmpString.append("1");
        EndPoint gatewayEndpoint;
        QByteArray arr{tmpString.toLatin1()};
        gatewayEndpoint.IpString = arr.data();
        gatewayEndpoint.family = IpV4;
        QString ptcol;
        ret = addRequiredService(Winid, fileName, instanceName, suscriptEventGroup, &gatewayEndpoint);
    }
    else
    {
        ret = addRequiredService(Winid, fileName, instanceName, suscriptEventGroup, nullptr);
    }

    if(!ret)
    {
        if(!m_clientList.contains(interfacePtr->serviceInterfaceId))
        {
            m_clientList.append(interfacePtr->serviceInterfaceId);
            m_serverList.removeAll(interfacePtr->serviceInterfaceId);
        }
        return true;
    }
    return false;
}

bool SomeIpManager::switchInstanceToServer(WindowId Winid, const QString &fileName, const QString instanceName)
{
    auto service=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(!service)
        return false;
    if(m_serverList.contains(service->serviceInterfaceId))
        return true;
    if(m_clientList.contains(service->serviceInterfaceId))
    {
        if(::removeRequiredService(service->serviceInterfaceId))
            return false;
        bool flag=configInstanceToServer(Winid,fileName,instanceName);
        if(!flag)
            return false;
        QList<WindowId> windowIds=RequiredServiceInfo[service->serviceInterfaceId];
        RequiredServiceInfo.remove(service->serviceInterfaceId);
        OfferedServiceInfo[service->serviceInterfaceId].append(windowIds);
    }
    emit sigInstanceRoleChange(instanceName,Server);
    return true;
}

bool SomeIpManager::switchInstanceTClient(WindowId Winid, const QString &fileName, const QString instanceName,EventGroupMode mode, EventGroupId id)
{
    auto service=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(!service)
        return false;
    if(m_clientList.contains(service->serviceInterfaceId))
        return true;
    if(m_serverList.contains(service->serviceInterfaceId))
    {
        if(::removeOfferService(service->serviceInterfaceId))
            return false;
        bool flag=configInstanceToClient(Winid,fileName,instanceName,mode,id);
        if(!flag)
            return false;
        QList<WindowId> windowIds=OfferedServiceInfo[service->serviceInterfaceId];
        OfferedServiceInfo.remove(service->serviceInterfaceId);
        RequiredServiceInfo[service->serviceInterfaceId].append(windowIds);
    }
    emit sigInstanceRoleChange(instanceName,Client);
    return true;
}

InstanceRole SomeIpManager::getInstanceRole(const QString &fileName, const QString &instanceName)
{
    auto info = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    ServiceRole role;
    ::getServiceRole(info->serviceInterfaceId,&role);
    return InstanceRole(role);
}

void SomeIpManager::removeInstanceInNetwork(WindowId winid, const QString &fileName, const QString &instanceName)
{
    auto interfacePtr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName)};
    auto roleinNetwork{getInstanceRole(fileName, instanceName)};
    if (roleinNetwork == InstanceRole::Server)
    {
        m_instancePair.removeAll({instanceName, fileName});
        removeOfferService(winid, interfacePtr->serviceInterfaceId);
    }
    else if(roleinNetwork == InstanceRole::Client)
    {
        m_instancePair.removeAll({instanceName, fileName});
        removeRequiredService(winid, interfacePtr->serviceInterfaceId);
    }
    else return;
}

bool SomeIpManager::isUsingSomeip()
{
    return (!m_serverList.isEmpty())||(!m_clientList.isEmpty());
}

bool SomeIpManager::isInstanceExisting(const QString &fileName,const QString &instanceName)
{
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(!interface)
        return false;
    return m_serverList.contains(interface->serviceInterfaceId)||m_clientList.contains(interface->serviceInterfaceId);
}

void SomeIpManager::makeRawdatafromDatabase(const QString &arxmlfilePath, const QString &instanceName, const QString &fieldName, CharVector &rawdata)
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto arxmlHanlde{arxmlServiceInfo.getArxmlFileByFName(arxmlfilePath)};
    rawdata.resize(4096);
    c_uint32_t realSize{4096};
    auto ret{::makeFieldValueDataArrayFromDb((ARXMLHANDLE)arxmlHanlde, instanceName.toStdString().data(), fieldName.toStdString().data(), rawdata.data(), 4096, &realSize)};
    if (ret)
        rawdata.clear();
    else
        rawdata.resize(realSize);
}

void SomeIpManager::makeMethodArgDataArrayFromDb(const QString &arxmlfilePath, const QString &instanceName, const QString &methodName, CharVector &rawdata)
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto arxmlHanlde{arxmlServiceInfo.getArxmlFileByFName(arxmlfilePath)};
    rawdata.resize(4096);
    c_uint32_t realSize{4096};
    auto ret{::makeMethodArgDataArrayFromDb((ARXMLHANDLE)arxmlHanlde, instanceName.toStdString().data(), methodName.toStdString().data(), rawdata.data(), 4096, &realSize)};
    if (ret)
        rawdata.clear();
    else
        rawdata.resize(realSize);
}

void SomeIpManager::callServiceMethod(ServiceId serviceid, MethodId methodid, const FieldValue *paramit, bool neewResp)
{
    ::callServiceMethod(serviceid, methodid, paramit, neewResp);
}

int SomeIpManager::modifyFieldInfoByRawData(const QString &arxmlfilePath, const QString &fieldName, const QByteArray& rawdata)
{
    auto &arxmlservice{AppSingleton<ArxmlServiceInfo>::instance()};
    auto arxmlhanlde{arxmlservice.getArxmlFileByFName(arxmlfilePath)};
    QByteArray tmprawData{rawdata};
    return ::modifyFieldInfoByRawData((ARXMLHANDLE)arxmlhanlde, fieldName.toStdString().data(), tmprawData.data(), tmprawData.size());
}

int SomeIpManager::modifyFieldInfoByRawdataIgnoreVectorSize(const QString &arxmlfilePath, const QString &fieldName, const QByteArray &rawdata)
{
    auto &arxmlservice{AppSingleton<ArxmlServiceInfo>::instance()};
    auto arxmlhanlde{arxmlservice.getArxmlFileByFName(arxmlfilePath)};
    qDebug()<<arxmlhanlde;
    QByteArray tmprawData{rawdata};
    return ::modifyFieldInfoByRawdataIgnoreVectorSize((ARXMLHANDLE)arxmlhanlde, fieldName.toStdString().data(), tmprawData.data(), tmprawData.size());
}

void SomeIpManager::MethodRun(ServiceId serviceId, MethodId methodId, const FieldValue* in, FieldValue *out)
{
    static QString hexString;
    static QVariant retVariant;
    static CharVector stRawData;
    if (in)
    {
        // 远程调用方法有in参数
        CharVector rawData(in->value, in->value + in->len);
        hexString = vectorToHexString(rawData);
        QVariant inVariant(hexString);
        auto ret = AppSingleton<PythonHandlerControl>::instance().callPythonFunction(serviceId, methodId, hexString, retVariant);
        if(ret)
        {
            stRawData = hexStringToVector(retVariant.toString());
            out->value = stRawData.data();
            out->len = stRawData.size();
            // 服务端计算出来远程调用结果，通过发送此信号，更改method call界面
            emit updataMethodOutValueItem(serviceId, methodId, rawData, stRawData);
        }
    }
    else
    {
        CharVector rawData;
        hexString.clear();
        QVariant inVariant(hexString);
        auto ret = AppSingleton<PythonHandlerControl>::instance().callPythonFunction(serviceId, methodId, hexString, retVariant);
        if(ret)
        {
            static CharVector stRawData;
            stRawData = hexStringToVector(retVariant.toString());
            out->value = stRawData.data();
            out->len = stRawData.size();
            // 服务端计算出来远程调用结果，通过发送此信号，更改method call界面
            emit updataMethodOutValueItem(serviceId, methodId, rawData, stRawData);
        }
    }
}

void SomeIpManager::ethernetRawDataCallBack(const PEthRawData &&ethRawData)
{
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    if(proObj.isRunning())
    {
        std::shared_ptr<SomeIpRawData> dataPtr=std::make_shared<SomeIpRawData>(ethRawData);
        emit SomeIpManager::Instance()->sigSomeIpDataReady(dataPtr);
        // 每次执行回调函数时发送一个信号，在Trace窗口添加响应的回调函数，进行数据的添加
    }
}

void SomeIpManager::ethernetRawDataCallBackFromSDK(const PEthRawDataFromSomeIp &&ethRawData)
{
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    if(proObj.isRunning())
    {
        std::shared_ptr<SomeIpRawData> dataPtr=std::make_shared<SomeIpRawData>(reinterpret_pointer_cast<EthRawData>(ethRawData));
        emit SomeIpManager::Instance()->sigSomeIpDataReady(dataPtr);
        // 每次执行回调函数时发送一个信号，在Trace窗口添加响应的回调函数，进行数据的添加
    }
}

void SomeIpManager::SubscripteStateCallback(const SubscriptState *offersState, int offersStateNumber, const SubscriptState *requiresState, int requiresNumber)
{
    QList<SubscriptState> offerstateList;
    for(int i=0;i<offersStateNumber;i++)
    {
        offerstateList.push_back(offersState[i]);
    }
    QList<SubscriptState> requirestateList;
    for(int i=0;i<requiresNumber;i++)
    {
        requirestateList.push_back(requiresState[i]);
    }
    emit sigsubscripteStateChange(offerstateList,requirestateList);
}

void SomeIpManager::setServiceMethodCallRun(ServiceId serviceId, MethodId methodId)
{
    auto func = std::bind(&SomeIpManager::MethodRun, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4);
    ::setServiceMethodCallRunObj(serviceId, methodId, MethodCallRunObj(func));
}

int SomeIpManager::readLastMethodCallInfo(ServiceId serviceId, MethodId methodId, QByteArray &in, QByteArray &out, char &returnCode)
{
    FieldValue inValue, outValue;
    auto ret=::readLastMethodCallInfo(serviceId, methodId, &inValue, &outValue, &returnCode);
    if(!ret)
    {
        in.resize(inValue.len);
        memcpy(in.data(),inValue.value,in.size());
        out.resize(outValue.len);
        memcpy(out.data(),outValue.value,out.size());
    }
    return ret;
}

QList<EventId> SomeIpManager::getRequiredServiceSubscribedEventGroup(ServiceId serviceid)
{
    QList<EventId> result;
    std::vector<EventId> eventIds;
    int ret{getEventGroupsSubscripted(serviceid, eventIds)};
    if (ret)
        return result;
    for (auto eventid: eventIds)
    {
        result.push_back(eventid);
    }
    return result;
}

int SomeIpManager::rebuildMethodOutArgument(const QString &arxmlfilePath, const QString &instanceName, const QString &methodName, const QByteArray &rawdata)
{
    auto &arxmlservice{AppSingleton<ArxmlServiceInfo>::instance()};
    auto arxmlhanlde{arxmlservice.getArxmlFileByFName(arxmlfilePath)};
    QByteArray tmprawData{rawdata};
    return ::rebuildMethodOutArgument((ARXMLHANDLE)arxmlhanlde, instanceName.toStdString().data(), methodName.toStdString().data(), (char*)tmprawData.data(), tmprawData.size());
}

int SomeIpManager::rebuildMethodInArgument(const QString &arxmlfilePath, const QString &instanceName, const QString &methodName, const QByteArray &rawdata)
{
    auto &arxmlservice{AppSingleton<ArxmlServiceInfo>::instance()};
    auto arxmlhanlde{arxmlservice.getArxmlFileByFName(arxmlfilePath)};
    QByteArray tmprawData{rawdata};
    return ::rebuildMethodInArgument((ARXMLHANDLE)arxmlhanlde, instanceName.toStdString().data(), methodName.toStdString().data(), (char*)tmprawData.data(), tmprawData.size());
}

