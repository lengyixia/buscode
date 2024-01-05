#ifndef UDPBACKEND_H
#define UDPBACKEND_H

#include <winsock2.h>
#include "canconnection.h"
#include <QUdpSocket>
#include <QObject>
#include <QHostAddress>
#include <QNetworkDatagram>
#include <QTimer>
#include <condition_variable>



class UDPBackend : public CANConnection
{
    Q_OBJECT
public:
    explicit UDPBackend(QString &devName, CANCon::Connect_Type type,const QString& addr,int port,QObject* parent);
    virtual ~UDPBackend();
public slots:
    int open()override;
    int close()override;
    int write(PByteArr)override;
    int readAll(QByteArray&)override;
    void startAutoRead()override;
    void stopAutoRead()override;
    void requestDeviceName()override;
    void requestDeviceInfo()override;

signals:
    void stopTx();

protected slots:
    virtual void readPendingDatagrams();
    void recvAndAnalysisRxData();

protected:
    void startTxWorker();
    void stopTxWorker();
    void startRead();
    void startWrite();
    QByteArray getResponse(const QByteArray &prefix, QByteArray &rxData);

    int openWinUdpSocket();

    QByteArray m_TxBuffer;

    bool m_getDevInfo=false;
    bool m_getDevAlias=false;
    QTimer* requestDevInfoTime=nullptr;
    QTimer* writeDlay=nullptr;

    QThread* analysisThread=nullptr;
    bool analysisEnable=false;

//    int writenum=0;
    QByteArray rxBuffer;
    QByteArray lastLeft;
    SOCKET sockServer;
    bool openState=false;
    static std::atomic_int serverport;
    SOCKADDR_IN addr_dev;   //服务器的地址数据结构
#ifdef TEST_USB_PERFERMENCE
    int allRecvBytes=0;
    int allRecvFrames=0;
#endif

private:
    void sendPackedDataToDev()override;
};

#endif // UDPBACKEND_H
