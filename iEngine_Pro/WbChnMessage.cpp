#include "WbChnMessage.h"
#include "userclientmanager.h"

ChMessage::ChMessage(qintptr id, const QString &dn, const QByteArray &dt):userid(id),name(dn),data(dt)
{}


ChMessage::ChMessage(qintptr id, const QString &&name, QByteArray &&dt):
    userid(id),name(name),data(dt)
{

}

ChMessage::~ChMessage()
{

}
