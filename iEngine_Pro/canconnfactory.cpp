#include "canconnfactory.h"
#include "ftusbbackend.h"
#include "udpbackend.h"
#include "serialbackend.h"
#include "xilinxusbbackend.h"

CANConnection *CANConnFactory::create(CANCon::Connect_Type type, QString devName, QObject *parent, const QString& addr, quint16 dstPort)
{
    switch(type) {
    case CANCon::Connect_Type::FTDI_USB:
        return new FTUSBBackend(devName,parent);
    case CANCon::Connect_Type::FTDI_SERIAL:
        return new SerialBackend(devName,parent);
    case CANCon::Connect_Type::NET_UDP:
    {
        UDPBackend *pconn = new UDPBackend(devName, type, addr,dstPort,parent);
        return pconn;
    }
    case CANCon::Connect_Type::NET_ALL:
    {
        return NULL;
    }
#ifdef VPIPE_SUPPORT
    case CANCon::Connect_Type::VIRTUAL_PIPE_END:
        return  NULL;
#endif
    default: {}
    }

    return NULL;
}

CANConnection *CANConnFactory::creat(const QString &portname, libusb_device* dev, QObject* parent)
{
    return new XilinxUsbBackend(portname,dev,parent);
}
