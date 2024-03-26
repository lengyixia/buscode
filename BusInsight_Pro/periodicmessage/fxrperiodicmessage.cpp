#include "fxrperiodicmessage.h"
#include "projectobject.h"
#include "connobject.h"
#include "FibexFile.h"
#include "utils.h"

#include <QDebug>

#include "wizbus_flexray.h"
#include "wizbus_error.h"

QVector<FxrPeriodicMessage*> FxrPeriodicMessage::m_allFxrMsg = initAllFxrMsg();

FxrPeriodicMessage::FxrPeriodicMessage(quint16 id, quint8 offset, quint8 repetition, QString chnName, quint8 sync, bool nf, bool pp, QByteArray message, bool enable, quint8 txFlag)
    : m_id(id)
    , m_offset(offset)
    , m_repetition(repetition)
    , m_chnName(chnName)
    , m_sync(sync)
    , m_nf(nf)
    , m_pp(pp)
    , m_message(message)
    , m_enable(enable)
    , m_txFlag(txFlag)
    , m_active(true)
{
    m_allFxrMsg.push_back(this);
}

FxrPeriodicMessage::FxrPeriodicMessage(const QString &chnName,const FibexFrameKey &key,ASAM::FIBEX::FBFrame *frame)
    : m_chnName(chnName)
    , m_sync(0)
    , m_nf(false)
    , m_pp(false)
    , m_enable(false)
    , m_txFlag(1)
    , m_active(true)
{
    setDataFromDb(key,frame);
    m_allFxrMsg.push_back(this);
}

FxrPeriodicMessage::FxrPeriodicMessage(const FxrPeriodicMessage &fpm)
    : m_id(fpm.m_id)
    , m_offset(fpm.m_offset)
    , m_repetition(fpm.m_repetition)
    , m_chnName(fpm.m_chnName)
    , m_sync(fpm.m_sync)
    , m_nf(fpm.m_nf)
    , m_pp(fpm.m_pp)
    , m_message(fpm.m_message)
    , m_enable(false)
    , m_txFlag(fpm.m_txFlag)
    , m_comment(fpm.m_comment)
    , m_active(fpm.m_active)
{
    m_allFxrMsg.push_back(this);
}

FxrPeriodicMessage::~FxrPeriodicMessage()
{
    if(m_enable) removeFromDev();
    m_allFxrMsg.removeOne(this);
}

void FxrPeriodicMessage::setMessageLen(int len)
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

void FxrPeriodicMessage::setBitData(int column, quint8 data)
{
    if(m_message.size()<=column || column<0) return;
    m_message[column] = data;
}

void FxrPeriodicMessage::setEnable(bool enable)
{
    m_enable = enable;
    if(m_enable)
    {
        if(!AppSingleton<ProjectObject>::instance().isRunning())
        {
            notifyUi();
            return;
        }
        if(m_active)
        {
            if(m_txFlag==0) sendEventFrame();
            else configureToDev();
        }
        notifyUi();
    }
    else
    {
        removeFromDev();
    }
}

void FxrPeriodicMessage::setActive(bool active)
{
    m_active = active;
    if(m_active)
    {
        if(m_enable) setEnable(true);
    }
    else
    {
        removeFromDev();
    }
}

void FxrPeriodicMessage::setDataFromDb(const FibexFrameKey &key, ASAM::FIBEX::FBFrame *frame)
{
    if(frame)
    {
        setId(frame->m_slotId);
        setOffset(frame->m_baseCycle);
        setRepetition(frame->m_cycleRepetition);

        QByteArray rawData(frame->m_fxFrame->m_byteLength,0);
        for(auto pSignal : frame->m_signals)
        {
            double value = 0.0;
            pSignal->getSigCurRawValue(value);
            pSignal->encode((uint8_t *)rawData.data(),value);
        }
        setMessage(rawData);
    }
    else
    {
        setId(key.m_slotId);
        setOffset(key.m_baseCycle);
        setRepetition(key.m_cycleRepetition);
    }
}

QVector<FxrPeriodicMessage *> FxrPeriodicMessage::initAllFxrMsg()
{
    QObject::connect(&AppSingleton<ProjectObject>::instance(),&ProjectObject::proStatusChange,[](bool isRunning){
        for(auto &msg : FxrPeriodicMessage::m_allFxrMsg)
        {
            if(msg->m_enable && msg->m_active)
            {
                if(isRunning) msg->configureToDev();
                else msg->removeFromDev();
            }
        }
    });
    return QVector<FxrPeriodicMessage*>();
}

void FxrPeriodicMessage::sendEventFrame()
{
    m_enable = false;
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    if(rChnName.isEmpty()) return;

    quint8 option = 0x00;
    if(m_sync==1) option = 0x02;
    else if(m_sync==2) option = 0x01;
    if(!m_nf) option |= 0x04;
    if(m_pp) option |= 0x08;

    int ret = 0;
    ret = wbSendFrMsg(rChnName.toLatin1().data(),
                      option,
                      m_id,
                      m_offset,
                      m_repetition,
                      (quint8*)m_message.data(),
                      m_message.size());
    if(ret != SUCCESS) qDebug() << ret;
}

void FxrPeriodicMessage::configureToDev()
{
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    if(rChnName.isEmpty()) return;

    quint8 option = 0x00;
    if(m_sync==1) option = 0x2;
    else if(m_sync==2) option = 0x1;
    if(!m_nf) option |= 0x4;
    if(m_pp) option |= 0x8;

    int ret = 0;
    ret = wbSetFrTimeTriggerMsg(rChnName.toLatin1().data(),
                                option,
                                m_id,
                                m_offset,
                                m_repetition,
                                (quint8*)m_message.data(),
                                m_message.size());
    qDebug() << ret << m_id << m_offset << m_repetition;
}

void FxrPeriodicMessage::removeFromDev()
{
    const QString rChnName = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    if(rChnName.isEmpty()) return;

    int ret = 0;
    ret = wbDelFrTimeTriggerMsg(rChnName.toLatin1().data(),
                                m_id,
                                m_offset,
                                m_repetition);
    if(ret != SUCCESS) qDebug() << ret;
}

void FxrPeriodicMessage::notifyUi()
{
    for(auto &msg : m_allFxrMsg)
    {
        if(msg != this && msg->m_id == m_id && msg->m_offset == m_offset && msg->m_repetition == m_repetition)
        {
            msg->m_enable = false;
        }
    }
    emit AppSingleton<ProjectObject>::instance().updateFxrMsgModel();
}
