#include "allmsgrecver.h"
#include "periodicmsgreceiver.h"

#include <QDebug>
#include <QTimer>

#include "wizbus_basic_c++.h"
#include "wizbus_error.h"

AllMsgRecver::AllMsgRecver(QObject *parent)
    : QObject(parent)
{
    m_recvTimer = new QTimer(this);
    connect(m_recvTimer,&QTimer::timeout,this,&AllMsgRecver::onRecvTimerTimeout);

    m_delayTimer = new QTimer(this);
    m_delayTimer->setSingleShot(true);
    connect(m_delayTimer,&QTimer::timeout,this,&AllMsgRecver::onDelayTimerTimeout);
}

AllMsgRecver::~AllMsgRecver()
{
    qDebug() << __func__;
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
    PRxMsgVec rxMsgVec;
    wb_uint16_t msglen = 10000;

    ret = wbRecvHandleMsg(AppSingleton<PeriodicMsgReceiver>::instance().m_handle,rxMsgVec,&msglen,10);
//    for(auto &it : rxMsgVec)
//    {
//        if(it->protocol > 3)
//        {
//            qDebug() << __LINE__ << it->protocol;
//        }
//    }
    if(ret==SUCCESS)
    {
        emit recvNewMsg(rxMsgVec);
    }
}

void AllMsgRecver::onDelayTimerTimeout()
{
    m_recvTimer->stop();
}
