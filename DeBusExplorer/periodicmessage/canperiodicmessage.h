#ifndef CANPERIODICMESSAGE_H
#define CANPERIODICMESSAGE_H

#include <QString>
#include <QMutex>

enum class CanMsgColumn
{
    Name,Id,Channel,Format,Brs,DataLen,Enable,Period,Delay,Times,
    Bit0,Bit1,Bit2,Bit3,Bit4,Bit5,Bit6,Bit7,
    Add,
    Comment,
};

enum class CanSigColumn
{
    Name,RawValue,PhyValue,PhyDescription,Unit,Comment,
};

class CanPeriodicMessage
{
public:
    static QMutex m_allMsgMutex;
    static QList<CanPeriodicMessage*> m_allCycleMessage;
    static bool m_hasE2eCalcScript;//标记是否注册了计算e2e的脚本
    static QByteArray calcE2eByScript(const QString &msgName,const quint32 &id,const quint32 &rollingCount,const QByteArray &data) noexcept;

    CanPeriodicMessage(quint32 id = 0,const QString &chnName = "CAN-1",bool fd = false,bool brs = false,const QByteArray &message = QByteArray(8,0),
                       bool enable = false,int period = 15,int delay = 0,int times = 0,const QString &comment = "");
    CanPeriodicMessage(const CanPeriodicMessage &msg);
    ~CanPeriodicMessage();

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
    void setFd(bool fd) { m_fd = fd; }
    void setBrs(bool brs) { m_brs = brs; }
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
    bool isFd() const { return m_fd; }
    bool isBrs() const { return m_brs; }
    bool isActive() const { return m_active; }

    bool addElapsed(int elapsed);
    void sendMessage();

    void setDataFromDb(const QString &chnName,quint32 id);
    QString setDataFromDbByScript(const QString &chnName,const QString &messageName);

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

    bool m_fd;
    bool m_brs;
    QString m_msgName;//数据库中的帧名称

    bool m_completeDelay;   //是否延迟过了
    int m_delayProgress;    //已经延迟的时间
    bool m_active;          //所在节点是否激活
    int m_canIdx;           //序号-1，如CAN-1为0
    bool m_isArxml=false;     //区分信号来源(Arxml/DBC)
    quint32 m_rollingCounter{0};
};

#endif // CANPERIODICMESSAGE_H
