#include "DataReceiver.h"

#include"wizbus_error.h"
#include"wizbus_basic.h"
#include"wizbus_docan.h"
#include"wizbus_can.h"
#include"lasaLog.h"
#include<QApplication>

DataReceiver::DataReceiver(QObject *parent) : QObject(parent)
{

}

void DataReceiver::onCurPortChanged(const QString portName)
{
    m_curPort=portName.toLatin1().data();
    sabug<<"m_curPort:"<<m_curPort;
    sabug<<"m_dataLen:"<<m_dataLen;
}

void DataReceiver::onStart(bool start)
{
    sabug<<"m_dataLen:"<<m_dataLen;
    while(start)
    {
        QApplication::processEvents();
        int ret=wbRecvDoCanData(m_curPort.data(),m_receiveCache,&m_dataLen,10);
        if(ret==SUCCESS)
        {

            QByteArray reqest((char*)m_receiveCache,m_dataLen);
            sabug<<"reqest:"<<reqest;
            emit sigReceivedData(reqest.toHex());
        }
    }
}
