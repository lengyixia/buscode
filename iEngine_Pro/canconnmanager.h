#ifndef CANCONNMANAGER_H
#define CANCONNMANAGER_H

#include <QObject>
#include <QMutex>
#include "updatedevdialog.h"
#include "GlobalDefine.h"
#include "libusb.h"
#include <QPointer>
#include <QMap>

class QNetworkDatagram;
class QUdpSocket;
class QNetworkAddressEntry;
class QTimer;
typedef QPointer<DevClient> QPDevClient;

struct DeviceChannelInfo
{
    DeviceChannelInfo() {}
    QString deviceName;
    bool isDevEnable;
    CANCon::Connect_Type connetType;
    QString wizbusVersion;
    typedef QPair<QString,bool/*是否可用，为1时可用，显示白色*/>ChannelPair;
    typedef QList<ChannelPair>  ChnlList;
    QMap<BusType,ChnlList> protocolChannels;
    quint16 getChannelNums(BusType t)const{return protocolChannels[t].size();}
};
typedef QSharedPointer<QList<DeviceChannelInfo>> PDeviceChannelInfo;

//管理与下位机连接的类
class CANConnManager : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(CANConnManager)
public:

    static CANConnManager *instance()
    {
        static QMutex mutex;
        static QScopedPointer<CANConnManager> inst;
        if (Q_UNLIKELY(!inst)) {
            mutex.lock();
            if (!inst) inst.reset(new CANConnManager());
            mutex.unlock();
        }
        return inst.data();
    }
    ~CANConnManager();

    int getDevcieUdpPort()const;

signals:
    void protocolPortChanged(PDeviceChannelInfo info);//通知界面更新
    void willEndManager();//即将结束管理
    void errorChangeAliasToExsitNanme(const QString& alias);
    void devicePortChange(bool isPortChange,bool isBootLoader);

public slots:
    void changeAliasName(const QString&  devName,CANCon::Connect_Type ctype,BusType ptype,quint16 channel,const QString& toAlias);//修改别名
    void stopManager();
    void UserSendMessageToDev(PLPChMessage);
    void getAllAvailblePorts(QByteArray &arr);
    void getAllDevice(QByteArray &arr);
    void setUpdateDialogPointer(const QString& devName,CANCon::Connect_Type,QPointer<UpdateDevDialog>);
    QString getDevNameByPortName(const QString &portname);//根据端口名获取这个端口所在的设备名
    bool getIsDevEnable(const QString &devName, CANCon::Connect_Type cyt);
    void changeDevEnable(const QString &devName, CANCon::Connect_Type ct);
    void startDetectUdp();//开始检测设备，包括USB和UDP
    void stopDetectUdp();//停止检测设备
    void detectFtlUsb();
    void detectXinlixUsb();
    void updateFtDevices();
    void setUdpDetectPort(int port);
    void syncAllDevTime();
private:
    explicit CANConnManager(QObject *parent = nullptr);
    QList<DevClient *> m_AllDev;
    QPDevClient getClientBySeriesNumber(const QString &number);
    QStringList allValidPort;
    QPDevClient getClientByNameAndCTyple(const QString& name,CANCon::Connect_Type ctype);
    QUdpSocket *m_UdpDetectSocket = nullptr;
    QTimer* m_UdpDetectTimer=nullptr;
    quint16 m_UdpDetectPort=8093;
    void CloseAllDev();

    QByteArray seperateLongData;//含有分片包的数据缓存
    uchar nextSeperateNumber=0;

    void refreshAvailableInterfaces(QList<QNetworkAddressEntry>&);
    void procRXChar(QByteArray& buffer, QList<QByteArray> &);
    void getAllPorts(QStringList&);
    libusb_context *context = nullptr;
    void addXinlixUsb(libusb_device *dev, const QString &serNum);
    DevClient* getDevByName(const QString& name)const;
    bool  willFinish=false; //将关闭标志
private slots:
    void removeFinishedDev();
    void manageDev(const QString& name,
                   CANCon::Connect_Type=CANCon::Connect_Type::FTDI_USB,
                   QString wizverson="");
    void manageDev(const QString& name,
                   const QString& address,
                   int port,
                   CANCon::Connect_Type=CANCon::Connect_Type::NET_UDP,
                   QString wizverson="");
    void manageDev(
                   libusb_device *dev,
                   const QString& seriesnum,
                   CANCon::Connect_Type=CANCon::Connect_Type::XILINX_ZYNQ_USB
                   );

    void sendUdpDetectCommand();
    void recvUdpDetectData();
    void deviceDogOverTime();
    void refreshDev(bool portChanged,bool isBootLoader);
    void recvErrCode(const QString& name,const PByteArr& code);

};

#endif // CANCONNMANAGER_H
