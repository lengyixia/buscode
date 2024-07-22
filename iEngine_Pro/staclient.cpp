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
            CANCon::Connect_Type tp=CANCon::Connect_Type(by->at(1));
            QString name(by->data()+2);
            by->remove(0,name.size()+1+2);
            PChMessage msg;
            if(Q_LIKELY(USERMANAGER->tryGetMsg(msg))) //优先从池子中申请
            {
                msg->userid=q->myClientId;
                msg->cType=tp;
                msg->name=std::move(name);
                msg->data=std::move(*by);
            }
            else
            {
                msg=std::make_shared<ChMessage>(q->myClientId,std::move(name),std::move(*by));
                msg->cType=tp;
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
            default:
                break;
            }
        }

            break;
        default:
            break;
        }
    }
    if(!msgList->isEmpty())
        emit q->SendMessageToDev(msgList);
}

void StaClientPrivate::_q_disconnected()
{
    Q_Q(StaClient);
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
    sendToUserDlay->start(10);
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
    if(isPortChange)
        getAllAvaPorts();
    if(!isBootLoaer)
        getAllDeviceNames();
}




