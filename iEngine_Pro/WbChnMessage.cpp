#include "WbChnMessage.h"
#include "userclientmanager.h"

ChMessage::ChMessage(qintptr id, const QString &dn, const QByteArray &dt):userid(id),name(dn),
    cType(CANCon::Connect_Type::UNKNOWN),data(dt)
{}


ChMessage::ChMessage(qintptr id, const QString &&name, QByteArray &&dt):
    userid(id),name(name),cType(CANCon::Connect_Type::UNKNOWN),data(dt)
{

}

ChMessage::~ChMessage()
{

}
