#include "allmsgrecver.h"
#include "periodicmsgreceiver.h"

#include <QDebug>
#include <QTimer>

#include "wizbus_basic_c++.h"
#include "wizbus_error.h"

AllMsgRecver::AllMsgRecver(QObject *parent)
    : QObject(parent)
{
    m_timer = new QTimer(this);
    connect(m_timer,&QTimer::timeout,this,&AllMsgRecver::onTimeout);
}

AllMsgRecver::~AllMsgRecver()
{
    qDebug() << __func__;
}

void AllMsgRecver::onStartRecv()
{
    m_timer->start(1);
}

void AllMsgRecver::onStopRecv()
{
    m_timer->stop();
}

void AllMsgRecver::onTimeout()
{
    int ret = 0;
    PRxMsgVec rxMsgVec;
    wb_uint16_t msglen = 10000;

    ret = wbRecvHandleMsg(AppSingleton<PeriodicMsgReceiver>::instance().m_handle,rxMsgVec,&msglen,10);
    if(ret==SUCCESS)
    {
        emit recvNewMsg(rxMsgVec);
    }
}
