#include "recvthread.h"
#include "recvhandle.h"
#include "wizbus_basic_c++.h"
#include "wizbus_error.h"

RecvThread::RecvThread(QObject *parent)
    : QThread(parent)
    , m_running(true)
{
}

void RecvThread::run()
{
    wb_uint16_t msglen = 3000;
    PRxMsgVec rxMsgVec;
    int ret = 0;

    while(m_running)
    {
        rxMsgVec.clear();
        ret = wbRecvHandleMsg(AppSingleton<RecvHandle>::instance().m_handle,rxMsgVec,&msglen,10);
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
