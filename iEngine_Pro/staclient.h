#ifndef STACLIENT_H
#define STACLIENT_H

#include <QTcpSocket>
#include <QObject>
#include <QMultiHash>
#include "WbChnMessage.h"
#include "QTimer"

class StaClientPrivate;
class StaServer;

//用户端连接类
class StaClient : public QTcpSocket
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(StaClient)
public:
    StaClient(int socketDescriptor,QObject* parent);
    virtual ~StaClient();

    int getClientSocketDescriptor();
    QString getClientAddress();

    bool ifIsListenPort(const QString& alias);
    bool ifIsMyId(int id);

public slots:
    void freshDeviceInfo();
    void getAllAvaPorts();//请求端口
    void getAllDeviceNames();
    void quit();
    void sendPortListToUser(const QByteArray &arr);
    void sendDeviceListToUser(const QByteArray &arr);
    void sendFrameToUser(PChMessage);

private slots:
    void sendBufferToUser();

signals:
    void clientDisconnect(int);
    void writeToSocketError(int);
    void finishWork();
    void portAdded(const QString& str);
    void portRemoved(const QStringList& str);
    void SendMessageToDev(PLPChMessage msg);
protected:

private:
    StaClientPrivate * const d_ptr;
    int myClientId;
    //接收什么协议的，哪个别名设备的消息
    QStringList listenPortList;
    QTimer* sendToUserDlay;
    moodycamel::ConcurrentQueue<PChMessage> TxBuffer;


    void addConnectAlias(const QString&);//增加监视的设备
    void removeConnectAlias(const QString&); //删除监视的设备
    void writeFrame(const QByteArray& data);
    void checkTxBufferSize();
    std::vector<PChMessage> vecTx;
    QByteArray txToUserArr;


#ifdef TEST_USB_PERFERMENCE
    int allWillTxSize=0;
#endif

};

#endif // STACLIENT_H
