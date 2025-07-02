#include "periodicmsgreceiver.h"
#include "allmsgrecver.h"

#include <QDebug>
#include <QThread>
PeriodicMsgReceiver* pMsgReciever=nullptr;

PeriodicMsgReceiver::PeriodicMsgReceiver(QObject *parent)
    : QObject(parent)
    , m_thread(new QThread)
    , m_allMsgRecver(new AllMsgRecver)
{
    qRegisterMetaType<PDgDoIpData>("PDgDoIpData");
    m_allMsgRecver->moveToThread(m_thread);
    connect(this,&PeriodicMsgReceiver::startRecv,m_allMsgRecver,&AllMsgRecver::onStartRecv);
    connect(this,&PeriodicMsgReceiver::stopRecv,m_allMsgRecver,&AllMsgRecver::onStopRecv);
    connect(m_allMsgRecver,&AllMsgRecver::recvNewMsg,this,&PeriodicMsgReceiver::onRecvNewMsg);
    m_thread->start();
}

PeriodicMsgReceiver::~PeriodicMsgReceiver()
{
    m_thread->quit();
    m_thread->wait();
    delete m_thread;

    m_allMsgRecver->moveToThread(QThread::currentThread());
    delete m_allMsgRecver;

}

int PeriodicMsgReceiver::bindChnToRxHandle(char *chn)
{
    return m_allMsgRecver->bindChn(chn);
}

void PeriodicMsgReceiver::unbindChn(char *chn)
{
   m_allMsgRecver->unbindChn(chn);
}

void PeriodicMsgReceiver::onRecvNewMsg(const PRxhMsg &msgs)
{
    PDataFrames dataframes(new std::vector<std::shared_ptr<BusDataFrame>>());
    dataframes->reserve(msgs->size());
    for(auto &msg : *msgs)
    {
        dataframes->push_back(std::make_shared<BusDataFrame>(msg));
    }
    emit readyRead(dataframes);
}
