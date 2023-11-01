#include "xcanpacket.h"
//#include "log.h"

/// @date: 2023.08.30 change by name
/// @brief:

XCanPacket::XCanPacket()
{

}

qint32 XCanPacket::dlc2DataSize(quint8 dlc)
{
   quint8  dataSize = 0;

   switch(dlc)
   {
      case 0:
      case 1: case 2: case 3: case 4:
      case 5: case 6: case 7: case 8:
         dataSize = dlc;
         break;

      case 9:
         dataSize = 12;
         break;

      case 10:
         dataSize = 16;
         break;

      case 11:
         dataSize = 20;
         break;

      case 12:
         dataSize = 24;
         break;

      case 13:
         dataSize = 32;
         break;

      case 14:
         dataSize = 48;
         break;

      case 15:
         dataSize = 64;
         break;

      default:
         dataSize = 0;
         break;

   }

   return(dataSize);
}

quint8 XCanPacket::dataSize2Dlc(qint32 dataSize)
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

bool XCanPacket::decodeToMessage(QSharedPointer<XCanMessage> &msg, const QByteArray &bs, int sduPosition, const XNetwork &net)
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
//        QLOG_DEBUG() << "extended format message with size invalid";
        return false;
    }

    msg->m_isRemote = IS_BIT_SET(c, CANHDR_BITPOS_REMOTE)?true:false;
    if (msg->m_isRemote) {
//        QLOG_DEBUG() << "message is not a data frame";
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
