
#ifndef DEVCLIENT_H
#define DEVCLIENT_H

#include "canconnection.h"
#include <QVector>
#include <QObject>
#include <QTimer>
#include <QHostAddress>
#include <QMutex>
#include "GlobalDefine.h"
#include "libusb.h"
#include <functional>
#include <QDateTime>
#include "WbChnMessage.h"
#include <condition_variable>

enum UPGRADESTEP:uchar{
    HANDSHAKE =0xE2 ,
    MD5CHECK  =0xee ,
    WRITEPROGRESS = 0XE3
};

typedef enum DevType:unsigned char{
    Wizbus=0,  //Wizbus模块
    WizbusWithIOController=Wizbus,//Wizbus和IO混合模块
    EthGateWay,//以太网网关
    WizbusWithEthGateWay=EthGateWay,//以太网网关和Wizbus混合模块
    UNKNOWN=0xff
}TagDeviceType;

typedef std::function<int(QString&,PChMessage&)> MATCHFUNCTION;
class QTimer;

//和下位机的连接管理类，一个下位机一个对象
class DevClient:public QObject
{
    Q_OBJECT
public:
    DevClient(const ConnectKey& key,TagDeviceType maybeDevType,QObject* parent=nullptr);
    DevClient(const ConnectKey& key,const QString& address,int port,TagDeviceType maybeDevType,QObject* parent=nullptr
           );
    DevClient(const ConnectKey& key,libusb_device *dev,TagDeviceType maybeDevType,QObject* parent=nullptr); //xilin_usb
    ~DevClient();
    const ConnectKey& getConnectKey()const{return connection->getConnectKey();}
    QString getDeviceName()const{return m_DeviceName;}
    DeviceRunState getDeviceRunState()const{return appState;}

    void setWizbusVersion(const QString& wizbusV){wizbusVersion=wizbusV;}
    QString getWizbusVersion()const{return wizbusVersion;}
    int getDeviceFunction()const{return devFunction;}
    QString getDeviceModelStr()const;
    TagDeviceType getDevType()const{return devType;}
    void startWatchDog();
    void stopWatchDog();

    const QMap<BusType,QStringList>& getProtocolAliasList()const {return ProtocolChannel_AliasList;}
    bool ifMatchProtocolAlias(BusType,const QString& name);
    bool ifIsMe(const ConnectKey& key);
    bool ifHasPort(const QString& portname,BusType& proto,int& index);
    bool ifHasPort(const QString& portname);
    bool getIsEnable()const{return m_isEnable;}

    void synvcDeviceTime();

    bool getDevnameResult=false;
    bool getFiremVersionResult=false;
    bool getDevPortListResult=false;
    bool getDevFunctionResult=false;

    bool operator == (const DevClient &other)const  {
        return this->getConnectKey() == other.getConnectKey();
    }


signals:
    void feedDogOverTime();
    void finishedWork();//工作结束信号
    void channelInfoChange(bool isPortChange,bool isBootLoader);
    void recieveUpdateUnswer(UPGRADESTEP,quint8);//执行更新时的信号
    void devCommError(int errocode,bool isTx); //下位机通信失败
    void recvDeviceErrorCode(const QString& name,const PChMessage& errcode);
public slots:
    int startWork();
    void pauseWork();
    //停止，并将删除此设备
    void stopWork();
    void sendUserDataToDev(quint64 userid, QByteArray& data);
    bool setAlias(BusType,int channel,const QString& alis);//修改某一通道别名

    //下发下位机升级包，升级专用
    void sendUpdateDataToDev(const PByteArr& data);
    void feedDog();
    void updateValidPort(QStringList& list);
    void setEnable(bool b);
    void setHighSpeedEnable(bool enable);
    void recDevData(PLPChMessage data);
private:
    //重要字段，下位机名称，默认为连接的名称
    QString m_DeviceName;
    QString wizbusVersion; //下位机协议版本
    std::pair<BusType,int> getAliasInfo(const QString&);
    //UDP通信时地址和端口号
    QHostAddress udpAddress;
    int udpPort;
    //看门狗
    QTimer* dogTimer=nullptr;
    /// @date: 2026.01.08 change by mahg
    /// @brief:添加一个变量，防止频繁启动dogTimer，导致性能下降
    std::atomic<bool> hasDataTravelling{false};

    //连接管理：发现设备时自动连接，中途可以手动关闭
    typedef QSharedPointer<CANConnection> PCanconect;
    PCanconect connection;

    bool isUpgrading=false; //是否正在升级固件
    bool writeAble=false; //是否可写
    QList<MATCHFUNCTION> functionList; //应答回调函数

    //下位机能力列表，存储通道别名，可修改
    QMap<BusType,QStringList> ProtocolChannel_AliasList;
    QStringList ValidPortList; //有效端口列表,每次下位机列表变化都刷新
    QMutex chanelMutex;
    bool m_isEnable=true; //新增
    bool is_Valid;
    QString getChannelNameByRec(const QByteArray& arr)const;
#ifdef TEST_USB_PERFERMENCE
    int allRecvFrames=0;
#endif
    int devFunction=0;
    DeviceRunState appState;
    /// @date: 2024.11.12 change by mahg
    /// @brief:funciton 采用加密算法，解密funciton
    int decryptyFunciton(const QByteArray& arr);
    int highSpeedEnableNum=0;
    TagDeviceType devType=UNKNOWN;

private slots:
    //下位机发送的数据

    void analisisCapabilityData(const QByteArray& data);//解析能力集数据
    void analisisUpgradeRespData(const QByteArray &data);
    void dealDevCommError(int errorcode,bool isTx);
    void disConnectWizbus();//与下位机断开连接
    int  connectToWizbus(); //连接下位机
    bool analysisCommandAnswer(QString &string, PChMessage &arr);
    //当正在升级固件时此函数不发任何数据
    int checkUnswerFunction(quint64 userId, QByteArray head, QDateTime settime, QString &name, PChMessage &rec);
    bool getPortIsValid(const QString& portname);//端口是否可用：端口没重名，或者在重名的第一个

};


#endif // DEVCLIENT_H
