#include "lintransmitter.h"
#include "wizbus_lin.h"
#include <QDebug>
#include <QTimer>
#include <QDateTime>
#include "linperiodicmessage.h"
#include "projectobject.h"
#include "connobject.h"

static QMap<QString,LinTransmitter*> linTransmitterMap;

void LinTransmitter::appendMsgToTransmitter(LinPeriodicMessage *msg)
{
    if(!msg->isMaster()) return;
    const QString chnName = msg->getChnName();
    if(!linTransmitterMap.contains(chnName))
    {
        linTransmitterMap.insert(chnName,new LinTransmitter(chnName));
    }
    linTransmitterMap[chnName]->appendMessage(msg);
}

void LinTransmitter::removeMsgFromTransmitter(LinPeriodicMessage *msg)
{
    if(!msg->isMaster()) return;
    const QString chnName = msg->getChnName();
    if(!linTransmitterMap.contains(chnName)) return;

    auto &transmitter = linTransmitterMap[chnName];
    transmitter->removeMessage(msg);
    if(transmitter->getMessageCount()==0)
    {
        linTransmitterMap.remove(chnName);
        transmitter->deleteLater();
    }
}

LinTransmitter::LinTransmitter(const QString &chnName,QObject *parent)
    : QObject(parent)
    , m_chnName(chnName)
    , m_curIdx(0)
{
    m_lastTime = QDateTime::currentMSecsSinceEpoch();
    m_timer = new QTimer(this);
    connect(m_timer,&QTimer::timeout,this,&LinTransmitter::onTimeOut);
    m_timer->start(1);
}

int LinTransmitter::getMessageCount()
{
    return m_allMessages.size();
}

void LinTransmitter::appendMessage(LinPeriodicMessage *msg)
{
    m_allMessages.append(msg);
}

void LinTransmitter::removeMessage(LinPeriodicMessage *msg)
{
    m_allMessages.removeOne(msg);
}

void LinTransmitter::onTimeOut()
{
    if(!AppSingleton<ProjectObject>::instance().isRunning()) return;

    for(;m_curIdx<m_allMessages.size();++m_curIdx)
    {
        if(m_allMessages[m_curIdx]->isEnable())
        {
            break;
        }
    }
    if(m_curIdx>=m_allMessages.size())
    {
        m_curIdx = 0;
        return;
    }

    const int curTime = QDateTime::currentMSecsSinceEpoch();
    const int elapsed = curTime - m_lastTime;
    m_lastTime = curTime;
    LinPeriodicMessage *msg = m_allMessages[m_curIdx];
    if(msg->addElapsed(elapsed))
    {
        msg->sendMasterMessage();
        ++m_curIdx;
    }
}
