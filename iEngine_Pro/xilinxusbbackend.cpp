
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


XilinxUsbBackend::XilinxUsbBackend(QString name, libusb_device *dev, QObject *parent):
    CANConnection(name,parent,XINLIX_MAX_PACK_SIZE_WRITE_TO_DEV),deviceptr(dev),commEnable(0),
    rxBufferArray(RXBUFFERHEAD+RXBUFFERBODY+UNUSERESERVED,'\0')
{

}

XilinxUsbBackend::~XilinxUsbBackend()
{

}

void XilinxUsbBackend::setEnable(bool b)
{
    CANConnection::setEnable(b);

    /// @date: 2024.04.03 change by mahg
    /// @brief: 现在 disable后不会关闭读线程，只是降低了读的频率，所以不用再重启读线程了
    // if(b)
    //     startAutoRead();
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
    int ret=libusb_bulk_transfer(handle,endpoint_in,(uchar*)rxBufferArray.data()+RXBUFFERHEAD,RXBUFFERBODY,&realRecieveNum,1);
    switch(ret)
    {
    case LIBUSB_SUCCESS:
    case LIBUSB_ERROR_TIMEOUT: //读超时
        if(realRecieveNum)
        {
            QLOG_TRACE()<<QString("xinlix %1 recv data:%2")
                                .arg(connectName,QString(QByteArray(rxBufferArray.data()+RXBUFFERHEAD,realRecieveNum).toHex(' ')))
                                ;
#ifdef TEST_USB_PERFERMENCE
            qDebug()<<"all recv size:"<<(allSize+=realRecieveNum);
#endif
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
    int ret=libusb_bulk_transfer(handle,endpoint_in,(uchar*)rxBufferArray.data()+RXBUFFERHEAD,RXBUFFERBODY,&realRecieveNum,1);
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

// void XilinxUsbBackend::setDeviceTime()
// {
//     PByteArr arr;
//     if(USERMANAGER->tryGetPraw(arr))
//     {
//         *arr=QByteArrayLiteral("\xaf\x80\xfe");
//     }
//     else
//         arr=std::make_shared<QByteArray>("\xaf\x80\xfe");

//     std::chrono::microseconds ss = std::chrono::duration_cast< std::chrono::microseconds >(
//         std::chrono::system_clock::now().time_since_epoch()
//         );
//     uint64_t timet_us=ss.count();
//     timet_us=qToBigEndian(timet_us);
//     arr->append((char*)&timet_us,sizeof(timet_us));
//     Wizbus4USBCommProtocol::packDataToDev(arr,0,false,false,0);
//     write(arr);
// }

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
    startAutoRead();    
    return 0;
}

int XilinxUsbBackend::close()
{
    sendEnable=false;
    writeCv.notify_all();
    if(writeThread)
    {
      writeThread->wait();
      writeThread->deleteLater();
      writeThread= nullptr;
    }

    stopAutoRead();   

    if(handle)
    {
      libusb_release_interface(handle,0);
      libusb_close(handle);
      handle=nullptr;
    }
    qInfo()<<"close Xilix USB!";
    return 0;
}

int XilinxUsbBackend::write(PByteArr arr)
{
    int allsendsize=0;
    int allsize=arr->size();
    int trywritetimes=0;
    while(allsendsize<allsize)
    {
      if(!commEnable)
         return -1;
      int sendsize=0;
      int ret=libusb_bulk_transfer(handle,endpoint_out,(uchar*)arr->data()+allsendsize,arr->size()-allsendsize,&sendsize,10);
      switch (ret) {
      case LIBUSB_SUCCESS:
          QLOG_TRACE()<<QString("write data to xilinx %1:%2").arg(connectName,QString((*arr).toHex(' ')));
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
               QThread::msleep(1);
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
         QLOG_ERROR()<<QString("xinlix %1 write pipe error").arg(connectName);
      default:
         commEnable=false;
         emit CommError(ret,true);
         return -1;
         break;
      }
    }
    arr->clear();
    USERMANAGER->tryPushPraw(arr);
    return allsendsize;
}

int XilinxUsbBackend::readAll(QByteArray & arr)
{
    int realrRecieveNum=0;
    //read time 为0时为杜塞读取
    int ret=libusb_bulk_transfer(handle,endpoint_in,(uchar*)rxBufferArray.data()+RXBUFFERHEAD,RXBUFFERBODY,&realrRecieveNum,1);
    switch(ret)
    {
    case LIBUSB_SUCCESS:
    case LIBUSB_ERROR_TIMEOUT: //读超时
        arr.append(rxBufferArray.data()+RXBUFFERHEAD,realrRecieveNum);
        if(realrRecieveNum)
        {
            QLOG_TRACE()<<QString("xinlix %1 recv data:%2").arg(connectName,QString(QByteArray(rxBufferArray.data()+RXBUFFERHEAD,realrRecieveNum).toHex(' ')));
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

    if(requestDevNameTime)
    {
      requestDevNameTime->stop();
      requestDevNameTime->deleteLater();
      requestDevNameTime=nullptr;
    }

    commEnable=false;

    //因为是多线程，这里必须等到接收线程关闭才能继续往下走，
    if(recthread.joinable())
      recthread.join();
}

void XilinxUsbBackend::requestDeviceInfo()
{
    requestDeviceName();//获取设备名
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
    requestDevInfoTime->start(1000);

    //设备名
    requestDevNameTime=new QTimer(this);
    requestDevNameTime->callOnTimeout(this,[&]()
                                      {
       requestDeviceName();//获取设备名, 作为心跳使用
    });
    // requestDevNameTime->start(5000);
    setDeviceTime();//同步下位机时间
}
