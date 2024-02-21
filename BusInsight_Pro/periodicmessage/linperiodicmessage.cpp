#include "linperiodicmessage.h"
#include <QDebug>
#include "wizbus_lin.h"
#include "connobject.h"
#include "projectobject.h"
#include "databasemanager.h"
#include "lintransmitter.h"
#include "appmessagebox.h"
#include <QElapsedTimer>

LinPeriodicMessage::LinPeriodicMessage(bool isMaster, quint8 id, const QString &chnName, bool enable, int delay,int times,const QByteArray &message, const QString &comment)
    : m_isMaster(isMaster)
    , m_id(id)
    , m_chnName(chnName)
    , m_enable(enable)
    , m_delay(delay)
    , m_times(times)
    , m_message(message)
    , m_comment(comment)
    , m_elapsed(0)
    , m_active(true)
    , m_finishTimes(0)
{
    LinTransmitter::appendMsgToTransmitter(this);
}

//elapsed不能被复制
LinPeriodicMessage::LinPeriodicMessage(const LinPeriodicMessage &lpm)
    : m_isMaster(lpm.m_isMaster)
    , m_id(lpm.m_id)
    , m_chnName(lpm.m_chnName)
    , m_enable(lpm.m_enable)
    , m_delay(lpm.m_delay)
    , m_message(lpm.m_message)
    , m_comment(lpm.m_comment)
    , m_elapsed(0)
    , m_active(lpm.m_active)
{
    LinTransmitter::appendMsgToTransmitter(this);
}

LinPeriodicMessage::~LinPeriodicMessage()
{
    removeSlaveMessage();
    LinTransmitter::removeMsgFromTransmitter(this);
}

void LinPeriodicMessage::setChnName(const QString &chnName)
{
    m_elapsed = 0;
    LinTransmitter::removeMsgFromTransmitter(this);
    m_chnName = chnName;
    LinTransmitter::appendMsgToTransmitter(this);
}

void LinPeriodicMessage::setEnable(bool enable)
{
    m_enable = enable;
    m_finishTimes = 0;
    m_elapsed = 0;
}

void LinPeriodicMessage::setMessageLen(int len)
{
    const int msgSize = m_message.size();
    if(len > msgSize)
    {
        QByteArray tmp(len - msgSize,0);
        m_message.append(tmp);
    }
    else
    {
        m_message.truncate(len);
    }
}

void LinPeriodicMessage::setBitData(int column, quint8 data)
{
    if(m_message.size()<=column || column<0) return;
    m_message[column] = data;
}

bool LinPeriodicMessage::isNeedSend()
{
    return m_enable && m_active && (m_times == 0 || m_finishTimes<m_times);
}

bool LinPeriodicMessage::addElapsed(int elapsed)
{
    m_elapsed += elapsed;
    if(m_elapsed >= m_delay)
    {
        m_elapsed = 0;
        return true;
    }
    return false;
}

void LinPeriodicMessage::sendMasterMessage()
{
    QString realName = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    if(realName.isEmpty()) return;

    const int size = m_message.size();
    if(size==0)
    {
        wbLinMasterSendHead(realName.toLatin1().data(),
                            m_id);
    }
    else
    {
        wbLinMasterSendHeadWithData(realName.toLatin1().data(),
                                    m_id,
                                    reinterpret_cast<wb_uint8_t*>(m_message.data()),
                                    size,
                                    1);
    }
    if(m_times != 0 && ++m_finishTimes >= m_times)
    {
        setEnable(false);
        emit AppSingleton<ProjectObject>::instance().updateMsgModel(this,false);
    }
}

void LinPeriodicMessage::configureSlaveMessage()
{
    if(m_isMaster) return;
    if(m_message.size()==0) //数据长度为0一定是master
    {
        AppMessageBox::critical(nullptr,"Error","Failed to configure slave data, slave data length will not be zero.");
        return;
    }

    QString realName = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    if(realName.isEmpty()) return;

    int ret = 0;
    QElapsedTimer testE;
    testE.start();
    ret = wbSetLinSlaveData(realName.toLatin1().data(),
                      m_id,
                      (wb_uint8_t*)(m_message.data()),
                      m_message.size(),
                      1);

    qDebug() << __LINE__ << ret << m_message.size() << testE.elapsed();

    testE.start();
    ret = wbEnableLinSlaveData(realName.toLatin1().data(),
                         m_id,
                         1);

    qDebug() << __LINE__ << ret << testE.elapsed();
}

void LinPeriodicMessage::removeSlaveMessage()
{
    if(m_isMaster) return;
    QString realName = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    if(realName.isEmpty()) return;

    QElapsedTimer testE;
    testE.start();
    int ret = wbClearLinSlaveData(realName.toLatin1().data(),m_id);
    qDebug() << __func__ << ret << testE.elapsed();
}

void LinPeriodicMessage::setDataFromDb(const QString &chnName, quint8 id)
{
    m_chnName = chnName;
    m_id = id;
    auto pMessage = AppSingleton<DataBaseManager>::instance().getLdfFrame(chnName,id);
    if(!pMessage) return;

    setMessageLen(pMessage->size());
    auto itEnd = pMessage->mySignals().constEnd();
    for(auto it = pMessage->mySignals().constBegin();it!=itEnd;++it)
    {
        const ASAM::LDF::LdfSignal *pSignal = it.value().signal;
        auto defValueVec = pSignal->defaultValue();
        if(defValueVec.isEmpty()) continue;
        double rawValue = defValueVec.at(0);
        pMessage->encode((uint8_t*)m_message.data(),rawValue,pSignal->name());
    }
    m_enable = true;
}
