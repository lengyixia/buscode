#include "userclientmanager.h"
#include "QsLog.h"
#include <QThread>
#include "canconnmanager.h"
#include <QApplication>
constexpr int maxMsgExisteSize=21000;
constexpr int deleteSize=1000;

UserClientManager::UserClientManager(QObject *parent)
    : QObject{parent}
{
    qRegisterMetaType<QAbstractSocket::SocketError>();
    //每2分钟检查一次申请的队列
    thowAwayMsg.resize(deleteSize);
    checkMsgExisteTimer=new QTimer(this);
    checkMsgExisteTimer->callOnTimeout(this,[&]()
    {
      if(MsgExiste.size_approx()>maxMsgExisteSize)
      {
        MsgExiste.try_dequeue_bulk(thowAwayMsg.begin(),deleteSize);
      }
    });
    checkMsgExisteTimer->start(2000);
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
    connect(clinet,&StaClient::recvSomeIpDataMsg,this,&UserClientManager::sendSomeIpDataToWizbusSDK);
    connect(clinet,&StaClient::signalSetHighSpeedMode,CANConnManager::instance(),&CANConnManager::setDeviceHighSpeedEnable);

    connect(this,&UserClientManager::deviceChanged,clinet,&StaClient::freshDeviceInfo);

    userClientList.emplace(std::make_pair(socketDescriptor,clinet));
    clinet->moveToThread(thread);
    thread->start();
    QTimer::singleShot(3000,clinet,&StaClient::freshDevWhenConnect);
    emit updateConnectInfoDialog();
}

void UserClientManager::writeToSocketErr(qintptr id)
{
    if(userClientList.find(id)==userClientList.end())
        return;
    QMetaObject::invokeMethod(userClientList[id],"quit",Qt::BlockingQueuedConnection);
    userClientList.erase(id);
}

void UserClientManager::recievedFrameFromDev(qintptr userid, PLPChMessage msgList)
{
    for(auto&msg : *msgList )
    {        
        auto userclient=userClientList[userid];
        if(userclient)
            userclient->sendFrameToUser(msg);
    }
}

void UserClientManager::recieveCommnadAnswerFromDev(qintptr userid,PChMessage msg)
{
    auto  cl=userClientList[userid];
    if(cl)
       cl->sendFrameToUser(msg);
}

void UserClientManager::finishWork()
{
    checkMsgExisteTimer->stop();
    checkMsgExisteTimer->deleteLater();
    checkMsgExisteTimer=nullptr;
    auto iter=userClientList.begin();
    for(;iter!=userClientList.end();)//在遍历中删除元素
    {
        QMetaObject::invokeMethod(iter->second,"quit",Qt::BlockingQueuedConnection);
        userClientList.erase(iter++);
    }
    emit willFinishedManager();
}

void UserClientManager::addLinkPort(const QString & port, qintptr client)
{
    if(PortLinkedInfo[port].contains(client))
        return;
    else
       PortLinkedInfo[port].append(client);
    emit reFreshPortConnectState();
    emit updateConnectInfoDialog();
}

void UserClientManager::removeLinkPort(const QList<PortClient> po)
{
    foreach(auto& port,po)
    {
        PortLinkedInfo[port.first].removeOne(port.second);
    }
    emit reFreshPortConnectState();
    emit updateConnectInfoDialog();
}

void UserClientManager::rxDevDIPortData(const QString& devname, const PChMessage &data)
{
    data->name=devname;
    data->isPortData=false;
   for(auto iter=userClientList.begin();iter!=userClientList.end();iter++)
   {
       iter->second->sendFrameToUser(data);
   }

}

void UserClientManager::userClientDisconnect(qintptr id)
{
    if(userClientList.find(id)==userClientList.end())
        return;
    QMetaObject::invokeMethod(userClientList[id],"quit");
    userClientList.erase(id);
}

void UserClientManager::sendSomeIpDataToWizbusSDK(PLPChMessage msgs)
{
    for(auto&client:userClientList)
    {
        if(client.second->getWorkMode()==StaClient::WizbusClient)
        {
            QMetaObject::invokeMethod(client.second,
                                      "sendSomeIpDataToWizbus",
                                      Q_ARG(PLPChMessage,msgs));
        }
    }
}
