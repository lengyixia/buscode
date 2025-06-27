#ifndef PERIODICMSGRECEIVER_H
#define PERIODICMSGRECEIVER_H

#include <QObject>
#include <memory>
#include "appsingleton.h"
#include "allmsgrecver.h"
#include "busdataframe.h"
#include "diagnosewindow.h"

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
    /// @date: 2025.05.29 change by mahg
    /// @brief:改为传递一个智能指针，提升效率
    void readyRead(const PDataFrames &dataframes);
    void recvDoipRawData(PDgDoIpData data);

public slots:
    void onRecvNewMsg(const PRxhMsg &msgs);


private:
    QThread *m_thread;
    AllMsgRecver *m_allMsgRecver;
};
extern PeriodicMsgReceiver* pMsgReciever;
#endif // PERIODICMSGRECEIVER_H
