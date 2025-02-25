#include "ethernetperiodicmessage.h"
#include "wizbus_basic.h"

QMutex EthernetPeriodicMessage::m_allMsgMutex=QMutex();
QList<EthernetPeriodicMessage*> EthernetPeriodicMessage::m_allCycleMessage;

EthernetPeriodicMessage::EthernetPeriodicMessage(quint32 id, const QString &chnName, const QByteArray &message, bool enable, int period, int delay, int times, const QString &comment)
    : m_id(id)
    , m_enable(enable)
    , m_period(period)
    , m_delay(delay)
    , m_times(times)
    , m_finishTimes(0)
    , m_message(message)
    , m_comment(comment)
    , m_elapsed(0)
    , m_completeDelay(false)
    , m_delayProgress(0)
    , m_active(true)
{
    setChnName(chnName);
    QMutexLocker locker(&m_allMsgMutex);
    m_allCycleMessage.push_back(this);
}

void EthernetPeriodicMessage::setChnName(const QString &chnName)
{
    m_chnName = chnName;
    QStringList list = chnName.split("-");
    Q_ASSERT(list.size() == 2);
    m_ethIdx = list[1].toInt() - 1;
}

void EthernetPeriodicMessage::setEnable(bool enable)
{
    m_enable = enable;

    m_finishTimes = 0;
    m_completeDelay = false;
    m_delayProgress = 0;
}

void EthernetPeriodicMessage::setPeriod(int period)
{
    if(period == 0) m_times = 1;
    if(m_period == 0 && period != 0) m_times = 0;   //零 -> 非零
    m_period = period;
}

void EthernetPeriodicMessage::setMessageLen(int len)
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

void EthernetPeriodicMessage::setBitData(int column, quint8 data)
{
    if(m_message.size()<=column || column<0) return;
    m_message[column] = data;
}

void EthernetPeriodicMessage::setWorkMode(const EthernertWorkMode &workMode)
{
    m_WorkMode = workMode;
}

bool EthernetPeriodicMessage::addElapsed(int elapsed)
{
    if(!m_enable || !m_active) return false;

    //处理延迟
    if(!m_completeDelay)
    {
        m_delayProgress += elapsed;
        if(m_delayProgress >= m_delay)
        {
            elapsed = m_delayProgress - m_elapsed;
            m_completeDelay = true;
        }
        else
        {
            return false;
        }
    }

    m_elapsed += elapsed;
    if(m_elapsed >= m_period)
    {
        m_elapsed = 0;
        return true;
    }
    return false;
}

void EthernetPeriodicMessage::sendMessage()
{
    TxDataMessage message;
    // 设置ethernet的ServiceId
    // 通过DeviceLinkManager获取真实channel名字


    message.data = (wb_uint8_t*)m_message.data();
    message.dataLen = m_message.count();
//    wbSendMsg(realChannel.toLatin1().data(),&message);

//    ++CanStatisticsData::allSendCounts[m_canIdx];

//    if(m_times != 0 && ++m_finishTimes >= m_times)
//    {
//        setEnable(false);
//        emit AppSingleton<ProjectObject>::instance().updateMsgModel(this,false);
    //    }
}

void EthernetPeriodicMessage::setDataFromDb(const QString &chnName, quint32 id)
{
    // 根据network配置EthernetPeriodMessage中的message

}
