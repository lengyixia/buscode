#ifndef ACTIVEPERIODICMESSAGE_H
#define ACTIVEPERIODICMESSAGE_H

#include <QByteArray>

class ActivePeriodicMessage
{
public:
    ActivePeriodicMessage();
    void setEnable(bool enable);
    bool isEnable();
    void setMessageDelay(int delay);
    int getMessageDelay();
    void setMessagePeriod(int period);
    int getMessagePeriod();
    // 0 std 1 fd
    void setFrameType(int type);
    int getFrameType();
    void enableBrs(bool enableBrs);
    bool isEnableBrs();
    void setMessageId(int messageId);
    int getMessageId();

    void setDataLength(int length);
    int getDataLenght();

    void setData(const QByteArray &byteArray);
    QByteArray getData();

private:
    bool m_isEnable = false;
    int m_delay = 0;
    int m_period = 0;
    int m_type = 0;
    bool m_enableBrs = false;
    int m_msgId = 0;
    int m_dataLength = 0;
    QByteArray m_byteArray;
};

#endif // ACTIVEPERIODICMESSAGE_H
