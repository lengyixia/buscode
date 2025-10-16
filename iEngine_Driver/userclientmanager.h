#ifndef USERCLIENTMANAGER_H
#define USERCLIENTMANAGER_H

#include <QObject>
#include <QMutex>
#include <staclient.h>
#include "GlobalDefine.h"
#include "canconnmanager.h"
#include "iEngineCommprotocol.h"
#include "concurrentqueue.h"

using UserList=QList<qintptr>;
typedef QMap<qintptr, QStringList> SocketInfoMap;


//管理用户连接的客户端
class UserClientManager : public QObject
{
    Q_OBJECT
public:
    explicit UserClientManager(QObject *parent = nullptr);
    ~UserClientManager();
    static UserClientManager *instance()
    {
        static QMutex mutex;
        static QScopedPointer<UserClientManager> inst;
        if (Q_UNLIKELY(!inst)) {
            mutex.lock();
            if (!inst) inst.reset(new UserClientManager());
            mutex.unlock();
        }
        return inst.data();
    }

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
signals:
    void willFinishedManager();
    void reFreshPortConnectState();
    void deviceChanged(bool isPortChang,bool isBootloader);
    void updateConnectInfoDialog();

public slots:
    void newClientConnect(qintptr socketDescriptor);
    void writeToSocketErr(qintptr id);
    void recievedFrameFromDev(qintptr userid,PLPChMessage msg);
    void recieveCommnadAnswerFromDev(qintptr userid,PChMessage msg);
    void finishWork();
    void addLinkPort(const QString&, qintptr client);
    void removeLinkPort(const QList<PortClient>);
    void rxDevDIPortData(const QString&, const PChMessage &data);
    void getConnectInfo(SocketInfoMap& infomp);
private:

    std::map<qintptr,StaClient*> userClientList;
    QMap<QString,UserList> PortLinkedInfo;

    moodycamel::ConcurrentQueue<PChMessage> MsgExiste; //已经动态申请的内存
    QTimer* checkMsgExisteTimer;
    std::vector<PChMessage> thowAwayMsg;
private slots:
    void userClientDisconnect(qintptr id);
    void sendSomeIpDataToWizbusSDK(PLPChMessage msgs);
};

#define USERMANAGER UserClientManager::instance()
#endif // USERCLIENTMANAGER_H
