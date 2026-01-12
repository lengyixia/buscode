#include "userclientmanager.h"
#include "QsLog.h"
#include <QThread>
#include "canconnmanager.h"
#include <QApplication>
constexpr int maxMsgExisteSize=21000;
constexpr int deleteSize=1000;

std::unique_ptr<UserClientManager> userClientMng{nullptr};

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
    /// @date: 2025.08.05 change by mahg
    /// @brief:经验证发现有时连续执行相同python脚本时时，会先创建新链接，此时disconnect函数可能没触发，导致旧链接的socketDescriptor可能和新链接相同
    /// 此时旧的socket写错误，触发删除监听端口，把新链接的端口删除了
    /// ，socketDescriptor可能会重复，旧链接删除时，把心链接监听的端口给删了
    /// 导致新链接收不到数据，添加一个时间，提升复杂度
    auto ms=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    auto clinet=new StaClient(socketDescriptor,ms,nullptr);
    QThread* thread=new QThread();
    connect(clinet,&StaClient::finishWork,thread,&QThread::quit);
    connect(clinet,&StaClient::finishWork,clinet,&StaClient::deleteLater);
    connect(clinet,&StaClient::finishWork,this,&UserClientManager::reFreshPortConnectState);
    connect(thread,&QThread::finished,thread,&QThread::deleteLater);
    connect(clinet,&StaClient::clientDisconnect,this,&UserClientManager::userClientDisconnect);
    connect(clinet,&StaClient::writeToSocketError,this,&UserClientManager::writeToSocketErr);
    connect(clinet,&StaClient::portAdded,this,&UserClientManager::addLinkPort);
    connect(clinet,&StaClient::portRemoved,this,&UserClientManager::removeLinkPort);
    connect(clinet,&StaClient::signalSetHighSpeedMode,devCommManager.get(),&CANConnManager::setDeviceHighSpeedEnable);

    connect(this,&UserClientManager::deviceChanged,clinet,&StaClient::freshDeviceInfo);
    {
        std::unique_lock<std::shared_mutex> lock(userClientListPortect);
        userClientList[socketDescriptor+ms]=clinet;
    }
    clinet->moveToThread(thread);
    thread->start();
    QTimer::singleShot(3000,clinet,&StaClient::freshDevWhenConnect);
    emit updateConnectInfoDialog();
}

void UserClientManager::writeToSocketErr(qintptr id)
{
    /// @date: 2025.08.06 change by mahg
    /// @brief:改为使用map，防止生成空指针

    try{
        auto p=userClientList.at(id);
        {
        std::unique_lock<std::shared_mutex> lock(userClientListPortect);
        userClientList.erase(id);
        }
        QMetaObject::invokeMethod(p,"quit");
    }
    catch(std::out_of_range){

    }
}


void UserClientManager::recievedFrameFromDev(qintptr userid, PLPChMessage msgList)
{
    try{
        std::shared_lock<std::shared_mutex> lock(userClientListPortect);
        auto p=userClientList.at(userid);
        if(p)
        {
            for(auto&msg : *msgList )
            {
                p->sendFrameToUser(msg);
            }
        }
    }
    catch(std::out_of_range)
    {

    }
}

void UserClientManager::recieveCommnadAnswerFromDev(qintptr userid,PChMessage msg)
{
    try{
        std::shared_lock<std::shared_mutex> lock(userClientListPortect);
        auto  cl=userClientList.at(userid);
        if(cl)
            cl->sendFrameToUser(msg);
    }
    catch(std::out_of_range)
    {

    }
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
    }
    userClientList.clear();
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
        qintptr socketId=userClient.first;
        QStringList portList=userClient.second->getListenPortList();
        infomp[socketId]=portList;
    }
}

void UserClientManager::userClientDisconnect(qintptr id)
{
    try{
        auto p=userClientList.at(id);
        {
        std::unique_lock<std::shared_mutex> lock(userClientListPortect);
        userClientList.erase(id);
        }
        QMetaObject::invokeMethod(p,"quit");
    }
    catch(std::out_of_range){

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
