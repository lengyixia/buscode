#ifndef CANCONNFACTORY_H
#define CANCONNFACTORY_H

#include "canconnection.h"
#include <QHostAddress>
#include "libusb.h"

class CANConnFactory
{
public:
    //CannConnFactory();
    static CANConnection* create(const ConnectKey& key, QObject* parent, const QString& addr = QString(), quint16 dstPort = 0);
    static CANConnection* creat(const ConnectKey& portname, libusb_device *, QObject *parent);
};

#endif // CANNCONNFACTORY_H
