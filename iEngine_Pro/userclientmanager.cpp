#include "userclientmanager.h"
#include "QsLog.h"
#include <QThread>
#include "canconnmanager.h"

UserClientManager::UserClientManager(QObject *parent)
    : QObject{parent}
{
    qRegisterMetaType<QAbstractSocket::SocketError>();

}

UserClientManager::~UserClientManager()
{
}

UserList UserClientManager::getPortListener(const QString &port)
{
    return PortLinkedInfo[port];
}

bool UserClientManager::tryGetMsg(PChMessage & msg)
{
    return MsgExiste.try_dequeue(msg);
}

void UserClientManager::tryPushMsg(PChMessage & msg)
{
    MsgExiste.enqueue(std::move(msg));
}

void UserClientManager::newClientConnect(qintptr socketDescriptor)
{
    QLOG_INFO()<<QString("new connect %1 is comming!").arg(socketDescriptor);
    auto clinet=new StaClient(socketDescriptor,nullptr);
    QThread* thread=new QThread();
    connect(clinet,&StaClient::finishWork,thread,&QThread::quit);
    connect(clinet,&StaClient::finishWork,clinet,&StaClient::deleteLater);
    connect(clinet,&StaClient::finishWork,this,&UserClientManager::reFreshPortConnectState);
    connect(thread,&QThread::finished,thread,&QThread::deleteLater);
    connect(clinet,&StaClient::clientDisconnect,this,&UserClientManager::userClientDisconnect);
    connect(clinet,&StaClient::writeToSocketError,this,&UserClientManager::writeToSocketErr);
    connect(clinet,&StaClient::portAdded,this,&UserClientManager::addLinkPort);
    connect(clinet,&StaClient::portRemoved,this,&UserClientManager::removeLinkPort);
    connect(clinet,&StaClient::SendMessageToDev,CANConnManager::instance(),&CANConnManager::UserSendMessageToDev);

    connect(this,&UserClientManager::deviceChanged,clinet,&StaClient::freshDeviceInfo);

    userClientList.emplace(std::make_pair(socketDescriptor,clinet));
    clinet->moveToThread(thread);
    thread->start();
    QTimer::singleShot(3000,clinet,&StaClient::freshDevWhenConnect);
}

void UserClientManager::writeToSocketErr(qintptr id)
{
    if(userClientList.find(id)==userClientList.end())
        return;
    QMetaObject::invokeMethod(userClientList[id],"quit",Qt::BlockingQueuedConnection);
    userClientList.erase(id);
}

void UserClientManager::recievedFrameFromDev(PLPChMessage msgList)
{
    for(auto&msg : *msgList )
    {        
        auto userclient=userClientList[msg->userid];
        if(userclient)
            userclient->sendFrameToUser(msg);
    }
}

void UserClientManager::recieveCommnadAnswerFromDev(PChMessage msg)
{
    auto  cl=userClientList[msg->userid];
    if(cl)
       cl->sendFrameToUser(msg);
}

void UserClientManager::finishWork()
{
    auto iter=userClientList.begin();
    for(;iter!=userClientList.end();)//在遍历中删除元素
    {
        QMetaObject::invokeMethod(iter->second,"quit",Qt::BlockingQueuedConnection);
        userClientList.erase(iter++);
    }
    emit willFinishedManager();
}

void UserClientManager::addLinkPort(const QString & port, int client)
{
    if(PortLinkedInfo[port].contains(client))
        return;
    else
       PortLinkedInfo[port].append(client);
    emit reFreshPortConnectState();
}

void UserClientManager::removeLinkPort(const QList<PortClient> po)
{
    foreach(auto& port,po)
    {
        PortLinkedInfo[port.first].removeOne(port.second);
    }
    emit reFreshPortConnectState();
}

void UserClientManager::rxDevDIPortData(const QString& devname, const PByteArr &data)
{
   for(auto iter=userClientList.begin();iter!=userClientList.end();iter++)
   {
       PChMessage msg;
       if(Q_LIKELY(USERMANAGER->tryGetMsg(msg)))
       {
           msg->name=devname;
           msg->data=*data;
           msg->isPortData=false;
       }
       else
       {
           msg=std::make_shared<ChMessage>(0,devname,*data);
           msg->isPortData=false;
       }

       iter->second->sendFrameToUser(msg);
   }

}

void UserClientManager::userClientDisconnect(qintptr id)
{
    QMetaObject::invokeMethod(userClientList[id],"quit");
    userClientList.erase(id);
}
