#include "ethernetperiodicmessage.h"
#include "Debus_Common.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"
#include "someipmanager.h"
#include <QMessageBox>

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
    if (SomeIpManager::Instance()->isInstanceExisting(fileName, instanceName))
    {
        auto roleinNetWork{SomeIpManager::Instance()->getInstanceRole(fileName, instanceName)};
        int ret{0};
        if (roleinNetWork == Server)
        {
            ret = SomeIpManager::Instance()->addOfferService(WindowId(), fileName, instanceName);
        }
        else
        {
            EventGroupInfoForSuscript script;
            ret = SomeIpManager::Instance()->addRequiredService(WindowId(), fileName, instanceName, script);
        }
        return ret? false: true;
    }
    else
    {
        if (SomeIpManager::Instance()->configInstanceArxmlDefault(WindowId(), fileName, instanceName))
            return true;
        else
            return false;
    }
    return false;
}
