#include "clientwatchdog.h"
#include <QDebug>
#include <QTime>
#include "QsLog.h"

ClientWatchDog::ClientWatchDog(QObject *parent)
    : QObject(parent),
      m_isAlive(true),
    m_dogTimer(new QTimer(this))
{
    m_dogTimer->setInterval(1500);
    connect(m_dogTimer, &QTimer::timeout, [&](){
        QLOG_DEBUG() << "feed false dog" << "current time:" << QTime::currentTime().toString();
        m_isAlive=false;
        emit feedDogFail();
        m_dogTimer->stop();
    });
}


ClientWatchDog::~ClientWatchDog()
{
    m_dogTimer->stop();
    m_dogTimer->deleteLater();
}

void ClientWatchDog::startWatch()
{
    m_dogTimer->start();
}

