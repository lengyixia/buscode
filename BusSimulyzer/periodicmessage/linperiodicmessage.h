#ifndef LINPERIODICMESSAGE_H
#define LINPERIODICMESSAGE_H

#include <QString>
#include <functional>

enum class LinMsgColumn
{
    Name,Id,Channel,DataLen,Enable,Delay,Times,
    Bit0,Bit1,Bit2,Bit3,Bit4,Bit5,Bit6,Bit7,Add,
    UseUserChecksum,Checksum,Comment,
};

enum class LinSigColumn
{
    Name,RawValue,PhyValue,SymbolicValue,Unit,Comment,
};

class LinPeriodicMessage
{
public:
    LinPeriodicMessage();
    LinPeriodicMessage(bool isMaster,quint8 id = 0,const QString &chnName = "LIN-1",bool enable = false,int delay = 15,int times = 0,const QByteArray &message = QByteArray(8,0),const QString &comment = "");
    LinPeriodicMessage(const LinPeriodicMessage &lpm);
    ~LinPeriodicMessage();

    void setId(quint8 id);
    void setChnName(const QString &chnName);
    void setDelay(int delay) { m_delay = delay; }
    void setTimes(int times) { m_times = times; }
    void setMessage(const QByteArray &msg);
    void setMessageLen(int len);
    void setBitData(int column,quint8 data);
    void setComment(const QString &comment) { m_comment = comment; }
    void setActive(bool active);
    void setUseUserChecksum(const bool &useUserChecksum);
    void setChecksumData(const quint8 &checksumData);

    bool isMaster() const { return m_isMaster; }
    quint8 getId() const { return m_id; }
    QString getChnName() const { return m_chnName; }
    bool isEnable() const { return m_enable; }
    int getDelay() const { return m_delay; }
    int getTimes() const { return m_times; }
    QByteArray getMessage() const { return m_message; }
    QByteArray &getMessageRef() { return m_message; }
    int getMessageLen() const { return m_message.size(); }
    quint8 getBitData(int column) const { return m_message[column]; }
    QString getComment() const { return m_comment; }
    bool isActive() const { return m_active; }
    bool isUseUserChecksum();
    quint8 getChecksumData();

    void setDataFromDb(const QString &chnName,quint8 id);
    QString toString() const;
    void setFromString(const QString &dataStr);

    //master
    bool isNeedSend();
    bool addElapsed(int elapsed);
    void sendMasterMessage();
    void setEnable(bool enable);
    bool getEnable();
    QString setDataFromDbByScript(const QString &chnName,const QString &messageName);

private:
    //slave
    void configureSlaveMessage();
    void removeSlaveMessage();

    bool m_isMaster;
    quint8 m_id;
    QString m_chnName;
    bool m_enable;
    int m_delay;
    int m_times;
    QByteArray m_message;
    QString m_comment;
    int m_elapsed;
    bool m_active;
    int m_finishTimes;
    //checksum related
    bool m_useUserChecksum{false};
    quint8 m_checksumData{0};
};

#endif // LINPERIODICMESSAGE_H
