#include "ftusbbackend.h"
#include "ftusbbackend_p.h"
#include "settingsmanager.h"
#include "utils.h"
#include "QsLog.h"
#include <QCoreApplication>
#include <QWinEventNotifier>
#include <QThread>
#include <QElapsedTimer>
#include <QMutex>
#include <QDebug>
#include "userclientmanager.h"
#include <QtEndian>

#define MAX_TXDATA_BULK_SIZE        1024

namespace FTBInternal {

class ReadNotifier : public QWinEventNotifier
{
    // no Q_OBJECT macro!
public:
    explicit ReadNotifier(FTUSBBackendPrivate *d, QObject *parent)
        : QWinEventNotifier(parent)
        , dptr(d)
    {
        setHandle(dptr->m_eh);
    }
protected:
    bool event(QEvent *e) override
    {
//Node:读取设备信息入口
        if (e->type() == QEvent::WinEventAct) {
            dptr->startRead();
            return true;
        }
        return QWinEventNotifier::event(e);
    }

private:
    FTUSBBackendPrivate * const dptr;

};
}

using namespace FTBInternal;

FTUSBBackendPrivate::FTUSBBackendPrivate(FTUSBBackend *parent)
    : q_ptr(parent),rxBuffer(RXBUFFERHEAD+USB_CHUNK_LEN+UNUSERESERVED,'\0')
{
#ifndef F_NO_DEBUG
    QLOG_DEBUG() << "FTUSBBackendPrivate contruct in thread " << QThread::currentThreadId();
#endif
}

FTUSBBackendPrivate::~FTUSBBackendPrivate()
{

}

int FTUSBBackendPrivate::open()
{
    Q_Q(FTUSBBackend);

    FT_STATUS ftStatus;
    ftStatus = FT_OpenEx((void *)(q->connectName.toStdString().data()),
                         FT_OPEN_BY_SERIAL_NUMBER,
                         &m_ftHandle);
    if (ftStatus != FT_OK) {
#ifndef F_NO_DEBUG
        QLOG_ERROR() << QObject::tr("FT_OpenEx failed with dev %1").arg(q->connectName);
#endif
        return -1;
    }

    ftStatus = FT_SetTimeouts(m_ftHandle, 5000, 200);
    if (ftStatus != FT_OK) {
#ifndef F_NO_DEBUG
        QLOG_WARN() << QObject::tr("FT_SetTimeouts failed with dev %1").arg(q->connectName);
#endif
    }

    ftStatus = FT_SetLatencyTimer(m_ftHandle, 2);
    if (ftStatus != FT_OK) {
#ifndef F_NO_DEBUG
        QLOG_WARN() << QObject::tr("FT_SetLatencyTimer failed with dev %1").arg(q->connectName);
#endif
    }

    DWORD rsize;
    ftStatus = FT_GetQueueStatus(m_ftHandle, &rsize);
    if (ftStatus != FT_OK) {
#ifndef F_NO_DEBUG
        QLOG_WARN() << QObject::tr("Unable to get Queue status");
#endif
    } else {
#ifndef F_NO_DEBUG
        QLOG_DEBUG() << QObject::tr("At Init there are %1 characters in read queue").arg(rsize);
#endif
    }

    ftStatus = FT_Purge(m_ftHandle, FT_PURGE_RX|FT_PURGE_TX);
    if (ftStatus != FT_OK) {
#ifndef F_NO_DEBUG
        QLOG_WARN() << QObject::tr("FT_Purge failed");
#endif
    } else {
#ifndef F_NO_DEBUG
        QLOG_DEBUG() << QObject::tr("FT_Purge OK");
#endif
    }  

    DWORD eventMask = FT_EVENT_RXCHAR;
    m_eh = CreateEvent(NULL, false, false,
                     reinterpret_cast<LPCWSTR>(q->connectName.toLatin1().data()));
    ftStatus = FT_SetEventNotification(m_ftHandle, eventMask, (PVOID)m_eh);
    if (ftStatus == FT_OK) {

    } else {
#ifndef F_NO_DEBUG
        QLOG_ERROR() << "FT_SetEventNotification fail";
#endif
    }

    m_readNotifier = new ReadNotifier(this, q);

    return 0;
}

int FTUSBBackendPrivate::close()
{
    qDebug()<<" start close FTUSB!";

    if (m_readNotifier) {
        delete m_readNotifier;
        m_readNotifier = nullptr;
    }

    FT_Close(m_ftHandle);
    m_ftHandle = nullptr;
    return 0;
}


void FTUSBBackendPrivate::startRead()
{
    Q_Q(FTUSBBackend);
    DWORD txBytes, rxBytes, eventMask;
    FT_STATUS ftStatus;
    DWORD bytesReceived = 0;

    FT_GetStatus(m_ftHandle, &rxBytes, &txBytes, &eventMask);
    if (rxBytes > 0) {
        ftStatus = FT_Read(m_ftHandle, rxBuffer.data()+RXBUFFERHEAD, rxBytes, &bytesReceived);
        if (ftStatus == FT_OK) {
            QLOG_TRACE() << QObject::tr("FT USB [%1] rx %2").arg(q->connectName,QString(QByteArray(rxBuffer.data()+RXBUFFERHEAD,bytesReceived).toHex(' ')));
            Q_ASSERT(bytesReceived < USB_CHUNK_LEN);
            int leftsize=lastLeft.size();
            int coeff=RXBUFFERHEAD;
            if(!leftsize&&leftsize<=RXBUFFERHEAD)  //上次解析有遗留的数据
            {
                coeff-=leftsize;
                bytesReceived+=leftsize;
                memcpy(rxBuffer.data()+coeff,lastLeft.data(),leftsize);
            }
            q->procRXChar(rxBuffer,coeff,bytesReceived,lastLeft);
        } else {
#ifndef F_NO_DEBUG
            QLOG_WARN() << "FT_Read Failed";
#endif
        }
    }
}

void FTUSBBackendPrivate::stopAutoRead()
{
    if(m_readNotifier)
        m_readNotifier->setEnabled(false);
}

void FTUSBBackendPrivate::startAutoRead()
{
    m_readNotifier->setEnabled(true);
}

int FTUSBBackendPrivate::startWrite(const QByteArray& arr)
{
    Q_Q(FTUSBBackend);

    if(arr.isEmpty())
        return 0;
    if(arr.size()>MAX_TXDATA_BULK_SIZE)
    {
        return -1;
    }
    FT_STATUS ftStatus = FT_OK;
    QByteArray txBa(arr);
    DWORD bytesWritten = 0;
    ftStatus = FT_Write(m_ftHandle, txBa.data(), txBa.size(), &bytesWritten);

    if (ftStatus == FT_OK) {
        QLOG_TRACE() << QObject::tr("FT USB [%1] tx %2").arg(q->connectName,Utils::Base::formatByteArray(&txBa));
        if (bytesWritten != static_cast<quint64>(txBa.size())) {
            QLOG_WARN() << "FT_Write error" << bytesWritten << txBa.size();
        }
        return bytesWritten;

    } else {
#ifndef F_NO_DEBUG
        QLOG_WARN() << "FT_Write error, ftStatus = " << ftStatus;
#endif
        return -1;
    }
    return -1;
}

int FTUSBBackendPrivate::readAll(QByteArray &arr)
{
    DWORD txBytes, rxBytes, eventMask;
    FT_STATUS ftStatus;
    DWORD bytesReceived = 0;

    FT_GetStatus(m_ftHandle, &rxBytes, &txBytes, &eventMask);
    if (rxBytes > 0) {
        ftStatus = FT_Read(m_ftHandle, rxBuffer.data(), rxBytes, &bytesReceived);
        if (ftStatus == FT_OK) {
            Q_ASSERT(bytesReceived < USB_CHUNK_LEN);
            arr.append(rxBuffer.data(),bytesReceived);
            return bytesReceived;
        } else {
#ifndef F_NO_DEBUG
            QLOG_WARN() << "FT_Read Failed";           
#endif
            return -1;
        }
    }
    return 0;
}

FTUSBBackend::FTUSBBackend(QString devName, QObject *parent)
    : CANConnection(devName, parent,FTUSB_MAX_PACK_SIZE_WRITE_TO_DEV)
    , d_ptr(new FTUSBBackendPrivate(this))
{

}

FTUSBBackend::~FTUSBBackend()
{
    QLOG_DEBUG() << "FTUSBBackend destract in thread " << QThread::currentThreadId();
    delete d_ptr;
}

FT_HANDLE FTUSBBackend::getFtHandle() const
{
    return d_ptr->m_ftHandle;
}


QStringList FTUSBBackend::getDeviceList(bool isNumberPrepend)
{
    FT_STATUS ftStatus;
    FT_DEVICE_LIST_INFO_NODE *devInfo;
    DWORD numDevs;
    QStringList devNames;

    // create the device information list
    FT_CreateDeviceInfoList(&numDevs);

    if (isNumberPrepend) {
        devNames.append(QString::number(numDevs));
    }

    if (numDevs > 0) {
        // allocate storage for list based on numDevs
        devInfo =
                (FT_DEVICE_LIST_INFO_NODE *)malloc(sizeof(FT_DEVICE_LIST_INFO_NODE)*numDevs);
        // get the device information list
        ftStatus = FT_GetDeviceInfoList(devInfo, &numDevs);
        if (ftStatus == FT_OK) {
            bool isSerialPortSupport = false;
#ifdef SERIAL_SUPPORT
            QSettings settings(SettingsManager::getConfigFilePath(),QSettings::IniFormat);
            isSerialPortSupport = settings.value(QStringLiteral("comPortEnable"), false).toBool();
#endif                
            for (DWORD i = 0; i < numDevs; i++) {
                if (!isSerialPortSupport) {
                    quint64 vendorId = (devInfo[i].ID&0xFFFF0000) >> 16;
                    if (!g_isVendorSupport(vendorId)) {
                        continue;
                    }
                }

                if (devInfo[i].SerialNumber[0] != '\0') {
                    devNames.append(devInfo[i].SerialNumber);
                }
            }
        }
    }
    return devNames;
}

void FTUSBBackend::PackDataAndSendToDev(PByteArr data, uchar)
{
    PByteArr ret;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(ret)))
        ret->clear();
    else
        ret=std::make_shared<QByteArray>(0,'\0');
    Wizbus3USBCommProtocol::packDataToDev(data,ret);
    dataToTxDev.enqueue(ret);
    if(dataToTxDev.size_approx()>MAX_TX_BUFFER_COUNT)//超出最大条数限制
    {
        std::vector<PByteArr> throwAway(MAX_TX_OVER_COUNT);
        dataToTxDev.try_dequeue_bulk(throwAway.begin(),MAX_TX_OVER_COUNT);
        QLOG_ERROR()<<QString("[Tx Buffer Full:] device %1 tx buffer full,throw away 1000 buffer lines ").arg(connectName);
    }
    writeCv.notify_all();
    //回收动态申请的内存
    data->clear();
    USERMANAGER->tryPushPraw(data);
}

int FTUSBBackend::open()
{
    Q_D(FTUSBBackend);
    int ret=d->open();
    if(ret<0)
        return -1;
    startAutoRead();
    return 0;
}

int FTUSBBackend::close()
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
    Q_D(FTUSBBackend);
    return  d->close();
}

int FTUSBBackend::write(PByteArr arr)
{
    Q_D(FTUSBBackend);
    int ret= d->startWrite(*arr);
    arr->clear();
    USERMANAGER->tryPushPraw(arr);
    return ret;
}

int FTUSBBackend::readAll(QByteArray &arr)
{
    Q_D(FTUSBBackend);
    return d->readAll(arr);
}

void FTUSBBackend::startAutoRead()
{
    Q_D(FTUSBBackend);
    d->startAutoRead();
}

void FTUSBBackend::stopAutoRead()
{
   Q_D(FTUSBBackend);

    d->stopAutoRead();
}

void FTUSBBackend::setDeviceTime()
{
    PByteArr arr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(arr)))
    {
        *arr=QByteArrayLiteral("\xaf\x80\xfe");
    }
    else
        arr=std::make_shared<QByteArray>("\xaf\x80\xfe");

    std::chrono::microseconds ss = std::chrono::duration_cast< std::chrono::microseconds >(
        std::chrono::system_clock::now().time_since_epoch()
        );
    uint64_t timet_us=ss.count();
    timet_us=qToBigEndian(timet_us);
    arr->append((char*)&timet_us,sizeof(timet_us));
    Wizbus3USBCommProtocol::packDataToDev(arr);
    write(arr);
}

void FTUSBBackend::requestDeviceInfo()
{
    requestDeviceName();//获取设备名

    requestDevInfoTime=new QTimer(this);
    requestDevInfoTime->callOnTimeout(this,
                                      [&](){
                                          if(getDevPortListResult&&getFiremVersionResult
                                              &&getDevnameResult)
                                          {
                                              requestDevInfoTime->stop();
                                              requestDevInfoTime->deleteLater();
                                              requestDevInfoTime=nullptr;
                                              return;
                                          }
                                          if(!getDevnameResult)
                                              requestDeviceName();
                                          if(!getFiremVersionResult)
                                              requestDeviceFirmWare();
                                          if(!getDevPortListResult)
                                              requestPowerList();
                                      });
    requestDevInfoTime->start(500);
    setDeviceTime();
}

void FTUSBBackend::requestDeviceName()
{
    PByteArr arr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(arr)))
    {
        *arr=QByteArrayLiteral("\xaf\x80\xa5");
    }
    else
        arr=std::make_shared<QByteArray>("\xaf\x80\xa5");
    Wizbus3USBCommProtocol::packDataToDev(arr);
    write(arr);
}

void FTUSBBackend::requestPowerList()
{
    PByteArr arr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(arr)))
    {
        *arr=QByteArrayLiteral("\xaf\x80\xfc");
    }
    else
        arr=std::make_shared<QByteArray>("\xaf\x80\xfc");

    Wizbus3USBCommProtocol::packDataToDev(arr);
    write(arr);

}

void FTUSBBackend::requestDeviceFirmWare()
{
    PByteArr arr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(arr)))
    {
        *arr=QByteArrayLiteral("\xaf\x80\x92");
    }
    else
        arr=std::make_shared<QByteArray>("\xaf\x80\x92");
    Wizbus3USBCommProtocol::packDataToDev(arr);
    write(arr);

}

//FT设备USB层通信协议和WIZBUS4不一样
void FTUSBBackend::procRXChar(const QByteArray &mrxBuffer, size_t start, size_t dtleng, QByteArray &left)
{
   decltype(mrxBuffer.begin()) begin=mrxBuffer.begin()+start;
   decltype(mrxBuffer.begin()) lastUseIter=begin;
   decltype(mrxBuffer.begin()) end=mrxBuffer.begin()+start+dtleng;
   decltype(mrxBuffer.begin()) iter=std::search(begin,end,endTagV1.begin(),endTagV1.end());
   PBList list(new QList<PByteArr>());
   while(iter<end)
   {
        if(iter==lastUseIter)
        {
            lastUseIter+=endTagV1Size;
            if(lastUseIter>=end)
                break;
            iter=std::search(lastUseIter,end,endTagV1.begin(),endTagV1.end());
            continue;
        }
        QByteArray bef(mrxBuffer.data()+(lastUseIter-mrxBuffer.begin()),iter-lastUseIter);
        int num=bef.count(0xff);
        if(num%2) //有奇数个ff时，此 0xff不是结尾
        {
            iter+=endTagV1Size;
            if(iter>=end)
                break;
            iter=std::search(iter,end,endTagV1.begin(),endTagV1.end());
            continue;
        }
        else
        {
            rmFFinByteArr(bef);//移除中间填充的 FF
            PByteArr dt;
            if(!Q_LIKELY(USERMANAGER->tryGetPraw(dt)))
                dt=std::make_shared<QByteArray>(0,'\0');
            dt->swap(bef);
            list->append(dt);
            lastUseIter=iter+endTagV1Size;
            if(lastUseIter>=end)
                break;
            iter=std::search(lastUseIter,end,endTagV1.begin(),endTagV1.end());
            continue;
        }
   }
   if(end>lastUseIter)
   {
        left=mrxBuffer.mid(lastUseIter-mrxBuffer.begin(),end-lastUseIter);
   }
   else
        left.clear();
   if(!list->isEmpty())
        emit recievedFrameData(list);
}

void FTUSBBackend::rmFFinByteArr(QByteArray &buffer)
{
   QByteArray Spacesf = QByteArrayLiteral("\xFF\xFF");
   int startpo=0;
   while(true)
   {
        int index=buffer.indexOf(Spacesf,startpo);
        if(index<0)
            break;
        else
        {
            buffer.remove(index,1);//移除第一个ff
            startpo=index+1;
        }
   }
}



