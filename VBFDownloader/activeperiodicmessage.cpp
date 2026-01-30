#include "activeperiodicmessage.h"

ActivePeriodicMessage::ActivePeriodicMessage()
{

}

void ActivePeriodicMessage::setEnable(bool enable)
{
    m_isEnable = enable;
}

bool ActivePeriodicMessage::isEnable()
{
    return m_isEnable;
}

void ActivePeriodicMessage::setMessageDelay(int delay)
{
    m_delay = delay;
}

int ActivePeriodicMessage::getMessageDelay()
{
    return m_delay;
}

void ActivePeriodicMessage::setMessagePeriod(int period)
{
    m_period = period;
}

int ActivePeriodicMessage::getMessagePeriod()
{
    return m_period;
}

void ActivePeriodicMessage::setFrameType(int type)
{
    m_type = type;
}

int ActivePeriodicMessage::getFrameType()
{
    return m_type;
}

void ActivePeriodicMessage::enableBrs(bool enableBrs)
{
    m_enableBrs = enableBrs;
}

bool ActivePeriodicMessage::isEnableBrs()
{
    return m_enableBrs;
}

void ActivePeriodicMessage::setMessageId(int messageId)
{
    m_msgId = messageId;
}

int ActivePeriodicMessage::getMessageId()
{
    return m_msgId;
}

void ActivePeriodicMessage::setDataLength(int length)
{
    m_dataLength = length;
}

int ActivePeriodicMessage::getDataLenght()
{
    return m_dataLength;
}

void ActivePeriodicMessage::setData(const QByteArray &byteArray)
{
    m_byteArray = byteArray;
}

QByteArray ActivePeriodicMessage::getData()
{
    return m_byteArray;
}
