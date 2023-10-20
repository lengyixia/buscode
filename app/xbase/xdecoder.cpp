#include "xdecoder.h"
#include "xcanmessage.h"
#include "xcanpacket.h"

/// @date: 2023.08.30 change by name
/// @brief:

XDecoder::XDecoder(QObject *parent)
    : QObject(parent)
{

}

bool XDecoder::decode(QSharedPointer<XMessage> &result, const QByteArray &bs)
{
    const QByteArray &pdu = bs;

    if (pdu.isEmpty())
        return false;

    quint8 netHeader = pdu.at(0);
    XNetwork net(netHeader);
    switch (net.getType()) {
        case XNetwork::Type::eCAN: {
            auto msg = QSharedPointer<XCanMessage>::create();
            bool isOk = XCanPacket::decodeToMessage(msg, pdu, 1, net);
            if (isOk) {
                result = msg;
                return true;
            }
            break;
        }
        default:
            break;
    }

    return false;
}
