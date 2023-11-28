#include "linreceivethread.h"
#include <QDebug>
#include "linobject.h"
#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include "wizbus_error.h"

LinReceiveThread::LinReceiveThread(QObject *parent)
    : QThread(parent)
{
}

void LinReceiveThread::stopReceive()
{
    m_isRunning = false;
}

void LinReceiveThread::run()
{
    const int MSGSIZE = 100;
    wb_uint16_t msglen = MSGSIZE;
    PRxMsgVec rxMsgVec;

    while(m_isRunning)
    {
        rxMsgVec.clear();
        msglen = MSGSIZE;
        int ret = wbRecvHandleMsg(AppSingleton<LinObject>::instance().m_recvHandle,rxMsgVec,&msglen,10);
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
