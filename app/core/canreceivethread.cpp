#include "canreceivethread.h"
#include <QDebug>
#include "canobject.h"
#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include "wizbus_error.h"

CanReceiveThread::CanReceiveThread(QObject *parent)
    : QThread(parent)
{
}

void CanReceiveThread::stopReceive()
{
    m_isRunning = false;
}

void CanReceiveThread::run()
{
    const int MSGSIZE = 1000;
    wb_uint16_t msglen = MSGSIZE;
    PRxMsgVec rxMsgVec;

    while(m_isRunning)
    {
        rxMsgVec.clear();
        msglen = MSGSIZE;
        int ret = wbRecvHandleMsg(AppSingleton<CanObject>::instance().m_recvHandle,rxMsgVec,&msglen,10);
        if(ret == WIZBUS_NO_ERROR)
        {
            emit recvNewMsg(rxMsgVec);
        }
        else
        {
            QThread::msleep(1);
        }
    }
}
