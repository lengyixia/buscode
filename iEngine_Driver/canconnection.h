#ifndef CANCONNECTION_H
#define CANCONNECTION_H

#include <QObject>
#include <QHostAddress>
#include "GlobalDefine.h"
#include <QTimer>
#include "WbChnMessage.h"
#include <condition_variable>

#define RXBUFFERHEAD 1024
/// @date: 2024.04.18 change by mahg
/// @brief:一次读取的消息字节数加大
#define USBRXBUFFERBODY 1024*16
#define UDPRXBUFFERBODY 1024*64
#define UNUSERESERVED 1024

class  DevClient;

//负责建立下位机的连接，并发送数据（接口类）
enum DeviceRunState{
    BootLoader=0,
    App=1
};

class CANConnection : public QObject
{
    Q_OBJECT
public:
    CANConnection(const ConnectKey& ckey, QObject* parent,int maxpacksize,int period,int version=0);
    virtual ~CANConnection();
    bool getIsOpened()const{return m_isOpen;}

    void setEnable(bool b){m_Enable=b;}
    const ConnectKey& getConnectKey()const{return connectKey;}
    void enquequeDataToSend(QByteArray &data);


signals:
    void readyToRead();
    void recievedFrameData(PLPChMessage);
    void CommError(int errorcode,bool isTx);
    void revDevAlias(const QString& alias);
    void recDevFirmware(const QString& alias);
public slots:
    virtual int open()=0;
    virtual int write(const QByteArray&)=0;
    virtual int close()=0;
    virtual int readAll(QByteArray&)=0;
    virtual void requestDeviceInfo();
    virtual void requestDeviceName(); //请求下位机名字
    virtual void requestPowerList(); //请求下位机能力列表
    virtual void requestDeviceFirmWare(); //请求下位机软件版本
    virtual void requestDeviceFunction();//请求下位机功能版本（高配版或低配版）
    virtual void setDeviceTime();
    void setHighSpeedEnable(bool b);

protected:
    const ConnectKey connectKey; //下位机建立链接时的名字和类型，重要字段，在构造函数中赋值，之后不再变更，作为标识下位机身份的手段
    virtual void procRXChar(const QByteArray& data, size_t start, size_t dtleng, QByteArray& left);
    void procRXChar(const QByteArray& data,size_t start,size_t dtleng, LPChMessage &ret,QByteArray& left);
    bool m_isOpen=false;
    std::atomic_int8_t m_Enable;
    PBConcurrentQue dataToTxDev;

    int maxPackSize;
    int m_sendPeriod; //数据发送周期
    int packedVersion=0;

    /// @date: 2025.09.11 change by mahg
    /// @brief:用定时器，当在标定时，设interval为0会导致占用CPU过高，不用定时器了
    /// 改用线程和条件变量
    // QTimer* m_WriteTimer=nullptr;
    //改为
    bool workHighSped=false;
    std::thread writeThread;
    bool sendEnable=true;
    std::condition_variable writeDataCv;
    std::atomic_char newUserDataCome=false;
    //----------------

    DevClient* m_parent;

private:
    QByteArray seperateLongData;//含有分片包的数据缓存
    uchar nextSeperateNumber=0;

};

#endif // CANCONNECTION_H
