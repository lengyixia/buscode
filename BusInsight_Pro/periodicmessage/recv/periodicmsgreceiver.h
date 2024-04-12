#ifndef PERIODICMSGRECEIVER_H
#define PERIODICMSGRECEIVER_H

#include <QObject>
#include <memory>
#include "appsingleton.h"
#include "wizbus_message.h"
class AllMsgRecver;
class BusDataFrame;

class PeriodicMsgReceiver : public QObject
{
    Q_OBJECT
public:
    WB_HANDLE m_handle;
    explicit PeriodicMsgReceiver(QObject *parent = nullptr);
    ~PeriodicMsgReceiver();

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

#endif // PERIODICMSGRECEIVER_H
