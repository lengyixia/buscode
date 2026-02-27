#include "staclient.h"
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


StaClient::StaClient(qintptr socketDescriptor, quint64 clinetId, QObject *parent)
    :QObject(parent),myClientId(clinetId),socketDicription(socketDescriptor),
    TxBuffer(MAX_TX_BUFFER_SIZE),vecTx(1000),tcpSocket(new QTcpSocket(this))
{
    txToUserArr.reserve(8192);
    tcpSocket->setSocketDescriptor(socketDescriptor);
    m_sAddress = tcpSocket->peerAddress().toString() + ":" + QString::number(tcpSocket->peerPort());
    connect(tcpSocket, &QTcpSocket::readyRead, this, &StaClient::dataRecived);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &StaClient::disconnetced);


    sendToUserDlay=new QTimer(this);
    sendToUserDlay->start(20);
    sendToUserDlay->callOnTimeout(this,&StaClient::sendBufferToUser);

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
    QMetaObject::invokeMethod(devCommManager.get(),"getAllAvailblePorts",
                              Qt::BlockingQueuedConnection,
                              Q_ARG(QByteArray&,arr));
    sendPortListToUser(arr);
}

void StaClient::getAllDeviceNames()
{
    QByteArray arr;
    QMetaObject::invokeMethod(devCommManager.get(),"getAllDevice",
                              Qt::BlockingQueuedConnection,
                              Q_ARG(QByteArray&,arr));
    sendDeviceListToUser(arr);
}

void StaClient::writeFrame(QByteArray data)
{
    if(!tcpSocket->isOpen())
        return;
    int nums=tcpSocket->write(data);
    if(nums!=data.size()) //写入错误
    {
        stopWorkByUser();
    }
    else
    {
    QLOG_TRACE()<<
               QString("Tx data to User[%2]:%1")
                           .arg(QString(data.toHex(' ')))
                           .arg(socketDicription);
    }
}

void StaClient::writeFrame(PByteArr data)
{
    if(!tcpSocket->isOpen())
        return;
    int nums=tcpSocket->write(*data);
    if(nums!=data->size()) //写入错误
    {
        stopWorkByUser();
    }
    else
    {
        QLOG_TRACE()<<
            QString("Tx data to User[%2]:%1")
                .arg(QString(data->toHex(' ')))
                .arg(socketDicription);
    }
}

void StaClient::dataRecived()
{
    int num=tcpSocket->bytesAvailable();
    auto snum=mRxBufer.size();
    mRxBufer.resize(num+snum);
    tcpSocket->read(mRxBufer.data()+snum,num);
    QLOG_TRACE()<<QString("Recv User[%1] data:%2").arg(socketDicription).arg(QString(mRxBufer.right(num).toHex(' ')));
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
                getAllAvaPorts();
                break;
            case RequestDevice:
                getAllDeviceNames();
                break;
            case AddListenPort:
            {
                by.remove(0,2);
                QString name(by);
                addConnectAlias(name);
            }
            break;
            case RmListenPort:
            {
                by.remove(0,2);
                QString name(by);
                removeConnectAlias(name);
            }
            break;
            case EnableHighSpeedMode:
            {
                by.remove(0,2);
                QString name(by);
                setHighSped(name,true);
            }
            break;
            case DisableHighSpeedMode:
            {
                by.remove(0,2);
                QString name(by);
                setHighSped(name,false);
            }
            break;
            case SetWorkMode:
            {
                by.remove(0,2);
                setWorkMode(StaClient::ClientWorkMode(by.at(0)));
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
        if(workMode==StaClient::WizbusClient)
            devCommManager->UserSendMessageToDev(myClientId,std::move(msgList));
        else
            userClientMng->sendSomeIpDataToWizbusSDK(std::move(msgList));
    }
}

void StaClient::disconnetced()
{
    for(auto iter=highSpedState.begin();iter!=highSpedState.end();iter++)
    {
        if(iter.value())
        {
            emit signalSetHighSpeedMode(iter.key(),false);
        }
    }
    stopWorkByUser();

}

void StaClient::checkTxBufferSize()
{
    while(TxBuffer.size_approx()>MAX_TX_BUFFER_SIZE+OVER_BUFFER_LIMIT_SIZE)
    {
        std::vector<PChMessage> throwAway(OVER_BUFFER_LIMIT_SIZE);
        int num=TxBuffer.try_dequeue_bulk(throwAway.begin(),OVER_BUFFER_LIMIT_SIZE);
        QLOG_ERROR()<<QString("tx to User %1 is full,throw away %2 pieces").
                        arg(socketDicription).
                        arg(num);

    }
}

void StaClient::stopWorkByUser()
{

    sendToUserEnable=false;
    sendToUserDlay->stop();
    delete sendToUserDlay;

    detectConnectTime->stop();
    delete detectConnectTime;

    QList<PortClient> list;
    for(auto& port:listenPortList)
        list<<qMakePair(port,myClientId);
    userClientMng->removeLinkPort(list);
    emit willFinishByUser(myClientId);

}

void StaClient::setHighSped(const QString &str, bool enable)
{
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



void StaClient::proFinishClose()
{
    sendToUserEnable=false;
    sendToUserDlay->stop();
    delete sendToUserDlay;

    detectConnectTime->stop();
    delete detectConnectTime;
    tcpSocket->disconnect();
    delete tcpSocket;
    qDebug()<<"close socket:"<<socketDicription;
}

void StaClient::sendPortListToUser(const QByteArray &arr)
{
    if(!sendToUserEnable)
        return;
    QByteArray txarr;
    UserCommProtocol::packedDataToUser(OnlyToIengine,RequestPort,arr,txarr);
    writeFrame(std::move(txarr));
}

void StaClient::sendDeviceListToUser(const QByteArray &arr)
{
    if(!sendToUserEnable)
        return;
    QByteArray txarr;
    UserCommProtocol::packedDataToUser(OnlyToIengine,RequestDevice,arr,txarr);
    writeFrame(std::move(txarr));
}

void StaClient::sendFrameToUser(PChMessage msg)
{
    if(!sendToUserEnable)
        return;
    TxBuffer.enqueue(std::move(msg));
    checkTxBufferSize();
    if(isHighSped)
    {
        WriteState e=WriteOver;
        WriteState s=HasNewDataToWrite;
        if(writeState.compare_exchange_strong(e,s,std::memory_order_release))
        {
            QMetaObject::invokeMethod(this,"sendBufferToUser");
            return;
        }
        writeState.store(HasNewDataToWrite,std::memory_order_release);
    }
}

void StaClient::sendFrameToUser(PLPChMessage list)
{
    if(!sendToUserEnable)
        return;
    TxBuffer.enqueue_bulk(list->begin(),list->size());
    checkTxBufferSize();
    if(isHighSped)
    {
        WriteState e=WriteOver;
        WriteState s=HasNewDataToWrite;
        if(writeState.compare_exchange_strong(e,s,std::memory_order_release))
        {
            QMetaObject::invokeMethod(this,"sendBufferToUser");
            return;
        }
        writeState.store(HasNewDataToWrite,std::memory_order_release);
    }
}

QStringList StaClient::getListenPortList()
{
    return listenPortList;
}

void StaClient::sendSomeIpDataToWizbus(LPChMessage &msg)
{
    if(!sendToUserEnable)
        return;
    QByteArray dataToTx;
    for(auto& msgdata:msg){
        UserCommProtocol::packedSomeIpDataToUser(msgdata->data,dataToTx);
        if(msgdata.use_count()==1)
            userClientMng->tryPushMsg(msgdata);
    }
    writeFrame(std::move(dataToTx));
}

void StaClient::sendBufferToUser()
{
         sendToUserDlay->stop();
         writeState.store(Writing,std::memory_order_release);
         int num=0;
Sending: while((num=TxBuffer.try_dequeue_bulk(vecTx.begin(),1000))>0)
         {
             for(int i=0;i<num;i++)
             {
                 UserCommProtocol::packedDataToUser(vecTx[i],txToUserArr);
             }
             writeFrame(txToUserArr);
             txToUserArr.clear();
         }
         WriteState e=Writing;
         WriteState s=WriteOver;
    //当前值还为Writing时，说明在发送期间没有数据到来,标志位置为WriteOver，并返回
        if(writeState.compare_exchange_strong(e,s,std::memory_order_release))
        {
            if(sendToUserEnable)
                sendToUserDlay->start();
            return;
        }

        //有数据到来
        writeState.store(Writing,std::memory_order_relaxed);
        //再开始发送一次
        goto Sending;
}

void StaClient::addConnectAlias(const QString & name)
{
    QLOG_INFO()<<QString("User [%1] add listen port:%2").arg(socketDicription).arg(name);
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
    userClientMng->removeLinkPort(list);
}


qintptr StaClient::getClientSocketDescriptor() const
{
    return socketDicription;
}

QString StaClient::getClientAddress() const
{
    return m_sAddress;
}

bool StaClient::ifIsMyId(quint64 id) const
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




