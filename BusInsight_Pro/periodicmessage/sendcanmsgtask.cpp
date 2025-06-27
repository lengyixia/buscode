#include "sendcanmsgtask.h"
#include <QTimer>
#include <QDateTime>
#include "canperiodicmessage.h"
#include <QDebug>

SendCanMsgTask::SendCanMsgTask(QObject *parent)
    : QObject(parent)
{
    m_timer = new QTimer(this);
    //m_timer->setTimerType(Qt::PreciseTimer);
    connect(m_timer,&QTimer::timeout,this,&SendCanMsgTask::onTimeOut);
}

void SendCanMsgTask::run()
{

}

void SendCanMsgTask::onProStatusChange(bool isRunning)
{
    if(isRunning)
    {
        m_lastTime = QDateTime::currentMSecsSinceEpoch();
        m_timer->start(1);
    }
    else
    {
        m_timer->stop();
    }
}

void SendCanMsgTask::onTimeOut()
{
    m_curTime = QDateTime::currentMSecsSinceEpoch();
    m_elapsed = m_curTime - m_lastTime;
    m_lastTime = m_curTime;

    if(m_elapsed >= 1)
    {
        QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
        for(auto msg : CanPeriodicMessage::m_allCycleMessage)
        {
            if(msg->addElapsed(m_elapsed))
            {
                msg->sendMessage();
            }
        }
    }
}
