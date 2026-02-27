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
    inline bool tryGetMsg(PChMessage& msg){return MsgExiste.try_dequeue(msg);}
    inline void tryPushMsg(PChMessage & msg){MsgExiste.enqueue(std::move(msg));}

    template<typename T>
    inline void tryPushMsgs(T& msgs,int size)
    {
        MsgExiste.enqueue_bulk(std::make_move_iterator(msgs.begin()),size);
    }
    template<typename T>
    inline void tryPushMsgs(T& msgs)
    {
         MsgExiste.enqueue_bulk(std::make_move_iterator(msgs.begin()),msgs.size());
    }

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

    QMap<QString,UserList> PortLinkedInfo;

    moodycamel::ConcurrentQueue<PChMessage> MsgExiste; //已经动态申请的内存
    QTimer* checkMsgFullTimer;
    std::vector<PChMessage> thowAwayMsg;
private slots:

};

extern std::unique_ptr<UserClientManager> userClientMng;
#endif // USERCLIENTMANAGER_H
