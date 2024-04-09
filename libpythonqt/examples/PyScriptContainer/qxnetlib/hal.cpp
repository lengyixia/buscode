#include "hal.h"
#include "log.h"

namespace {
static const char g_frameEndStr[2]  = {(char)0xFF, (char)0x00};
static const char g_frameEscapeChar = 0xFF;

QByteArray packFrame(const QByteArray &data)
{
    QByteArray buffer;

    // escape 0xFF
    for (int i = 0; i < data.count(); i++) {
        buffer.append(data.at(i));
        if (data.at(i) == g_frameEscapeChar) {
            buffer.append(g_frameEscapeChar);
        }
    }

    // append the end
    buffer.append(QByteArray::fromRawData(g_frameEndStr, sizeof(g_frameEndStr)));

    return buffer;
}

}
XNL_BEGIN_NAMESPACE

HAL::HAL(QObject *parent)
    : QObject(parent)
    , m_devName()
{

}

HAL::~HAL()
{

}

quint64 HAL::txCount() const
{
    return m_txCount;
}

void HAL::setTxCount(int v)
{
    if (v < 0) {
        m_txCount++;
    } else {
        m_txCount = v;
    }
}

quint64 HAL::rxCount() const
{
    return m_rxCount;
}

void HAL::setRxCount(int v)
{
    if (v < 0) {
        m_rxCount++;
    } else {
        m_rxCount = v;
    }
}

quint64 HAL::rxErrCount() const
{
    return m_rxErrCount;
}

void HAL::setRxErrCount(int v)
{
    if (v < 0) {
        m_rxErrCount++;
    } else {
        m_rxErrCount = v;
    }
}

quint64 HAL::txErrCount() const
{
    return m_txErrCount;
}

void HAL::setTxErrCount(int v)
{
    if (v < 0) {
        m_txErrCount++;
    } else {
        m_txErrCount = v;
    }
}

moodycamel::ConcurrentQueue<QByteArray>& HAL::getRxQueue()
{
    return m_rxQueue;
}

moodycamel::ConcurrentQueue<QByteArray>& HAL::getTxQueue()
{
    return m_txQueue;
}

bool HAL::putFrameInRxQueue(const QByteArray &block)
{
    if (block.isEmpty()) {
        return false;
    }

#ifndef F_NO_DEBUG
    //QLOG_TRACE() << QObject::tr("rx[%1]: %2").arg(devName()).arg(block.toHex(' ').constData());
#endif
    if(getRxQueue().size_approx() >= m_rxQueueSize) {
#ifndef F_NO_DEBUG
        QLOG_DEBUG() << "rxQueue is full";
#endif
        return false;
    }

    bool ret = getRxQueue().enqueue(std::move(block));
    if (ret) {
        setRxCount();
    } else {
#ifndef F_NO_DEBUG
        QLOG_DEBUG() << "Can't get a rxQueue frame";
#endif
        setRxErrCount();
        return false;
    }
    return true;
}

void HAL::handleFullData(const QByteArray &raw)
{
    if (raw.isEmpty())
        return;

    emit pduCatched(raw, true);

}

//void HAL::sendFrame(const INetFrame &frame)
//{
//	QByteArray buffer, ba;

//    if (!isConnected()) return;


//}

void HAL::sendRawData(const QByteArray &raw)
{
    if (raw.isEmpty())
        return;

#ifndef F_NO_DEBUG
    //QLOG_TRACE() << "HAL sendRawData" << raw.toHex(' ').constData();
#endif
    halWrite(packFrame(raw));
}

XNL_END_NAMESPACE
