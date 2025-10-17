#include "WbChnMessage.h"

ChMessage::ChMessage(const QString &dn, const QByteArray &dt):name(dn),data(dt)
{}


ChMessage::ChMessage(const QString &name,QByteArray &&dt):
    name(name),data(dt)
{

}

ChMessage::~ChMessage()
{

}
