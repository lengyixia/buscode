
#include "xilinxusbbackend.h"
#include "QsLog.h"
#include <QCoreApplication>
#include <QWinEventNotifier>
#include <QThread>
#include <QElapsedTimer>
#include <QMutex>
#include <QDebug>
#include <QTimer>
#include "userclientmanager.h"
#include <chrono>
#include <QtEndian>

/// @date: 2024.10.30 change by mahg
/// @brief:测试：为提高数据时效性，延迟时间由2改为0
/// @date: 2024.11.12 change by mahg
/// @brief:发现占用内存过高，延迟时间动态调整，无数据时为20，有数据时为0
XilinxUsbBackend::XilinxUsbBackend(const ConnectKey &key, libusb_device *dev, QObject *parent):
    CANConnection(key,parent,XINLIX_MAX_PACK_SIZE_WRITE_TO_DEV,10,0),deviceptr(dev),commEnable(0),
    rxBufferArray(RXBUFFERHEAD+USBRXBUFFERBODY+UNUSERESERVED,'\0')
{

}

XilinxUsbBackend::~XilinxUsbBackend()
{
    if(keepUsbHeartBeat)
    {
        keepUsbHeartBeat->stop();
        keepUsbHeartBeat->deleteLater();
    }
}

void XilinxUsbBackend::runRecv()
{
    while(commEnable)
    {
        if(!m_Enable) //端口被禁用
        {
            bool ret=detectRxError();//设备被扒出
            if(!ret)
            {
                commEnable=false;
                emit CommError(ret,false);
            }
            else
            {
                QThread::msleep(1000);
            }
        }
        recvAndDealData();
    }
}

void XilinxUsbBackend::recvAndDealData()
{
    int realRecieveNum = 0;
    //read time 为0时为杜塞读取
    /// @date: 2024.10.30 change by mahg
    /// @brief:测试：为提高数据时效性，读取时长由3改为1
    int ret=libusb_bulk_transfer(handle,endpoint_in,(uchar*)rxBufferArray.data()+RXBUFFERHEAD,USBRXBUFFERBODY,&realRecieveNum,1);
    switch(ret)
    {
    case LIBUSB_SUCCESS:
    case LIBUSB_ERROR_TIMEOUT: //读超时
        if(realRecieveNum)
        {
            QLOG_INFO()<<QString("xilinx[%1] recv %3 bytes data:%2")
                               .arg(connectKey.getConnectName(),QString(QByteArray(rxBufferArray.data()+RXBUFFERHEAD,realRecieveNum).toHex(' '))).arg(realRecieveNum);
            int leftsize=lastLeft.size();
            int coeff=RXBUFFERHEAD;
            if(leftsize&&leftsize<=RXBUFFERHEAD)  //上次解析有遗留的数据
            {
                coeff-=leftsize;
                realRecieveNum+=leftsize;
                memcpy((uchar*)rxBufferArray.data()+coeff,lastLeft.data(),leftsize);
            }
            procRXChar(rxBufferArray,coeff,realRecieveNum,lastLeft);

        }
        return;
    case LIBUSB_ERROR_PIPE:
    case LIBUSB_ERROR_IO:
    default:
        commEnable=false;
        emit CommError(ret,false);
        break;
    }
    return ;
}

bool XilinxUsbBackend::detectRxError()
{
    int realRecieveNum = 0;
    //read time 为0时为杜塞读取
    int ret=libusb_bulk_transfer(handle,endpoint_in,(uchar*)rxBufferArray.data()+RXBUFFERHEAD,USBRXBUFFERBODY,&realRecieveNum,1);
    switch(ret)
    {
    case LIBUSB_SUCCESS:
    case LIBUSB_ERROR_TIMEOUT: //读超时
        return true;
    case LIBUSB_ERROR_PIPE:
    case LIBUSB_ERROR_IO:
    default:
        return false;
        break;
    }
    return false ;
}

void XilinxUsbBackend::sendUsersDataToDev()
{
    while(true){
        PackDataAndSendToDev();
        if(!sendEnable)
            return;
        std::mutex mutex;
        std::unique_lock lock(mutex);
        /// @date: 2026.03.31 change by mahg
        /// @brief:客户反应延迟较多，由10ms改为2ms
        if(writeDataCv.wait_for(lock,std::chrono::milliseconds(2),[this](){
            return newUserDataCome.load(std::memory_order_acquire);
            }))
        {
            newUserDataCome.store(false,std::memory_order_release);
        }
    }
}

int XilinxUsbBackend::open()
{
    if(commEnable)
        return 0;

    libusb_open(deviceptr,&handle);
    if(handle==nullptr)
    {
        QLOG_ERROR()<<QString("open xilinx usb  error");
        return -1;
    }
    libusb_device* dev;
    dev=libusb_get_device(handle);
    m_bus=libusb_get_bus_number(dev);

    libusb_set_auto_detach_kernel_driver(handle, 1);
    auto ret=libusb_claim_interface(handle,0);
    if(ret!=LIBUSB_SUCCESS)
    {
        QLOG_ERROR()<<QString("xilinx usb claim interface error:%1").arg(ret);
        libusb_close(handle);
        handle=nullptr;
        return -1;
    }

    //确定读写端点
    struct libusb_config_descriptor *conf_desc;
    libusb_get_config_descriptor(dev, 0, &conf_desc);
    int nb_ifaces = conf_desc->bNumInterfaces;
    if(nb_ifaces>0)
    {
      int altesetting=conf_desc->interface[0].num_altsetting;
      if(altesetting>0)
      {
         const struct libusb_endpoint_descriptor *endpoint;
         int endpoint_num=conf_desc->interface[0].altsetting[0].bNumEndpoints;
         if(endpoint_num>0)
         {
             for(int i=0;i<endpoint_num;i++)
             {
                 endpoint= &conf_desc->interface[0].altsetting[0].endpoint[i];
                 if ((endpoint->bmAttributes & LIBUSB_TRANSFER_TYPE_MASK) & (LIBUSB_TRANSFER_TYPE_BULK | LIBUSB_TRANSFER_TYPE_INTERRUPT)) {
                     if (endpoint->bEndpointAddress & LIBUSB_ENDPOINT_IN) {
                             endpoint_in = endpoint->bEndpointAddress;
                     }
                     else {
                             endpoint_out = endpoint->bEndpointAddress;
                     }
                 }
             }
         }
      }
    }
    commEnable=true;
    requestDeviceInfo();
    // connect(m_WriteTimer,&QTimer::timeout,this,&XilinxUsbBackend::PackDataAndSendToDev);
    // m_WriteTimer->start();
    writeThread=std::thread(&XilinxUsbBackend::sendUsersDataToDev,this);

    startAutoRead();    
    return 0;
}

void XilinxUsbBackend::PackDataAndSendToDev()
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

int XilinxUsbBackend::close()
{
    sendEnable=false;
    // m_WriteTimer->stop();
    newUserDataCome.store(true,std::memory_order_release);
    writeDataCv.notify_all();
    if(writeThread.joinable())
        writeThread.join();
    stopAutoRead();
    if(handle)
    {
      libusb_release_interface(handle,0);
      libusb_close(handle);
      handle=nullptr;
    }
    qInfo()<<QString("close Xilix USB:%1!").arg(connectKey.getConnectName());
    return 0;
}

int XilinxUsbBackend::write(const QByteArray &arr)
{
    int allsendsize=0;
    int allsize=arr.size();
    int trywritetimes=0;
    while(allsendsize<allsize)
    {
      if(!commEnable)
         return -1;
      int sendsize=0;
      int ret=libusb_bulk_transfer(handle,endpoint_out,(uchar*)arr.data()+allsendsize,arr.size()-allsendsize,&sendsize,10);
      switch (ret) {
      case LIBUSB_SUCCESS:
          QLOG_INFO()<<QString("xilinx[%1] tx data:%2").arg(connectKey.getConnectName(),QString(arr.toHex(' ')));
         allsendsize+=sendsize;
         break;
      case LIBUSB_ERROR_TIMEOUT:
         if(sendsize>0)
         {
             allsendsize+=sendsize;
             QThread::msleep(1);
             continue;
         }
         else
         {
             if(trywritetimes++<10)
             {
               QThread::msleep(5);
               continue;
             }
             else
             {
               commEnable=false;
               emit CommError(ret,true);
             }
         }
         break;
      case LIBUSB_ERROR_PIPE:
         QLOG_ERROR()<<QString("xinlix[%1] write pipe error").arg(connectKey.getConnectName());
      default:
         commEnable=false;
         emit CommError(ret,true);
         return -1;
         break;
      }
    }
    return allsendsize;
}

int XilinxUsbBackend::readAll(QByteArray & arr)
{
    int realrRecieveNum=0;
    //read time 为0时为杜塞读取
    int ret=libusb_bulk_transfer(handle,endpoint_in,(uchar*)rxBufferArray.data()+RXBUFFERHEAD,USBRXBUFFERBODY,&realrRecieveNum,1);
    switch(ret)
    {
    case LIBUSB_SUCCESS:
    case LIBUSB_ERROR_TIMEOUT: //读超时
        arr.append(rxBufferArray.data()+RXBUFFERHEAD,realrRecieveNum);
        if(realrRecieveNum)
        {
            QLOG_INFO()<<QString("xinlix[%1] recv data:%2").arg(connectKey.getConnectName(),QString(QByteArray(rxBufferArray.data()+RXBUFFERHEAD,realrRecieveNum).toHex(' ')));
        }
        return realrRecieveNum;
        break;
    case LIBUSB_ERROR_PIPE:
    case LIBUSB_ERROR_IO: 
    default:
          commEnable=false;
          emit CommError(ret,false);
          break;
    }
    return ret;
}

void XilinxUsbBackend::startAutoRead()
{

    if(recthread.joinable())
          recthread.join();
    recthread=std::thread(&XilinxUsbBackend::runRecv,this);

}

void XilinxUsbBackend::stopAutoRead()
{
    if(requestDevInfoTime)
    {
      requestDevInfoTime->stop();
      requestDevInfoTime->deleteLater();
      requestDevInfoTime=nullptr;
    }
    commEnable=false;
    //因为是多线程，这里必须等到接收线程关闭才能继续往下走，
    if(recthread.joinable())
      recthread.join();
}

void XilinxUsbBackend::requestDeviceInfo()
{
    if(m_parentDev->getDeviceRunState()==BootLoader)
    {
      requestDeviceFirmWare();
      return;
    }
    //设备名
    requestDevInfoTime=new QTimer(this);
    requestDevInfoTime->callOnTimeout(this,
                                      [&](){
        if(m_parentDev->getDevnameResult&&m_parentDev->getFiremVersionResult)
        {
            if(!m_parentDev->getDevPortListResult)
                requestPowerList();
            else
            {
                requestDevInfoTime->stop();
                requestDevInfoTime->deleteLater();
                requestDevInfoTime=nullptr;

                if(keepUsbHeartBeat==nullptr)
                {
                    keepUsbHeartBeat= new QTimer(this);
                    keepUsbHeartBeat->callOnTimeout(this,[&]()
                    {
                        if(m_Enable) //当设备被禁用时，不发心跳
                            requestDeviceName();
                    });
                    keepUsbHeartBeat->start(1000*60*2);
                }
                return;
            }

        }
        if(!m_parentDev->getDevnameResult)
            requestDeviceName();//获取设备名
        if(!m_parentDev->getFiremVersionResult&&m_parentDev->getDevnameResult)
            requestDeviceFirmWare();
        if(!m_parentDev->getDevFunctionResult)
            requestDeviceFunction();
    });
    requestDeviceName();//获取设备名
    requestDeviceFunction();
    requestDevInfoTime->start(20);
    setDeviceTime();//同步下位机时间
}
