#include "staclient.h"
#include "QsLog.h"

#include <QDataStream>
#include <QByteArray>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <QDateTime>

#include "canconnmanager.h"

#include "userclientmanager.h"
#include "iEngineCommprotocol.h"
#define  MAX_TX_BUFFER_SIZE 20000
#define  OVER_BUFFER_LIMIT_SIZE   1000


StaClient::StaClient(qintptr socketDescriptor, quint64 clinetId, int port, QObject *parent)
    :QObject(parent),myClientId(clinetId),socketDicription(socketDescriptor),
    TxBuffer(MAX_TX_BUFFER_SIZE),vecTx(1000),sport(port)
{

    writeThread=std::thread(&StaClient::sendBufferToUser,this);
    readThread=std::thread(&StaClient::readSocketData,this);
}

StaClient::~StaClient()
{
    if(readThread.joinable())
        readThread.join();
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


void StaClient::readSocketData()
{
    int bytesReadOneTime=4096;
    for(;;)
    {
        auto snum=mRxBufer.size();
        mRxBufer.resize(bytesReadOneTime+snum);
        int readNum=recv(socketDicription,mRxBufer.data()+snum,bytesReadOneTime,0);
        if(readNum<=0)//关闭或出错
        {
            disconnetced();
            return;
        }
        mRxBufer.resize(snum+readNum);
        QLOG_TRACE()<<QString("Recv User[%1] data:%2").arg(socketDicription).arg(QString(mRxBufer.right(readNum).toHex(' ')));
        UserSendDataArray ret;
        ret.reserve(1024);
        UserCommProtocol::analysisDataFromUser(mRxBufer,ret);
        UserSendDataMap msgListMap;
        for(auto& by:ret)
        {
            if(by.size()<2)
                continue;
            Function func=(Function)by.at(0);
            switch (func) {
            case ToDevice:
            case ToPort:
            {
                QString name(by.data()+1);
                by.remove(0,name.size()+2/*2为func字节和字符串后的空字节*/);
                msgListMap[name].push_back(std::move(by));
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
                case immdiatelySendMode:
                {
                    by.remove(0,2);
                    QString name(by);
                    setDevSendMode(name,0);
                }
                break;
                case cyclelySendMode:
                {
                    by.remove(0,2);
                    QString name(by);
                    setDevSendMode(name,1);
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
                    msgListMap["someip"].push_back(std::move(by));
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
        if(!msgListMap.empty()){
            if(workMode==StaClient::WizbusClient)
                devCommManager->UserSendMessageToDev(myClientId,msgListMap);
            else
                userClientMng->sendSomeIpDataToWizbusSDK(msgListMap["someip"]);
        }
    }
}

void StaClient::disconnetced()
{
    stopWorkByUser();
}

void StaClient::stopWorkByUser()
{
    {
        std::unique_lock lock(writeMutex);
        if(!socketAvaliable)
            return;
        socketAvaliable=false;
    }

    needSend.store(true);
    writeCv.notify_all();
    if(writeThread.joinable()) //等待写线程关闭
        writeThread.join();
    closesocket(socketDicription);
    QList<PortClient> list;
    for(auto& port:listenPortList)
        list<<qMakePair(port,myClientId);
    userClientMng->removeLinkPort(list);
    emit willFinishByUser(myClientId);
}

void StaClient::setDevSendMode(const QString &str, char mode)
{
    emit signalSetDevSendMode(str,mode);
}



void StaClient::proFinishClose()
{
    {
        std::unique_lock lock(writeMutex);
        socketAvaliable=false;
    }
    needSend.store(true);
    writeCv.notify_all();
    if(writeThread.joinable()) //等待写线程关闭
        writeThread.join();

    closesocket(socketDicription);
    if(readThread.joinable()) //等待读线程关闭
        readThread.join();

    qDebug()<<"close socket:"<<socketDicription;
}

void StaClient::sendPortListToUser(const QByteArray &arr)
{
    if(!socketAvaliable)
        return;
    QByteArray txarr;
    UserCommProtocol::packedFuncData(OnlyToIengine,RequestPort,arr,txarr);

    TxBuffer.enqueue(std::move(txarr));
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
}

void StaClient::sendDeviceListToUser(const QByteArray &arr)
{
    QByteArray txarr;
    UserCommProtocol::packedFuncData(OnlyToIengine,RequestDevice,arr,txarr);
    TxBuffer.enqueue(std::move(txarr));
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
}

void StaClient::sendFrameToUser(const PDeviceMsg& msg)
{
    QByteArray txarr;
    txarr.reserve(1024);
    UserCommProtocol::packedDataToUser(msg,txarr);
    TxBuffer.enqueue(std::move(txarr));
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
}

void StaClient::sendFramesToUser(const LPDeviceMsg &list)
{  
    QByteArray txarr;
    txarr.reserve(4096);
    for(int i=0;i<list.size();i++)
    {
        UserCommProtocol::packedDataToUser(list.at(i),txarr);
    }
    TxBuffer.enqueue(std::move(txarr));
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
}

QStringList StaClient::getListenPortList()
{
    return listenPortList;
}

void StaClient::sendSomeIpDataToWizbus(PSomeIpMsg msg)
{
    QByteArray dataToTx;
    dataToTx.reserve(4096);
    for(auto& msgdata:*msg){
        UserCommProtocol::packedSomeIpDataToUser(msgdata,dataToTx);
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
                    qDebug()<<"tx data to user error!";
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
        if(!socketAvaliable)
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

int StaClient::getClientPort() const
{
    return sport;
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




