#include "cansendthread.h"
#include "canperiodicmessage.h"
#include <QElapsedTimer>
#include <QDebug>

CanSendThread::CanSendThread(QObject *parent)
    : QThread(parent)
    , m_running(true)
{

}

void CanSendThread::run()
{
    QElapsedTimer e;
    e.start();
    int elapsed = 0;
    while(m_running)
    {
        elapsed = e.elapsed();
        if(elapsed>=1)
        {
            QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
            for(auto msg : CanPeriodicMessage::m_allCycleMessage)
            {
                if(msg->addElapsed(elapsed))
                {
                    msg->sendMessage();
                }
            }
            e.restart();
        }
    }
}
