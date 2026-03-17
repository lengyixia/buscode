#include "userclientmanager.h"
#include "QsLog.h"
#include <QThread>
#include "canconnmanager.h"
#include <QApplication>


std::unique_ptr<UserClientManager> userClientMng{nullptr};

UserClientManager::UserClientManager(QObject *parent)
    : QObject{parent}
{
    qRegisterMetaType<QAbstractSocket::SocketError>();
    //每2分钟检查一次申请的队列
    thowAwayMsg.resize(deleteSize);
    checkMsgFullTimer=new QTimer(this);
    checkMsgFullTimer->callOnTimeout(this,[&]()
                                     {
                                         if(userSendToDevMsgMaked.size_approx()>maxMsgExisteSize)
                                         {
                                             int size_t=userSendToDevMsgMaked.try_dequeue_bulk(thowAwayMsg.begin(),deleteSize);
                                             for(int i=0;i<size_t;i++)
                                             {
                                                 delete thowAwayMsg[i];
                                             }
                                         }
                                     });
    checkMsgFullTimer->start(2000);
}

UserClientManager::~UserClientManager()
{
    ChMessage* willmsg;
    while(userSendToDevMsgMaked.try_dequeue(willmsg))
        delete willmsg;
    qDebug()<<"end UserClientManager";
}

UserList UserClientManager::getPortListener(const QString &port)
{
    std::shared_lock<std::shared_mutex> lock(PortLinkedInfoPortect);
    return PortLinkedInfo[port];
}

PChMessage UserClientManager::GetUserMsgMaked()
{
    PChMessage msg;
    ChMessage* willmsg;
    if(userSendToDevMsgMaked.try_dequeue(willmsg))
    {
        //自定义删除器,不释放内存，放入队列，留着下次使用
        msg = std::shared_ptr<ChMessage>(willmsg,
                                         [this](ChMessage* used){
            userSendToDevMsgMaked.enqueue(used);
        });
    }
    else
    {
        msg=std::shared_ptr<ChMessage>(new ChMessage,[this](ChMessage* used){
            userSendToDevMsgMaked.enqueue(used);
        });
    }
    return msg;
}


void UserClientManager::newClientConnect(qintptr socketDescriptor)
{
    QLOG_INFO()<<QString("new User connect %1 is comming!").arg(socketDescriptor);
    /// @date: 2025.08.05 change by mahg
    /// @brief:经验证发现有时连续执行相同python脚本时时，会先创建新链接，此时disconnect函数可能没触发，导致旧链接的socketDescriptor可能和新链接相同
    /// 此时旧的socket写错误，触发删除监听端口，把新链接的端口删除了
    /// ，socketDescriptor可能会重复，旧链接删除时，把心链接监听的端口给删了
    /// 导致新链接收不到数据，添加一个时间，提升复杂度
    auto clientId=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count()+socketDescriptor;
    auto clinet=new StaClient(socketDescriptor,clientId,nullptr);
    QThread* thread=new QThread();
    connect(clinet,&StaClient::willFinishByUser,this,[=](quint64 clientId){
        {
            std::unique_lock<std::shared_mutex> lock(userClientListPortect);
            userClientList.erase(clientId);
        }
        delete clinet;
        thread->quit();
        thread->wait();
        delete thread;
        QLOG_INFO()<<QString("User connect %1 is closed!").arg(socketDescriptor);

    });
    //-------------------------------
    connect(clinet,&StaClient::portAdded,this,&UserClientManager::addLinkPort);
    connect(clinet,&StaClient::signalSetHighSpeedMode,devCommManager.get(),&CANConnManager::setDeviceHighSpeedEnable);
    connect(this,&UserClientManager::deviceChanged,clinet,&StaClient::freshDeviceInfo);
    {
        std::unique_lock<std::shared_mutex> lock(userClientListPortect);
        userClientList[clientId]=clinet;
    }
    clinet->moveToThread(thread);
    thread->start();
    QTimer::singleShot(3000,clinet,&StaClient::freshDevWhenConnect);
    emit updateConnectInfoDialog();
}



void UserClientManager::recievedFrameFromDev(quint64 userid, PLPChMessage msgList)
{
    std::shared_lock<std::shared_mutex> lock(userClientListPortect);
    auto iter=userClientList.find(userid);
    if(iter!=userClientList.end())
    {
        for(auto&msg : *msgList )
        {
            iter->second->sendFrameToUser(msg);
        }
    }
}

void UserClientManager::recieveCommnadAnswerFromDev(quint64 userid,PChMessage msg)
{
    std::shared_lock<std::shared_mutex> lock(userClientListPortect);
    auto iter=userClientList.find(userid);
    if(iter!=userClientList.end())
        iter->second->sendFrameToUser(msg);

}

void UserClientManager::userMngfinishWork()
{
    checkMsgFullTimer->stop();
    delete checkMsgFullTimer;
    checkMsgFullTimer=nullptr;
    {
        std::unique_lock<std::shared_mutex> lock(userClientListPortect);
        for(auto iter=userClientList.begin();iter!=userClientList.end();iter++)
        {
            QMetaObject::invokeMethod(iter->second,"proFinishClose",Qt::BlockingQueuedConnection);
            auto thread=iter->second->thread();
            delete iter->second;
            if(thread)
            {
                thread->quit();
                thread->wait();
                delete thread;
            }
        }
        userClientList.clear();
    }
}

void UserClientManager::addLinkPort(const QString & port, quint64 client)
{
    if(PortLinkedInfo[port].contains(client))
        return;
    else
    {
       std::unique_lock<std::shared_mutex> lock(PortLinkedInfoPortect);
       PortLinkedInfo[port].append(client);
    }
    emit reFreshPortConnectState();
    emit updateConnectInfoDialog();
}

void UserClientManager::removeLinkPort(const QList<PortClient> po)
{
    {
        std::unique_lock<std::shared_mutex> lock(PortLinkedInfoPortect);
        foreach(auto& port,po)
        {
            PortLinkedInfo[port.first].removeOne(port.second);
        }
    }
    emit reFreshPortConnectState();
    emit updateConnectInfoDialog();
}

void UserClientManager::rxDevReportData(const QString& devname, const PChMessage &data)
{
    data->name=devname;
    data->isPortData=false;
    std::shared_lock<std::shared_mutex> lock(userClientListPortect);
   for(auto iter=userClientList.begin();iter!=userClientList.end();iter++)
   {
        if(iter->second)
            iter->second->sendFrameToUser(data);
   }

}

void UserClientManager::getConnectInfo(SocketInfoMap& infomp)
{
    for(auto &userClient:userClientList)
    {
        if(!userClient.second)
            continue;
        quintptr socketId=userClient.second->getClientSocketDescriptor();
        QStringList portList=userClient.second->getListenPortList();
        infomp[socketId]=portList;
    }
}


void UserClientManager::sendSomeIpDataToWizbusSDK(PLPChMessage msgs)
{
    std::shared_lock<std::shared_mutex> lock(userClientListPortect);
    for(auto&client:userClientList)
    {
        if(client.second&&client.second->getWorkMode()==StaClient::WizbusClient)
        {
            QMetaObject::invokeMethod(client.second,
                                      "sendSomeIpDataToWizbus",
                                      Q_ARG(LPChMessage&,*msgs));
        }
    }
}
