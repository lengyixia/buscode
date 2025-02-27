#ifndef ETHERNETPERIODICMESSAGE_H
#define ETHERNETPERIODICMESSAGE_H

#include <QString>
#include <QMutex>
#include <QList>

// triggerMode: method/event
// 使用的是method时, 才存在Period,
enum class EthernetServiceColumn
{
    Name, Id, Channel, WorkMode, Vlan, DestinationIp, DestinationPort, Enable, Period, Times, Subscribe,
    Comment
};

enum class EthernetPropertiesColumn
{
    Name, RawValue, PhyValue, PhyDescription, Setter, Getter, Event, Unit, Comment
};

enum class EthernertWorkMode
{
    CLIENT,SERVER
};

enum class ServiceTriggerMode
{
    METHOD, EVENT
};

class EthernetPeriodicMessage
{
public:
    static QMutex m_allMsgMutex;
    static QList<EthernetPeriodicMessage*> m_allCycleMessage;

    EthernetPeriodicMessage(quint32 id = 0,const QString &chnName = "Ethernet-1",const QByteArray &message = QByteArray(8,0),
                            const EthernertWorkMode &workMode = EthernertWorkMode::CLIENT, const QString &vlan = "vlan1", const QString &destinationIp = "127.0.0.1",
                            short destinationPort = 8888, bool enable = false,int period = 15,int delay = 0,int times = 0, bool isSubscribe = false, const QString &comment = "");
    EthernetPeriodicMessage(const EthernetPeriodicMessage &msg);
    ~EthernetPeriodicMessage();
    void setId(quint32 id) { m_id = id; }
    void setChnName(const QString &chnName);
    void setWorkMode(const EthernertWorkMode &mode);
    void setVlan(const QString &vlan);
    void setDestinationIp(const QString &ip);
    void setDestinationPort(short port);
    void setEnable(bool enable);
    void setPeriod(int period);
    void setDelay(int delay) { m_delay = delay; }
    void setTimes(int times) { m_times = times; }
    void setComment(const QString &comment) { m_comment = comment; }
    void setActive(bool active) { m_active = active; }
    void setSubscribe(bool isSubscribe) { m_IsSubscribe = isSubscribe; }

    quint32 getId() const { return m_id; }
    QString getChnName() const { return m_chnName; }
    QString getVlan() const { return m_Vlan; }
    QString getDestinationIp() const { return m_DestationIp; }
    short getDestinationPort() const { return m_DestationPort; }
    bool isEnable() const { return m_enable; }
    int getPeriod() const { return m_period; }
    int getDelay() const { return m_delay; }
    int getTimes() const { return m_times; }
    QByteArray getMessage() const { return m_message; }
    QByteArray &getMessageRef() { return m_message; }
    QString getComment() const { return m_comment; }
    bool isActive() const { return m_active; }
    EthernertWorkMode getWorkMode() const { return m_WorkMode; }
    bool isSubscribe() const { return m_IsSubscribe; }

    bool addElapsed(int elapsed);
    void sendMessage();

    void setDataFromDb(const QString &chnName,quint32 id);


private:
    quint32 m_id;
    QString m_chnName;
    EthernertWorkMode m_WorkMode;
    QString m_Vlan;
    QString m_DestationIp;
    short m_DestationPort;
    bool m_enable;
    int m_period;
    int m_delay;
    int m_times;
    bool m_IsSubscribe;
    int m_finishTimes;  //完成次数
    QByteArray m_message;
    QString m_comment;
    int m_elapsed;
    bool m_completeDelay;   //是否延迟过了
    int m_delayProgress;    //已经延迟的时间
    bool m_active;          //所在节点是否激活
    int m_ethIdx;           //序号-1，如Ethernet-1为0

};

#endif // ETHERNETPERIODICMESSAGE_H
