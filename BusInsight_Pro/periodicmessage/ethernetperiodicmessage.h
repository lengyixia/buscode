#ifndef ETHERNETPERIODICMESSAGE_H
#define ETHERNETPERIODICMESSAGE_H

#include <QString>
#include <QMutex>
#include <QList>

// triggerMode: method/event
// 使用的是method时, 才存在Period,
enum class EthernetServiceColumn
{
    InstanceName, ServiceId, InstanceId, PortNumber, ProtocolVersion, SdAddress, WorkMode
};

enum class EthernertWorkMode
{
    CLIENT,SERVER
};

class EthernetPeriodicMessage
{
public:
    static QMutex m_allMsgMutex;
    static QList<EthernetPeriodicMessage*> m_allCycleMessage;

    EthernetPeriodicMessage(const QString &fileName, const QString &instanceName, quint16 serviceId, quint16 instanceId, quint16 portNumber, const QString &sdAddress, const QString &protocolVersion);
    EthernetPeriodicMessage(const EthernetPeriodicMessage &msg);
    EthernetPeriodicMessage();
    ~EthernetPeriodicMessage();

    void setInstanceName(const QString &instanceName) { m_instanceNm = instanceName; }
    void setServiceId(quint16 serviceId) { m_serviceId = serviceId; }
    void setInstanceId(quint16 instanceId) { m_instanceId = instanceId; }
    void setPortNumber(quint16 portNumber) { m_portNumber = portNumber; }
    void setSdAddress(const QString &sdAddress) { m_sdAddress = sdAddress; }
    void setProtocolVersion(const QString &protocolVersion) { m_protocolVersion = protocolVersion; }
    void setFileName(const QString &fileName) { m_fileName = fileName; };

    QString getInstanceName() { return m_instanceNm; }
    quint16 getServiceId() { return m_serviceId; }
    quint16 getInstanceId() { return m_instanceId; }
    quint16 getPortNumber() { return m_portNumber; }
    QString getSdAddress() { return m_sdAddress; }
    QString getProtocolVersion() { return m_protocolVersion; }
    QString getFileName() { return m_fileName; }
    EthernertWorkMode getInstanceWorkMode();

    void configInstanceByArxml(const QString &fileName, const QString &instanceName);
    void removeInstanceByArxml(const QString &fileName, const QString &instanceName);


private:
    QString m_fileName;
    QString m_instanceNm;
    quint16 m_serviceId;
    quint16 m_instanceId;
    quint16 m_portNumber;
    QString m_sdAddress;
    QString m_protocolVersion;
};

#endif // ETHERNETPERIODICMESSAGE_H
