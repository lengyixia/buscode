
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
    EthGateWay,//以太网网关
    UNKNOWN=0xff
}TagDeviceType;



typedef std::function<int(QString&,PByteArr&)> MATCHFUNCTION;
class QTimer;

//和下位机的连接管理类，一个下位机一个对象
class DevClient:public QObject
{
    Q_OBJECT
public:
    DevClient(QString _name, CANCon::Connect_Type _type,QObject* parent=nullptr);
    DevClient(QString _name, CANCon::Connect_Type _type,const QString& address,int port,QObject* parent=nullptr
           );
    DevClient(libusb_device *dev, const QString& number,
              CANCon::Connect_Type ctype,QObject* parent=nullptr); //xilin_usb
    ~DevClient();
    QString getDevName() const
    {
        return m_DeviceName;
    }
    const QString& getConnectName()const{return connection->getConnectName();}
    CANCon::Connect_Type getConnectType() const
    {
        return m_ConnectType;
    }

    void setConnectType(CANCon::Connect_Type _type)
    {
        m_ConnectType = _type;
    }

    DeviceRunState getDeviceRunState()const{return appState;}

    void setWizbusVersion(const QString& wizbusV){wizbusVersion=wizbusV;}
    QString getWizbusVersion()const{return wizbusVersion;}
    int getDeviceFunction()const{return devFunction;}
    TagDeviceType getDevType()const{return devType;}
    void startWatchDog();
    void stopWatchDog();

    const QMap<BusType,QStringList>& getProtocolAliasList()const {return ProtocolChannel_AliasList;}
    bool ifMatchProtocolAlias(BusType,const QString& name);
    bool ifIsMyDeviceName(const QString& name,CANCon::Connect_Type ctype);
    bool ifIsMyConnectName(const QString& name,CANCon::Connect_Type ctype);
    bool ifHasPort(const QString& portname,BusType& proto,int& index);
    bool ifHasPort(const QString& portname);
    bool getIsEnable()const{return m_isEnable;}

    void synvcDeviceTime();

    bool getDevnameResult=false;
    bool getFiremVersionResult=false;
    bool getDevPortListResult=false;
    bool getDevFunctionResult=false;


signals:
    void feedDogOverTime();
    void recievedChannelMessage(PLPChMessage channelMessage);
    void recievedChannelSetMessage(PChMessage chCmdMessage);
    void finishedWork();//工作结束信号
    void channelInfoChange(bool isPortChange,bool isBootLoader);
    void recieveUpdateUnswer(UPGRADESTEP,quint8);//执行更新时的信号
    void devCommError(int errocode,bool isTx); //下位机通信失败
    void recvDeviceErrorCode(const QString& name,const PByteArr& errcode);
    void recvDIPortData(const QString& name,const PByteArr& data);
public slots:
    int startWork();
    void pauseWork();
    //停止，并将删除此设备
    void stopWork();
    void sendUserDataToDev(qintptr userid, QByteArray& data);
    bool setAlias(BusType,int channel,const QString& alis);//修改某一通道别名

    //下发下位机升级包，升级专用
    void sendUpdateDataToDev(const PByteArr& data);
    void feedDog();
    void updateValidPort(QStringList& list);
    void changeEnable();

private:
    //重要字段，标识下位机连接的身份：名称和连接方式
    QString m_DeviceName;
    CANCon::Connect_Type m_ConnectType;
    QString wizbusVersion; //下位机协议版本
    std::pair<BusType,int> getAliasInfo(const QString&);
    //UDP通信时地址和端口号
    QHostAddress udpAddress;
    int udpPort;
    //看门狗
    QTimer* dogTimer=nullptr;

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

    TagDeviceType devType=UNKNOWN;
    DeviceRunState appState;

private slots:
    //下位机发送的数据
    void recDevData(PBList data);
    void analisisCapabilityData(const QByteArray& data);//解析能力集数据
    void analisisUpgradeRespData(const PByteArr &data);
    void dealDevCommError(int errorcode,bool isTx);
    void disConnectWizbus();//与下位机断开连接
    int  connectToWizbus(); //连接下位机
    void analysisCommandAnswer(QString &string, PByteArr &arr);
    //当正在升级固件时此函数不发任何数据
    int checkUnswerFunction(qintptr userId, QByteArray head, QDateTime settime, QString &name, PByteArr& rec);
    void setIsUpgrade(bool toValue);
    bool getPortIsValid(const QString& portname);//端口是否可用：端口没重名，或者在重名的第一个

};

inline bool operator == (const DevClient &c1, const DevClient &c2)
{
    return c1.getDevName() == c2.getDevName();
}

#endif // DEVCLIENT_H
