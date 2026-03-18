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
    return a.exec();
}
