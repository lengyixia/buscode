#include "configsignal.h"

ConfigSignal::ConfigSignal(): m_byteOrder(1), m_valueType(0), m_factor(0), m_offset(0), m_sigLen(0), m_startBit(0), m_initValue(0), m_signalName("newSignal"), m_ioType(0), m_startPosition(0), m_stopPosition(0)
{

}

void ConfigSignal::setIsBigEndian(bool isBigEndian)
{
    m_byteOrder = isBigEndian;
}

bool ConfigSignal::getIsBigEndian()
{
    return m_byteOrder;
}

void ConfigSignal::setValueType(quint8 valueType)
{
    m_valueType = valueType;
}

quint8 ConfigSignal::getValueType()
{
    return m_valueType;
}

void ConfigSignal::setFactor(double factor)
{
    m_factor = factor;
}

double ConfigSignal::getFactor()
{
    return m_factor;
}

void ConfigSignal::setOffset(double offset)
{
    m_offset = offset;
}

double ConfigSignal::getOffset()
{
    return m_offset;
}

void ConfigSignal::setSignalLength(quint16 sigLen)
{
    m_sigLen = sigLen;
}

quint16 ConfigSignal::getSignalLength()
{
    return m_sigLen;
}

void ConfigSignal::setStartbit(quint16 startBit)
{
    m_startBit = startBit;
}

quint16 ConfigSignal::getStartbit()
{
    return m_startBit;
}

void ConfigSignal::setInitValue(quint32 initValue)
{
    m_initValue = initValue;
}

quint32 ConfigSignal::getInitValue()
{
    return m_initValue;
}

void ConfigSignal::setSignalName(const QString &signalName)
{
    m_signalName = signalName;
}

QString ConfigSignal::getSignalName()
{
    return m_signalName;
}

void ConfigSignal::setIOType(int ioType)
{
    m_ioType = ioType;
}

int ConfigSignal::getIOType()
{
    return m_ioType;
}

void ConfigSignal::setStartPosition(int startPostion)
{
    m_startPosition = startPostion;
}

int ConfigSignal::getStartPosition()
{
    return m_startPosition;
}

void ConfigSignal::setEndPosition(int endPosition)
{
    m_stopPosition = endPosition;
}

int ConfigSignal::getEndPosition()
{
    return m_stopPosition;
}
