#include "udpbackend.h"
#include <QCoreApplication>
#include <QThread>
#include <QElapsedTimer>
#include <QNetworkDatagram>
#include <QTimer>
#include <QDateTime>
#include "userclientmanager.h"
#include "QsLog.h"

std::atomic_int UDPBackend::serverport=10777;
UDPBackend::UDPBackend(QString &devName, const QString &addr, int port, QObject *parent)
    :CANConnection(devName,parent,UDP_MAX_PACK_SIZE_WRITE_TO_DEV),rxBuffer(RXBUFFERHEAD+RXBUFFERBODY+RXBUFFERHEAD,'\0')
    ,timeout{0,0}/*设置select不堵塞*/
{
    memset(&addr_dev,0,sizeof(addr_dev));
    addr_dev.sin_family=AF_INET;
    addr_dev.sin_port=htons(port);
    addr_dev.sin_addr.S_un.S_addr=inet_addr(addr.toStdString().c_str());
   /// @date: 2023.09.12 change by mahg
   /// @brief:UDP 3 毫秒 发送一次
   readUdpTimer=new QTimer(this);

   readUdpTimer->callOnTimeout(this,[&](){
       if(!openState)
           return;

       fd_set fds;
       FD_ZERO(&fds);
       FD_SET(sockServer, &fds);
       int ret = select(sockServer + 1, &fds, NULL, NULL, &timeout);
       if(ret>0)
           {
           int bytesRecved=recv(sockServer,rxBuffer.data()+RXBUFFERHEAD,RXBUFFERBODY,0);
           if(bytesRecved>0)
           {
#ifdef TEST_USB_PERFERMENCE
               allRecvBytes+=bytesRecved;
               qDebug()<<QDateTime::currentMSecsSinceEpoch()<<bytesRecved<<allRecvBytes;
#endif
               QLOG_INFO()<<QString("UDP[%1] recv data:%2").arg(connectName,QString(QByteArray(rxBuffer.data()+RXBUFFERHEAD,bytesRecved).toHex(' ')));
               PBList list(new QList<PByteArr>());
               int leftsize=lastLeft.size();
               int coeff=RXBUFFERHEAD;
               if(leftsize&&leftsize<=RXBUFFERHEAD) //上次解析有遗留的数据
               {
                   coeff-=leftsize;
                   bytesRecved+=leftsize;
                   memcpy(rxBuffer.data()+coeff,lastLeft.data(),leftsize);
               }
               procRXChar(rxBuffer,coeff,bytesRecved,*list,lastLeft);

#ifdef TEST_USB_PERFERMENCE
               allRecvFrames+= list->size();
               qDebug()<<"all recvFrames:"<<allRecvFrames;
#endif
               emit recievedFrameData(list);
           }
           else
           {
               int error=  WSAGetLastError();
               QLOG_ERROR()<<QString("UDP[%1] recv error:%2").arg(connectName).arg(error);
           }
       }
        else if (ret == 0) {

            QLOG_DEBUG()<<QString("UDP[%1] select recv timeout").arg(connectName);

        } else
       {
         int error=  WSAGetLastError();
         QLOG_ERROR()<<QString("UDP[%1] select recv error:%2").arg(connectName).arg(error);
       }

   });
   readUdpTimer->start(2);
}

UDPBackend::~UDPBackend()
{

}

int UDPBackend::open()
{
   int ret=openWinUdpSocket();
   if(ret<0)
       return ret;
   startAutoRead();
   return 0;
}

// response maybe not start with a full frame end
QByteArray UDPBackend::getResponse(const QByteArray &prefixTag, QByteArray &rxData)
{
    if(!rxData.startsWith(prefixTag))
        return QByteArray();
    else
    {
        rxData.remove(0,2);
    }
    return rxData.trimmed();
}

int UDPBackend::openWinUdpSocket()
{
    sockServer = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sockServer == INVALID_SOCKET)
    {
        printf("Failed socket() \n");
        return -1;
    }
    //设置UDP接收缓冲区大小
    int bufferSize = 1024 * 1024*10; // 设置为1MB
    setsockopt(sockServer, SOL_SOCKET, SO_RCVBUF, (char*)&bufferSize, sizeof(bufferSize));

//    //设置超时
//    int timeout=1;
//    setsockopt(sockServer, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));

    while(!openState){
        SOCKADDR_IN addr_Server; //服务器的地址等信息
        memset(&addr_Server,0,sizeof(SOCKADDR_IN));
        addr_Server.sin_family = AF_INET;
        addr_Server.sin_port = htons(serverport++);
        addr_Server.sin_addr.S_un.S_addr = INADDR_ANY;
        if (bind(sockServer, (SOCKADDR*)&addr_Server, sizeof(addr_Server)) == 0)
        {//服务器与本地地址绑定
            openState=true;
            return 0;
        }

        if(serverport>=65535)
        {
          serverport=10777;
          printf("Failed socket() %d \n", WSAGetLastError());
          return -1;
        }
    }
    return  -1;
}

void UDPBackend::sendPackedDataToDev()
{

    QByteArray arr;
    while(true)
    {
        QByteArray txdata;
        while(dataToTxDev.try_dequeue(arr))
        {
          txdata.append(arr);
        }
        if(!txdata.isEmpty())
        {
            write(txdata);
          // QMetaObject::invokeMethod(this,"write",Q_ARG(QByteArray,std::move(txdata)));
        }
        if(!sendEnable)
        {
          break;
        }
        QThread::msleep(3);
    }
}

void UDPBackend::readPendingDatagrams()
{
    if(!openState)
        return;
    int bytesRecved=recvfrom(sockServer,rxBuffer.data()+RXBUFFERHEAD,RXBUFFERBODY,0,nullptr,nullptr);
    if(bytesRecved>0)
    {
#ifdef TEST_USB_PERFERMENCE
        allRecvBytes+=bytesRecved;
        qDebug()<<QDateTime::currentMSecsSinceEpoch()<<bytesRecved<<allRecvBytes;
#endif
        QLOG_INFO()<<QString("UDP[%1] recv data:%2").arg(connectName,QString(QByteArray(rxBuffer.data()+RXBUFFERHEAD,bytesRecved).toHex(' ')));
        PBList list(new QList<PByteArr>());
        int leftsize=lastLeft.size();
        int coeff=RXBUFFERHEAD;
        if(leftsize&&leftsize<=RXBUFFERHEAD) //上次解析有遗留的数据
        {
            coeff-=leftsize;
            bytesRecved+=leftsize;
            memcpy(rxBuffer.data()+coeff,lastLeft.data(),leftsize);
        }
        procRXChar(rxBuffer,coeff,bytesRecved,*list,lastLeft);

#ifdef TEST_USB_PERFERMENCE
        allRecvFrames+= list->size();
        qDebug()<<"all recvFrames:"<<allRecvFrames;
#endif
        emit recievedFrameData(list);
    }
}

void UDPBackend::recvAndAnalysisRxData()
{
    while(analysisEnable)
    {
        readPendingDatagrams();

        /// @date: 2024.04.18 change by mahg
        /// @brief:mahg添加
        QThread::msleep(15);
    }
}

int UDPBackend::close()
{
    sendEnable=false;
    writeCv.notify_all();
    if(writeThread)
    {
        writeThread->wait();
        writeThread->deleteLater();
        writeThread= nullptr;
    }
    readUdpTimer->stop();
    readUdpTimer->deleteLater();
    stopAutoRead();
    return 0;
}

int UDPBackend::write(const QByteArray &arr)
{
    if(!openState)
        return -1;
    int num=sendto(sockServer,arr.data(),arr.size(),0,(SOCKADDR*)&addr_dev,sizeof(SOCKADDR));
        if(num==arr.size())
        {
            QLOG_INFO() << QObject::tr("UDP[%1] tx data:%2").arg(connectName,QString(arr.toHex(' ')));
        }
        else
        {
            int error=  WSAGetLastError();
            QLOG_ERROR()<<QString("UDP[%1] write error:%2").arg(connectName).arg(error);
        }
    return arr.size();
}

int UDPBackend::readAll(QByteArray &)
{
     return 0;
}

void UDPBackend::startAutoRead()
{
    //开始数据处理线程
    // analysisEnable=true;
    // analysisThread=QThread::create(&UDPBackend::recvAndAnalysisRxData,this);
    // analysisThread->start(QThread::HighPriority);

}

void UDPBackend::stopAutoRead()
{
    if(requestDevInfoTime)
    {
        requestDevInfoTime->stop();
        requestDevInfoTime->deleteLater();
        requestDevInfoTime=nullptr;
    }
    //结束数据处理线程
    analysisEnable=false;
    if(analysisThread)
    {
        analysisThread->wait(3000);
        analysisThread->deleteLater();
        analysisThread=nullptr;
    }
    openState=false;
    closesocket(sockServer);
}

void UDPBackend::requestDeviceName()
{
    qDebug()<<"UDP Not need requestDeviceName!";
}

void UDPBackend::requestDeviceInfo()
{
    requestDevInfoTime=new QTimer(this);
    requestDevInfoTime->callOnTimeout(this,
       [&](){
              if(getDevPortListResult&&getFiremVersionResult)
                    {
                       requestDevInfoTime->stop();
                       requestDevInfoTime->deleteLater();
                       requestDevInfoTime=nullptr;
                       return;
                     }
                     if(!getFiremVersionResult)
                          requestDeviceFirmWare();
                      if(!getDevPortListResult)
                             requestPowerList();
                                      });
    requestDevInfoTime->start(500);
    setDeviceTime();
}


