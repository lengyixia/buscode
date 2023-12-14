#include "xsimulator.h"
#include "iproject.h"

#include <QTime>
static int randInt(int low, int high)
{
    // Random number between low and high
    return qrand() % ((high + 1) - low) + low;
}

static const int s_dataLenArray[] = {
    16, 64, 8, 48
};

XSimulator::XSimulator(IProject *pro, QObject *parent)
    : QObject(parent)
    , m_pro(pro)
{
    connect(this, &XSimulator::rawDataReceived, pro, &Project::handleFrame);
}

static QByteArray buildFrRxFrame(quint16 flags, quint16 slotId,
                                 quint8 offset, quint8 repetition, quint8 channel, quint8 txMode,
                                 const QByteArray &data)
{
    QByteArray ba;
    char protocol = static_cast<char>(PROTOCOL_ID_FLEXRAY);
    protocol |= TIMESTAMP_MASK;
    char c = protocol;

    ba.append(c);
    c = static_cast<char>(flags & 0xFF);
    c |= (slotId >> 8)&0x07;
    ba.append(c);
    ba.append(static_cast<char>(slotId & 0xFF));
    c = static_cast<char>(channel);
    if (txMode == static_cast<quint8>(XBusFrame::FRTxMode::eCyclic)) {
        SET_BIT(c, XBusFrame::FR_BIT_TXMODE);
    }
    ba.append(c);

    static quint8 cycle = offset;
    ba.append(static_cast<char>(cycle));
    cycle = (cycle + repetition)%64;

    ba.append(static_cast<char>(repetition));
    ba.append(data);
    ba.append(0x10);

    quint64 ms = QDateTime::currentMSecsSinceEpoch();
    ba.append((ms&0xFF00)>>8);
    ba.append(ms&0xFF);

    return ba;
}

void XSimulator::run()
{
    m_pTimer = new QTimer(this);
    m_pTimer->setTimerType(Qt::PreciseTimer);
    m_pTimer->setInterval(100);

    connect(m_pTimer, &QTimer::timeout, [&](){
        QByteArray data(32, 0);
        QByteArray raw = buildFrRxFrame(0x0000, 0x24, 0, 1, 0x02, 0x01, data);
        emit rawDataReceived(raw);
    });
}

void XSimulator::startTxFrFrames()
{
    m_pTimer->start();
}
