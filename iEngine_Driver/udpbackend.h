#ifndef UDPBACKEND_H
#define UDPBACKEND_H

#if defined(__WIN32__)
#include <WinSock2.h>
#include <Windows.h>
#elif defined(__linux__)
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
typedef int SOCKET;
#define INVALID_SOCKET -1
#define SOCKET_ERROR -1
typedef struct sockaddr_in SOCKADDR_IN;
typedef struct sockaddr SOCKADDR;
#endif
#include "canconnection.h"
#include <QUdpSocket>
#include <QObject>
#include <QHostAddress>
#include <QNetworkDatagram>
#include <QTimer>



class UDPBackend : public CANConnection
{
    Q_OBJECT
public:
    explicit UDPBackend(const ConnectKey& key, const QString& addr, int port, QObject* parent);
    virtual ~UDPBackend();
public slots:
    int open()override;
    int close()override;
    int write(const QByteArray& arr)override;
    int readAll(QByteArray&)override;
    void startAutoRead();
    void stopAutoRead();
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
    bool m_getDevInfo=false;
    bool m_getDevAlias=false;
    QTimer* requestDevInfoTime=nullptr;

    std::thread readAndAnalysisThread;
    std::atomic_bool analysisEnable=false;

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
    struct timeval timeout;

private slots:
    void PackDataAndSendToDev();
    void sendUsersDataToDev();
};

#endif // UDPBACKEND_H
