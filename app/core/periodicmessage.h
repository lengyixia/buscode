#ifndef PERIODICMESSAGE_H
#define PERIODICMESSAGE_H

#include <QObject>
#include <memory>
#include "wizbus_basic.h"
class QTimer;

//周期性消息
class PeriodicMessage : public QObject
{
    Q_OBJECT
public:
    static QList<PeriodicMessage*> m_allCycleMessage;
    static bool m_isConnSignal;

    PeriodicMessage(const QString &chnName,QObject *parent = nullptr);
    ~PeriodicMessage();

    void setChnName(const QString &chnName);
    QString getChnName();
    void setEnable(bool enable);
    bool getEnable();
    void setPeriod(int period);
    int getPeriod();
    //std::shared_ptr<TxDataMessage> getData();

    void setId(quint32 id);
    quint32 getId();
    void setDelay(int delay);
    int getDelay();
    void setTimes(int times);
    int getTimes();
    void setDataLen(int dataLen);
    int getDataLen();
    void setData(const QByteArray &data);
    void setData(int idx,quint8 val);
    quint8 getData(int idx);
    QByteArray getData();
    QByteArray &getDataRef();

signals:
    void sendOver();

protected slots:
    virtual void onTimeout() = 0;
    virtual void sendMessageOnce() = 0;

protected:
    //std::shared_ptr<TxDataMessage> m_data;
    QString m_chnName;
    bool m_enable = false;
    QTimer *m_timer = nullptr;

    quint32 m_id = 0;
    //int m_period = 0;
    int m_delay = 0;        //延迟
    int m_times = 0;        //发送次数
    int m_compTimes = 0;    //完成次数
    QByteArray m_data;
};

enum class CanMsgColumn
{
    Name,Id,Channel,Format,Brs,DataLen,Enable,Period,Delay,Times,
    Bit0,Bit1,Bit2,Bit3,Bit4,Bit5,Bit6,Bit7,
    Add,
    Comment,
};

enum class CanSigColumn
{
    Name,RawValue,PhyValue,Unit,Comment,
};

//can周期性消息
class CanPeriodicMessage : public PeriodicMessage
{
    Q_OBJECT
public:
    CanPeriodicMessage(const QString &chnName,QObject *parent = nullptr);
    ~CanPeriodicMessage();

    void operator=(const CanPeriodicMessage &cpm);
    void setDataFromDb(const QString &chnName,quint32 id);

    void setIsBrs(bool isBrs) {m_isBrs = isBrs;}
    bool getIsBrs() {return m_isBrs;}
    void setIsFd(bool isFd) {m_isFd = isFd;}
    bool getIsFd() {return m_isFd;}

protected:
    void sendMessageOnce() override;

protected slots:
    void onTimeout() override;

private:
    bool m_isBrs = false;
    bool m_isFd = false;
};

#endif // PERIODICMESSAGE_H
