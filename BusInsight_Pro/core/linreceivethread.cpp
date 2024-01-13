#include "linreceivethread.h"
#include <QDebug>
#include "linobject.h"
#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include "wizbus_error.h"

LinReceiveThread::LinReceiveThread(QObject *parent)
    : QThread(parent)
    , m_running(true)
{
}

void LinReceiveThread::run()
{
    const int MSGSIZE = 100;
    wb_uint16_t msglen = MSGSIZE;
    PRxMsgVec rxMsgVec;

    while(m_running)
    {
        rxMsgVec.clear();
        msglen = MSGSIZE;
        int ret = wbRecvHandleMsg(AppSingleton<LinObject>::instance().m_recvHandle,rxMsgVec,&msglen,10);
        if(ret == SUCCESS)
        {
            emit recvNewMsg(rxMsgVec);
        }
        else
        {
            QThread::msleep(1);
        }
    }
}
