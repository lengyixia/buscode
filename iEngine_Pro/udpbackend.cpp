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
UDPBackend::UDPBackend(const ConnectKey &key, const QString &addr, int port, QObject *parent)
    :CANConnection(key,parent,UDP_MAX_PACK_SIZE_WRITE_TO_DEV,5,0),rxBuffer(RXBUFFERHEAD+UDPRXBUFFERBODY+RXBUFFERHEAD,'\0')
    ,timeout{0,0}/*设置select不堵塞*/
{

    memset(&addr_dev,0,sizeof(addr_dev));
    addr_dev.sin_family=AF_INET;
    addr_dev.sin_port=htons(port);
    addr_dev.sin_addr.s_addr=inet_addr(addr.toStdString().c_str());
}

UDPBackend::~UDPBackend()
{

}

int UDPBackend::open()
{
   int ret=openWinUdpSocket();
   if(ret<0)
       return ret;
   requestDeviceInfo();
   // connect(m_WriteTimer,&QTimer::timeout,this,&UDPBackend::PackDataAndSendToDev);
   // m_WriteTimer->start();
   writeThread=std::thread(&UDPBackend::sendUsersDataToDev,this);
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
        addr_Server.sin_addr.s_addr = INADDR_ANY;
        if (bind(sockServer, (SOCKADDR*)&addr_Server, sizeof(addr_Server)) == 0)
        {//服务器与本地地址绑定
            openState=true;
            return 0;
        }

        if(serverport>=65535)
        {
          serverport=10777;
#ifdef __WIN32__
          printf("Failed socket() %d \n", WSAGetLastError());
#elif __linux__
        printf("Failed socket() %d \n", errno);
#endif
          return -1;
        }
    }
    return  -1;
}

void UDPBackend::PackDataAndSendToDev()
{
    QByteArray data;
    QByteArray willTxData;
    willTxData .reserve(maxPackSize);
    while(dataToTxDev.try_dequeue(data))
    {
        bool isSeperate=data.size()>MAX_DATA_LENG;
        char sequce=0;
        while(data.size()>MAX_DATA_LENG)
        {
            QByteArray arr=data.left(MAX_DATA_LENG);
            Wizbus4CommProtocol::packDataToDev(arr,packedVersion,isSeperate,true,sequce);
            data.remove(0,MAX_DATA_LENG);
            sequce++;
            if(willTxData.size()+arr.size()>maxPackSize)
            {
                write(willTxData);
                willTxData.clear();
            }
            willTxData.append(arr);
        }
        Wizbus4CommProtocol::packDataToDev(data,packedVersion,isSeperate,false,sequce);
        if(willTxData.size()+data.size()>maxPackSize)
        {
            write(willTxData);
            willTxData.clear();
        }
        willTxData.append(data);
    }
    if(!willTxData.isEmpty())
        write(willTxData);
}

void UDPBackend::sendUsersDataToDev()
{
    while(true){
        PackDataAndSendToDev();
        if(!sendEnable)
            return;
        std::mutex mutex;
        std::unique_lock lock(mutex);

        if(writeDataCv.wait_for(lock,std::chrono::milliseconds(10),[this](){
                return newUserDataCome.load(std::memory_order_acquire);
            }))
        {
            newUserDataCome.store(false,std::memory_order_release);
        }
    }
}


void UDPBackend::readPendingDatagrams()
{
    if(!openState)
        return;
    int bytesRecved=recvfrom(sockServer,rxBuffer.data()+RXBUFFERHEAD,UDPRXBUFFERBODY,0,nullptr,nullptr);
    if(bytesRecved>0)
    {
#ifdef TEST_USB_PERFERMENCE
        allRecvBytes+=bytesRecved;
        qDebug()<<QDateTime::currentMSecsSinceEpoch()<<bytesRecved<<allRecvBytes;
#endif
        QLOG_INFO()<<QString("UDP[%1] recv data:%2").arg(connectKey.getConnectName(),QString(QByteArray(rxBuffer.data()+RXBUFFERHEAD,bytesRecved).toHex(' ')));
        PLPChMessage list(new LPChMessage());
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
        m_parentDev->recDevData(list);
    }
}

void UDPBackend::recvAndAnalysisRxData()
{
    while(analysisEnable)
    {
        readPendingDatagrams();
    }
}

int UDPBackend::close()
{
    // m_WriteTimer->stop();
    sendEnable=false;
    newUserDataCome.store(true,std::memory_order_release);
    writeDataCv.notify_all();
    if(writeThread.joinable())
        writeThread.join();
    stopAutoRead();
    qInfo()<<QString("close UDP device:%1!").arg(connectKey.getConnectName());
    return 0;
}

int UDPBackend::write(const QByteArray &arr)
{
    if(!openState)
        return -1;
    int num=sendto(sockServer,arr.data(),arr.size(),0,(SOCKADDR*)&addr_dev,sizeof(SOCKADDR));
        if(num==arr.size())
        {
            QLOG_INFO() << QObject::tr("UDP[%1] tx data:%2").arg(connectKey.getConnectName(),QString(arr.toHex(' ')));
        }
        else
        {
#ifdef __WIN32__
            int error=  WSAGetLastError();
#elif __linux__
            int error=  errno;
#endif

            QLOG_ERROR()<<QString("UDP[%1] write error:%2").arg(connectKey.getConnectName()).arg(error);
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
    analysisEnable=true;
    readAndAnalysisThread=QThread::create(&UDPBackend::recvAndAnalysisRxData,this);
    readAndAnalysisThread->start();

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
#ifdef __WIN32__
    closesocket(sockServer);
#elif __linux__
    shutdown(sockServer,SHUT_RD);
#endif
    analysisEnable=false;
    if(readAndAnalysisThread)
    {
        readAndAnalysisThread->wait(3000);
        readAndAnalysisThread->deleteLater();
        readAndAnalysisThread=nullptr;
    }
    openState=false;
#ifdef __WIN32__
    //donothing
#elif __linux__
    ::close(sockServer);
#endif

}

void UDPBackend::requestDeviceName()
{
    qDebug()<<"UDP Not need requestDeviceName!";
}

void UDPBackend::requestDeviceInfo()
{
    if(m_parentDev->getDeviceRunState()==BootLoader)
    {
        requestDeviceFirmWare();
        return;
    }
    requestDevInfoTime=new QTimer(this);
    requestDevInfoTime->callOnTimeout(this,
                                      [&](){
        if(!m_parentDev->getFiremVersionResult)
            requestDeviceFirmWare();
        if(!m_parentDev->getDevFunctionResult)
            requestDeviceFunction();
        if(m_parentDev->getFiremVersionResult)
        {
            if(!m_parentDev->getDevPortListResult)
                requestPowerList();
            else
            {
                requestDevInfoTime->stop();
                requestDevInfoTime->deleteLater();
                requestDevInfoTime=nullptr;
                return;
            }
        }
    });

    requestDeviceFirmWare();
    requestDeviceFunction();
    requestDevInfoTime->start(50);
    setDeviceTime();
}



