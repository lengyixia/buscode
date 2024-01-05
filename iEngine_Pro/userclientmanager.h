#ifndef USERCLIENTMANAGER_H
#define USERCLIENTMANAGER_H

#include <QObject>
#include <QMutex>
#include <staclient.h>
#include "GlobalDefine.h"
#include "canconnmanager.h"
#include "iEngineCommprotocol.h"
#include "concurrentqueue.h"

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

    bool getPortIsListen(const QString& port);
    bool tryGetMsg(PChMessage&);
    void tryPushMsg(PChMessage &);

    bool tryGetPraw(PByteArr&);
    void tryPushPraw(PByteArr&);

    template<typename T>
    void tryPushPraws(T& raws,int size)
    {
        RawDataQueue.enqueue_bulk(std::make_move_iterator(raws.begin()),size);
    }

    template<typename T>
    void tryPushPraws(T& raws)
    {
        RawDataQueue.enqueue_bulk(std::make_move_iterator(raws.begin()),raws.size());
    }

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
signals:
    void willFinishedManager();
    void reFreshPortConnectState();
    void portLinkedChanged(const QStringList&);
    void deviceChanged();
public slots:
    void newClientConnect(int socketDescriptor);
    void writeToSocketErr(int id);

    void recievedFrameFromDev(PLPChMessage msg);
    void recieveCommnadAnswerFromDev(PChMessage msg);
    void finishWork();
    void addLinkPort(const QString&);
    void removeLinkPort(const QStringList& list);

private:
    std::map<int,StaClient*> userClientList;
    QMap<QString,qint16> PortLinkedInfo;

    //2个队列顺序不可以交换
    moodycamel::ConcurrentQueue<PByteArr> RawDataQueue;//已经为Rawdata 申请的指针列表
    moodycamel::ConcurrentQueue<PChMessage> MsgExiste; //已经动态申请的内存
private slots:
    void userClientDisconnect(int id);
};

#define USERMANAGER UserClientManager::instance()
#endif // USERCLIENTMANAGER_H
