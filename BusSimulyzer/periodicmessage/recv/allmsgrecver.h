#ifndef ALLMSGRECVER_H
#define ALLMSGRECVER_H

#include <QObject>
#include <memory>
#include "Debus_Types.h"
namespace DeBusDevice{
    struct RxDataMessage;
}
class QTimer;

//在接收消息的线程中使用
//主要功能：负责接收所有来自sdk的周期性消息
typedef QSharedPointer<std::vector<std::shared_ptr<DeBusDevice::RxDataMessage>>> PRxhMsg;
class AllMsgRecver : public QObject
{
    Q_OBJECT
public:
    explicit AllMsgRecver(QObject *parent = nullptr);
    ~AllMsgRecver();
    int bindChn(char* chn);
    void unbindChn(char* chn);

signals:
    /// @date: 2025.05.29 change by mahg
    /// @brief:改为传递一个智能指针，提升效率
    void recvNewMsg(const PRxhMsg &msgs);

public slots:
    void onStartRecv();
    void onStopRecv(bool delay);

private slots:
    void onRecvTimerTimeout();
    void onDelayTimerTimeout();

private:
    QTimer *m_recvTimer;
    QTimer *m_delayTimer;   //延迟几秒再停止（防止回上来的数据收不到）
    C_HANDLE m_handle;
};

#endif // ALLMSGRECVER_H
