#include "fxrperiodicmessage.h"
#include "projectobject.h"
#include "devicelinkmanager.h"
#include "FibexFile.h"
#include "utils.h"
#include "databasemanager.h"

#include <QDebug>
#include <QThread>

#include "Debus_FLEXRAY.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"
#include "devicelinkmanager.h"

QVector<FxrPeriodicMessage*> FxrPeriodicMessage::m_allFxrMsg = initAllFxrMsg();

FxrPeriodicMessage::FxrPeriodicMessage()
    : m_id(0)
    , m_offset(0)
    , m_repetition(1)
    , m_chnName("FlexRay-1")
    , m_sync(0)
    , m_nf(false)
    , m_pp(false)
    , m_message(QByteArray(32,0))
    , m_enable(false)
    , m_txFlag(1)
    , m_active(true)
{
    m_allFxrMsg.push_back(this);
}

FxrPeriodicMessage::FxrPeriodicMessage(const QString &chnName,const FibexFrameKey &key)
    : m_chnName(chnName)
    , m_sync(0)
    , m_nf(false)
    , m_pp(false)
    , m_enable(false)
    , m_txFlag(1)
    , m_active(true)
{
    setDataFromDb(chnName,key);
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
    , m_channelType(fpm.m_channelType)
{
    m_allFxrMsg.push_back(this);
}

FxrPeriodicMessage::~FxrPeriodicMessage()
{
    if(m_enable) removeFromDev();
    m_allFxrMsg.removeOne(this);
}

void FxrPeriodicMessage::setId(quint16 id)
{
    bool oldEnable = m_enable;
    setEnable(false);
    m_id = id;
    setEnable(oldEnable);
}

void FxrPeriodicMessage::setOffset(quint8 offset)
{
    bool oldEnable = m_enable;
    setEnable(false);
    m_offset = offset;
    setEnable(oldEnable);
}

void FxrPeriodicMessage::setRepetition(quint8 repetition)
{
    bool oldEnable = m_enable;
    setEnable(false);
    m_repetition = repetition;
    setEnable(oldEnable);
}

void FxrPeriodicMessage::setChnName(const QString &chnName)
{
    bool oldEnable = m_enable;
    setEnable(false);
    m_chnName = chnName;
    setEnable(oldEnable);
}

void FxrPeriodicMessage::setFlexrayChannel(int type)
{
    m_channelType = type;
}

void FxrPeriodicMessage::setSync(quint8 sync)
{
    m_sync = sync;
    setEnable(m_enable);
}

void FxrPeriodicMessage::setNF(bool nf)
{
    m_nf = nf;
    setEnable(m_enable);
}

void FxrPeriodicMessage::setPP(bool pp)
{
    m_pp = pp;
    setEnable(m_enable);
}

void FxrPeriodicMessage::setMessage(const QByteArray &message)
{
    m_message = message;
    setEnable(m_enable);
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

    setEnable(m_enable);
}

void FxrPeriodicMessage::setBitData(int column, quint8 data)
{
    if(m_message.size()<=column || column<0) return;
    m_message[column] = data;
    setEnable(m_enable);
}

void FxrPeriodicMessage::setEnable(bool enable)
{
    if(enable == false && m_enable == false) return;

    if(enable)
    {
        if(!AppSingleton<ProjectObject>::instance().isRunning())
        {
            notifyUi();
            m_enable = enable;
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
        if(m_enable)
        {
            removeFromDev();
        }
    }
    m_enable = enable;
}

void FxrPeriodicMessage::setTxFlag(quint8 txFlag)
{
    m_txFlag = txFlag;
    setEnable(m_enable);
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
        if(m_enable) removeFromDev();
    }
}

void FxrPeriodicMessage::setGlobalCtrl(quint8 globalCtrl)
{
    m_globalCtrl = globalCtrl;
}

void FxrPeriodicMessage::setSignalCtrl(quint8 signalCtrl)
{
    m_singnalCtrl = signalCtrl;
}

void FxrPeriodicMessage::setMode(quint8 mode)
{
    m_mode = mode;
}

void FxrPeriodicMessage::setBitSize(quint8 bitSize)
{
    m_bitSize = bitSize;
}

void FxrPeriodicMessage::setStartBit(quint16 startBit)
{
    m_startBit = startBit;
}

void FxrPeriodicMessage::setMinValue(quint16 minValue)
{
    m_minValue = minValue;
}

void FxrPeriodicMessage::setMaxValue(quint16 maxValue)
{
    m_maxValue = maxValue;
}

bool FxrPeriodicMessage::setUsrRollingCounter()
{
    quint8 option = 0x00;
    if(m_sync==1) option = 0x2;
    else if(m_sync==2) option = 0x1;
    if(!m_nf) option |= 0x4;
    if(m_pp) option |= 0x8;
    if(m_channelType == 0)
    {
        option |= 0x80;
    }
    else if(m_channelType == 1)
    {
        option |= 0x40;
    }
    else if(m_channelType == 2)
    {
        option |= 0x80;
        option |= 0x40;
    }
    if (!p_frUserDefinedRollCounter)
    {
        p_frUserDefinedRollCounter = QSharedPointer<DeBusDevice::FrUserDefinedRollCounter>(new DeBusDevice::FrUserDefinedRollCounter());
    }
    p_frUserDefinedRollCounter->mode = m_mode;
    p_frUserDefinedRollCounter->bitSize = m_bitSize;
    p_frUserDefinedRollCounter->maxValue = m_maxValue;
    p_frUserDefinedRollCounter->minValue = m_minValue;
    p_frUserDefinedRollCounter->startBit = m_startBit;
    p_frUserDefinedRollCounter->globalCtrl = 0x80;
    p_frUserDefinedRollCounter->singalCtrl = 0x00;
    QString realName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if (::SetFrTimeTriggerMsgUsrRollingCounter(realName.toUtf8().data(), option, m_id, m_offset, m_repetition,
                                           (c_uint8_t*)m_message.data(), m_message.size(), p_frUserDefinedRollCounter.data()))
        return false;
    notifyUi();
    m_enable = true;

    return true;
}

bool FxrPeriodicMessage::clearUserRollingCounter()
{
    quint8 option = 0x00;
    if(m_sync==1) option = 0x2;
    else if(m_sync==2) option = 0x1;
    if(!m_nf) option |= 0x4;
    if(m_pp) option |= 0x8;
    if(m_channelType == 0)
    {
        option |= 0x80;
    }
    else if(m_channelType == 1)
    {
        option |= 0x40;
    }
    else if(m_channelType == 2)
    {
        option |= 0x80;
        option |= 0x40;
    }
    FrUserDefinedRollCounter frUserDefinedRollCounter;
    frUserDefinedRollCounter.globalCtrl = 0x1 <<4;
    QString realName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if(::SetFrTimeTriggerMsgUsrRollingCounter(realName.toUtf8().data(), option, m_id, m_offset, m_repetition,
                                           (c_uint8_t*)m_message.data(), m_message.size(), &frUserDefinedRollCounter))
        return false;
    notifyUi();
    m_enable = true;
    return true;
}

bool FxrPeriodicMessage::saveUserRollingCounter()
{
    quint8 option = 0x00;
    if(m_sync==1) option = 0x2;
    else if(m_sync==2) option = 0x1;
    if(!m_nf) option |= 0x4;
    if(m_pp) option |= 0x8;
    if(m_channelType == 0)
    {
        option |= 0x80;
    }
    else if(m_channelType == 1)
    {
        option |= 0x40;
    }
    else if(m_channelType == 2)
    {
        option |= 0x80;
        option |= 0x40;
    }
    if (!p_frUserDefinedRollCounter)
        return false;
    else
    {
        p_frUserDefinedRollCounter->globalCtrl = 0x1 << 5;
        p_frUserDefinedRollCounter->globalCtrl |= 0x1 << 7;
        p_frUserDefinedRollCounter->singalCtrl = 0x1 << 5;
        QString realName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
        if (::SetFrTimeTriggerMsgExt(realName.toUtf8().data(), option, m_id, m_offset, m_repetition, (c_uint8_t*)m_message.data(), m_message.size(), 0x00, true))
        {
            return false;
        }
        if (::SetFrTimeTriggerMsgUsrRollingCounter(realName.toUtf8().data(), option, m_id, m_offset, m_repetition,
                                               (c_uint8_t*)m_message.data(), m_message.size(), p_frUserDefinedRollCounter.data()))
            return false;
    }
    return true;
}

bool FxrPeriodicMessage::saveMsg()
{
    quint8 option = 0x00;
    if(m_sync==1) option = 0x2;
    else if(m_sync==2) option = 0x1;
    if(!m_nf) option |= 0x4;
    if(m_pp) option |= 0x8;
    if(m_channelType == 0)
    {
        option |= 0x80;
    }
    else if(m_channelType == 1)
    {
        option |= 0x40;
    }
    else if(m_channelType == 2)
    {
        option |= 0x80;
        option |= 0x40;
    }
    QString realName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if (::SetFrTimeTriggerMsgExt(realName.toUtf8().data(), option, m_id, m_offset, m_repetition, (c_uint8_t*)m_message.data(), m_message.size(), 0x00, true))
    {
        return false;
    }
    notifyUi();
    m_enable = true;
    return true;
}

int FxrPeriodicMessage::getChannelFlexrayChannel()
{
    return m_channelType;
}

quint8 FxrPeriodicMessage::getGlobalCtrl()
{
    return m_globalCtrl;
}

quint8 FxrPeriodicMessage::getSignalCtrl()
{
    return m_singnalCtrl;
}

quint8 FxrPeriodicMessage::getMode()
{
    return m_mode;
}

quint8 FxrPeriodicMessage::getBitSize()
{
    return m_bitSize;
}

quint8 FxrPeriodicMessage::getStartBit()
{
    return m_startBit;
}

quint8 FxrPeriodicMessage::getMinValue()
{
    return m_minValue;
}

quint8 FxrPeriodicMessage::getMaxValue()
{
    return m_maxValue;
}

void FxrPeriodicMessage::setDataFromDb(const QString &chnName,const FibexFrameKey &key)
{
    m_chnName = chnName;
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnName.toUtf8().data());
        if(!AutosarArxmlHandle)
            return;
        auto frame=AutosarArxmlHandle->getFbFrame(key.m_slotId,key.m_baseCycle,key.m_cycleRepetition);
        if(frame)
        {
            setId(frame->slotId);
            setOffset(frame->offset);
            setRepetition(frame->repetation);
            QByteArray rawData(frame->length,0);
            for(const auto &pdu:frame->containPdus)
            {
                uint64_t length=pdu->length;
                QByteArray tmpData(length,0);
                for(const auto &signal:pdu->containSignals)
                {
                    signal->encodeRawToPduData((uint8_t*)tmpData.data(),tmpData.size(),signal->getInitValue());
                }
                std::vector<uint8_t> tmpVec(tmpData.data(),tmpData.data()+tmpData.size());
                pdu->encodeDataToFrameData(tmpVec,(uint8_t*)rawData.data(),rawData.size());
            }
            setMessage(rawData);
            setMessageLen(rawData.size());
        }
        else
        {
            setId(key.m_slotId);
            setOffset(key.m_baseCycle);
            setRepetition(key.m_cycleRepetition);
        }
    }
    else
    {
        auto frame = AppSingleton<DataBaseManager>::instance().getFbFrame(chnName,key);
        if(frame)
        {
            setId(frame->m_slotId);
            setOffset(frame->m_baseCycle);
            setRepetition(frame->m_cycleRepetition);

            QByteArray rawData(frame->m_fxFrame->m_byteLength,0);
            for(auto& pSignal : frame->m_signals)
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
}

QString FxrPeriodicMessage::toString() const
{
    QStringList list;
    list << QString::number(m_id)
         << QString::number(m_offset)
         << QString::number(m_repetition)
         << m_chnName
         << QString::number(m_sync)
         << QString::number(m_nf)
         << QString::number(m_pp)
         << QString::number(m_message.size())
         << QString::number(m_enable)
         << QString::number(m_txFlag)
         << m_comment;
    for(int i =0;i<m_message.size();++i)
    {
        list << QString::number((unsigned char)m_message[i]);
    }
    return list.join(",");
}

void FxrPeriodicMessage::setFromString(const QString &dataStr)
{
    QStringList rawDataList = dataStr.split(",");
    Q_ASSERT(rawDataList.size()>=8);
    int dataLen = rawDataList[7].toInt();
    Q_ASSERT(dataLen+11==rawDataList.size());

    m_id = rawDataList[0].toInt();
    m_offset = rawDataList[1].toInt();
    m_repetition = rawDataList[2].toInt();
    m_chnName = rawDataList[3];
    m_sync = rawDataList[4].toInt();
    m_nf = rawDataList[5].toInt();
    m_pp = rawDataList[6].toInt();
    m_enable = rawDataList[8].toInt();
    m_txFlag = rawDataList[9].toInt();
    m_comment = rawDataList[10];
    QByteArray ba;
    for(int i =11;i<rawDataList.size();++i)
    {
        ba.push_back(rawDataList[i].toInt());
    }
    m_message = ba;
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
            QThread::msleep(15);  //发慢一点
        }
    });
    return QVector<FxrPeriodicMessage*>();
}

void FxrPeriodicMessage::sendEventFrame()
{
    m_enable = false;
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if(rChnName.isEmpty()) return;

    quint8 option = 0x00;
    if(m_sync==1) option = 0x02;
    else if(m_sync==2) option = 0x01;
    if(!m_nf) option |= 0x04;
    if(m_pp) option |= 0x08;
    if(m_channelType == 0)
    {
        option |= 0x80;
    }
    else if(m_channelType == 1)
    {
        option |= 0x40;
    }
    else if(m_channelType == 2)
    {
        option |= 0x80;
        option |= 0x40;
    }

    int ret = 0;
    ret = SendFrMsg(rChnName.toLatin1().data(),
                      option,
                      m_id,
                      m_offset,
                      m_repetition,
                      (quint8*)m_message.data(),
                      m_message.size());
    if(ret != SUCCESS) qDebug() << __LINE__ << ret;
}

void FxrPeriodicMessage::configureToDev()
{
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if(rChnName.isEmpty()) return;

    quint8 option = 0x00;
    if(m_sync==1) option = 0x2;
    else if(m_sync==2) option = 0x1;
    if(!m_nf) option |= 0x4;
    if(m_pp) option |= 0x8;
    if(m_channelType == 0)
    {
        option |= 0x80;
    }
    else if(m_channelType == 1)
    {
        option |= 0x40;
    }
    else if(m_channelType == 2)
    {
        option |= 0x80;
        option |= 0x40;
    }

    int ret = 0;
    ret = SetFrTimeTriggerMsg(rChnName.toLatin1().data(),
                                option,
                                m_id,
                                m_offset,
                                m_repetition,
                                (quint8*)m_message.data(),
                                m_message.size());
    if(ret != SUCCESS) qDebug()<< __LINE__ << ret << m_id << m_offset << m_repetition;
}

void FxrPeriodicMessage::removeFromDev()
{
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if(rChnName.isEmpty()) return;

    int ret = 0;
    ret = DelFrTimeTriggerMsg(rChnName.toLatin1().data(),
                                m_id,
                                m_offset,
                                m_repetition);
    if(ret != SUCCESS) qDebug() << __LINE__ << ret << m_id << m_offset << m_repetition;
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
