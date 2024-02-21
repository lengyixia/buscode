#include "prot_iso17987.h"
#include "xcommdefine.h"

#include "wizbus_docan.h"
#include <QDebug>




DoLIN::DoLIN(int bus, QObject *parent)
   : UDSTPLayerBase(bus, parent)
{
}

void DoLIN::initilaize()
{

}

void DoLIN::initProtocols(bool isConnected)
{
    if (isConnected) {
        initilaize();
    }
}

quint32 DoLIN::getRxId() const
{

}

void DoLIN::sendRawData(const QByteArray &ba)
{

}



void DoLIN::applySettings()
{
    return;
}

void DoLIN::send(quint32 id, const QByteArray &data)
{


}

void DoLIN::handleResponse(const QByteArray &raw)
{

}


