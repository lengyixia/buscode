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
    tcpSocket->setSocketDescriptor(socketDescriptor);
    m_sAddress = tcpSocket->peerAddress().toString() + ":" + QString::number(tcpSocket->peerPort());
    connect(tcpSocket, &QTcpSocket::readyRead, this, &StaClient::dataRecived);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &StaClient::disconnetced);

    writeThread=std::thread(&StaClient::sendBufferToUser,this);
}

StaClient::~StaClient()
{

}

//刷新设备
void StaClient::getAllAvaPorts()
{
    QByteArray arr;
    QMetaObject::invokeMethod(devCommManager,"getAllAvailblePorts",
                              Qt::BlockingQueuedConnection,
                              Q_ARG(QByteArray&,arr));
    sendPortListToUser(arr);
}

void StaClient::getAllDeviceNames()
{
    QByteArray arr;
    QMetaObject::invokeMethod(devCommManager,"getAllDevice",
                              Qt::BlockingQueuedConnection,
                              Q_ARG(QByteArray&,arr));
    sendDeviceListToUser(arr);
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

void StaClient::stopWorkByUser()
{
    {
        std::unique_lock lock(writeMutex);
        sendToUserEnable=false;
    }
    writeCv.notify_all();
    if(writeThread.joinable())
        writeThread.join();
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
}



void StaClient::proFinishClose()
{
    {
        std::unique_lock lock(writeMutex);
        sendToUserEnable=false;
    }
    needSend.store(true);
    writeCv.notify_all();
    if(writeThread.joinable())
        writeThread.join();
    tcpSocket->disconnect();
    delete tcpSocket;
    qDebug()<<"close socket:"<<socketDicription;
}

void StaClient::sendPortListToUser(const QByteArray &arr)
{
    if(!sendToUserEnable)
        return;
    QByteArray txarr;
    UserCommProtocol::packedFuncData(OnlyToIengine,RequestPort,arr,txarr);

    TxBuffer.enqueue(std::move(txarr));
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
}

void StaClient::sendDeviceListToUser(const QByteArray &arr)
{
    if(!sendToUserEnable)
        return;
    QByteArray txarr;
    UserCommProtocol::packedFuncData(OnlyToIengine,RequestDevice,arr,txarr);
    TxBuffer.enqueue(std::move(txarr));
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
}

void StaClient::sendFrameToUser(PChMessage msg)
{
    if(!sendToUserEnable)
        return;
    QByteArray txarr;
    txarr.reserve(1024);
    UserCommProtocol::packedDataToUser(msg,txarr);
    TxBuffer.enqueue(std::move(txarr));
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
}

void StaClient::sendFramesToUser(PLPChMessage list)
{
    if(!sendToUserEnable)
        return;
    QByteArray txarr;
    txarr.reserve(4096);
    for(int i=0;i<list->size();i++)
    {
        UserCommProtocol::packedDataToUser(list->at(i),txarr);
    }
    TxBuffer.enqueue(std::move(txarr));
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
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
    dataToTx.reserve(4096);
    for(auto& msgdata:msg){
        UserCommProtocol::packedSomeIpDataToUser(msgdata->data,dataToTx);
    }
    TxBuffer.enqueue(std::move(dataToTx));
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
}

void StaClient::sendBufferToUser()
{
    moodycamel::ConsumerToken ctok(TxBuffer);
    int dequeNum=0;
    for(;;)
    {
        if((dequeNum=TxBuffer.try_dequeue_bulk(ctok,vecTx.begin(),1000))>0)
        {
            for(int i=0;i<dequeNum;i++)
            {
                auto& txToUserArr=vecTx.at(i);
                int nums=send(socketDicription,txToUserArr.data(),txToUserArr.size(),0);
                if(nums!=txToUserArr.size()) //写入错误
                {
                    stopWorkByUser();
                    return;
                }
                else
                {
                    QLOG_TRACE()<<
                        QString("Tx data to User[%2]:%1")
                            .arg(QString(txToUserArr.toHex(' ')))
                            .arg(socketDicription);
                }
            }

            continue;
        }
        std::unique_lock<std::mutex> lock(writeMutex);
        if(!sendToUserEnable)
        {
            break;
        }
        writeCv.wait(lock,[this](){return needSend.load(std::memory_order_acq_rel);});
        needSend.store(false,std::memory_order_relaxed);
    }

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




