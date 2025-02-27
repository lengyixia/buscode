#include "ethernetperiodicmessage.h"
#include "wizbus_basic.h"

QMutex EthernetPeriodicMessage::m_allMsgMutex=QMutex();
QList<EthernetPeriodicMessage*> EthernetPeriodicMessage::m_allCycleMessage;

EthernetPeriodicMessage::EthernetPeriodicMessage(quint32 id, const QString &chnName, const QByteArray &message, const EthernertWorkMode &workMode, const QString &vlan, const QString &detinationIp, short port, bool enable, int period, int delay, int times, bool isSubscribe, const QString &comment)
    : m_id(id)
    , m_WorkMode(workMode)
    , m_Vlan(vlan)
    , m_DestationIp(detinationIp)
    , m_DestationPort(port)
    , m_enable(enable)
    , m_period(period)
    , m_times(times)
    , m_IsSubscribe(isSubscribe)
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

EthernetPeriodicMessage::EthernetPeriodicMessage(const EthernetPeriodicMessage &msg)
    : m_id(msg.m_id)
    , m_WorkMode(msg.m_WorkMode)
    , m_Vlan(msg.m_Vlan)
    , m_DestationIp(msg.m_DestationIp)
    , m_DestationPort(msg.m_DestationPort)
    , m_enable(msg.m_enable)
    , m_period(msg.m_period)
    , m_times(msg.m_times)
    , m_IsSubscribe(msg.m_IsSubscribe)
    , m_finishTimes(msg.m_finishTimes)
    , m_message(msg.m_message)
    , m_comment(msg.m_comment)
    , m_elapsed(msg.m_elapsed)
    , m_completeDelay(msg.m_completeDelay)
    , m_delayProgress(msg.m_delayProgress)
    , m_active(msg.m_active)
{
    setChnName(msg.m_chnName);
    QMutexLocker locker(&m_allMsgMutex);
    m_allCycleMessage.push_back(this);
}

EthernetPeriodicMessage::~EthernetPeriodicMessage()
{
    m_allMsgMutex.lock();
    m_allCycleMessage.removeOne(this);
    m_allMsgMutex.unlock();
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

void EthernetPeriodicMessage::setWorkMode(const EthernertWorkMode &workMode)
{
    m_WorkMode = workMode;
}

void EthernetPeriodicMessage::setVlan(const QString &vlan)
{
    m_Vlan = vlan;
}

void EthernetPeriodicMessage::setDestinationIp(const QString &ip)
{
    m_DestationIp = ip;
}

void EthernetPeriodicMessage::setDestinationPort(short port)
{
    m_DestationPort = port;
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
    Q_UNUSED(chnName);
    Q_UNUSED(id);
}
