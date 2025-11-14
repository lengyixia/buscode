
#ifndef BUSNESSDATAPACKET_H
#define BUSNESSDATAPACKET_H

#include <QByteArray>
//业务层面数据打包
class BusnessDataPacket
{
public:
    BusnessDataPacket();

    static void packBunessData(QByteArray& data,uchar id,uchar instance,uchar command);
};

#endif // BUSNESSDATAPACKET_H
