#include "ethernetperiodicmessage.h"
#include "wizbus_basic.h"
#include "appsingleton.h"
#include "arxmlserviceinfo.h"
#include "someipmanager.h"

QMutex EthernetPeriodicMessage::m_allMsgMutex=QMutex();
QList<EthernetPeriodicMessage*> EthernetPeriodicMessage::m_allCycleMessage;

EthernetPeriodicMessage::EthernetPeriodicMessage(const QString &fileName, const QString &instanceName, quint16 serviceId, quint16 instanceId, quint16 portNumber, const QString &sdAddress, const QString &protocolVersion)
    : m_fileName(fileName)
    , m_instanceNm(instanceName)
    , m_serviceId(serviceId)
    , m_instanceId(instanceId)
    , m_portNumber(portNumber)
    , m_sdAddress(sdAddress)
    , m_protocolVersion(protocolVersion)
{
    QMutexLocker locker(&m_allMsgMutex);
    m_allCycleMessage.push_back(this);
}

EthernetPeriodicMessage::EthernetPeriodicMessage()
{

}

EthernetPeriodicMessage::~EthernetPeriodicMessage()
{
    m_allMsgMutex.lock();
    m_allCycleMessage.removeOne(this);
    m_allMsgMutex.unlock();
}

EthernertWorkMode EthernetPeriodicMessage::getInstanceWorkMode()
{
    auto someIpManager = SomeIpManager::Instance();
    auto role = someIpManager->getInstanceRole(m_fileName, m_instanceNm);
    return role == InstanceRole::Client ? EthernertWorkMode::CLIENT : EthernertWorkMode::SERVER;
}

bool EthernetPeriodicMessage::configInstanceByArxml(const QString &fileName, const QString &instanceName)
{
    auto instanceType = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, instanceName);
    std::shared_ptr<ProvidedServiceInstaceInfo> providedService = nullptr;
    std::shared_ptr<RequiredServiceInstaceInfo> requiredService = nullptr;
    if(instanceType == PROVIDED_INSTANCE)
    {
        providedService = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, instanceName);
    }
    else if(instanceType == REQUIRED_INSTANCE)
    {
        requiredService = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName, instanceName);
    }
    else
        return false;
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
    if(interface == nullptr)
        return false;
    setInstanceName(instanceName);
    setServiceId(interface->serviceInterfaceId);
    if(providedService == nullptr && requiredService == nullptr)
        return false;
    setInstanceId(providedService != nullptr ? providedService->serviceInstanceId : requiredService->requiredServiceInstanceId);
    setPortNumber(providedService != nullptr ? providedService->port : requiredService->port);
    setSdAddress(providedService != nullptr ? providedService->sd->endpoint->address.data() : requiredService->sd->endpoint->address.data());
    setProtocolVersion(QString::number(interface->interfaceMajorversion));
    setFileName(fileName);
    auto someIpManager = SomeIpManager::Instance();
    /// @date: 2025.04.30 change by wtf
    /// @brief: realInstanceType用于指示当前运行环境下，instance实际的角色，如果返回值为unknow，
    /// 就代表没有添加过按照数据库的role对instance进行添加
    auto realInstanceType = someIpManager->getInstanceRole(fileName, instanceName);
    bool ret=false;
    if(realInstanceType == UnKnown)
    {
        if(instanceType == PROVIDED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, providedService, Client, AllGroup, 0);
        }
        else if(instanceType == REQUIRED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, requiredService, Server, AllGroup, 0);
        }
    }
    else if(realInstanceType == Server)
    {
        if(instanceType == PROVIDED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, providedService, Server, AllGroup, 0);
        }
        else if(instanceType == REQUIRED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, requiredService, Server, AllGroup, 0);
        }
    }
    else if(realInstanceType == Client)
    {
        if(instanceType == PROVIDED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, providedService, Client, AllGroup, 0);
        }
        else if(instanceType == REQUIRED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, requiredService, Client, AllGroup, 0);
        }
    }
    return ret;
}

void EthernetPeriodicMessage::removeInstanceByArxml(const QString &fileName, const QString &instanceName)
{
    /// @date: 2025.04.30 change by wtf
    /// @brief: 首先获取配置的intance实际运行的角色，去决定调用rmRequired还是rmOffer
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
    auto instanceRole = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, instanceName);
    if(instanceRole == UNKNOW_INSTANCE) return;
    if(interface == nullptr) return;
    auto someIpManager = SomeIpManager::Instance();
    auto realInstanceRole = someIpManager->getInstanceRole(fileName, instanceName);
    if(realInstanceRole == UnKnown)
    {
        if(instanceRole == REQUIRED_INSTANCE)
        {
            someIpManager->rmOfferService(WindowId(), interface->serviceInterfaceId);
        }
        else
        {
            someIpManager->rmRequiredService(WindowId(), interface->serviceInterfaceId);
        }
    }
    else if(realInstanceRole == Server)
    {
        someIpManager->rmOfferService(WindowId(), interface->serviceInterfaceId);
    }
    else if(realInstanceRole == Client)
    {
        someIpManager->rmRequiredService(WindowId(), interface->serviceInterfaceId);
    }
}
