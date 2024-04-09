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

bool UserClientManager::tryGetPraw(PByteArr & raw)
{
    return RawDataQueue.try_dequeue(raw);
}

void UserClientManager::tryPushPraw(PByteArr & raw)
{
    RawDataQueue.enqueue(std::move(raw));
}

void UserClientManager::newClientConnect(qintptr socketDescriptor)
{
    qDebug()<<"new connect is comming!"<<socketDescriptor;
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

    userClientList.emplace(socketDescriptor,clinet);
    clinet->moveToThread(thread);
    thread->start();
    QTimer::singleShot(3000,clinet,&StaClient::freshDeviceInfo);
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
    /// @date: 2024.04.07 change by name
    /// @brief:修改算法
    // if(userClientList.find(msg->userid)==userClientList.end())
    //     return;
    // auto cl=userClientList.at(msg->userid);
    // if(cl)
    //     cl->sendFrameToUser(msg);
    //改为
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

void UserClientManager::userClientDisconnect(qintptr id)
{
    QMetaObject::invokeMethod(userClientList[id],"quit");
    userClientList.erase(id);
}
