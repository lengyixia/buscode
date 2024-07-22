#ifndef ALLMSGRECVER_H
#define ALLMSGRECVER_H

#include <QObject>
#include <memory>
#include "wizbus_message.h"
namespace wizbus{
    struct RxDataMessage;
}
class QTimer;

//在接收消息的线程中使用
//主要功能：负责接收所有来自sdk的周期性消息
class AllMsgRecver : public QObject
{
    Q_OBJECT
public:
    explicit AllMsgRecver(QObject *parent = nullptr);
    ~AllMsgRecver();
    int bindChn(char* chn);
    void unbindChn(char* chn);

signals:
    void recvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

public slots:
    void onStartRecv();
    void onStopRecv(bool delay);

private slots:
    void onRecvTimerTimeout();
    void onDelayTimerTimeout();

private:
    QTimer *m_recvTimer;
    QTimer *m_delayTimer;   //延迟几秒再停止（防止回上来的数据收不到）
    WB_HANDLE m_handle;
};

#endif // ALLMSGRECVER_H
