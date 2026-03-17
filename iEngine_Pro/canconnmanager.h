#ifndef CANCONNMANAGER_H
#define CANCONNMANAGER_H

#include <QObject>
#include "updatedevdialog.h"
#include "GlobalDefine.h"
#include "libusb.h"
#include <QPointer>
#include <QMap>
#include <shared_mutex>

class QNetworkDatagram;
class QUdpSocket;
class QNetworkAddressEntry;
class QTimer;
typedef QPointer<DevClient> QPDevClient;

struct DeviceChannelInfo
{
    DeviceChannelInfo(const ConnectKey& key):connectKey(key) {}
    QString deviceName;
    ConnectKey connectKey;
    QString wizbusVersion;
    TagDeviceType devType;
    typedef QPair<QString,bool/*是否可用，为1时可用，显示白色*/>ChannelPair;
    typedef QList<ChannelPair>  ChnlList;
    QMap<BusType,ChnlList> protocolChannels;
    quint16 getChannelNums(BusType t)const{return protocolChannels[t].size();}
};

constexpr int maxMsgExisteSize=21000;
constexpr int deleteSize=1000;

typedef QSharedPointer<QList<DeviceChannelInfo>> PDeviceChannelInfo;

//管理与下位机连接的类
class CANConnManager : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(CANConnManager)
public:
    explicit CANConnManager(QObject *parent = nullptr);
    ~CANConnManager();

    int getDevcieUdpPort()const;
    QList<QPair<QString,DeviceIpAddrInfo>> getDevIpInfoList()const;
    quint16 getUdpDetectSelfPort()const{return m_UdpDetectDeviceIpPort;}

    //有可能被其他线程直接调用，需加锁保护内部资源
    void UserSendMessageToDev(quint64, PLPChMessage);
    PChMessage GetDevMsgMaked();
signals:
    void protocolPortChanged(PDeviceChannelInfo info);//通知界面更新
    void errorChangeAliasToExsitNanme(const QString& alias);
    void devicePortChange(bool isPortChange,bool isBootLoader);
    void devIpDetected();

public slots:
    void changeAliasName(const QString &keyNameStr,BusType ptype,quint16 channel,const QString& toAlias);//修改别名
    void stopManager();

    void setDeviceHighSpeedEnable(const QString& devName,bool enable);
    void getAllAvailblePorts(QByteArray &arr);
    void getAllDevice(QByteArray &arr);
    void setUpdateDialogPointer(const QString& devName,CANCon::Connect_Type,QPointer<UpdateDevDialog>);
    QString getDevNameByPortName(const QString &portname);//根据端口名获取这个端口所在的设备名
    bool getIsDevEnable(const QString &devName, CANCon::Connect_Type cyt);
    void setDeviceEnable(const QString &devName, CANCon::Connect_Type ct,bool);
    void startDetectUdp();//开始检测设备，包括USB和UDP
    void stopDetectUdp();//停止检测设备
    void detectFtlUsb();
    void detectXinlixUsb();
    void updateFtDevices();
    void setUdpDetectPort(int port);
    void syncAllDevTime();
private:
    /// @date: 2024.07.15 change by mahg
    /// @brief:改为Map存储,提高多个设备时查询效率
    QList<DevClient *> m_AllDevList;

    std::shared_mutex devMapMutex;
    QMap<QString,DevClient *> m_AllDevMap;
    //=====================
    QStringList allValidPort;
    QPDevClient getClientByDeviceKey(const ConnectKey& key);
    /// @date: 2025.09.12 change by mahg
    /// @brief:为了解决多个网卡可能出现IP地址冲突问题，使用单个UDP发送数据时，操作
    /// 系统可能会把消息路由到错误的网卡上，导致发现不了设备，改为根据网卡的IP个数创建UDP
    /// 每个UDP绑定不同的地址
    QMap<QString,QUdpSocket*> m_UdpDetectSocketMap;
    //----------------------------------
    //用于侦探下位机的IP地址
    const quint16 m_UdpDetectDeviceIpPort=51073; //用于侦测下位机发送的255.255.255.255消息端口
    QUdpSocket *m_UdpDetectDeviceIpSocket = nullptr;
    //
    QTimer* m_UdpDetectTimer=nullptr;
    quint16 m_UdpDetectPort=8093; //用于向下位机发送发现设备使用的目标端口
    void CloseAllDev();

    QByteArray seperateLongData;//含有分片包的数据缓存
    uchar nextSeperateNumber=0;

    void refreshAvailableInterfaces(QList<QNetworkAddressEntry>&);
    void procRXChar(QByteArray& buffer, QList<QByteArray> &);
    void getAllPorts(QStringList&);
    libusb_context *context = nullptr;
    void addXinlixUsb(libusb_device *dev, const QString &serNum);
    bool  willFinish=false; //将关闭标志
    QMap<QString,DeviceIpAddrInfo> deviceIpInfo;

    /// @date: 2026.03.17 change by mahg
    /// @brief:向下发送和向上发送各用一个队列，降低设备数量多时对队列的竞争
    moodycamel::ConcurrentQueue<ChMessage*> devSendToUserMsgMaked; //已经创建的对象重复使用
    QTimer* checkMsgFullTimer;
    std::vector<ChMessage*> thowAwayMsg;
private slots:
    void removeFinishedDev();
    void manageDev(const ConnectKey& deviceKey,
                   QString wizverson="");
    void manageDev(const ConnectKey& key,
                   const QString& address,
                   int port,
                   QString wizverson="");
    void manageDev(const ConnectKey& key,
                   libusb_device *dev);

    void sendUdpDetectCommand();
    void recvUdpDetectData();
    void deviceDogOverTime();
    void refreshDev(bool portChanged,bool isBootLoader);
    void recvErrCode(const QString& name, const PChMessage &code);

};

extern std::unique_ptr<CANConnManager> devCommManager;

#endif // CANCONNMANAGER_H
