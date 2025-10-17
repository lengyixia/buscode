#include "canperiodicmessage.h"
#include "wizbus_basic.h"
#include "devicelinkmanager.h"
#include "databasemanager.h"
#include "projectobject.h"
#include "DBCHelper.h"
#include "canstatisticswidget.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

#include <DBCHelper.h>

QMutex CanPeriodicMessage::m_allMsgMutex=QMutex();
QList<CanPeriodicMessage*> CanPeriodicMessage::m_allCycleMessage;

CanPeriodicMessage::CanPeriodicMessage(quint32 id, const QString &chnName, bool fd, bool brs, const QByteArray &message, bool enable, int period, int delay, int times, const QString &comment)
    : m_id(id)
    , m_enable(enable)
    , m_period(period)
    , m_delay(delay)
    , m_times(times)
    , m_finishTimes(0)
    , m_message(message)
    , m_comment(comment)
    , m_elapsed(0)
    , m_fd(fd)
    , m_brs(brs)
    , m_completeDelay(false)
    , m_delayProgress(0)
    , m_active(true)
{
    setChnName(chnName);
    QMutexLocker locker(&m_allMsgMutex);
    m_allCycleMessage.push_back(this);
}

CanPeriodicMessage::CanPeriodicMessage(const CanPeriodicMessage &msg)
    : m_id(msg.m_id)
    , m_enable(msg.m_enable)
    , m_period(msg.m_period)
    , m_delay(msg.m_delay)
    , m_times(msg.m_times)
    , m_finishTimes(msg.m_finishTimes)
    , m_message(msg.m_message)
    , m_comment(msg.m_comment)
    , m_elapsed(msg.m_elapsed)
    , m_fd(msg.m_fd)
    , m_brs(msg.m_brs)
    , m_completeDelay(msg.m_completeDelay)
    , m_delayProgress(msg.m_delayProgress)
    , m_active(msg.m_active)
{
    setChnName(msg.m_chnName);
    QMutexLocker locker(&m_allMsgMutex);
    m_allCycleMessage.push_back(this);
}

CanPeriodicMessage::~CanPeriodicMessage()
{
    m_allMsgMutex.lock();
    m_allCycleMessage.removeOne(this);
    m_allMsgMutex.unlock();
}

void CanPeriodicMessage::setChnName(const QString &chnName)
{
    m_chnName = chnName;

    QStringList list = chnName.split("-");
    Q_ASSERT(list.size()==2);
    m_canIdx = list[1].toInt()-1;
}

void CanPeriodicMessage::setEnable(bool enable)
{
    m_enable = enable;

    m_finishTimes = 0;
    m_completeDelay = false;
    m_delayProgress = 0;
}

void CanPeriodicMessage::setPeriod(int period)
{
    if(period == 0) m_times = 1;
    if(m_period == 0 && period != 0) m_times = 0;   //零 -> 非零
    m_period = period;
}

void CanPeriodicMessage::setMessageLen(int len)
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

void CanPeriodicMessage::setBitData(int column, quint8 data)
{
    if(m_message.size()<=column || column<0) return;
    m_message[column] = data;
}

bool CanPeriodicMessage::addElapsed(int elapsed)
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

void CanPeriodicMessage::sendMessage()
{
    TxDataMessage message;
    message.m_Id.canId = m_id;
    message.option.CanOption.option = 0;
    if(m_fd) message.option.CanOption.option |= 1<<7;
    if(m_brs) message.option.CanOption.option |= 1<<6;
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);

    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_chnName);
    if(network)
    {
        network->e2eVerification(message.m_Id.canId,m_message,AppSingleton<ProjectObject>::instance().e2ePram.poly,
                                 AppSingleton<ProjectObject>::instance().e2ePram.init,
                                 AppSingleton<ProjectObject>::instance().e2ePram.xorout);

    }

    message.data = (wb_uint8_t*)m_message.data();
    message.dataLen = m_message.count();
    wbSendMsg(realChannel.toLatin1().data(),&message);

    ++CanStatisticsData::allSendCounts[m_canIdx];

    if(m_times != 0 && ++m_finishTimes >= m_times)
    {
        setEnable(false);
        emit AppSingleton<ProjectObject>::instance().updateMsgModel(this,false);
    }
}

void CanPeriodicMessage::setDataFromDb(const QString &chnName, quint32 id)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
    if(network)
    {
        auto msg = network->findMsgByID(id);
        if(!msg) return;

        this->m_id = msg->id;
        setChnName(chnName);
        this->m_fd = DBCHelper::isMessageForamtFD(msg, network);
        //通过每个信号获取对应位置的值
        QByteArray tmpdata(msg->frameSize,'0');
        for(auto it = msg->m_signals.constBegin();it!=msg->m_signals.constEnd();++it)
        {
            const Vector::DBC::PSignal pSignal = it.value();
            bool ok = false;
            double rawvalue = DBCHelper::getDefaultSignalValue(pSignal.get(), network, &ok);
            pSignal->encode((uint8_t *)tmpdata.data(), rawvalue);
        }
        this->m_message = tmpdata;
        setPeriod(DBCHelper::getMessageCycleTime(msg, network, (quint8 *)tmpdata.data()));
        setFd(msg->isCanfd);
        setBrs(msg->useBrs);
        setDelay(qMax(0,DBCHelper::getMessageDelayTime(msg,network)));
    }
    else
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnName);
        if(arxmlLib&&arxmlLib->getArxmlHandle())
        {
            ArxmlHandle *handle=arxmlLib->getArxmlHandle();
            auto frame=handle->getCanFrameById(id);
            if(!frame)
                return;
            this->m_id=frame->identifier;
            setChnName(chnName);
            QByteArray tmpdata(frame->length,'0');
            auto pdus=frame->containPdus;
            for(const auto &pdu:pdus)
            {
                QByteArray tmpData2(pdu->length,'0');
                if(pdu->startPosition>=tmpdata.size()-1)
                {
                    return;
                }
                auto containSignals=pdu->containSignals;
                for(const auto &signal:containSignals)
                {
                    signal->encode((uint8_t*)tmpData2.data(),signal->initValue);
                }
                memcpy(tmpdata.data()+pdu->startPosition,tmpData2.data(),tmpData2.size());
            }
            this->m_message=tmpdata;
            setPeriod(frame->period);
            setFd(frame->txBehavior=="CanFd"?true:false);
            setDelay(qMax(uint8_t(0),frame->offset));
            this->m_isArxml=true;
        }
    }

    /// @date: 2024.05.23 change by mahg
    /// @brief:解决panel添加信号会自动启动发送问题
    //    if(getPeriod()!=0) setEnable(true);
}

QString CanPeriodicMessage::setDataFromDbByScript(const QString &chnName, const QString &messageName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
    if(!network)
        return QString{"There no database at channel %1"}.arg(chnName);
    auto msg = network->findMsgByName(messageName);
    if(!msg)
        return QString{"There no message named %1 in database."}.arg(messageName);

    this->m_id = msg->id;
    setChnName(chnName);
    this->m_fd = DBCHelper::isMessageForamtFD(msg, network);
    //通过每个信号获取对应位置的值
    QByteArray tmpdata(msg->frameSize,'0');
    for(auto it = msg->m_signals.constBegin();it!=msg->m_signals.constEnd();++it)
    {
        const Vector::DBC::PSignal pSignal = it.value();
        bool ok = false;
        double rawvalue = DBCHelper::getDefaultSignalValue(pSignal.get(), network, &ok);
        pSignal->encode((uint8_t *)tmpdata.data(), rawvalue);
    }
    this->m_message = tmpdata;
    setPeriod(DBCHelper::getMessageCycleTime(msg, network, (quint8 *)tmpdata.data()));
    setFd(msg->isCanfd);
    setBrs(msg->useBrs);
    setDelay(qMax(0,DBCHelper::getMessageDelayTime(msg,network)));
    return "Success";
}
