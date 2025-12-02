#include "someipmanager.h"
#include "SettingsManager.h"
#include "SDeviceSomeip.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"
#include "pythonhandlercontrol.h"
#include "SDev_Common_C++.h"
#include "projectobject.h"
#include "someiphelp.h"
#include "someipinterfacesettingdialog.h"
#include <QMessageBox>

using namespace std;
SomeIpManager* SomeIpManager::self=nullptr;
QMutex SomeIpManager::mutex;
bool SomeIpManager::m_configStatus=false;

SomeIpManager::SomeIpManager(QObject *parent)
    : QObject{parent}
{
    qRegisterMetaType<ElementValue*>("ElementValue*");
    qRegisterMetaType<ServiceId>("ServiceId");
    qRegisterMetaType<MethodId>("MethodId");
}


int SomeIpManager::addOfferService(WindowId winid, const OfferServiceInfo *serviceInfo, DataTransmitProtocol protocolType, const char *SdIpAddr, uint16_t port, const EndPoint *GateWayMappedipAddr)
{

    auto& vec=OfferedServiceInfo[serviceInfo->serviceId];
    if(vec.contains(winid))
        return 0;
    vec.append(winid);
    return ::addOfferService(serviceInfo,protocolType,SdIpAddr,port,GateWayMappedipAddr);
}

int SomeIpManager::rmOfferService(WindowId winid, ServiceId id)
{
    auto& vec=OfferedServiceInfo[id];
    vec.removeOne(winid);
    m_serverList.removeAll(id);
    if(vec.empty())
        return ::removeOfferService(id);
    return 0;
}

int SomeIpManager::addRequiredService(WindowId winid, const struct RequiredServiceInfo *info, const char *SdIpAddr, uint16_t port, const EndPoint *ipAddr)
{
    auto& vec=RequiredServiceInfo[info->serviceId];
    if(vec.contains(winid))
        return 0;
    vec.append(winid);
    return ::addRequiredService(info,SdIpAddr,port,ipAddr);
}

int SomeIpManager::rmRequiredService(WindowId Winid, ServiceId id)
{
    auto& vec=RequiredServiceInfo[id];
    vec.removeOne(Winid);
    m_clientList.removeAll(id);
    if(vec.empty())
        return ::removeRequiredService(id);
    return 0;
}

int SomeIpManager::readFieldValue(ServiceId serviceId, const char *fieldName, FieldValue* value)
{
    qDebug()<<"readFieldValue serviceId:"<<(int)serviceId<<"fieldName:"<<QString{fieldName}<<endl;
    return readServiceFieldValue(serviceId,fieldName,value);
}

int SomeIpManager::setFielValue(ServiceId serviceId, const char *fieldName, const FieldValue *value)
{
    return setServiceFieldValue(serviceId,fieldName,value);
}

bool SomeIpManager::makeRawData(RawDataType &rawData, std::shared_ptr<Cpp> cpp)
{
    if(!cpp)
        return false;
    auto category = cpp->categry;
    int ret=0;
    switch (category)
    {
    case VECTOR:
    {
        ret=makeRawDataInVector(rawData,cpp);
        break;
    }
    case STRUCTURE:
    {
        ret=makeRawDataInStructure(rawData,cpp);
        break;
    }
    case ARRAY:
    {
        ret=makeRawDataInArray(rawData,cpp);
        break;
    }
    case TYPE_REFERENCE:
    {
        ret=0;
        auto type=cpp->type;
        switch (type)
        {
        case type_bool:
        {
            bool tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_uint8_t:
        {
            uint8_t tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_int8_t:
        {
            int8_t tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_uint16_t:
        {
            uint16_t tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_int16_t:
        {
            int16_t tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_uint32_t:
        {
            uint32_t tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_int32_t:
        {
            int32_t tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_uint64_t:
        {
            uint64_t tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_int64_t:
        {
            int64_t tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_float:
        {
            float tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        case type_double:
        {
            double tmpVal=cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(),&tmpVal,sizeof(tmpVal));
            break;
        }
        default:
            return false;
        }
        swapEndian(rawData);
    }
    break;
    default:
        return false;
    }
    return ret!=-1?true:false;
}
typedef std::shared_ptr<RawDataType> Pdt;
typedef std::shared_ptr<vector<uint16_t>> pVec16;
bool SomeIpManager::configInstance(WindowId Winid, const QString &fileName, std::shared_ptr<RequiredServiceInstaceInfo> requiredInfo, InstanceRole role, EventGroupMode mode, EventGroupId id)
{
    if(!requiredInfo)
        return false;
    auto instanceName=requiredInfo->shortName.data();
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(!interface)
        return false;

    if(m_serverList.contains(interface->serviceInterfaceId))
    {
        if(!OfferedServiceInfo[interface->serviceInterfaceId].contains(Winid))
            OfferedServiceInfo[interface->serviceInterfaceId].push_back(Winid);
        emit sigInstanceRoleChange(instanceName,Server);
        return true;
    }
    if(m_clientList.contains(interface->serviceInterfaceId))
    {
        if(!RequiredServiceInfo[interface->serviceInterfaceId].contains(Winid))
            RequiredServiceInfo[interface->serviceInterfaceId].push_back(Winid);
        emit sigInstanceRoleChange(instanceName,Client);
        return true;
    }
    if(role==Server)
    {
        if(configInstanceToServer(Winid,fileName,instanceName))
        {
            return true;
        }
        return false;
    }
    else
    {
        if(configInstanceToClient(Winid,fileName,instanceName,mode,id))
        {
            return true;
        }
        return false;
    }
}

bool SomeIpManager::configInstance(WindowId Winid, const QString &fileName, std::shared_ptr<ProvidedServiceInstaceInfo> provideInfo, InstanceRole role, EventGroupMode mode, EventGroupId id)
{
    if(!provideInfo)
        return false;
    auto instanceName=provideInfo->shortName.data();
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
    if(!interface)
        return false;
    if(m_serverList.contains(interface->serviceInterfaceId))
    {
        if(!OfferedServiceInfo[interface->serviceInterfaceId].contains(Winid))
            OfferedServiceInfo[interface->serviceInterfaceId].push_back(Winid);
        emit sigInstanceRoleChange(instanceName,Server);
        return true;
    }
    if(m_clientList.contains(interface->serviceInterfaceId))
    {
        if(!RequiredServiceInfo[interface->serviceInterfaceId].contains(Winid))
            RequiredServiceInfo[interface->serviceInterfaceId].push_back(Winid);
        emit sigInstanceRoleChange(instanceName,Client);
        return true;
    }
    if(role==Server)
    {
        if(configInstanceToServer(Winid,fileName,instanceName))
        {
            return true;
        }
        return false;
    }
    else
    {
        if(configInstanceToClient(Winid,fileName,instanceName,mode,id))
        {
            return true;
        }
        return false;
    }
}

bool SomeIpManager::configInstanceToServer(WindowId Winid, const QString fileName, const QString instanceName)
{
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(!interface)
        return false;
    auto provideInstance=AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName,instanceName);
    auto requiredInstance=AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName,instanceName);
    if(!provideInstance&&!requiredInstance)
        return false;
    auto fields=interface->field;
    int fieldSize=fields->size();
    vector<ServiceField> serviceFields;
    serviceFields.resize(fieldSize);
    int inx = 0;
    QList<Pdt> rawDataList;
    for(auto &fd:*fields)
    {
        auto status=fd->hasGetSetNotifier;
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasGetting(status))
            serviceFields[inx].fieldFunction.getter=fd->getting->methodId;
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasSetting(status))
            serviceFields[inx].fieldFunction.setter=fd->setting->methodId;
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(status))
            serviceFields[inx].fieldFunction.notify=fd->notifier->eventId;
        serviceFields[inx].fieldName=fd->shortName.c_str();
        Pdt tmpRawData(new RawDataType);
        auto ret=makeRawData(*tmpRawData, fd->Cpp);
        if(!ret)
            continue;
        serviceFields[inx].fieldValue.value=tmpRawData->data();
        serviceFields[inx].fieldValue.len=tmpRawData->size();
        inx++;
        rawDataList.append(std::move(tmpRawData));
    }
    int ret=0;
    OfferServiceInfo offer;
    offer.serviceId=interface->serviceInterfaceId;
    if(provideInstance)
        offer.instanceId=provideInstance->serviceInstanceId;
    if(requiredInstance)
        offer.instanceId=requiredInstance->requiredServiceInstanceId;
    offer.majorVersion=interface->interfaceMajorversion;
    offer.minorVersion=interface->interfaceMinorVersion;
    if(provideInstance)
        offer.ttl=provideInstance->sd->endpoint->ttl;
    if(requiredInstance)
        offer.ttl=requiredInstance->sd->endpoint->ttl;
    if(offer.ttl==0)
        offer.ttl=32;
    offer.field=serviceFields.data();
    offer.fieldNumber=serviceFields.size();
    auto methods = interface->method;
    vector<uint16_t> methodVec;
    for(auto &method:*methods)
    {
        methodVec.push_back(method->methodId);
    }
    offer.methodId=methodVec.data();
    offer.methodIdNumber=methodVec.size();
    auto eventGrp=interface->eventGroup;
    vector<EventGroupInfo> eventGroups;
    eventGroups.resize(eventGrp->size());
    int index=0;
    QList<pVec16> eventsList;
    for(auto &egrp:*eventGrp)
    {
        eventGroups[index].eventGroupId=egrp->eventGroupId;
        pVec16 events(new vector<uint16_t>);
        auto notifiers=egrp->notifier;
        for(auto &event:*notifiers)
        {
            events->push_back(event->eventId);
        }
        eventGroups[index].notifierId=events->data();
        eventGroups[index].idNumber=events->size();
        index++;
        eventsList.append(std::move(events));
    }
    offer.eventGroup=eventGroups.data();
    offer.eventGroupNumber=eventGroups.size();
    auto set=SettingsManager::instance()->getSettings();
    set->beginGroup(SomeIpGroup);
    bool useMap=set->value("EnableOptionMap",true).toBool();
    set->endGroup();
    if(useMap)
    {
        std::shared_ptr<Endpoint> endpoint;
        if(provideInstance)
            endpoint=provideInstance->unicastEndpoint;
        if(requiredInstance)
            endpoint=requiredInstance->unicastEndpoint;
        auto string=QString::fromStdString(endpoint->address);
        auto lastp=string.lastIndexOf(".");
        string.remove(lastp+1,string.size());
        string.append("1");
        EndPoint first;
        QByteArray arr=string.toLatin1();
        first.IpString=arr.data();
        first.family=IpV4;
        QString ptcol;
        if(provideInstance)
            ptcol=provideInstance->protocol.data();
        if(requiredInstance)
            ptcol=requiredInstance->protocol.data();
        if(ptcol=="TCP")
        {
            if(provideInstance)
                ret=addOfferService(Winid,&offer,UseTcpOnly,provideInstance->sd->endpoint->address.data(),atoi(provideInstance->sd->serviceDiscoveryPort.c_str()),&first);
            if(requiredInstance)
                ret=addOfferService(Winid,&offer,UseTcpOnly,requiredInstance->sd->endpoint->address.data(),atoi(requiredInstance->sd->serviceDiscoveryPort.c_str()),&first);
        }
        else if(ptcol=="UDP")
        {
            if(provideInstance)
                ret=addOfferService(Winid,&offer,UseUdpOnly,provideInstance->sd->endpoint->address.data(),atoi(provideInstance->sd->serviceDiscoveryPort.c_str()),&first);
            if(requiredInstance)
                ret=addOfferService(Winid,&offer,UseUdpOnly,requiredInstance->sd->endpoint->address.data(),atoi(requiredInstance->sd->serviceDiscoveryPort.c_str()),&first);
        }
        else
        {
            if(provideInstance)
                ret=addOfferService(Winid,&offer,UseUdpOrTcp,provideInstance->sd->endpoint->address.data(),atoi(provideInstance->sd->serviceDiscoveryPort.c_str()),&first);
            if(requiredInstance)
                ret=addOfferService(Winid,&offer,UseUdpOrTcp,requiredInstance->sd->endpoint->address.data(),atoi(requiredInstance->sd->serviceDiscoveryPort.c_str()),&first);
        }
    }
    else
    {
        QString ptcol;
        if(provideInstance)
            ptcol=provideInstance->protocol.data();
        if(requiredInstance)
            ptcol=requiredInstance->protocol.data();
        if(ptcol=="TCP")
        {
            if(provideInstance)
                ret=addOfferService(Winid,&offer,UseTcpOnly,provideInstance->sd->endpoint->address.data(),atoi(provideInstance->sd->serviceDiscoveryPort.c_str()),nullptr);
            if(requiredInstance)
                ret=addOfferService(Winid,&offer,UseTcpOnly,requiredInstance->sd->endpoint->address.data(),atoi(requiredInstance->sd->serviceDiscoveryPort.c_str()),nullptr);
        }
        else if(ptcol=="UDP")
        {
            if(provideInstance)
                ret=addOfferService(Winid,&offer,UseUdpOnly,provideInstance->sd->endpoint->address.data(),atoi(provideInstance->sd->serviceDiscoveryPort.c_str()),nullptr);
            if(requiredInstance)
                ret=addOfferService(Winid,&offer,UseUdpOnly,requiredInstance->sd->endpoint->address.data(),atoi(requiredInstance->sd->serviceDiscoveryPort.c_str()),nullptr);
        }
        else
        {
            if(provideInstance)
                ret=addOfferService(Winid,&offer,UseUdpOrTcp,provideInstance->sd->endpoint->address.data(),atoi(provideInstance->sd->serviceDiscoveryPort.c_str()),nullptr);
            if(requiredInstance)
                ret=addOfferService(Winid,&offer,UseUdpOrTcp,requiredInstance->sd->endpoint->address.data(),atoi(requiredInstance->sd->serviceDiscoveryPort.c_str()),nullptr);
        }
    }
    for(auto methodId:methodVec)
    {
        setServiceMethodCallRun(interface->serviceInterfaceId,methodId);
    }
    if(!ret)
    {
        if(!m_serverList.contains(interface->serviceInterfaceId))
        {
            m_serverList.append(interface->serviceInterfaceId);
            m_clientList.removeAll(interface->serviceInterfaceId);
        }
        return true;
    }
    return false;
}

bool SomeIpManager::configInstanceToClient(WindowId Winid, const QString fileName, const QString instanceName, EventGroupMode mode, EventGroupId id)
{
    auto interface=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName,instanceName);
    if(!interface)
        return false;
    auto fields=interface->field;
    int fieldSize=fields->size();
    vector<ServiceField> serviceFields;
    serviceFields.resize(fieldSize);
    int inx = 0;
    QList<Pdt> rawDataList;
    for(auto &fd:*fields)
    {
        auto status=fd->hasGetSetNotifier;
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasGetting(status))
            serviceFields[inx].fieldFunction.getter=fd->getting->methodId;
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasSetting(status))
            serviceFields[inx].fieldFunction.setter=fd->setting->methodId;
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(status))
            serviceFields[inx].fieldFunction.notify=fd->notifier->eventId;
        serviceFields[inx].fieldName=fd->shortName.c_str();
        Pdt tmpRawData(new RawDataType);
        auto ret=makeRawData(*tmpRawData, fd->Cpp);
        if(!ret)
            continue;
        serviceFields[inx].fieldValue.value=tmpRawData->data();
        serviceFields[inx].fieldValue.len=tmpRawData->size();
        inx++;
        rawDataList.append(std::move(tmpRawData));
    }
    int ret=0;
    auto requiredInfo=AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName,instanceName);
    auto providedInfo=AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName,instanceName);
    if(!requiredInfo&&!providedInfo)
        return false;
    struct RequiredServiceInfo rqsInfo;
    rqsInfo.serviceId=interface->serviceInterfaceId;
    if(requiredInfo)
        rqsInfo.instanceId=requiredInfo->requiredServiceInstanceId;
    if(providedInfo)
        rqsInfo.instanceId=providedInfo->serviceInstanceId;
    rqsInfo.majorVersion=interface->interfaceMajorversion;
    rqsInfo.minorVersion=interface->interfaceMinorVersion;
    if(requiredInfo)
        rqsInfo.ttl=requiredInfo->sd->endpoint->ttl;
    if(providedInfo)
        rqsInfo.ttl=providedInfo->sd->endpoint->ttl;
    if(rqsInfo.ttl==0)
        rqsInfo.ttl=32;
    rqsInfo.field=serviceFields.data();
    rqsInfo.fieldNumber=serviceFields.size();
    auto eventGrps=interface->eventGroup;
    vector<uint16_t> eventGrpVec;
    if(mode==AllGroup)
    {
        for(auto &eventGrp:*eventGrps)
        {
            eventGrpVec.push_back(eventGrp->eventGroupId);
        }
    }
    else
    {
        for(auto &eventGrp:*eventGrps)
        {
            if(eventGrp->eventGroupId==id)
                eventGrpVec.push_back(eventGrp->eventGroupId);
        }
    }
    rqsInfo.groupToSubscript.ttl=rqsInfo.ttl;
    if(requiredInfo)
        rqsInfo.groupToSubscript.isReliable=requiredInfo->protocol == "UDP" ? false : true;
    if(providedInfo)
        rqsInfo.groupToSubscript.isReliable=providedInfo->protocol == "UDP" ? false : true;
    rqsInfo.groupToSubscript.initialData=false;
    rqsInfo.groupToSubscript.eventGroupId=eventGrpVec.data();
    rqsInfo.groupToSubscript.eventGroupNum=eventGrpVec.size();
    rqsInfo.groupToSubscript.subscritptWhenFound = true;

    auto set=SettingsManager::instance()->getSettings();
    set->beginGroup(SomeIpGroup);
    bool useMap=set->value("EnableOptionMap",true).toBool();
    set->endGroup();
    if(useMap)
    {
        std::shared_ptr<Endpoint> endpoint;
        if(requiredInfo)
            endpoint=requiredInfo->unicastEndpoint;
        if(providedInfo)
            endpoint=providedInfo->unicastEndpoint;
        auto string=QString::fromStdString(endpoint->address);
        auto index=string.lastIndexOf(".");
        string.remove(index+1,string.size());
        string.append("1");
        EndPoint first;
        QByteArray arr=string.toLatin1();
        first.IpString=arr.data();
        first.family=IpV4;
        if(requiredInfo)
            ret=addRequiredService(Winid,&rqsInfo, requiredInfo->sd->endpoint->address.data(), atoi(requiredInfo->sd->serviceDiscoveryPort.c_str()),&first);
        if(providedInfo)
            ret=addRequiredService(Winid,&rqsInfo, providedInfo->sd->endpoint->address.data(), atoi(providedInfo->sd->serviceDiscoveryPort.c_str()),&first);
    }
    else
    {
        if(requiredInfo)
            ret=addRequiredService(Winid,&rqsInfo, requiredInfo->sd->endpoint->address.data(),atoi(requiredInfo->sd->serviceDiscoveryPort.c_str()), nullptr);
        if(providedInfo)
            ret=addRequiredService(Winid,&rqsInfo, providedInfo->sd->endpoint->address.data(),atoi(providedInfo->sd->serviceDiscoveryPort.c_str()), nullptr);
    }
    if(!ret)
    {
        if(!m_clientList.contains(interface->serviceInterfaceId))
        {
            m_clientList.append(interface->serviceInterfaceId);
            m_serverList.removeAll(interface->serviceInterfaceId);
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

int SomeIpManager::getElementValueByRaw(const QString &fileName, const QString &pathName, const QByteArray &bytes, ElementValue *elevalue)
{
    auto arxml = AppSingleton<ArxmlServiceInfo>::instance().getArxmlFileByFName(fileName);
    FieldValue value;
    value.len = bytes.size();
    value.value = const_cast<char *>(bytes.data());
    if(arxml == nullptr) return -1;
    return getElementValueFromRaw(arxml, pathName.toLatin1().data(), &value, elevalue);
}

int SomeIpManager::setElementValueInRaw(const QString &fileName, const QString &pathName, RawDataType &rawData, ElementValue elementValue)
{
    auto arxml = AppSingleton<ArxmlServiceInfo>::instance().getArxmlFileByFName(fileName);
    if(arxml == nullptr) return -100;
    return setElementValueToRaw(arxml, pathName.toStdString().data(), rawData.data(), rawData.size(), elementValue);
}

int SomeIpManager::callServiceMethodByDll(ServiceId serviceId, MethodId methodId, const FieldValue *paramit, bool needResp)
{
    return callServiceMethod(serviceId, methodId, paramit, needResp);
}

int SomeIpManager::getInstanceUsingEventGroupIds(const QString &fileName, const QString &instanceName, QStringList& retList)
{
    vector<EventGroupId> eventGroupIds;
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
    if(interface == nullptr) return -1;
    ::getEventGroupsSubscripted(interface->serviceInterfaceId, eventGroupIds);
    for(auto &eventGroupId : eventGroupIds)
    {
        retList << QString::number(eventGroupId);
    }
    return 0;
}

int SomeIpManager::modifyVectorCppByRawData(const QString &fileName, const QString &pathName, const QByteArray &bytes)
{
    auto arxml = AppSingleton<ArxmlServiceInfo>::instance().getArxmlFileByFName(fileName);
    FieldValue value;
    value.len = bytes.size();
    value.value = const_cast<char *>(bytes.data());
    if(arxml == nullptr) return -1;
    return ::modifyVectorCppByRawData(arxml, pathName.toStdString().data(), &value);
}

void SomeIpManager::setServiceMethodCallRun(ServiceId serviceId, MethodId methodId)
{
    auto func = std::bind(&SomeIpManager::MethodRun, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4);
    ::setServiceMethodCallRunObj(serviceId, methodId, MethodCallRunObj(func));
}

int SomeIpManager::readLastMethodCallInfo(ServiceId serviceId, MethodId methodId, RawDataType &in, RawDataType &out, char &returnCode)
{
    FieldValue inValue,outValue;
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

void SomeIpManager::someIpInit()
{
    auto set=SettingsManager::instance()->getSettings();
    set->beginGroup(SomeIpGroup);
    libSomeIpInit(set->value("ClientId").toInt());
    set->endGroup();
}

bool SomeIpManager::WillStartSomeIP()
{
    auto set=SettingsManager::instance()->getSettings();
    set->beginGroup(SomeIpGroup);
    QString interfaceIp=set->value("InterfaceForSomeIp").toString();
    set->endGroup();
    if(interfaceIp.isEmpty()||interfaceIp=="0.0.0.0")
    {
        SomeIpInterfaceSettingDialog dialog(nullptr);
        dialog.exec();
        set=SettingsManager::instance()->getSettings();
    }
    set->beginGroup(SomeIpGroup);
    int result=libStartSomeIp(set->value("InterfaceForSomeIp").toString().toLatin1().data(),
                  set->value("UdpPortForTransdata").toInt(),
                  set->value("TcpServerPort").toInt());
    if(!result)
    {
        m_configStatus=true;
        auto func=std::bind(&SomeIpManager::recvSomeIpValueNotifier,this,std::placeholders::_1,
                              std::placeholders::_2,std::placeholders::_3,std::placeholders::_4);
        setServiceFieldValueCallBackObj(FiedValueCallBackObj(func));
        auto func1=std::bind(&SomeIpManager::recvSomeIpMethodNotifier,this,std::placeholders::_1,
                              std::placeholders::_2,std::placeholders::_3,std::placeholders::_4);
        setMethodCallRespCallbackObj(MethodCallRespCallbackObj(func1));
        // 注册Trace窗口使用到的回调函数
        auto func2=std::bind(&SomeIpManager::ethernetRawDataCallBack,this,std::placeholders::_1);
        setSomeIpRawDataCallbackObj(func2);
        auto func3=std::bind(&SomeIpManager::ethernetRawDataCallBackFromSDK,this,std::placeholders::_1);
        SDev_SetEthRawDataCallBackObj(func3);
        // 设置服务订阅状态发生改变时用于通知的回调函数
        auto stateChangeFunc=std::bind(&SomeIpManager::SubscripteStateCallback,this,std::placeholders::_1
                                       ,std::placeholders::_2,std::placeholders::_3,std::placeholders::_4);
        setSubscripteStateCallbackObj(stateChangeFunc);
    }
    set->endGroup();
    return !result?true:false;
}

void SomeIpManager::WillStopSomeIP()
{
    if(self)
        libStopSomeIp();
}

void SomeIpManager::recvSomeIpValueNotifier(ServiceId serviceId, MethodId method, const FieldValue* value, const char *fieldName)
{
    QByteArray bytes(value->value, value->len);
    emit sigRecvFieldValue(serviceId,method,QString(fieldName),bytes);
}

void SomeIpManager::recvSomeIpMethodNotifier(ServiceId serviceId, MethodId methodId, const FieldValue *result, char returnCode)
{
    QByteArray bytes(result->value, result->len);
    emit sigRecvMethodValue(serviceId, methodId, bytes, returnCode);
}

void SomeIpManager::MethodRun(ServiceId serviceId, MethodId methodId, const FieldValue* in, FieldValue *out)
{
    RawDataType rawData;
    if(in != nullptr)
    {
        rawData.resize(in->len);
        memcpy(rawData.data(), in->value, in->len);
    }
    static QString hexString;
    hexString = vectorToHexString(rawData);
    QVariant inVariant;
    if(!hexString.isEmpty()) inVariant = hexString;
    static QVariant retVariant;
    auto ret = AppSingleton<PythonHandlerControl>::instance().callPythonFunction(serviceId, methodId, hexString, retVariant);
    if(ret)
    {
        static RawDataType stRawData;
        stRawData = hexStringToVector(retVariant.toString());
        out->value = stRawData.data();
        out->len = stRawData.size();
        // 服务端计算出来远程调用结果，通过发送此信号，更改method call界面
        emit updataMethodOutValueItem(serviceId, methodId, rawData, stRawData);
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

int SomeIpManager::makeRawDataInVector(RawDataType &rawData, std::shared_ptr<Cpp> cpp)
{
    auto vectorEles = cpp->subElements;
    int ret = 0;
    RawDataType tmpData;
    for(auto &vectorEle : *vectorEles)
    {
        auto vectorEleCategory = vectorEle->categry;
        int len = makeRawDataByCategory(tmpData, vectorEle, vectorEleCategory);
        if(len == -1) return -1;
        ret += len;
    }
    insertLengthData(tmpData, ret);
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    return ret + 4;
}

int SomeIpManager::makeRawDataInArray(RawDataType &rawData, std::shared_ptr<Cpp> cpp)
{
    auto arrayEles = cpp->subElements;
    int ret = 0;
    RawDataType tmpData;
    for(auto &arrEle : *arrayEles)
    {
        auto arrCategory = arrEle->categry;
        int len = makeRawDataByCategory(tmpData, arrEle, arrCategory);
        if(len == -1) return -1;
        ret += len;
    }
    insertLengthData(tmpData, ret);
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    return ret + 4;
}

int SomeIpManager::makeRawDataInStructure(RawDataType &rawData, std::shared_ptr<Cpp> cpp)
{
    auto elements = cpp->subElements;
    int ret = 0;
    RawDataType tmpData;
    for(auto element : *elements)
    {
        auto subCategory = element->categry;
        int len = makeRawDataByCategory(tmpData, element, subCategory);
        if(len == -1) return -1;
        ret += len;
    }
    insertLengthData(tmpData, ret);
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    return ret + 4;
}

int SomeIpManager::makeRawDataInTypeReference(RawDataType &rawData, std::shared_ptr<Cpp> cpp)
{
    RawDataType tmpData;
    auto cppType = cpp->type;
    switch (cppType)
    {
    case type_bool:
    {
        bool tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(bool));
        memcpy(tmpData.data(), &tmpVal, sizeof(bool));
        swapEndian(tmpData);
        break;
    }
    case type_uint8_t:
    {
        uint8_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint8_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint8_t));
        swapEndian(tmpData);
        break;
    }
    case type_int8_t:
    {
        int8_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int8_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int8_t));
        swapEndian(tmpData);
        break;
    }
    case type_uint16_t:
    {
        uint16_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint16_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint16_t));
        swapEndian(tmpData);
        break;
    }
    case type_int16_t:
    {
        int16_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int16_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int16_t));
        swapEndian(tmpData);
        break;
    }
    case type_uint32_t:
    {
        uint32_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint32_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint32_t));
        swapEndian(tmpData);
        break;
    }
    case type_int32_t:
    {
        int32_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int32_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int32_t));
        swapEndian(tmpData);
        break;
    }
    case type_uint64_t:
    {
        uint64_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint64_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint64_t));
        swapEndian(tmpData);
        break;
    }
    case type_int64_t:
    {
        int64_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int64_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int64_t));
        swapEndian(tmpData);
        break;
    }
    case type_float:
    {
        float tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(float));
        memcpy(tmpData.data(), &tmpVal, sizeof(float));
        swapEndian(tmpData);
        break;
    }
    case type_double:
    {
        double tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(double));
        memcpy(tmpData.data(), &tmpVal, sizeof(double));
        swapEndian(tmpData);
        break;
    }
    default:
    {
        break;
    }
    }
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    return tmpData.size() == 0 ? -1 : tmpData.size();
}

int SomeIpManager::makeRawDataInString(RawDataType &rawData, std::shared_ptr<Cpp> cpp)
{
    return -1;
}

int SomeIpManager::makeRawDataByCategory(RawDataType &rawData, std::shared_ptr<Cpp> cpp, FieldCategory category)
{
    int len = 0;
    switch (category)
    {
    case TYPE_REFERENCE:
    {
        len = makeRawDataInTypeReference(rawData, cpp);
        break;
    }
    case VECTOR:
    {
        len = makeRawDataInVector(rawData, cpp);
        break;
    }
    case STRUCTURE:
    {
        len = makeRawDataInStructure(rawData, cpp);
        break;
    }
    case ARRAY:
    {
        len = makeRawDataInArray(rawData, cpp);
        break;
    }
    case STRING:
    {
        len = makeRawDataInString(rawData, cpp);
        break;
    }
    default:
    {
        len = -1;
        break;
    }
    }
    return len;
}

void SomeIpManager::insertLengthData(RawDataType &rawData, int len)
{
    RawDataType sizeData;
    sizeData.resize(4);
    memcpy(sizeData.data(), &len, sizeof(int));
    swapEndian(sizeData);
    rawData.insert(rawData.begin(), sizeData.begin(), sizeData.end());
}
