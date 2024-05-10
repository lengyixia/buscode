#include<QDebug>
#include "RecvThread.h"
#include"wizbus_basic.h"
#include"wizbus_types.h"
#include"wizbus_basic_c++.h"
#include"wizbus_error.h"
#include"AppSingleton.h"
#include"Project.h"

RecvThread::RecvThread(QObject *parent)
    : QThread{parent}
{}

void RecvThread::run()
{
    wb_uint16_t msglen = 6000;
    PRxMsgVec rxMsgVec;
    int ret = 0;

    forever
    {
        rxMsgVec.clear();
        ret = wbRecvHandleMsg(AppSingleton<Project>::instance().m_handle,rxMsgVec,&msglen,10);
        if(ret == SUCCESS)
        {
            for(auto item:rxMsgVec)
            {
                qDebug()<<"receive data:"<<item->data;
            }
        }
        else
        {
            QThread::msleep(5);
        }
    }
}
