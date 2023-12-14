#include "framedecoder.h"
#include "frframe.h"
#include "canframe.h"

#include <QDebug>

XNL_BEGIN_NAMESPACE

FrameDecoder::FrameDecoder(QObject *parent)
    : QObject(parent)
{

}

static quint8 dataSize2Dlc(qint32 dataSize)
{
   quint8 dlc = 0;

   switch(dataSize) {
      case 0:
      case 1: case 2: case 3: case 4:
      case 5: case 6: case 7: case 8:
         dlc = static_cast<quint8>(dataSize);
         break;

      case 12:
         dlc = 9;
         break;

      case 16:
         dlc = 10;
         break;

      case 20:
         dlc = 11;
         break;

      case 24:
         dlc = 12;
         break;

      case 32:
         dlc = 13;
         break;

      case 48:
         dlc = 14;
         break;

      case 64:
         dlc = 15;
         break;

      default:
         dlc = 0;
         break;

   }

   return(dlc);
}

static bool decodeToFrFrame(QSharedPointer<FrFrame> &frame,
                            const QByteArray &bs,
                            int sduPosition,
                            const Network &net
                            )
{
    const QByteArray &pdu = bs;
    int i = sduPosition;

    frame->m_net = net;

    if (pdu.count() <= i) {
        return false;
    }

    quint8 c = pdu.at(i++);

    frame->m_flags = 0;
    frame->m_flags = c & FrFrame::FR_INDICATOR_MASK;
    frame->m_slotId = ((c & 0x07) << 8) & 0xFF00;
    frame->m_slotId |= (pdu.at(i++) & 0xFF);
    frame->m_channel = pdu.at(i++) & FrFrame::FR_CHANNEL_MASK;
    frame->m_cycleCount = pdu.at(i++);
    frame->m_baseCycle = 0;
    frame->m_repetition = 0;
    i++;
    int payloadLen = pdu.size() - i;
    if (frame->m_isCompleteCodeIncluded) {
        payloadLen -= COMPLETE_CODE_LEN;
    }
    if (frame->m_net.isTimesStampIncluded()) payloadLen -= TIME_STAMP_LEN;
    if (payloadLen < 0) return -1;
    frame->m_data = pdu.mid(i, payloadLen);
    i += payloadLen;

    if (frame->m_isCompleteCodeIncluded) {
        frame->m_completeCode = pdu.at(i++) & 0xFF;
    }

    if (frame->m_net.isTimesStampIncluded() && !frame->m_timestamp) {
        frame->m_timestamp = ((pdu.at(i++) & 0xFF) << 8) & 0xFF00;
        frame->m_timestamp |= (pdu.at(i) & 0xFF);
    }

    return true;
}

static bool decodeToCanFrame(QSharedPointer<CanFrame> &msg, const QByteArray &bs, int sduPosition, const Network &net)
{
    const QByteArray &pdu = bs;
    int i = sduPosition;

    msg->m_net = net;

    if (pdu.isEmpty()) {
        return false;
    }

    quint8 c = pdu.at(i++);

    msg->m_isExtended = IS_BIT_SET(c, CANHDR_BITPOS_29BIT);
    if (msg->m_isExtended && (pdu.size() < 5)) {
        qDebug() << "extended format message with size invalid";
        return false;
    }

    msg->m_isRemote = IS_BIT_SET(c, CANHDR_BITPOS_REMOTE)?true:false;
    if (msg->m_isRemote) {
        qDebug() << "message is not a data frame";
        return false;
    }

    if (!msg->m_isExtended) {
        msg->m_id = (static_cast<quint32>(c & 0x07)) << 8;
        msg->m_id |= (pdu.at(i++) & 0xFF) ;
    } else {
        msg->m_id = (static_cast<quint32>(c & 0x1F)) << 24;
        msg->m_id |= (static_cast<quint32>(pdu.at(i++) & 0xFF)) << 16;
        msg->m_id |= (static_cast<quint32>(pdu.at(i++) & 0xFF)) << 8;
        msg->m_id |= (pdu.at(i++) & 0xFF);
    }

    //qDebug() << "id = 0x" << QString::number(id, 16);
    qint32 payloadLen = static_cast<qint32>(pdu.size()) - static_cast<qint32>(i);
    if (msg->m_isCompleteCodeIncluded) {
        payloadLen -= COMPLETE_CODE_LEN;
    }
    if (msg->m_net.isTimesStampIncluded()) payloadLen -= TIME_STAMP_LEN;
    if (payloadLen < 0) {
        return false;
    }

    msg->m_dlc = dataSize2Dlc(payloadLen);
    msg->m_data = pdu.mid(i, payloadLen);
    i += static_cast<quint32>(payloadLen);

    if (msg->m_isCompleteCodeIncluded) {
        msg->m_completeCode = pdu.at(i++) & 0xFF;
    }

    return true;
}

bool FrameDecoder::decode(QSharedPointer<NetFrame> &result, const QByteArray &bs)
{
    const QByteArray &pdu = bs;

    if (pdu.isEmpty())
        return false;

    quint8 netHeader = pdu.at(0);
    Network net(netHeader);
    switch (net.getType()) {
        case Network::Type::eFlexray: {
            auto frame = QSharedPointer<FrFrame>::create();
            bool isOk = decodeToFrFrame(frame, pdu, 1, net);
            if (isOk) {
                result = frame;
                return true;
            }
            break;
        }
        case Network::Type::eCAN: {
            auto frame = QSharedPointer<CanFrame>::create();
            bool isOk = decodeToCanFrame(frame, pdu, 1, net);
            if (isOk) {
                result = frame;
                return true;
            }
            break;
        }
        default: {
            break;
        }

    }

    result->m_net = net;
    result->m_data = bs;

    return true;
}

XNL_END_NAMESPACE
