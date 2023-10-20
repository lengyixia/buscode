#ifndef CANRECEIVETHREAD_H
#define CANRECEIVETHREAD_H

#include <QThread>

class CanReceiveThread : public QThread
{
public:
    CanReceiveThread(QObject *parent = nullptr);

    void stopReceive();

protected:
    void run() override;

private:
    bool m_isRunning = true;
};

#endif // CANRECEIVETHREAD_H
