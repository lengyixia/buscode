#ifndef LINRECEIVETHREAD_H
#define LINRECEIVETHREAD_H

#include <QThread>
#include "wizbus_basic_c++.h"

class LinReceiveThread : public QThread
{
    Q_OBJECT
public:
    LinReceiveThread(QObject *parent = nullptr);
    void stopReceive();

signals:
    void recvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

protected:
    void run() override;

private:
    bool m_isRunning = true;
};

#endif // LINRECEIVETHREAD_H
