#ifndef ENGINEDRIVER_H
#define ENGINEDRIVER_H

#include "userclientmanager.h"
#include <QSharedMemory>
#include <QPointer>
#include "qtsinglecoreapplication.h"

struct DevExpadState{
    bool isExpade;
    QMap<QString/*BusName*/,bool> BusExpadeState;
    DevExpadState():isExpade(true),BusExpadeState(){}
    explicit DevExpadState(bool b):isExpade(b){

    }
};

class CANConnManager;
class StaServer;

#ifdef __linux__
struct udev;
#endif

class EngineDriver:public QObject
{
    Q_OBJECT

public:
    explicit EngineDriver(QObject *parent = 0);
    ~EngineDriver();

public slots:
    void qsaMessageReceived(const QString &msg);

signals:
    void ftdi_usbDevRemoved();
    void ftdi_usbDevPlugged();

protected:
#ifdef QT_GUI_LIB
    //捕获操作系统消息
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    bool nativeEvent(const QByteArray &eventType, void *message, qintptr *result)override;
#else
    bool nativeEvent(const QByteArray &eventType, void *message, long *result)override;
#endif
#endif
	
private slots:


    void setLocolTcpPort(int port);

    void setLogPara(int level,int dest);

    void syncDevime();

    void programWillClose();


private:
    void registerSysEvent();
    CANConnManager *m_connMgr;
    UserClientManager* m_userManager;
    StaServer *m_staServer;

    PDeviceChannelInfo deviceInfo=nullptr;
#ifdef __WIN32__
    HANDLE hMap=nullptr;
#elif __linux__
    int hMap=-1;
#endif
    void* pMemBuffer=nullptr;
    void creatMMapWritePort(int port);
    StaServer* creatServer(int port,bool chooseOther);
    void readLogSettings();


    int logLevel;
    int logDest=0;

#ifdef __linux__
    struct udev* usbwatch=nullptr;
#endif
};

#endif // ENGINEDRIVER_H
