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
    QList<PByteArr> ret;
    UserCommProtocol::analysisDataFromUser(mRxBufer,ret);
    PLPChMessage msgList=std::make_shared<LPChMessage>();
    for(auto& by:ret)
    {
        if(by->size()<2)
            continue;
        Function func=(Function)by->at(0);
        switch (func) {
        case ToDevice:
        case ToPort:
        {
            QString name(by->data()+1);
            by->remove(0,name.size()+2/*2为func字节和字符串后的空字节*/);
            PChMessage msg;
            if(Q_LIKELY(USERMANAGER->tryGetMsg(msg))) //优先从池子中申请
            {
                msg->userid=q->myClientId;
                msg->name=std::move(name);
                msg->data=std::move(*by);
            }
            else
            {
                msg=std::make_shared<ChMessage>(q->myClientId,std::move(name),std::move(*by));
            }

            msgList->append(msg);
        }
            break;

        case OnlyToIengine:
        {
            IEngFunction ifuc=(IEngFunction)by->at(1);
            switch (ifuc) {
            case RequestPort:
                q->getAllAvaPorts();
                break;
            case RequestDevice:
                q->getAllDeviceNames();
                break;
            case AddListenPort:
            {
                by->remove(0,2);
                QString name(*by);
                q->addConnectAlias(name);
            }
                break;
            case RmListenPort:
            {
                by->remove(0,2);
                QString name(*by);
                q->removeConnectAlias(name);
            }
                break;
            case EnableHighSpeedMode:
            {
                by->remove(0,2);
                QString name(*by);
                q->setHighSped(name,true);
            }
                break;
            case DisableHighSpeedMode:
            {
                by->remove(0,2);
                QString name(*by);
                q->setHighSped(name,false);
            }
                break;
            case SetWorkMode:
            {
                by->remove(0,2);
                q->setWorkMode(StaClient::ClientWorkMode(by->at(0)));
            }
            break;
            case SomeIpData:
            {
                by->remove(0,2); //someip SDK发送来的Someip数据
                PChMessage msg;
                if(Q_LIKELY(USERMANAGER->tryGetMsg(msg))) //优先从池子中申请
                {
                    msg->userid=q->myClientId;
                    msg->name="";
                    msg->data=std::move(*by);
                }
                else
                {
                    msg=std::make_shared<ChMessage>(q->myClientId,QString(""),std::move(*by));
                }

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
            emit q->SendMessageToDev(msgList);
        else
            emit q->recvSomeIpDataMsg(msgList);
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

StaClient::StaClient(qintptr socketDescriptor, QObject *parent)
    :QTcpSocket(parent),d_ptr(new StaClientPrivate(this)),myClientId(socketDescriptor),
    TxBuffer(MAX_TX_BUFFER_SIZE),vecTx(1000)
{
    txToUserArr.reserve(8192);
    setSocketDescriptor(socketDescriptor);
    d_ptr->init(socketDescriptor);

    sendToUserDlay=new QTimer(this);
    /// @date: 2024.10.30 change by mahg
    /// @brief:测试实时性，由10改为0
    /// @date: 2024.11.12 change by mahg
    /// @brief:发现改为0，无数据时占用CPU过高，改为动态调整时钟，SDK中添加一个接口，由用户来启用高性能模式
    sendToUserDlay->start(20);
    sendToUserDlay->callOnTimeout(this,&StaClient::sendBufferToUser);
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

void StaClient::writeFrame(const QByteArray &data)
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
    sendToUserDlay->setInterval(enable?0:20);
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
}

void StaClient::quit()
{
    sendBufferToUser();
    sendToUserDlay->stop();
    sendToUserDlay->deleteLater();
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
    writeFrame(txarr);
}

void StaClient::sendDeviceListToUser(const QByteArray &arr)
{
    QByteArray txarr;
    UserCommProtocol::packedDataToUser(OnlyToIengine,RequestDevice,arr,txarr);
    writeFrame(txarr);
}

void StaClient::sendFrameToUser(PChMessage msg)
{   
    TxBuffer.enqueue(std::move(msg));
    checkTxBufferSize();
}

QStringList StaClient::getListenPortList()
{
    return listenPortList;
}

void StaClient::sendBufferToUser()
{
    int num=0;
    while((num=TxBuffer.try_dequeue_bulk(vecTx.begin(),1000))>0)
    {
#ifdef TEST_USB_PERFERMENCE
        allWillTxSize+=num;
        qDebug()<<"tx to user frames:"<<allWillTxSize;
#endif
        for(int i=0;i<num;i++)
        {
            UserCommProtocol::packedDataToUser(vecTx[i],txToUserArr);
        }
        writeFrame(txToUserArr);
        txToUserArr.clear();
    }
}

void StaClient::addConnectAlias(const QString & name)
{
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




