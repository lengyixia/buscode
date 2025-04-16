#include "someipmanager.h"
#include "SettingsManager.h"
#include "dysomeip.h"

SomeIpManager* SomeIpManager::self=nullptr;
QMutex SomeIpManager::mutex;
SomeIpManager::SomeIpManager(QObject *parent)
    : QObject{parent}
{
    qRegisterMetaType<ElementValue*>("ElementValue*");
    qRegisterMetaType<ServiceId>("ServiceId");
    qRegisterMetaType<MethodId>("MethodId");
    auto set=SettingsManager::instance()->getSettings();
    libSomeIpInit(set->value("ClientId",10).toInt(),
                  set->value("InterfaceForSomeIp","192.168.99.100").toString().toLatin1().data(),
                  set->value("UdpPortForTransdata",31400).toInt(),
                  set->value("TcpServerPort",32400).toInt());
    auto func=std::bind(&SomeIpManager::recvSomeIpValueNotifier,this,std::placeholders::_1,
                          std::placeholders::_2,std::placeholders::_3,std::placeholders::_4);
    setServiceFieldValueCallBackObj(func);
}


int SomeIpManager::addOfferService(WindowId winid, const OfferServiceInfo *serviceInfo, DataTransmitProtocol protocolType, const char *SdIpAddr, const EndPoint *GateWayMappedipAddr)
{
    auto& vec=OfferedServiceInfo[serviceInfo->serviceId];
    if(vec.contains(winid))
        return 0;
    vec.append(winid);
    return ::addOfferService(serviceInfo,protocolType,SdIpAddr,GateWayMappedipAddr);
}

int SomeIpManager::rmOfferService(WindowId winid, ServiceId id)
{
    auto& vec=OfferedServiceInfo[id];
    vec.removeOne(winid);
    if(vec.empty())
        return ::stopOfferService(id);
    return 0;
}

int SomeIpManager::addRequiredService(WindowId winid, const struct RequiredServiceInfo *info, const char *SdIpAddr, const EndPoint *ipAddr)
{
    auto& vec=RequiredServiceInfo[info->serviceId];
    if(vec.contains(winid))
        return 0;
    vec.append(winid);
    return ::addRequiredService(info,SdIpAddr,ipAddr);
}

int SomeIpManager::rmRequiredService(WindowId Winid, ServiceId id)
{
    auto& vec=RequiredServiceInfo[id];
    vec.removeOne(Winid);
    if(vec.empty())
        return ::removeRequiredService(id);
    return 0;
}

int SomeIpManager::readFieldValue(ServiceId serviceId, const char *fieldName, ElementValue *value)
{
    return readServiceFieldValue(serviceId,fieldName,value);
}

int SomeIpManager::setFielValue(ServiceId serviceId, const char *fieldName, const ElementValue *value)
{
    return setServiceFieldValue(serviceId,fieldName,value);
}


void SomeIpManager::WillStopSomeIP()
{
    if(self)
        libSomeIpExit();
}

void SomeIpManager::recvSomeIpValueNotifier(ServiceId serviceId, MethodId method, const char *fieldName, const ElementValue *value)
{
    emit sigRecvFieldValue(serviceId,method,QString(fieldName),value);
}
