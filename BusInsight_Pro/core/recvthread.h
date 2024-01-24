#ifndef RECVTHREAD_H
#define RECVTHREAD_H

#include <QThread>
namespace wizbus{
    struct RxDataMessage;
}

class RecvThread : public QThread
{
    Q_OBJECT
public:
    explicit RecvThread(QObject *parent = nullptr);
    void setRunning(bool running) { m_running = running; }

signals:
    void recvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

protected:
    void run() override;

private:
    bool m_running;
};

#endif // RECVTHREAD_H
