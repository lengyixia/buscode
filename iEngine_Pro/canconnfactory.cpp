#include "canconnfactory.h"
#include "ftusbbackend.h"
#include "udpbackend.h"
#include "serialbackend.h"
#include "xilinxusbbackend.h"

CANConnection *CANConnFactory::create(const ConnectKey& key, QObject *parent, const QString& addr, quint16 dstPort)
{
    switch(key.getConnectType()) {
    case CANCon::Connect_Type::FTDI_USB:
        return new FTUSBBackend(key,parent);
    case CANCon::Connect_Type::FTDI_SERIAL:
        return new SerialBackend(key,parent);
    case CANCon::Connect_Type::NET_UDP:
    {
        UDPBackend *pconn = new UDPBackend(key,addr,dstPort,parent);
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

CANConnection *CANConnFactory::creat(const ConnectKey &key, libusb_device* dev, QObject* parent)
{
    return new XilinxUsbBackend(key,dev,parent);
}
