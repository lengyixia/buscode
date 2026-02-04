#include "activeperiodicmessage.h"

ActivePeriodicMessage::ActivePeriodicMessage()
{

}

void ActivePeriodicMessage::setEnable(bool enable)
{
    m_isEnable = enable;
}

bool ActivePeriodicMessage::isEnable() const
{
    return m_isEnable;
}

void ActivePeriodicMessage::setMessageDelay(int delay)
{
    m_delay = delay;
}

int ActivePeriodicMessage::getMessageDelay() const
{
    return m_delay;
}

void ActivePeriodicMessage::setMessagePeriod(int period)
{
    m_period = period;
}

int ActivePeriodicMessage::getMessagePeriod() const
{
    return m_period;
}

void ActivePeriodicMessage::setFrameType(int type)
{
    m_type = type;
}

int ActivePeriodicMessage::getFrameType() const
{
    return m_type;
}

void ActivePeriodicMessage::enableBrs(bool enableBrs)
{
    m_enableBrs = enableBrs;
}

bool ActivePeriodicMessage::isEnableBrs() const
{
    return m_enableBrs;
}

void ActivePeriodicMessage::setMessageId(int messageId)
{
    m_msgId = messageId;
}

int ActivePeriodicMessage::getMessageId() const
{
    return m_msgId;
}

void ActivePeriodicMessage::setDataLength(int length)
{
    m_dataLength = length;
}

int ActivePeriodicMessage::getDataLenght() const
{
    return m_dataLength;
}

void ActivePeriodicMessage::setData(const QByteArray &byteArray)
{
    m_byteArray = byteArray;
}

QByteArray ActivePeriodicMessage::getData() const
{
    return m_byteArray;
}
