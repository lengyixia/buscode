#ifndef ALLMSGRECVER_H
#define ALLMSGRECVER_H

#include <QObject>
#include <memory>
namespace wizbus{
    struct RxDataMessage;
}
class QTimer;

class AllMsgRecver : public QObject
{
    Q_OBJECT
public:
    explicit AllMsgRecver(QObject *parent = nullptr);
    ~AllMsgRecver();

signals:
    void recvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

public slots:
    void onStartRecv();
    void onStopRecv();

private slots:
    void onTimeout();

private:
    QTimer *m_timer;
};

#endif // ALLMSGRECVER_H
