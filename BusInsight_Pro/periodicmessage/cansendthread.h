#ifndef CANSENDTHREAD_H
#define CANSENDTHREAD_H

#include <QThread>

class CanSendThread : public QThread
{
public:
    explicit CanSendThread(QObject *parent = nullptr);
    void stopSend() { m_running = false; };

protected:
    void run() override;

private:
    bool m_running;
};

#endif // CANSENDTHREAD_H
