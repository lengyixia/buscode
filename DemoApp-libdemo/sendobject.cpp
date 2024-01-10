#include "sendobject.h"
#include <QDateTime>
#include <QtEndian>
#include "wizbus_can.h"
#include "wizbus_error.h"
#include <QDebug>
QAtomicInt SendObject::allFramesHasSend=0;
QAtomicInteger<long long> SendObject::number=0;

SendObject::SendObject(QObject *parent)
    : QObject{parent}
{

}

SendObject::SendObject(const QString & nm, int alltms, int frames, int jgtm, int sid, QObject *parent)
    :QObject(parent),portname(nm),allSendTimes(alltms),oneSendFrames(frames),jiangeTime(jgtm),startId(sid)
{
    tm=new QTimer(this);
    tm->setInterval(jiangeTime);
    tm->callOnTimeout(this,&SendObject::sendFrames);
    tm->start();
}

void SendObject::clearAllSend()
{
    allFramesHasSend=0;
}

void SendObject::clearNum()
{
    number=0;
}

void SendObject::setUserData(const QByteArray &data)
{
    usrData=data;
}

void SendObject::sendFrames()
{
    if(oneSendFrames<=0) oneSendFrames=1;
    if(allSendTimes<0) allSendTimes=1;

        if(--allSendTimes<0)
            {
               quit();
            }
        int sendNumThisTime=0;;
        for(int i=0;i<oneSendFrames;i++)
        {
               int ret=0;
            if(useMyData)
               {
                   ret=makeAndSend(usrData,i);
                if(ret==SUCCESS)
                {
                    sendNumThisTime++;
                }
               }
            else
               {
                QByteArray data(oneFrameSize,0);
                if(useTimeData)
                {
                    quint64 times=QDateTime::currentMSecsSinceEpoch();
                    qToBigEndian(times);
                    memcpy(data.data(),&times,data.size()>8?8:data.size());
                }
                else
                {
                    auto num=number.fetchAndAddOrdered(1);
                    num=qToBigEndian(num);
                    memcpy(data.data(),&num,data.size()>8?8:data.size());

                }
                ret=makeAndSend(data,i);
                if(ret==SUCCESS)
                {
                    sendNumThisTime++;
                }
            }           
        }
        allFramesHasSend.fetchAndAddOrdered(sendNumThisTime);
        emit allSendFrame(allFramesHasSend.loadAcquire());
    }


void SendObject::quit()
{
    tm->stop();
    emit finished(portname);
}

int SendObject::makeAndSend(const QByteArray &data, int num)
{
        quint8 option=0;
        if(isCanfd)  option|=1<<7;
        if(isBrs) option|=1<<6;
        int ret=wbSendCanDataMsg(portname.toLatin1().data(),startId+num,(uchar*)data.data(),data.size(),option);
        return ret;
}
