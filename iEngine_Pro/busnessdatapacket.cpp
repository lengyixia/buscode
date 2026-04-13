
#include "busnessdatapacket.h"
#include <QtEndian>

BusnessDataPacket::BusnessDataPacket()
{

}

void BusnessDataPacket::packBunessData(QByteArray &data, uchar id, uchar instance, uchar command)
{
    quint16 size=data.size();
    QByteArray mid;
    mid.reserve(1024);
    mid.append(id).append(instance).append(command);
    size=qToBigEndian(size);
    mid.append((char*)&size,2);
    mid.append(data);
    data.swap(mid);
    return;
}

