#include "enginedriver.h"
#include "canconnmanager.h"
#include "staserver.h"
#include "ftusbbackend.h"
#include "settingsmanager.h"
#include "QsLog.h"
#include <QDebug>

//LOG
#include "globalconstants.h"
#include "QsLog.h"
#include "QsLogDest.h"
#include "QsLogDestConsole.h"

#if defined(__WIN32__)
#include <shlobj.h>
#include <windows.h>
#include <dbt.h>
std::wstring IENGINE_SHARED_MEMERY_NAME(L"iengine_pro_shm");
#elif defined(__linux__)
#include <stdio.h>
#include <stdlib.h>
#include <sys/fcntl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
// 和iengine共享内存通信的key
std::string IENGINE_SHARED_MEMERY_NAME("/iengine_pro_shm");

//通过libudev来监控USB设备热插拔
#include <libudev.h>
#include <QSocketNotifier>
#endif

#include <QThread>
#include <QMetaObject>

#ifdef Q_CC_MSVC
#pragma comment(lib,"user32.lib")
#endif

#define MAX_DEVDETECT_TIME      5
#define INIT_LISTEN_PORT      53214

//和iengine共享内存的结构体，需和wizbuslib中定义保持一致,其他程序通过共享内存发现 iengine的监听端口
struct IENGINE_SHARE_MEM{
    quint16 port;
    quint8 reserved[128];
    bool  isValid;
};

enum ITEMTYPE{
    DEVICE  = 0,
    PROTOCOL,
    CHANEL,
    NOTKNOWN=0xff
};

struct ITEMDATA{
    ITEMDATA():type(NOTKNOWN),dev(nullptr),busType(BUS_UNKNWON),m_channel(0xff){}
    ITEMDATA(ITEMTYPE t,DeviceChannelInfo* ptr,BusType tp=BUS_UNKNWON,int channel=0xff):
        type(t),dev(ptr),busType(tp),m_channel(channel){}
    ITEMTYPE type;
    DeviceChannelInfo* dev;
    BusType busType;
    int m_channel;
};

Q_DECLARE_METATYPE(ITEMDATA)


EngineDriver::EngineDriver(QObject *parent) :
    QObject(parent)

{
    qRegisterMetaType<CANCon::Connect_Type>("CANCon::Connect_Type");
    qRegisterMetaType<BusType>("BusType");
    qRegisterMetaType<PByteArr>("PByteArr");
    qRegisterMetaType<PByteArr>("PByteArr&");
    qRegisterMetaType<PChMessage>("PChMessage");
    qRegisterMetaType<LPChMessage>("LPChMessage&");
    qRegisterMetaType<QList<PortClient>>("QList<PortClient>");
    qRegisterMetaType<SocketInfoMap>("SocketInfoMap");
    //初始化log
    readLogSettings();
    //初始化下位机管理类
    m_connMgr = CANConnManager::instance();
    QThread *thread=new QThread;
    m_connMgr->moveToThread(thread);
    connect(m_connMgr,&CANConnManager::willEndManager,thread,&QThread::quit);

    connect(thread,&QThread::finished,&QThread::deleteLater);
    thread->start();
    QMetaObject::invokeMethod(m_connMgr,"startDetectUdp");
    QMetaObject::invokeMethod(m_connMgr,"detectXinlixUsb");
    QMetaObject::invokeMethod(m_connMgr,"detectFtlUsb");

    //初始化上位机管理类
    m_userManager=UserClientManager::instance();
    thread= new QThread;
    m_userManager->moveToThread(thread);
    connect(m_userManager,&UserClientManager::willFinishedManager,thread,&QThread::quit);
    connect(m_connMgr,&CANConnManager::devicePortChange,m_userManager,&UserClientManager::deviceChanged);

    connect(thread,&QThread::finished,&QThread::deleteLater);
    thread->start();
    //初始化服务器端
    int port =INIT_LISTEN_PORT;
    m_staServer= creatServer(port,true);
    connect(m_staServer,&StaServer::newComingConnection,m_userManager,&UserClientManager::newClientConnect);


    registerSysEvent();
    QObject::connect(this, &EngineDriver::ftdi_usbDevPlugged, [&](){
        m_connMgr->detectFtlUsb();
    });
    QObject::connect(this, &EngineDriver::ftdi_usbDevRemoved, [&](){
        m_connMgr->detectFtlUsb();
    });
    connect(qApp,&QCoreApplication::aboutToQuit,this,&EngineDriver::programWillClose);
}

EngineDriver::~EngineDriver()
{
    //关闭共享内存
#ifdef __WIN32__
    if(pMemBuffer)
        UnmapViewOfFile(pMemBuffer);
    if(hMap)
        CloseHandle(hMap);
#elif __linux__
    //释放
    if(pMemBuffer)
        munmap(pMemBuffer, sizeof(IENGINE_SHARE_MEM));
    //关闭
    if(hMap>0)
        ::close(hMap);
    //删除
    shm_unlink(IENGINE_SHARED_MEMERY_NAME.c_str());
    //udev
    udev_unref(usbwatch);
#endif
}



void EngineDriver::registerSysEvent()
{
#ifdef __WIN32__
    //系统注册，以获得端口变化通知
    DEV_BROADCAST_DEVICEINTERFACE NotifacationFiler;

    ZeroMemory(&NotifacationFiler, sizeof(DEV_BROADCAST_DEVICEINTERFACE));
    NotifacationFiler.dbcc_size = sizeof(DEV_BROADCAST_DEVICEINTERFACE);
    NotifacationFiler.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
    NotifacationFiler.dbcc_classguid = {
        0xA5DCBF10, 0x6530, 0x11D2, { 0x90, 0x1F, 0x00, 0xC0, 0x4F, 0xB9, 0x51, 0xED }
    };

    RegisterDeviceNotification((HANDLE)this->winId(), &NotifacationFiler, DEVICE_NOTIFY_WINDOW_HANDLE);
#elif __linux__
    //通过udev监控USB变化通知
    usbwatch=udev_new();
    udev_monitor* monitor=udev_monitor_new_from_netlink(usbwatch,"udev");
    udev_monitor_filter_add_match_subsystem_devtype(monitor,"usb",0);
    udev_monitor_enable_receiving(monitor);
    QSocketNotifier* notifier=new QSocketNotifier(udev_monitor_get_fd(monitor),QSocketNotifier::Read,this);
    connect(notifier,&QSocketNotifier::activated,this,[=](){
        udev_device* dev=udev_monitor_receive_device(monitor);
        if(dev){
            QString path=udev_device_get_devnode(dev);
            QString type=udev_device_get_devtype(dev);
            QString vid=udev_device_get_sysattr_value(dev,"idVendor");
            QString pid=udev_device_get_sysattr_value(dev, "idProduct");
            const char* action=udev_device_get_action(dev);
            udev_device_unref(dev);

            qDebug()<<"dev Action:"<<QString(action)<<path<<type<<vid<<pid;
            if(action&&std::string(action)=="remove"){
                QMetaObject::invokeMethod(m_connMgr,"detectXinlixUsb");
                QMetaObject::invokeMethod(m_connMgr,"detectFtlUsb");
                return;
            }
            if(vid.isEmpty())
                return;

            uint16_t vendorId=vid.toUInt(nullptr,16);
            uint16_t productid=pid.toUInt(nullptr,16);
            if(g_isWizbus4_Usb(vendorId,productid))
            {
                QMetaObject::invokeMethod(m_connMgr,"detectXinlixUsb");
                return ;
            }
            if (g_isVendorSupport(vendorId)) {  //FDTI 公司USB
                QMetaObject::invokeMethod(m_connMgr,"detectFtlUsb");
                return ;
            }
        }
    });

#endif
}

void EngineDriver::creatMMapWritePort(int port)
{
    if(pMemBuffer) //已经创建了文件映射
    {
        //向共享内存中写入数据
        IENGINE_SHARE_MEM* mem=static_cast<IENGINE_SHARE_MEM*>(pMemBuffer);
        mem->port=port;
        mem->isValid=true;
        QLOG_INFO()<<QString("write Server port %1 to share memery").arg(port);
        return;
    }
#ifdef __WIN32__
    HANDLE hMap = ::OpenFileMapping(FILE_MAP_ALL_ACCESS, 0, (LPCWSTR)IENGINE_SHARED_MEMERY_NAME.c_str());
    if(hMap==nullptr)
    {
        hMap = ::CreateFileMapping(INVALID_HANDLE_VALUE,
                                   NULL,
                                   PAGE_READWRITE,
                                   0,
                                   sizeof(IENGINE_SHARE_MEM),
                                   IENGINE_SHARED_MEMERY_NAME.c_str());
    }
    if(hMap==nullptr)
    {
       QLOG_ERROR()<<QString("Open filemapping fail");
       return;
    }
    else
       QLOG_INFO()<<QString("Open filemapping success,handle address:%1").arg((long long)hMap);
    //将该内存空间映射到进程的地址空间中
    pMemBuffer = ::MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);
#elif __linux__
    //使用共享内存读取
    //权限要用8进制
    hMap=shm_open(IENGINE_SHARED_MEMERY_NAME.c_str(),O_CREAT|O_RDWR,0444);
    if(hMap<0)
    {
        QLOG_ERROR()<<QString("open shm fail");
        return ;
    }
    int ret=ftruncate(hMap,sizeof(IENGINE_SHARE_MEM));
    if(ret<0)
    {
      ::close(hMap);
        hMap=-1;
        return;
    }
    pMemBuffer=mmap(NULL,sizeof(IENGINE_SHARE_MEM),PROT_WRITE,MAP_SHARED,hMap,0);
    if (pMemBuffer == MAP_FAILED)
    {
        pMemBuffer=nullptr;
        ::close(hMap);
        hMap=-1;
        shm_unlink(IENGINE_SHARED_MEMERY_NAME.c_str());
        QLOG_ERROR()<<QString("mat shm fail")<<errno;
        return;
    }
#endif

    if(pMemBuffer)
    {
        //向共享内存中写入数据
        IENGINE_SHARE_MEM* mem=static_cast<IENGINE_SHARE_MEM*>(pMemBuffer);
        mem->port=port;
        mem->isValid=true;

        QLOG_INFO()<<QString("write Server port %1 to share memery").arg(port);
    }
    else
        QLOG_ERROR()<<QString("mapping file to local fail!");

}

StaServer *EngineDriver::creatServer(int port, bool chooseOther)
{
    auto server = new StaServer(this);   
    if(!server)
        return nullptr;


    //设置独占模式
#ifdef __WIN32__
    auto sk=server->socketDescriptor();
    BOOL Ownaddr = FALSE;
    setsockopt(sk, SOL_SOCKET, SO_REUSEADDR, (const char*)&Ownaddr, sizeof(BOOL));
#elif __linux__
    auto sk=server->socketDescriptor();
    BOOL Ownaddr = FALSE;
    setsockopt(sk, SOL_SOCKET, SO_REUSEADDR, (const char*)&Ownaddr, sizeof(BOOL));

#endif

    if (!server->listen(QHostAddress::LocalHost, port)) {
        if(!chooseOther)
        {
            server->deleteLater();
            return nullptr;
        }

        while (!server->listen(QHostAddress::LocalHost, ++port));

    }
    QLOG_INFO()<<"Create TCP Server success!";
    creatMMapWritePort(port);
    return server;
}

void EngineDriver::readLogSettings()
{
    using namespace QsLogging;
    QSettings settings(SettingsManager::getConfigFilePath(),QSettings::IniFormat);
    Logger &logger = Logger::instance();
    logLevel=settings.value("logLevel",6).toInt();
    logger.setLoggingLevel(Level(logLevel));
    logDest=settings.value("logOutput",0).toInt();
    switch(logDest)
    {
    case 0:
        break;
    case 1:
    {
        DestinationPtr debugDestination(DestinationFactory::MakeDebugOutputDestination());
        logger.addDestination(std::move(debugDestination));
    }
    break;
    case 2:
    {
        const QString sLogPath = SettingsManager::getLogDir(true) + QLatin1Char('/') + QStringLiteral("ieLog.txt");
        DestinationPtr fileDestination(
            DestinationFactory::MakeFileDestination(
                sLogPath, LogRotationOption::EnableLogRotation,
                MaxSizeBytes(Constants::CONFIG_LOGFILE_SIZE), MaxOldLogCount(Constants::CONFIG_LOGFILE_COUNT-1)));
        logger.addDestination(std::move(fileDestination));
    }

    break;
    }
}

#ifdef QT_GUI_LIB
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
bool EngineDriver::nativeEvent(const QByteArray &eventType, void *message, qintptr *result)
#else
bool EngineDriver::nativeEvent(const QByteArray &eventType, void *message, long *result)
#endif
{

    Q_UNUSED(eventType);
    Q_UNUSED(result);
#ifdef __WIN32__
    MSG *msg = reinterpret_cast<MSG*>(message);

    if(msg->message == WM_DEVICECHANGE) {
        PDEV_BROADCAST_HDR lpdb = (PDEV_BROADCAST_HDR)msg->lParam;
        PDEV_BROADCAST_DEVICEINTERFACE pDevInf= (PDEV_BROADCAST_DEVICEINTERFACE)msg->lParam;
        int type = msg->wParam, vid, pid;

        if(type != DBT_DEVICEARRIVAL && type != DBT_DEVICEREMOVECOMPLETE)
            return QWidget::nativeEvent(eventType,message,result);

        if(lpdb->dbch_devicetype != DBT_DEVTYP_DEVICEINTERFACE)
            return QWidget::nativeEvent(eventType,message,result);
        QString strName = QString::fromWCharArray(pDevInf->dbcc_name, pDevInf->dbcc_size);

        qInfo()<<"###########strName:"<<strName;

        vid = strName.indexOf("VID_");
        pid = strName.indexOf("PID_");

        if(vid <=0 || pid <= 0)
            return QWidget::nativeEvent(eventType,message,result);

        strName = strName.right(strName.size() - vid);
        //获取设备串口序列号
        strName = strName.left(strName.indexOf("#"));

        bool isSerialPortSupport = false;
#ifdef SERIAL_SUPPORT
       QSettings settings(SettingsManager::getConfigFilePath(),QSettings::IniFormat);
        isSerialPortSupport = settings.value(QStringLiteral("comPortEnable"), false).toBool();
#endif
        if (!isSerialPortSupport) {
            // prevent from non-ICITS devices detected
            QStringList sl = strName.split('&');
            if (sl.size() != 2) return false;
            QStringList slv = sl.at(0).split('_');
            if (slv.size() != 2) return false;
            quint64 vendorId = slv.at(1).toULong(NULL, 16);

            slv=sl.at(1).split("_");
            if(slv.size()!=2) return false;
            quint64 productid=slv.at(1).toULong(NULL,16);

            //改为
            if(g_isWizbus4_Usb(vendorId,productid))
            {
                if(type == DBT_DEVICEREMOVECOMPLETE) {
                    return true;
                }
                if(type == DBT_DEVICEARRIVAL)
                {
                    QMetaObject::invokeMethod(m_connMgr,"detectXinlixUsb");
                    return true;
                }
            }

            if (g_isVendorSupport(vendorId)) {  //FDTI 公司USB
                if(type == DBT_DEVICEREMOVECOMPLETE) {
#ifndef F_NO_DEBUG
                    QLOG_DEBUG() << "DBT_DEVICEREMOVECOMPLETE event received";
#endif
                    emit ftdi_usbDevRemoved();
                    return true;
                } else if(type == DBT_DEVICEARRIVAL) {
#ifndef F_NO_DEBUG
                    QLOG_DEBUG() << "DBT_DEVICEARRIVAL event received";
#endif
                    emit ftdi_usbDevPlugged();
                    return true;
                }
                return false;
            }


        }
    }
    return false;

#elif __linux__

    return false;
#endif
}

#endif

void EngineDriver::qsaMessageReceived(const QString &msg)
{
    return;
}




QString getConnetTypeStr(CANCon::Connect_Type t)
{
    switch(t)
    {
    case CANCon::Connect_Type::FTDI_USB:
    case CANCon::Connect_Type::XILINX_ZYNQ_USB:
        return QString("USB");
    case CANCon::Connect_Type::NET_UDP:
    case CANCon::Connect_Type::NET_ALL:
        return QString("UDP");
    case CANCon::Connect_Type::FTDI_SERIAL:
        return QString("Serial");
    default:
        return QString("");
    }
}
QString getBusName(BusType t)
{
    switch (t) {
    case BUS_CAN:
        return "CAN";
        break;
    case BUS_LIN:
        return "LIN";
        break;
    case BUS_FLEXRAY:
        return "FLEXRAY";
        break;
    case BUS_ETHERNET:
        return "ETHERNET";
        break;
    default:
        return "";
        break;
    }
}


void EngineDriver::setLocolTcpPort(int port)
{
    if(port==m_staServer->serverPort())
        return ;
    auto server=creatServer(port,false);
    if(server)
    {
        m_staServer->close();
        m_staServer->deleteLater();
        m_staServer=server;
        connect(m_staServer,&StaServer::newComingConnection,m_userManager,&UserClientManager::newClientConnect);
    }

}

void EngineDriver::setLogPara(int level, int dest)
{
    using namespace QsLogging;
    if(dest!=logDest) //目标变了，销毁旧的实例
    {
        Logger::destroyInstance();
        if(dest)
        {
            Logger &logger = Logger::instance();
            logger.setLoggingLevel(Level(level));
            if(dest==1)
            {
                DestinationPtr debugDestination(DestinationFactory::MakeDebugOutputDestination());
                logger.addDestination(std::move(debugDestination));
            }
            else if(dest==2)
            {
                const QString sLogPath = SettingsManager::getLogDir(true) + QLatin1Char('/') + QStringLiteral("ieLog.txt");
                DestinationPtr fileDestination(
                    DestinationFactory::MakeFileDestination(
                        sLogPath, LogRotationOption::EnableLogRotation,
                        MaxSizeBytes(Constants::CONFIG_LOGFILE_SIZE), MaxOldLogCount(Constants::CONFIG_LOGFILE_COUNT-1)));
                logger.addDestination(std::move(fileDestination));
            }
        }
    }
    else
        if(dest)
    {
        Logger &logger = Logger::instance();
        logger.setLoggingLevel(Level(level));
    }

    logDest=dest;
    logLevel=level;
}

void EngineDriver::syncDevime()
{
    QMetaObject::invokeMethod(m_connMgr,"syncAllDevTime");
}

void EngineDriver::programWillClose()
{
    //不再接受新连接
    disconnect(m_staServer,&StaServer::newComingConnection,m_userManager,&UserClientManager::newClientConnect);
    /// @date: 2023.12.01 change by mahg
    /// @brief:关闭服务器，防止SDK 瞬间又链接，导致回调函数调用2次
    m_staServer->close();

    QMetaObject::invokeMethod(m_connMgr,"stopDetectUdp");
    QMetaObject::invokeMethod(m_connMgr,"stopManager",Qt::BlockingQueuedConnection);
    QMetaObject::invokeMethod(m_userManager,"finishWork");
}



