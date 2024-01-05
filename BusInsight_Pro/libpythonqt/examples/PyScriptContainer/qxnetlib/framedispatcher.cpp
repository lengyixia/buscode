#include "framedispatcher.h"
#include "framedecoder.h"
#include "frframe.h"
#include "hal.h"
#include "inetclient.h"
#include "log.h"
#include "typedebug.h"
#include "ecuresource.h"
#include "comutils.h"

#include <math.h>
#include <QTimer>

XNL_BEGIN_NAMESPACE

FrameDispatcher::FrameDispatcher(INetClient *nc, HAL *hal, QObject *parent)
    : QObject(parent)
    , m_nc(nc)
    , m_hal(hal)
{
    QString fileName = "abc";
    m_logWriter = new FrFrameBINLogWriter(fileName, 50000000, 1000, this);
    m_decoder = new FrameDecoder(this);
    m_aliveTimer = new QTimer(this);
    m_aliveTimer->setTimerType(Qt::PreciseTimer);
    m_aliveTimer->setInterval(COM_SIGNAL_TIMEOUT_INTERVAL);
    connect(m_aliveTimer, &QTimer::timeout, this, &FrameDispatcher::handle_aliveTimeTicker);

    ComFrFrameIdMap_init();
}

void FrameDispatcher::handle_frameReceived()
{
    QByteArray block;
    bool ret = false;

    while( (ret = m_hal->getRxQueue().try_dequeue(block) ) ) {
#ifndef F_NO_DEBUG
        //QLOG_TRACE() << QObject::tr("readRxFrames frames.size = %1").arg(block.size());
#endif
        QSharedPointer<NetFrame> frame(new NetFrame);
        bool ret = m_decoder->decode(frame, block);
        if (ret) {

            emit m_nc->netFrameReceived(frame);

//            const Network &net = frame->m_net;
//            if (net.getType() == Network::Type::eFlexray) {
//                const QSharedPointer<FrFrame> frFrame = frame.dynamicCast<FrFrame>();
//#ifndef F_NO_DEBUG
//                //QLOG_TRACE() << *frFrame.data();
//#endif
//                m_logWriter->writeFrame(frFrame);
//                if (!processRxSignals(frFrame))
//                    continue;

//            }
        }
    }
}

bool FrameDispatcher::processRxSignals(const QSharedPointer<FrFrame> &frFrame)
{
    const ComFrFrame_type *comFrFrame = GET_FrFrameByCycle(frFrame->m_slotId, frFrame->m_cycleCount);
    //QLOG_DEBUG() << "comFrFrame =" << comFrFrame->name;

    if (comFrFrame == nullptr)
        return false;

    const ComSignal_type *comSignal;    
    for (uint8 i = 0; comFrFrame->ComSignalRef[i] != nullptr; i++) {
        comSignal = comFrFrame->ComSignalRef[i];
        Com_Arc_Signal_type * arcSignal = GET_ArcSignal(comSignal->ComHandleId);
        //qDebug() << comSignal->name;

        // If this signal uses an update bit, then it is only considered if this bit is set.
        if ((!comSignal->ComSignalArcUseUpdateBit)
             || ((comSignal->ComSignalArcUseUpdateBit)
                  && (TESTBIT(frFrame->data().data(), comSignal->ComUpdateBitPosition)))) {

            if (comSignal->ComTimeoutFactor > 0) { // If reception deadline monitoring is used.
//                if (arcSignal->ComSignalTimeouted == true) {
//                    // signal recover from alivetimeout state
//                    emit m_nc->rteSignalRecovered(comSignal->RteHandleId);
//                    arcSignal->ComSignalTimeouted = false;
//                }
                // Reset the deadline monitoring timer.
                arcSignal->Com_Arc_DeadlineCounter = comSignal->ComTimeoutFactor;
            }

            if (comSignal->Com_Arc_IsSignalGroup) {
                for (uint8 i = 0; comSignal->ComGroupSignal[i] != nullptr; i++) {
                    const ComGroupSignal_type *groupSignal = comSignal->ComGroupSignal[i];
                    double rawValue = ComUtils::Com_ReadSignalDataFromPdu(
                                reinterpret_cast<const quint8 *>(frFrame->data().data()),
                                groupSignal->ComBitPosition,
                                groupSignal->ComBitSize,
                                groupSignal->ComSignalEndianess,
                                groupSignal->ComSignalType
                                );
                    double phyValue = rawValue * groupSignal->ComSignalFactor + groupSignal->ComSignalOffset;
#ifndef F_NO_DEBUG
                    qInfo() << groupSignal->name << " = " << rawValue << phyValue;
#endif
                    emit m_nc->rteSignalUpdated(groupSignal->RteHandleId, phyValue);
                }
            } else {
                double rawValue = ComUtils::Com_ReadSignalDataFromPdu(
                            reinterpret_cast<const quint8 *>(frFrame->data().data()),
                            comSignal->ComBitPosition,
                            comSignal->ComBitSize,
                            comSignal->ComSignalEndianess,
                            comSignal->ComSignalType
                            );
                double phyValue = rawValue * comSignal->ComSignalFactor + comSignal->ComSignalOffset;
#ifndef F_NO_DEBUG
                qInfo() << comSignal->name << " = " << phyValue;
#endif
                emit m_nc->rteSignalUpdated(comSignal->RteHandleId, phyValue);
            }

        } else {
            QLOG_DEBUG() << tr("Com_RxIndication: Ignored signal %1 of Frame %2 since its update bit was not set").\
                            arg(comSignal->ComHandleId).
                            arg(comFrFrame->ComHandleId);
        }
    }

    return true;
}


#define timerDec(timer) \
    if (timer > 0) { \
        timer = timer - 1; \
    }

void FrameDispatcher::handle_aliveTimeTicker()
{
    for (uint16 frameId = 0; !ComConfig.ComFrFrame[frameId].Com_Arc_EOL; frameId++) {
        const ComFrFrame_type *comFrFrame = &ComConfig.ComFrFrame[frameId];

        for (uint8 i = 0; comFrFrame->ComSignalRef[i] != nullptr; i++) {
            const ComSignal_type *comSignal = comFrFrame->ComSignalRef[i];
            Com_Arc_Signal_type * arcSignal = GET_ArcSignal(comSignal->ComHandleId);

            // Monitor signal reception deadline
            if ((comSignal->ComTimeoutFactor > 0) ) {

                // Decrease deadline monitoring timer.
                timerDec(arcSignal->Com_Arc_DeadlineCounter);

                // Check if a timeout has occurred.
                if (arcSignal->Com_Arc_DeadlineCounter == 0) {
                    // A timeout has occurred.
                    if (comSignal->Com_Arc_IsSignalGroup) {
                        for (uint8 i = 0; comSignal->ComGroupSignal[i] != nullptr; i++) {
                            const ComGroupSignal_type *groupSignal = comSignal->ComGroupSignal[i];
                            qInfo() << tr("groupSignal %1 alive timeout").arg(groupSignal->name);
                            emit m_nc->rteSignalAliveTimeout(groupSignal->RteHandleId);
                        }
                    } else {
                        qInfo() << tr("signal %1 alive timeout").arg(comSignal->name);
                        emit m_nc->rteSignalAliveTimeout(comSignal->RteHandleId);
                    }

                    arcSignal->ComSignalTimeouted = true;
                    // Restart timer
                    arcSignal->Com_Arc_DeadlineCounter = comSignal->ComTimeoutFactor;
                }
            }
        }
    }
}

static void resetDeadLineCounters()
{
    for (uint16 frameId = 0; !ComConfig.ComFrFrame[frameId].Com_Arc_EOL; frameId++) {
        const ComFrFrame_type *comFrFrame = &ComConfig.ComFrFrame[frameId];

        for (uint8 i = 0; comFrFrame->ComSignalRef[i] != nullptr; i++) {
            const ComSignal_type *comSignal = comFrFrame->ComSignalRef[i];
            Com_Arc_Signal_type * arcSignal = GET_ArcSignal(comSignal->ComHandleId);
            arcSignal->Com_Arc_DeadlineCounter = comSignal->ComTimeoutFactor;
        }
    }
}

void FrameDispatcher::handle_setEcuActive(bool isActived)
{
    if (isActived) {
        if (!m_aliveTimer->isActive()) {
            resetDeadLineCounters();
            m_aliveTimer->start();
            qInfo() << "start AliveTimeout timer";
        }
    } else {
        m_aliveTimer->stop();
        qInfo() << "stop AliveTimeout timer";
    }
}

XNL_END_NAMESPACE
