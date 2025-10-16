
#include "busnessdatapacket.h"
#include <QtEndian>

BusnessDataPacket::BusnessDataPacket()
{

}

void BusnessDataPacket::packBunessData(QByteArray &data, uchar id, uchar instance, uchar command)
{
    quint16 size=data.size();
    size=qToBigEndian(size);
    data.prepend((char*)&size,2);
    data.prepend(command).prepend(instance).prepend(id);
    return;
}

