#ifndef CANRECEIVETHREAD_H
#define CANRECEIVETHREAD_H

#include <QThread>
#include "wizbus_basic_c++.h"

class CanReceiveThread : public QThread
{
    Q_OBJECT
public:
    CanReceiveThread(QObject *parent = nullptr);
    void setRunning(bool running) { m_running = running; }

signals:
    void recvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

protected:
    void run() override;

private:
    bool m_running;
};

#endif // CANRECEIVETHREAD_H
