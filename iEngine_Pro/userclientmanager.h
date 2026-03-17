#ifndef USERCLIENTMANAGER_H
#define USERCLIENTMANAGER_H

#include <QObject>
#include <staclient.h>
#include "GlobalDefine.h"
#include "canconnmanager.h"
#include "iEngineCommprotocol.h"
#include "concurrentqueue.h"
#include <shared_mutex>

using UserList=QList<quint64>;

typedef QMap<qintptr, QStringList> SocketInfoMap;


//管理用户连接的客户端
class UserClientManager : public QObject
{
    Q_OBJECT
public:
    explicit UserClientManager(QObject *parent = nullptr);
    ~UserClientManager();

    UserList getPortListener(const QString& port);
    PChMessage GetUserMsgMaked();

    //非槽函数，需要加锁保护数据安全
    void rxDevReportData(const QString&, const PChMessage &data);
    void recievedFrameFromDev(quint64 userid,PLPChMessage msg);
    void recieveCommnadAnswerFromDev(quint64 userid, PChMessage msg);
    void sendSomeIpDataToWizbusSDK(PLPChMessage msgs);
    void removeLinkPort(const QList<PortClient>);

signals:
    void reFreshPortConnectState();
    void deviceChanged(bool isPortChang,bool isBootloader);
    void updateConnectInfoDialog();

public slots:
    void newClientConnect(qintptr socketDescriptor);
    void userMngfinishWork();//软件关闭时执行
    void addLinkPort(const QString&, quint64 client);
    void getConnectInfo(SocketInfoMap& infomp);

private:
    std::shared_mutex userClientListPortect;//userClientList有些场景跨线程使用，且不在槽中，保护安全
    std::map<quint64,StaClient*> userClientList;
    std::shared_mutex PortLinkedInfoPortect;
    QMap<QString,UserList> PortLinkedInfo;
    moodycamel::ConcurrentQueue<ChMessage*> userSendToDevMsgMaked; //已经创建的对象重复使用
    QTimer* checkMsgFullTimer;
    std::vector<ChMessage*> thowAwayMsg;
private slots:

};

extern std::unique_ptr<UserClientManager> userClientMng;
#endif // USERCLIENTMANAGER_H
