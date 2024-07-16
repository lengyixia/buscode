#ifndef PERIODICMSGRECEIVER_H
#define PERIODICMSGRECEIVER_H

#include <QObject>
#include <memory>
#include "appsingleton.h"
#include "allmsgrecver.h"

class BusDataFrame;

//使用AppSingleton封装成单例对象
//主要功能：创建一个接收消息的线程，并不断的通过AllMsgRecver对象来接收sdk收到的周期性消息
class PeriodicMsgReceiver : public QObject
{
    Q_OBJECT
public:

    explicit PeriodicMsgReceiver(QObject *parent = nullptr);
    ~PeriodicMsgReceiver();
    int bindChnToRxHandle(char* chn);
    void unbindChn(char* chn);
signals:
    void startRecv();
    void stopRecv(bool delay);
    void readyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);

public slots:
    void onRecvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

private:
    QThread *m_thread;
    AllMsgRecver *m_allMsgRecver;
};
extern PeriodicMsgReceiver* pMsgReciever;
#endif // PERIODICMSGRECEIVER_H
