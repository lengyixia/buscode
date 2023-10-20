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
    const int MSGSIZE = 100;
    wb_uint16_t msglen = MSGSIZE;
    PRxMsgVec rxMsgVec;

    while(m_isRunning)
    {
        rxMsgVec.clear();
        msglen = MSGSIZE;
        int ret = wbRecvHandleMsg(AppSingleton<CanObject>::instance().m_recvHandle,rxMsgVec,&msglen,10);
        //qInfo() << __LINE__ << QString("ret=%1,len=%2").arg(ret).arg(msglen);
        if(ret == WIZBUS_NO_ERROR)
        {
            //qInfo() << __LINE__ << QString("len=%1").arg(msglen);
            for(int i =0;i<msglen;++i)
            {
                //qInfo() << __LINE__ << QString("recv[data:%1,fromt:0x%2]").arg(QString(QByteArray((char*)rxMsgVec[i]->data,rxMsgVec[i]->dataLeng).toHex(' '))).arg(rxMsgVec[i]->option.CanOption.option,2,16,QChar('0'));
                //qDebug() << __LINE__ << QString((char*)(rxMsgVec[0]->PortName));
                emit AppSingleton<CanObject>::instance().readyRead(rxMsgVec);
            }
        }
        else
        {
            QThread::msleep(1);
        }
    }
}
