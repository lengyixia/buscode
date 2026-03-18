#include <QCoreApplication>

#include "spxlib.h"
#include <QDebug>
#include <QTime>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    int ret = 0;

    ret = spxl_init();
    qDebug() << "spxl_init" << ret;

    xl_device_t deviceList[255];
    size_t count = 255;
    ret = spxl_find_alldevs(deviceList, &count);
    qDebug() << "spxl_find_alldevs" << ret << "count" << count;
    qDebug() << deviceList[0].serial;

    ret = spxl_open(&deviceList[0]);
    qDebug() << "spxl_open" << ret;

    c_uint8_t canData[2] = {0x10, 0x01};
    xl_msg_can_t msg_can;
    msg_can.tx = true;
    msg_can.bus = 0;
    msg_can.data = canData;
    msg_can.arbid = 0x1;
    msg_can.length = 2;
    msg_can.netInstance = 1;
    msg_can.netProtocol = PROTOCOL_T::BusCAN;
    msg_can.flags.B.is_can_fd = false;
    ret = spxl_transmit(&deviceList[0], (xl_msg_t*)&msg_can);
    qDebug() << "spxl_transmit" << ret;
    return a.exec();
}
