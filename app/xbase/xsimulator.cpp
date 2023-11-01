#include "xsimulator.h"
#include "iproject.h"
#include "ecuresource.h"
//#include "fr_commander.h"
#include "xbusframe.h"
#include "xtrigger.h"

#include <QTime>
#include <QRandomGenerator>
#include "databasemanager.h"

/// @date: 2023.08.30 change by name
/// @brief:

#define TIMER_INTERVAEL 1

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

//    m_maxFrameCount = 4;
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

    ba.append(static_cast<char>(offset));

//    static quint8 cycle = offset;
//    ba.append(static_cast<char>(cycle));
//    cycle = (cycle + repetition)%64;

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
    m_pTimer->setInterval(TIMER_INTERVAEL);


    connect(m_pTimer, &QTimer::timeout, [&](){
//        {
//            QByteArray data(32, 0);
//            for (const auto &tag : qAsConst(m_tagPool)) {
//                QByteArray raw = buildFrRxFrame(0x0000,
//                                                tag.m_slotId,
//                                                tag.m_baseCycle,
//                                                tag.m_cycleRepetition,
//                                                0x02,
//                                                0x01,
//                                                data);
//                emit rawDataReceived(raw);
//            }
//        }


        {
            QByteArray data;
            data.resize(32);
            QRandomGenerator *gen = QRandomGenerator::system();
            gen->generate(data.begin(), data.end());

            for (int i = 0; i < m_framePool.count(); i++) {
                auto &ctx = m_framePool[i];

                ctx.timerCount_--;
                int timerCount = ctx.isFirstCycle ? (ctx.timerCount_ + ctx.timerDelay_) : ctx.timerCount_;
                if (timerCount == 0) {
                    QByteArray raw = buildFrRxFrame(0x0000,
                                                    ctx.slotId_,
                                                    ctx.baseCycle_,
                                                    ctx.cycleRepetition_,
                                                    0x02,
                                                    0x01,
                                                    data);
                    emit rawDataReceived(raw);

                    ctx.timerCount_ = ctx.timerMax_;
                    if (ctx.isFirstCycle) {
                        ctx.isFirstCycle = false;
                    }
                }
            }

        }

//        QString dataStr =
//                "10 05 00 00 02 00 00 00 00 00 00 00 00 00 00 00"
//                "00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00";
//        QByteArray data = QByteArray::fromHex(dataStr.toLatin1().replace(" ", "").simplified());
//        QByteArray raw = buildFrRxFrame(0x0000, 0x05, 0, 4, 0x02, 0x01, data);
//        emit rawDataReceived(raw);
    });
}

void XSimulator::startTxFrFrames()
{
    genPoolFromFibexDb();

    m_pTimer->start();
}

bool XSimulator::genPoolFromFibexDb()
{
//    const auto *pNetwork = DataBaseManager::Instance()->getFibexNetwork(BUS_FLEXRAY1);
//    if (pNetwork == nullptr) {
//        return false;
//    }

    int delay = 0;

#if 0
    const auto &comFrFrames = XNL_NAMESPACE::ComConfig.ComFrFrame;
    for (uint8 i = 0; comFrFrames[i].Com_Arc_EOL != true; i++) {
        const auto *frame = &comFrFrames[i];

        FrameTag tag(frame->ComSlotId, frame->ComBaseCycle, frame->ComCycleRepetition);
        FrameCtx ctx;

        ctx.slotId_ = frame->ComSlotId;
        ctx.baseCycle_ = frame->ComBaseCycle;
        ctx.cycleRepetition_ = frame->ComCycleRepetition;
        ctx.timerMax_ = (frame->ComCycleRepetition * 5 / TIMER_INTERVAEL);
        ctx.timerDelay_ = delay++;
        ctx.timerCount_ = ctx.timerMax_;
        ctx.isFirstCycle = true;

        m_framePool.append(ctx);

        if (m_framePool.count() >= m_maxFrameCount) {
            break;
        }
    }

#else

//    const auto *channel = pNetwork->m_channels.values().at(0);
//    for (const auto *frame : channel->m_frames) {
//        if (frame->m_isTimeTriggered) {
//            FrameTag tag(frame->m_slotId, frame->m_baseCycle, frame->m_cycleRepetition);
//            FrameCtx ctx;

//            ctx.slotId_ = frame->m_slotId;
//            ctx.baseCycle_ = frame->m_baseCycle;
//            ctx.cycleRepetition_ = frame->m_cycleRepetition;
//            ctx.timerMax_ = (frame->m_cycleTime / TIMER_INTERVAEL);
//            ctx.timerDelay_ = delay++;
//            ctx.timerCount_ = ctx.timerMax_;
//            ctx.isFirstCycle = true;

//            m_framePool.append(ctx);
//        }

//        if (m_framePool.count() >= m_maxFrameCount) {
//            break;
//        }
//    }

#endif

    //qDebug() << m_framePool;
    for (int i = 0; i < m_framePool.count(); i++) {
        auto &ctx = m_framePool[i];
        qDebug() << ctx.timerCount_;
    }

    return true;
}

void XSimulator::configureFrEntries()
{
    int delay = 0;

    const auto &comFrFrames = XNL_NAMESPACE::ComConfig.ComFrFrame;
    for (uint8 i = 0; comFrFrames[i].Com_Arc_EOL != true; i++) {
        const auto *frame = &comFrFrames[i];

        FrameTag tag(frame->ComSlotId, frame->ComBaseCycle, frame->ComCycleRepetition);
        FrameCtx ctx;

        ctx.slotId_ = frame->ComSlotId;
        ctx.baseCycle_ = frame->ComBaseCycle;
        ctx.cycleRepetition_ = frame->ComCycleRepetition;
        ctx.timerMax_ = (frame->ComCycleRepetition * 5 / TIMER_INTERVAEL);
        ctx.timerDelay_ = delay++;
        ctx.timerCount_ = ctx.timerMax_;
        ctx.isFirstCycle = true;

        m_framePool.append(ctx);

        if (m_framePool.count() >= m_maxFrameCount) {
            break;
        }
    }

    quint8 frTxMode = true
                ? static_cast<int>(XBusFrame::FRTxMode::eCyclic)
                : static_cast<int>(XBusFrame::FRTxMode::eEvent);
    quint16 frFlags = static_cast<quint16>(XBusFrame::FRFrameFlag::eNullFrame);
    quint8 frChannel = static_cast<quint8>(XBusFrame::FRChannel::eChannelA);

    for (const auto &ctx : qAsConst(m_framePool)) {
        QByteArray data;
        data.resize(32);
        QRandomGenerator *gen = QRandomGenerator::system();
        gen->generate(data.begin(), data.end());

        XFrameData fd(frFlags,
                      ctx.slotId_,
                      ctx.baseCycle_,
                      ctx.cycleRepetition_,
                      frChannel,
                      frTxMode,
                      data,
                      true,
                      nullptr,
                      BUS_FLEXRAY1);
//        FRCommander::updateFrMsg2Device(fd, m_pro, true);
    }
}
