#ifndef XCANPACKET_H
#define XCANPACKET_H
/// @date: 2023.08.30 change by name
/// @brief:
#include "xcanmessage.h"
#include <QSharedPointer>

class XCanPacket
{
public:
    static const constexpr quint8 CANHDR_BITPOS_REMOTE  = 5;
    static const constexpr quint8 CANHDR_BITPOS_ERROR   = 6;
    static const constexpr quint8 CANHDR_BITPOS_29BIT   = 7;

    XCanPacket();

    static qint32 dlc2DataSize(quint8 dlc);
    static quint8 dataSize2Dlc(qint32 dataSize);

    /*!
     * \brief decodeToMessage
     * \param msg
     * \param bs byte stream
     * \param sduPosition service data unit start byte(the byte position after network header)
     * \param net
     * \return
     */
    static bool decodeToMessage(QSharedPointer<XCanMessage> &msg, const QByteArray &bs, int sduPosition, const XNetwork &net);

};

#endif // XCANPACKET_H
