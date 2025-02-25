#ifndef ETHERNETPERIODICMESSAGE_H
#define ETHERNETPERIODICMESSAGE_H

#include <QString>
#include <QMutex>
#include <QList>

// triggerMode: method/event
// 使用的是method时, 才存在Period,
enum class EthernetServiceColumn
{
    Name, Id, Channel, WorkMode, Vlan, DestinationIp, DestinationPort, TriggerMode, Methods, Events, Enable, Period, Delay, Times,
    Comment,
};

enum class EthernetPropertiesColumn
{
    Name, RawValue, PhyValue, PhyDescription, Setter, Getter, Notifier, Unit, Comment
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

    EthernetPeriodicMessage(quint32 id = 0,const QString &chnName = "ETHERNET-1",const QByteArray &message = QByteArray(8,0),
                            bool enable = false,int period = 15,int delay = 0,int times = 0,const QString &comment = "");
    void setId(quint32 id) { m_id = id; }
    void setChnName(const QString &chnName);
    void setEnable(bool enable);
    void setPeriod(int period);
    void setDelay(int delay) { m_delay = delay; }
    void setTimes(int times) { m_times = times; }
    void setMessage(const QByteArray &message) { m_message = message; }
    void setMessageLen(int len);
    void setBitData(int column,quint8 data);
    void setComment(const QString &comment) { m_comment = comment; }
    void setActive(bool active) { m_active = active; }

    quint32 getId() const { return m_id; }
    QString getChnName() const { return m_chnName; }
    bool isEnable() const { return m_enable; }
    int getPeriod() const { return m_period; }
    int getDelay() const { return m_delay; }
    int getTimes() const { return m_times; }
    QByteArray getMessage() const { return m_message; }
    int getMessageLen() const { return m_message.size(); }
    quint8 getBitData(int column) const { return m_message[column]; }
    QByteArray &getMessageRef() { return m_message; }
    QString getComment() const { return m_comment; }
    bool isActive() const { return m_active; }
    void setWorkMode(const EthernertWorkMode& workMode);
    EthernertWorkMode getWorkMode() const { return m_WorkMode; }

    bool addElapsed(int elapsed);
    void sendMessage();

    void setDataFromDb(const QString &chnName,quint32 id);


private:
    quint32 m_id;
    QString m_chnName;
    bool m_enable;
    int m_period;
    int m_delay;
    int m_times;
    int m_finishTimes;  //完成次数
    QByteArray m_message;
    QString m_comment;
    int m_elapsed;
    bool m_completeDelay;   //是否延迟过了
    int m_delayProgress;    //已经延迟的时间
    bool m_active;          //所在节点是否激活
    int m_ethIdx;           //序号-1，如CAN-1为0
    QString m_Vlan;
    QString m_DestationIp;
    QString m_DestationPort;
    ServiceTriggerMode m_TriggerMode;
    EthernertWorkMode m_WorkMode;
};

#endif // ETHERNETPERIODICMESSAGE_H
