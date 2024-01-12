//#include "cantransmitter.h"
//#include <QTimer>
//#include <QDateTime>
//#include "canperiodicmessage.h"
//#include "projectobject.h"
//#include <QDebug>

//static QMap<QString,CanTransmitter*> canTransmitterMap;

//void CanTransmitter::appendMsgToTransmitter(CanPeriodicMessage *msg)
//{
//    const QString chnName = msg->getChnName();
//    if(!canTransmitterMap.contains(chnName))
//    {
//        canTransmitterMap.insert(chnName,new CanTransmitter(chnName));
//    }
//    canTransmitterMap[chnName]->appendMessage(msg);
//}

//void CanTransmitter::removeMsgFromTransmitter(CanPeriodicMessage *msg)
//{
//    const QString chnName = msg->getChnName();
//    if(!canTransmitterMap.contains(chnName)) return;

//    auto transmitter = canTransmitterMap[chnName];
//    transmitter->removeMessage(msg);
//    if(transmitter->getMessageCount()==0)
//    {
//        canTransmitterMap.remove(chnName);
//        transmitter->deleteLater();
//    }
//}

//CanTransmitter::CanTransmitter(const QString &chnName, QObject *parent)
//    : QObject(parent)
//    , m_chnName(chnName)
//    , m_lastTime(QDateTime::currentMSecsSinceEpoch())
//{
//    m_timer = new QTimer(this);
//    m_timer->setTimerType(Qt::PreciseTimer);
//    connect(m_timer,&QTimer::timeout,this,&CanTransmitter::onTimeOut);
//    m_timer->start(1);
//}

//void CanTransmitter::onTimeOut()
//{
//    if(!AppSingleton<ProjectObject>::instance().isRunning()) return;

//    const int curTime = QDateTime::currentMSecsSinceEpoch();
//    const int elapsed = curTime - m_lastTime;
//    m_lastTime = curTime;

//    for(int i =0;i<m_allMessages.size();++i)
//    {
//        CanPeriodicMessage *msg = m_allMessages[i];
//        if(msg->addElapsed(elapsed))
//        {
//            msg->sendMessage();
//        }
//    }
//}
