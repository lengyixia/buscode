#include "staclient.h"
#include "staclient_p.h"
#include "QsLog.h"

#include <QDataStream>
#include <QByteArray>
#include <QHostAddress>
#include <QDebug>

#include "canconnmanager.h"
#include <QDateTime>
#include "userclientmanager.h"
#include "iEngineCommprotocol.h"
#define  MAX_TX_BUFFER_SIZE 20000
#define  OVER_BUFFER_LIMIT_SIZE   1000

StaClientPrivate::StaClientPrivate(StaClient *parent)
    : QObject(parent)
    , q_ptr(parent)
{
}

StaClientPrivate::~StaClientPrivate()
{
}

void StaClientPrivate::init(int sd)
{
    Q_Q(StaClient);

    m_descriptor = sd;
    m_sAddress = q->peerAddress().toString() + ":" + QString::number(q->peerPort());
    QObject::connect(q_ptr, &StaClient::readyRead, this, &StaClientPrivate::_q_dataRecived);
    QObject::connect(q_ptr, &StaClient::disconnected, this, &StaClientPrivate::_q_disconnected);
}

void StaClientPrivate::_q_dataRecived()
{
    Q_Q(StaClient);
    int num=q->bytesAvailable();
    auto snum=mRxBufer.size();
    mRxBufer.resize(num+snum);
    q->read(mRxBufer.data()+snum,num);
    QLOG_TRACE()<<QString("Recv User[%1] data:%2").arg(q->myClientId).arg(QString(mRxBufer.right(num).toHex(' ')));
    //---------------------
    LPChMessage ret;
    UserCommProtocol::analysisDataFromUser(mRxBufer,ret);
    PLPChMessage msgList=std::make_shared<LPChMessage>();
    for(auto& msg:ret)
    {
        auto& by=msg->data;
        if(by.size()<2)
            continue;
        Function func=(Function)by.at(0);
        switch (func) {
        case ToDevice:
        case ToPort:
        {
            QString name(by.data()+1);
            by.remove(0,name.size()+2/*2为func字节和字符串后的空字节*/);
            msg->name=std::move(name);
            msgList->append(msg);
        }
            break;

        case OnlyToIengine:
        {
            IEngFunction ifuc=(IEngFunction)by.at(1);
            switch (ifuc) {
            case RequestPort:
                q->getAllAvaPorts();
                break;
            case RequestDevice:
                q->getAllDeviceNames();
                break;
            case AddListenPort:
            {
                by.remove(0,2);
                QString name(by);
                q->addConnectAlias(name);
            }
                break;
            case RmListenPort:
            {
                by.remove(0,2);
                QString name(by);
                q->removeConnectAlias(name);
            }
                break;
            case EnableHighSpeedMode:
            {
                by.remove(0,2);
                QString name(by);
                q->setHighSped(name,true);
            }
                break;
            case DisableHighSpeedMode:
            {
                by.remove(0,2);
                QString name(by);
                q->setHighSped(name,false);
            }
                break;
            case SetWorkMode:
            {
                by.remove(0,2);
                q->setWorkMode(StaClient::ClientWorkMode(by.at(0)));
            }
            break;
            case SomeIpData:
            {
                msgList->append(msg);
            }
            break;
            default:
                break;
            }
        }
            break;
        default:
            break;
        }
    }
    if(!msgList->isEmpty()){
        if(q->workMode==StaClient::WizbusClient)
            emit q->SendMessageToDev(q->myClientId,std::move(msgList));
        else
            emit q->recvSomeIpDataMsg(std::move(msgList));
    }
}

void StaClientPrivate::_q_disconnected()
{
    Q_Q(StaClient);
    for(auto iter=q->highSpedState.begin();iter!=q->highSpedState.end();iter++)
    {
        if(iter.value())
        {
            emit q->signalSetHighSpeedMode(iter.key(),false);
        }
    }
    emit q->clientDisconnect(m_descriptor);
}

StaClient::StaClient(qintptr socketDescriptor, qintptr timems, QObject *parent)
    :QTcpSocket(parent),d_ptr(new StaClientPrivate(this)),myClientId(socketDescriptor+timems),
    TxBuffer(MAX_TX_BUFFER_SIZE),vecTx(1000),ArrHasRequested(500)
{
    // txToUserArr.reserve(8192);
    setSocketDescriptor(socketDescriptor);
    d_ptr->init(socketDescriptor);

    /// @date: 2025.09.11 change by mahg
    /// @brief:用户反应使用标定时，CPU占有率过高，改为使用独立线程配合条件变量，有数据时发送
    // sendToUserDlay=new QTimer(this);
    /// @date: 2024.10.30 change by mahg
    /// @brief:测试实时性，由10改为0
    /// @date: 2024.11.12 change by mahg
    /// @brief:发现改为0，无数据时占用CPU过高，改为动态调整时钟，SDK中添加一个接口，由用户来启用高性能模式

    // sendToUserDlay->start(20);
    // sendToUserDlay->callOnTimeout(this,&StaClient::sendBufferToUser);

    //改为
    txDataToUserThread=std::thread(&StaClient::sendBufferToUser,this);
    //---------
    detectConnectTime=new QTimer(this);
    detectConnectTime->callOnTimeout(this,[this](){
        QByteArray txarr;
        QByteArray arr;
        arr.append('\0');
        UserCommProtocol::packedDataToUser(OnlyToIengine,SetWorkMode,arr,txarr);
        writeFrame(std::move(txarr));
    });
    detectConnectTime->start(1000);
}

StaClient::~StaClient()
{

}

//刷新设备
void StaClient::getAllAvaPorts()
{
    QByteArray arr;
    QMetaObject::invokeMethod(CANConnManager::instance(),"getAllAvailblePorts",
                              Qt::BlockingQueuedConnection,
                              Q_ARG(QByteArray&,arr));
    sendPortListToUser(arr);
}

void StaClient::getAllDeviceNames()
{
    QByteArray arr;
    QMetaObject::invokeMethod(CANConnManager::instance(),"getAllDevice",
                              Qt::BlockingQueuedConnection,
                              Q_ARG(QByteArray&,arr));
    sendDeviceListToUser(arr);
}

void StaClient::writeFrame(QByteArray data)
{
    if(!isOpen())
        return;
    int nums=this->write(data);
    if(nums!=data.size()) //写入错误
    {
        emit writeToSocketError(myClientId);
    }
    else
    {
    QLOG_TRACE()<<
               QString("Tx data to User[%2]:%1")
                           .arg(QString(data.toHex(' ')))
                           .arg(d_ptr->m_descriptor);
    }
}

void StaClient::writeFrame(PByteArr data)
{
    if(!isOpen())
        return;
    int nums=this->write(*data);
    if(nums!=data->size()) //写入错误
    {
        emit writeToSocketError(myClientId);
    }
    else
    {
        QLOG_TRACE()<<
            QString("Tx data to User[%2]:%1")
                .arg(QString(data->toHex(' ')))
                .arg(d_ptr->m_descriptor);
    }

    ArrHasRequested.enqueue(std::move(data));
}

void StaClient::checkTxBufferSize()
{
    while(TxBuffer.size_approx()>MAX_TX_BUFFER_SIZE+OVER_BUFFER_LIMIT_SIZE)
    {
        std::vector<PChMessage> throwAway(OVER_BUFFER_LIMIT_SIZE);
        int num=TxBuffer.try_dequeue_bulk(throwAway.begin(),OVER_BUFFER_LIMIT_SIZE);
        QLOG_ERROR()<<QString("tx to User %1 is full,throw away %2 pieces").
                        arg(myClientId).
                        arg(num);

    }
}

void StaClient::setHighSped(const QString &str, bool enable)
{
    // sendToUserDlay->setInterval(enable?0:20);
    bool lastState=highSpedState.value(str,false);
    if(lastState)
    {
        if(!enable)
            emit signalSetHighSpeedMode(str,false);
    }
    if(!lastState)
    {
        if(enable)
            emit signalSetHighSpeedMode(str,true);
    }
    highSpedState[str]=enable;
    for(auto& state:highSpedState)
        if(state)
        {
            isHighSped=true;
            return;
        }
    isHighSped=false;
}

void StaClient::quit()
{
    /// @date: 2025.09.11 change by mahg
    /// @brief:发送放在单独线程
    // sendBufferToUser();
    // sendToUserDlay->stop();
    // sendToUserDlay->deleteLater();
    sendEnable=false;
    newDevDataCome.store(true,std::memory_order_release);
    txDataCv.notify_all();
    if(txDataToUserThread.joinable())
        txDataToUserThread.join();

    detectConnectTime->stop();
    detectConnectTime->deleteLater();
    QList<PortClient> list;
    for(auto& port:listenPortList)
        list<<qMakePair(port,myClientId);
    emit portRemoved(list);
    this->close();
    emit finishWork();
}

void StaClient::sendPortListToUser(const QByteArray &arr)
{
    QByteArray txarr;
    UserCommProtocol::packedDataToUser(OnlyToIengine,RequestPort,arr,txarr);
    writeFrame(std::move(txarr));
}

void StaClient::sendDeviceListToUser(const QByteArray &arr)
{
    QByteArray txarr;
    UserCommProtocol::packedDataToUser(OnlyToIengine,RequestDevice,arr,txarr);
    writeFrame(std::move(txarr));
}

void StaClient::sendFrameToUser(PChMessage msg)
{   
    TxBuffer.enqueue(std::move(msg));
    checkTxBufferSize();
    if(isHighSped)
    {
        newDevDataCome.store(true,std::memory_order_release);
        txDataCv.notify_all();
    }
}

void StaClient::sendFrameToUser(PLPChMessage list)
{
    TxBuffer.enqueue_bulk(list->begin(),list->size());
    checkTxBufferSize();
    if(isHighSped) //如果是高性能模式立即通知发送
    {
        newDevDataCome.store(true,std::memory_order_release);
        txDataCv.notify_all();
    }
}

QStringList StaClient::getListenPortList()
{
    return listenPortList;
}

void StaClient::sendSomeIpDataToWizbus(LPChMessage &msg)
{
    QByteArray dataToTx;
    for(auto& msgdata:msg){
        UserCommProtocol::packedSomeIpDataToUser(msgdata->data,dataToTx);
        if(msgdata.use_count()==1)
            UserClientManager::instance()->tryPushMsg(msgdata);
    }
    writeFrame(std::move(dataToTx));
}

void StaClient::sendBufferToUser()
{
    /// @date: 2025.09.11 change by mahg
    /// @brief:改为单线程发送，满足条件才返回
//     int num=0;
//     while((num=TxBuffer.try_dequeue_bulk(vecTx.begin(),1000))>0)
//     {
// #ifdef TEST_USB_PERFERMENCE
//         allWillTxSize+=num;
//         qDebug()<<"tx to user frames:"<<allWillTxSize;
// #endif
//         for(int i=0;i<num;i++)
//         {
//             UserCommProtocol::packedDataToUser(vecTx[i],txToUserArr);
//         }
//         writeFrame(txToUserArr);
//         txToUserArr.clear();
//     }

    //改为
    int num=0;
    int sz=vecTx.size();
    PByteArr arr;
    while(true)
    {
        if((num=TxBuffer.try_dequeue_bulk(vecTx.begin(),sz))>0)
        {
            if(Q_LIKELY(ArrHasRequested.try_dequeue(arr)))
                arr->clear();
            else
            {
                arr.reset(new QByteArray);
                arr->reserve(8192);
            }

            for(int i=0;i<num;i++)
            {
                UserCommProtocol::packedDataToUser(vecTx[i],*arr);
            }
            QMetaObject::invokeMethod(this,"writeFrame",
                                      Qt::QueuedConnection,
                                      Q_ARG(PByteArr,
                                      std::move(arr)));

            continue;
        }
        if(!sendEnable) //结束发送
            return;
        std::mutex mutex;
        std::unique_lock<std::mutex> lock(mutex);
        if(txDataCv.wait_for(lock,std::chrono::milliseconds(20),[this](){
            return newDevDataCome.load(std::memory_order_acquire);
            }))
        {
            //谓词返回true
            newDevDataCome.store(false,std::memory_order_release);
        }
    }
}

void StaClient::addConnectAlias(const QString & name)
{
    QLOG_INFO()<<QString("User [%1] add listen port:%2").arg(myClientId).arg(name);
    if(name.isEmpty())
        return;
    if(listenPortList.contains(name))
        return;
    listenPortList<<name;
    emit portAdded(name,myClientId);
}

void StaClient::removeConnectAlias(const QString & name)
{
    if(!listenPortList.contains(name))
        return;
    listenPortList.removeOne(name);
    QList<PortClient> list;
    list<<qMakePair(name,myClientId);
    emit portRemoved(list);
}


qintptr StaClient::getClientSocketDescriptor() const
{
    return d_ptr->m_descriptor;
}

QString StaClient::getClientAddress() const
{
    return d_ptr->m_sAddress;
}

bool StaClient::ifIsMyId(qintptr id) const
{
    return myClientId==id;
}

void StaClient::freshDevWhenConnect()
{
    freshDeviceInfo(true,false);
}

void StaClient::freshDeviceInfo(bool isPortChange,bool isBootLoaer)
{
    if(!isBootLoaer)
        getAllDeviceNames();
    if(isPortChange)
        getAllAvaPorts();
}




