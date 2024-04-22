#ifndef CANCONNECTION_H
#define CANCONNECTION_H

#include <QObject>
#include <QHostAddress>
#include "GlobalDefine.h"
#include <QThread>

#define RXBUFFERHEAD 1024
/// @date: 2024.04.18 change by mahg
/// @brief:一次读取的消息字节数加大
// #define RXBUFFERBODY 1024*16
//改为
#define RXBUFFERBODY 1024*64
#define UNUSERESERVED 1024

typedef QSharedPointer<QList<PByteArr>> PBList;
//负责建立下位机的连接，并发送数据（接口类）
class CANConnection : public QObject
{
    Q_OBJECT
public:
    CANConnection(QString connName, QObject* parent,int maxpacksize);
    virtual ~CANConnection();
    bool getIsOpened()const{return m_isOpen;}
    bool getDevnameResult=false;
    bool getFiremVersionResult=false;
    bool getDevPortListResult=false;
    virtual void setEnable(bool b){m_Enable=b;}
    const QString& getConnectName()const{return connectName;}
    bool checkConnectName(const QString& nm)const{return connectName==nm;}
    void startWriteThread();

    virtual void PackDataAndSendToDev(QByteArray &data, uchar version);

signals:
    void readyToRead();
    void recievedFrameData(PBList);
    void CommError(int errorcode,bool isTx);
    void revDevAlias(const QString& alias);
    void recDevFirmware(const QString& alias);
public slots:
    virtual int open()=0;
    virtual int write(const QByteArray&)=0;
    virtual int close()=0;
    virtual int readAll(QByteArray&)=0;
    virtual void startAutoRead()=0;
    virtual void stopAutoRead()=0;
    virtual void requestDeviceInfo();
    virtual void requestDeviceName(); //请求下位机名字
    virtual void requestPowerList(); //请求下位机能力列表
    virtual void requestDeviceFirmWare(); //请求下位机软件版本
    virtual void setDeviceTime();

protected:
    const QString connectName; //下位机建立链接时的名字，重要字段，在构造函数中赋值，之后不再变更，作为标识下位机身份的手段
    virtual void procRXChar(const QByteArray& data, size_t start, size_t dtleng, QByteArray& left);
    void procRXChar(const QByteArray& data,size_t start,size_t dtleng, QList<PByteArr> &ret,QByteArray& left);
    bool m_isOpen=false;
    std::atomic_int8_t m_Enable;
    PBConcurrentQue dataToTxDev;
    std::condition_variable writeCv;
    bool sendEnable=true;
    QThread* writeThread=nullptr;
    int maxPackSize;

private:
    QByteArray seperateLongData;//含有分片包的数据缓存
    uchar nextSeperateNumber=0;
    virtual void sendPackedDataToDev();

};

#endif // CANCONNECTION_H
