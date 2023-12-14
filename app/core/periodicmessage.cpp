#include "periodicmessage.h"
#include "projectobject.h"
#include <QDebug>
#include <QTimer>
#include <QDateTime>
#include "connobject.h"
#include "databasemanager.h"
#include "DBCHelper.h"

QList<PeriodicMessage*> PeriodicMessage::m_allCycleMessage = QList<PeriodicMessage*>();

PeriodicMessage::PeriodicMessage(const QString &chnName,QObject *parent)
    : QObject(parent)
    , m_chnName(chnName)
    , m_data(8,0)
{
    m_timer = new QTimer(this);
    m_timer->setTimerType(Qt::TimerType::PreciseTimer);
    this->setPeriod(0);
    connect(m_timer,&QTimer::timeout,this,&PeriodicMessage::onTimeout);
    m_allCycleMessage.push_back(this);
}

PeriodicMessage::~PeriodicMessage()
{
    m_allCycleMessage.removeOne(this);
    qDebug() << __func__;
}

void PeriodicMessage::setChnName(const QString &chnName)
{
    m_chnName = chnName;
}

QString PeriodicMessage::getChnName()
{
    return m_chnName;
}

void PeriodicMessage::setEnable(bool enable)
{
    m_enable = enable;
    if(m_enable)
    {
        m_compTimes = 0;
        if(m_timer->interval()==0)
        {
            m_enable = false;
            int times = qMax(m_times,1);
            for(int i =0;i<times;++i)
            {
                sendMessageOnce();
            }
        }
        else
        {
            QTimer::singleShot(m_delay,this,[this](){
                m_timer->start();
            });
        }
    }
    else
    {
        m_timer->stop();
    }
}

bool PeriodicMessage::getEnable()
{
    return m_enable;
}

void PeriodicMessage::setPeriod(int period)
{
    if(m_timer->interval() == period) return;

    m_timer->stop();
    m_enable = false;

    m_timer->setInterval(period);
    m_timer->setSingleShot(period == 0);
}

int PeriodicMessage::getPeriod()
{
    return m_timer->interval();
}

void PeriodicMessage::setId(quint32 id)
{
    m_id = id;
}

quint32 PeriodicMessage::getId()
{
    return m_id;
}

void PeriodicMessage::setDelay(int delay)
{
    m_delay = delay;
}

int PeriodicMessage::getDelay()
{
    return m_delay;
}

void PeriodicMessage::setTimes(int times)
{
    m_compTimes = 0;
    m_times = times;
}

int PeriodicMessage::getTimes()
{
    return m_times;
}

void PeriodicMessage::setDataLen(int dataLen)
{
    if(dataLen > m_data.count())
    {
        QByteArray tmp(dataLen-m_data.count(),0);
        m_data.append(tmp);
    }
    else
    {
        m_data.truncate(dataLen);
    }
}

int PeriodicMessage::getDataLen()
{
    return m_data.count();
}

void PeriodicMessage::setData(const QByteArray &data)
{
    m_data = data;
}

void PeriodicMessage::setData(int idx, quint8 val)
{
    if(m_data.size()<=idx || idx<0) return;
    m_data[idx] = val;
}

quint8 PeriodicMessage::getData(int idx)
{
    return m_data[idx];
}

QByteArray PeriodicMessage::getData()
{
    return m_data;
}

QByteArray &PeriodicMessage::getDataRef()
{
    return m_data;
}

CanPeriodicMessage::CanPeriodicMessage(const QString &chnName, QObject *parent)
    : PeriodicMessage(chnName,parent)
{
}

CanPeriodicMessage::~CanPeriodicMessage()
{
    qDebug() << __func__;
}

void CanPeriodicMessage::operator=(const CanPeriodicMessage &cpm)
{
    if(this == &cpm) return;
    this->m_chnName = cpm.m_chnName;
    this->m_enable = cpm.m_enable;
    this->m_id = cpm.m_id;
    this->m_delay = cpm.m_delay;
    this->m_times = cpm.m_times;
    this->m_compTimes = cpm.m_compTimes;
    this->m_data = cpm.m_data;
    this->m_isBrs = cpm.m_isBrs;
    this->m_isFd = cpm.m_isFd;

    this->m_timer->setInterval(cpm.m_timer->interval());
    if(cpm.m_timer->isActive()) this->m_timer->start();
}

void CanPeriodicMessage::setDataFromDb(const QString &chnName, quint32 id)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
    if(!network) return;
    auto msg = network->findMsgByID(id);
    if(!msg) return;

    this->m_id = msg->id;
    this->m_isFd = DBCHelper::isMessageForamtFD(msg, network);
    //通过每个信号获取对应位置的值
    QByteArray tmpdata(msg->size,'0');
    for(auto it = msg->m_signals.constBegin();it!=msg->m_signals.constEnd();++it)
    {
        const Vector::DBC::Signal *pSignal = &it.value();
        bool ok = false;
        double rawvalue = DBCHelper::getDefaultSignalValue(pSignal, network, &ok);
        pSignal->encode((uint8_t *)tmpdata.data(), rawvalue);
    }
    this->m_data = tmpdata;
    this->setPeriod(DBCHelper::getMessageCycleTime(msg, network, (quint8 *)tmpdata.data()));
    this->setEnable(true);
}

void CanPeriodicMessage::sendMessageOnce()
{
    if(!AppSingleton<ProjectObject>::instance().getRunning()) return;
    TxDataMessage message;
    message.m_Id.canId = m_id;
    message.dataLeng = m_data.count();
    message.data = (wb_uint8_t*)m_data.data();
    message.option.CanOption.option = 0;
    if(m_isFd) message.option.CanOption.option |= 1<<7;
    if(m_isBrs) message.option.CanOption.option |= 1<<6;
    QString realChannel = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    wbSendMessage(realChannel.toLatin1().data(),&message);
}

void CanPeriodicMessage::onTimeout()
{
    if(m_times!=0 && ++m_compTimes>=m_times)
    {
        m_timer->stop();
        m_enable = false;
        emit sendOver();
    }
    sendMessageOnce();
}
