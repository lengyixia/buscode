#ifndef STACLIENT_H
#define STACLIENT_H

#include <QObject>
#include <QMultiHash>
#include <thread>
#include <mutex>
#include <QMap>
#include <condition_variable>
#include "WbChnMessage.h"
#include "QTimer"

class StaServer;
using PortClient=QPair<QString,quint64>;
//用户端连接类
/// @date: 2025.09.12 change by mahg
/// @brief:由于使用QTcpSocket，导致没法跨线程写数据
/// 导致必须用invoke 函数，后期可考虑改为 SOCKET，不用QTCPSOKCET
/// 以提升性能
class StaClient : public QObject
{
    Q_OBJECT
public:
    enum ClientWorkMode{
        WizbusClient,
        SomeIpClient
    };
    StaClient(qintptr socketDescriptor,quint64 clinetId,int port,QObject* parent);
    ~StaClient();

    qintptr getClientSocketDescriptor()const;
    int getClientPort()const;

    bool ifIsMyId(quint64 id)const;
    void setWorkMode(ClientWorkMode mode){workMode=mode;}
    ClientWorkMode getWorkMode()const{return workMode;}

public slots:
    void freshDevWhenConnect();
    void freshDeviceInfo(bool isPortChange, bool isBootLoaer);
    void getAllAvaPorts();//请求端口
    void getAllDeviceNames();
    void sendPortListToUser(const QByteArray &arr);
    void sendDeviceListToUser(const QByteArray &arr);
    //只能按值传递，可能在多个线程调用
    void sendFrameToUser(PChMessage);
    void sendFramesToUser(PLPChMessage list);


    QStringList getListenPortList();
    void sendSomeIpDataToWizbus(LPChMessage &msg);

    //因为iengine 关闭导致的停止
    void proFinishClose();
private slots:
    void readSocketData();
    void disconnetced();
signals:   
    void willFinishByUser(quint64);//因为通信错误或者应用层socket关闭
    void portAdded(const QString& str,quint64);
    void signalSetHighSpeedMode(const QString&,bool enable);
protected:

private:
    const quint64 myClientId; //为socketDicription+创建的时间（微秒时间戳）
    const qintptr socketDicription;
    //接收什么协议的，哪个别名设备的消息
    QStringList listenPortList;

    moodycamel::ConcurrentQueue<QByteArray> TxBuffer;

    void addConnectAlias(const QString&);//增加监视的设备
    void removeConnectAlias(const QString&); //删除监视的设备
    //因为上层导致的停止，如SDK的应用关闭
    void stopWorkByUser();
    std::vector<QByteArray> vecTx;

    QMap<QString,bool> highSpedState;

    void setHighSped(const QString& str, bool enable);
    ClientWorkMode workMode=WizbusClient;
    unsigned short sport;
    QByteArray mRxBufer;

    std::thread  writeThread;
    std::thread  readThread;
    std::mutex writeMutex;
    std::condition_variable writeCv;

#ifdef TEST_USB_PERFERMENCE
    int allWillTxSize=0;
#endif
    bool socketAvaliable=true;
    std::atomic<bool> needSend=false;
    void sendBufferToUser();
};

#endif // STACLIENT_H
