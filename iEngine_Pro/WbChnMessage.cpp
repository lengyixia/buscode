#include "WbChnMessage.h"
#include "userclientmanager.h"

ChMessage::ChMessage(int id, const QString &dn, const PByteArr &dt):userid(id),name(dn),data(dt)
{}



ChMessage::ChMessage(const QString &dnconst,const PByteArr &dt):
    name(dnconst),data(dt)
{

}

ChMessage::ChMessage(int id, const QString &&name, const PByteArr &&dt):
    userid(id),name(name),data(dt)
{

}

ChMessage::~ChMessage()
{
    //回收，重复使用
    if(data)
        UserClientManager::instance()->tryPushPraw(data);
}
