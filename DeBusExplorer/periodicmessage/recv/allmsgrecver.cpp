#include "allmsgrecver.h"

#include <QDebug>
#include <QTimer>
#include "Debus_Common.h"
#include "Debus_Common_CPP.h"
#include <QDateTime>



AllMsgRecver::AllMsgRecver(QObject *parent)
    : QObject(parent)
{
    CreateRecvHandle(&m_handle,20000);
    m_recvTimer = new QTimer(this);
    connect(m_recvTimer,&QTimer::timeout,this,&AllMsgRecver::onRecvTimerTimeout);
    m_delayTimer = new QTimer(this);
    m_delayTimer->setSingleShot(true);
    connect(m_delayTimer,&QTimer::timeout,this,&AllMsgRecver::onDelayTimerTimeout);
}

AllMsgRecver::~AllMsgRecver()
{
    //此对象在一个静态全局对象中，静态全局对象在程序退出后销毁，比SDK销毁的晚，所以不能调用此函数
//    wbDestroyRecvHandle(m_handle);
    qDebug() << __func__;
}

int AllMsgRecver::bindChn(char *chn)
{
    return BindChnToHandle(m_handle,chn);
}

void AllMsgRecver::unbindChn(char *chn)
{
    UnbindChnFromHandle(m_handle,chn);
}

void AllMsgRecver::onStartRecv()
{
    m_delayTimer->stop();
    m_recvTimer->start(1);
}

void AllMsgRecver::onStopRecv(bool delay)
{
    m_delayTimer->start(delay);
}

void AllMsgRecver::onRecvTimerTimeout()
{
    int ret = 0;
    PRxhMsg msg(new std::vector<std::shared_ptr<DeBusDevice::RxDataMessage>>);
    c_uint32_t msglen;
    /// @date: 2025.05.29 change by mahg
    /// @brief:根据当前队列中有多少个数据进行读取
    GetMsgNumInRecvQueueByHandle(m_handle,&msglen);
    qDebug()<<"start read:"<<QDateTime::currentMSecsSinceEpoch();
    ret = RecvHandleMsg(m_handle,*msg,&msglen,10);
    qDebug()<<"read over:"<<QDateTime::currentMSecsSinceEpoch()<<"ret:"<<ret<<"num:"<<msglen;
    if(ret==SUCCESS)
    {
        emit recvNewMsg(msg);
    }
}

void AllMsgRecver::onDelayTimerTimeout()
{
    m_recvTimer->stop();
}
