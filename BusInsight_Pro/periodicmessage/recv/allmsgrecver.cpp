#include "allmsgrecver.h"
#include "periodicmsgreceiver.h"

#include <QDebug>
#include <QTimer>

#include "wizbus_basic_c++.h"
#include "wizbus_error.h"
#include "wizbus_basic.h"

AllMsgRecver::AllMsgRecver(QObject *parent)
    : QObject(parent)
{
    int ret = wbCreateRecvHandle(&m_handle,20000);
    qDebug() << "wbCreateRecvHandle:" << ret;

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
    return wbBindChnToHandle(m_handle,chn);
}

void AllMsgRecver::unbindChn(char *chn)
{
    wbUnbindChnFromHandle(m_handle,chn);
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
    PRxhMsg rxMsgVec(new PRxMsgVec);
    wb_uint32_t msglen;
    /// @date: 2025.05.29 change by mahg
    /// @brief:根据当前队列中有多少个数据进行读取
    wbGetMsgNumInRecvQueueByHandle(m_handle,&msglen);
    wb_uint16_t readNum=msglen;
    ret = wbRecvHandleMsg(m_handle,*rxMsgVec,&readNum,10);
    if(ret==SUCCESS)
    {
        emit recvNewMsg(rxMsgVec);
    }
}

void AllMsgRecver::onDelayTimerTimeout()
{
    m_recvTimer->stop();
}
