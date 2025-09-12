#ifndef STACLIENT_H
#define STACLIENT_H

#include <QTcpSocket>
#include <QObject>
#include <QMultiHash>
#include "WbChnMessage.h"
#include "QTimer"
#include <condition_variable>

class StaClientPrivate;
class StaServer;
using PortClient=QPair<QString,qintptr>;
//用户端连接类
/// @date: 2025.09.12 change by mahg
/// @brief:由于使用QTcpSocket，导致没法跨线程写数据
/// 导致必须用invoke 函数，后期可考虑改为 SOCKET，不用QTCPSOKCET
/// 以提升性能
class StaClient : public QTcpSocket
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(StaClient)
public:
    enum ClientWorkMode{
        WizbusClient,
        SomeIpClient
    };
    StaClient(qintptr socketDescriptor,qintptr timems,QObject* parent);
    virtual ~StaClient();

    qintptr getClientSocketDescriptor()const;
    QString getClientAddress()const;

    bool ifIsMyId(qintptr id)const;
    void setWorkMode(ClientWorkMode mode){workMode=mode;}
    ClientWorkMode getWorkMode()const{return workMode;}

public slots:
    void freshDevWhenConnect();
    void freshDeviceInfo(bool isPortChange, bool isBootLoaer);
    void getAllAvaPorts();//请求端口
    void getAllDeviceNames();
    void quit();
    void sendPortListToUser(const QByteArray &arr);
    void sendDeviceListToUser(const QByteArray &arr);
    void sendFrameToUser(PChMessage);
    void sendFrameToUser(PLPChMessage list);
    QStringList getListenPortList();
    void sendSomeIpDataToWizbus(LPChMessage &msg);

private slots:
    void sendBufferToUser();
    void writeFrame(QByteArray data);
    void writeFrame(PByteArr data);
signals:
    void clientDisconnect(qintptr);
    void writeToSocketError(qintptr);
    void finishWork();
    void portAdded(const QString& str,qintptr);
    void portRemoved(const QList<PortClient>&);
    void SendMessageToDev(qintptr,PLPChMessage msg);
    void signalSetHighSpeedMode(const QString&,bool enable);
    void recvSomeIpDataMsg(PLPChMessage msg);
protected:

private:
    StaClientPrivate * const d_ptr;
    const qintptr myClientId;
    //接收什么协议的，哪个别名设备的消息
    QStringList listenPortList;
    /// @date: 2025.09.11 change by mahg
    /// @brief:修改原因见87行
    // QTimer* sendToUserDlay;
    QTimer* detectConnectTime;
    moodycamel::ConcurrentQueue<PChMessage> TxBuffer;

    void addConnectAlias(const QString&);//增加监视的设备
    void removeConnectAlias(const QString&); //删除监视的设备


    void checkTxBufferSize();
    std::vector<PChMessage> vecTx;
    // QByteArray txToUserArr;

    QMap<QString,bool> highSpedState;

    void setHighSped(const QString& str, bool enable);
    ClientWorkMode workMode=WizbusClient;

#ifdef TEST_USB_PERFERMENCE
    int allWillTxSize=0;
#endif
    moodycamel::ConcurrentQueue<PByteArr> ArrHasRequested; //已经动态申请的QBytArray
    /// @date: 2025.09.11 change by mahg
    /// @brief:修改：用QTimer没法做到实时性和低CPU占用率兼得，
    /// 改用独立线程和条件变量
    std::thread txDataToUserThread;
    bool sendEnable=true;
    bool isHighSped=false;
    std::condition_variable txDataCv;
    std::atomic_char newDevDataCome=false;
};

#endif // STACLIENT_H
