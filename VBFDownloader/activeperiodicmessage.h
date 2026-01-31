#ifndef ACTIVEPERIODICMESSAGE_H
#define ACTIVEPERIODICMESSAGE_H

#include <QByteArray>
#include <QString>

class ActivePeriodicMessage
{
public:
    ActivePeriodicMessage();
    void setEnable(bool enable);
    bool isEnable() const;
    void setMessageDelay(int delay);
    int getMessageDelay() const;
    void setMessagePeriod(int period);
    int getMessagePeriod() const;
    // 0 std 1 fd
    void setFrameType(int type);
    int getFrameType() const;
    void enableBrs(bool enableBrs);
    bool isEnableBrs() const;
    void setMessageId(int messageId);
    int getMessageId() const;

    void setDataLength(int length);
    int getDataLenght() const;

    void setData(const QByteArray &byteArray);
    QByteArray getData() const;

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
