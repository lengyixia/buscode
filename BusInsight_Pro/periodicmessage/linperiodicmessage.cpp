#include "linperiodicmessage.h"
#include "connobject.h"
#include "projectobject.h"
#include "databasemanager.h"
#include "lintransmitter.h"
#include "appmessagebox.h"

#include <QDebug>
#include <QElapsedTimer>

#include "wizbus_lin.h"
#include "wizbus_error.h"

extern bool isChinese;
LinPeriodicMessage::LinPeriodicMessage()
    : m_enable(false)
    , m_elapsed(0)
    , m_active(true)
    , m_finishTimes(0)

{
    LinTransmitter::appendMsgToTransmitter(this);
}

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
        QString err = isChinese? "Error" : "错误";
        QString title = isChinese? "Failed to configure slave data, slave data length will not be zero." : "配置从属数据失败，slave数据长度不会为零.";
        AppMessageBox::critical(nullptr,err,title);
        return;
    }

    QString realName = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    if(realName.isEmpty()) return;

    int ret = 0;
    ret = wbSetLinSlaveData(realName.toLatin1().data(),
                            m_id,
                            (wb_uint8_t*)(m_message.data()),
                            m_message.size(),
                            1);

    qDebug() << __LINE__ << ret;

    ret = wbEnableLinSlaveData(realName.toLatin1().data(),
                               m_id,
                               1);

    qDebug() << __LINE__ << ret;
}

void LinPeriodicMessage::removeSlaveMessage()
{
    if(m_isMaster) return;
    QString realName = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    if(realName.isEmpty()) return;

    int ret = wbClearLinSlaveData(realName.toLatin1().data(),m_id);
    qDebug() << __func__ << ret;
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

QString LinPeriodicMessage::toString() const
{
    QString msgStr;
    msgStr += QString("%1,%2,%3,%4,%5,%6,%7,").arg(m_id)
                                              .arg(m_chnName)
                                              .arg(m_message.size())
                                              .arg(m_enable)
                                              .arg(m_delay)
                                              .arg(m_times)
                                              .arg(m_comment);
    for(int i=0;i<m_message.size();++i)
    {
        msgStr += QString::number((unsigned char)m_message.at(i));
        if(i+1!=m_message.size()) msgStr += ",";
    }
    return msgStr;
}

void LinPeriodicMessage::setFromString(const QString &dataStr)
{
    QStringList rawDataList = dataStr.split(",");
    Q_ASSERT(rawDataList.size()>=3);
    int dataLen = rawDataList[2].toInt();
    Q_ASSERT(dataLen+7==rawDataList.size());

    quint8 id = rawDataList[0].toInt();
    QString chnName = rawDataList[1];
    bool enable = rawDataList[3].toInt();
    int delay = rawDataList[4].toInt();
    int times = rawDataList[5].toInt();
    QString comment = rawDataList[6];
    QByteArray ba;
    for(int i =7;i<rawDataList.size();++i)
    {
        ba.push_back(rawDataList[i].toInt());
    }

    setId(id);
    setChnName(chnName);
    setComment(comment);
    setDelay(delay);
    setTimes(times);
    m_message = ba;
    setEnable(enable);
}
