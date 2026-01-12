#ifndef USERCLIENTMANAGER_H
#define USERCLIENTMANAGER_H

#include <QObject>
#include <staclient.h>
#include "GlobalDefine.h"
#include "canconnmanager.h"
#include "iEngineCommprotocol.h"
#include "concurrentqueue.h"
#include <shared_mutex>

using UserList=QList<qintptr>;
typedef QMap<qintptr, QStringList> SocketInfoMap;


//管理用户连接的客户端
class UserClientManager : public QObject
{
    Q_OBJECT
public:
    explicit UserClientManager(QObject *parent = nullptr);
    ~UserClientManager();

    UserList getPortListener(const QString& port);
    bool tryGetMsg(PChMessage&);
    void tryPushMsg(PChMessage &);
    std::map<qintptr,StaClient*> getUserClientList() { return userClientList; }

    template<typename T>
    void tryPushMsgs(T& msgs,int size)
    {
        MsgExiste.enqueue_bulk(std::make_move_iterator(msgs.begin()),size);
    }
    template<typename T>
    void tryPushMsgs(T& msgs)
    {
         MsgExiste.enqueue_bulk(std::make_move_iterator(msgs.begin()),msgs.size());
    }
    void getAllUser()const{}

    //非槽函数，需要加锁保护数据安全
    void rxDevReportData(const QString&, const PChMessage &data);
    void recievedFrameFromDev(qintptr userid,PLPChMessage msg);
    void recieveCommnadAnswerFromDev(qintptr userid,PChMessage msg);
    void sendSomeIpDataToWizbusSDK(PLPChMessage msgs);

signals:
    void willFinishedManager();
    void reFreshPortConnectState();
    void deviceChanged(bool isPortChang,bool isBootloader);
    void updateConnectInfoDialog();

public slots:
    void newClientConnect(qintptr socketDescriptor);
    void writeToSocketErr(qintptr id);
    void finishWork();
    void addLinkPort(const QString&, qintptr client);
    void removeLinkPort(const QList<PortClient>);
    void getConnectInfo(SocketInfoMap& infomp);


private:
    std::shared_mutex userClientListPortect;//userClientList有些场景跨线程使用，且不在槽中，保护安全
    std::map<qintptr,StaClient*> userClientList;

    QMap<QString,UserList> PortLinkedInfo;

    moodycamel::ConcurrentQueue<PChMessage> MsgExiste; //已经动态申请的内存
    QTimer* checkMsgExisteTimer;
    std::vector<PChMessage> thowAwayMsg;
private slots:
    void userClientDisconnect(qintptr id);
};

extern std::unique_ptr<UserClientManager> userClientMng;
#endif // USERCLIENTMANAGER_H
