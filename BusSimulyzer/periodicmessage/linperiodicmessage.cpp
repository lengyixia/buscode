#include "linperiodicmessage.h"
#include "devicelinkmanager.h"
#include "projectobject.h"
#include "databasemanager.h"
#include "lintransmitter.h"
#include "appmessagebox.h"

#include <QDebug>
#include <QElapsedTimer>

#include "SDev_LIN.h"
#include "wizbus_error.h"
#include "arxmllib.h"
#include "AutosarArxmlHandle.h"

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
    , m_times(lpm.m_times)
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
    /// @date: 2024.07.12 change by mahg
    /// @brief:在析构函数中此函数调用了deletelataer，导致程序关闭的时候崩溃，
    /// 添加一个bool参数，指示是否调用deletelataer
    LinTransmitter::removeMsgFromTransmitter(this,false);
}

void LinPeriodicMessage::setId(quint8 id)
{
    bool old = isEnable();
    setEnable(false);
    m_id = id;
    setEnable(old);
}

void LinPeriodicMessage::setChnName(const QString &chnName)
{
    m_elapsed = 0;
    bool old = isEnable();
    setEnable(false);
    LinTransmitter::removeMsgFromTransmitter(this,true);
    m_chnName = chnName;
    setEnable(old);
    LinTransmitter::appendMsgToTransmitter(this);
}

void LinPeriodicMessage::setEnable(bool enable)
{
    if(m_enable == enable) return;
    m_enable = enable;
    m_finishTimes = 0;
    m_elapsed = 0;
    if(m_isMaster) return;
    if(m_enable)
    {
        configureSlaveMessage();
    }
    else
    {
        removeSlaveMessage();
    }
}

bool LinPeriodicMessage::getEnable()
{
    return m_enable;
}

QString LinPeriodicMessage::setDataFromDbByScript(const QString &chnName, const QString &messageName)
{
    setEnable(false);
    m_chnName = chnName;
    auto ldfNetwork = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnName);
    if(!ldfNetwork)
        return QString{"Get channel %1 network failed."}.arg(chnName);
    auto pMessage{ldfNetwork->getFrameByName(messageName)};
    if(nullptr==pMessage)
        return QString{"Get message %1 failed."}.arg(messageName);
    m_id=pMessage->id();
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
    setEnable(true);
    return "Success";
}

void LinPeriodicMessage::setMessage(const QByteArray &msg)
{
    bool old = isEnable();
    setEnable(false);
    m_message = msg;
    setEnable(old);
}

void LinPeriodicMessage::setMessageLen(int len)
{
    QByteArray msg = m_message;
    const int msgSize = msg.size();
    if(len > msgSize)
    {
        QByteArray tmp(len - msgSize,0);
        msg.append(tmp);
    }
    else
    {
        msg.truncate(len);
    }
    setMessage(msg);
}

void LinPeriodicMessage::setBitData(int column, quint8 data)
{
    if(m_message.size()<=column || column<0) return;
    QByteArray msg = m_message;
    msg[column] = data;
    setMessage(msg);
}

void LinPeriodicMessage::setActive(bool active)
{
    m_active = active;
    if(m_isMaster) return;
    if(active)
        configureSlaveMessage();
    else
    {
        removeSlaveMessage();
    }
}

void LinPeriodicMessage::setUseUserChecksum(const bool &useUserChecksum)
{
    m_useUserChecksum=useUserChecksum;
}

void LinPeriodicMessage::setChecksumData(const quint8 &checksumData)
{
    m_checksumData=checksumData;
}

bool LinPeriodicMessage::isUseUserChecksum()
{
    return m_useUserChecksum;
}

quint8 LinPeriodicMessage::getChecksumData()
{
    return m_checksumData;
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
    if(!m_isMaster) return;
    QString realName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if(realName.isEmpty()) return;

    auto tmpMessage{m_message};
    if(m_useUserChecksum)
    {
        tmpMessage.append(m_checksumData);
    }
    const int size = tmpMessage.size();
    if(size==0)
    {
        wbLinMasterSendHead(realName.toLatin1().data(),m_id);
    }
    else
    {
        wbLinMasterSendHeadWithData(realName.toLatin1().data(),
                                    m_id,
                                    reinterpret_cast<c_uint8_t*>(tmpMessage.data()),
                                    size,
                                    !m_useUserChecksum);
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

    QString realName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if(realName.isEmpty()) return;

    int ret = 0;
    auto tmpMessage{m_message};
    if(m_useUserChecksum)
    {
        tmpMessage.append(m_checksumData);
    }
    ret = wbSetLinSlaveData(realName.toLatin1().data(),
                            m_id,
                            (c_uint8_t*)(tmpMessage.data()),
                            tmpMessage.size(),
                            !m_useUserChecksum);


    ret = wbEnableLinSlaveData(realName.toLatin1().data(),
                               m_id,
                               1);

}

void LinPeriodicMessage::removeSlaveMessage()
{
    if(m_isMaster)
        return;
    QString realName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if(realName.isEmpty()) return;

    int ret = wbClearLinSlaveData(realName.toLatin1().data(),m_id);
}

void LinPeriodicMessage::setDataFromDb(const QString &chnName, quint8 id)
{
    setEnable(false);
    m_chnName = chnName;
    m_id = id;
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::LinChannel,m_chnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(m_chnName);
        if(!AutosarArxmlHandle)
            return;
        auto linFrame=AutosarArxmlHandle->getLinFrameById(id);
        if(!linFrame)
            return;
        setMessageLen(linFrame->length);
        for(const auto &pdu:linFrame->containPdus)
        {
            QByteArray tmpData(pdu->length,0);
            for(const auto &signal:pdu->containSignals)
            {
                signal->encodeRawToPduData((uint8_t*)tmpData.data(),tmpData.size(),signal->getInitValue());
            }
            std::vector<uint8_t> tmpVec(tmpData.data(),tmpData.data()+tmpData.size());
            pdu->encodeDataToFrameData(tmpVec,(uint8_t*)m_message.data(),m_message.size());
        }
    }
    else
    {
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
    }
    setEnable(true);
}

QString LinPeriodicMessage::toString() const
{
    QStringList list;
    list << QString::number(m_id)
         << m_chnName
         << QString::number(m_message.size())
         << QString::number(m_enable)
         << QString::number(m_delay)
         << QString::number(m_times)
         << m_comment
         <<QString::number(m_useUserChecksum)
        <<QString::number((unsigned char)m_checksumData);
    for(int i =0;i<m_message.size();++i)
    {
        list << QString::number((unsigned char)m_message[i]);
    }

    return list.join(",");
}

void LinPeriodicMessage::setFromString(const QString &dataStr)
{
    QStringList rawDataList = dataStr.split(",");
    Q_ASSERT(rawDataList.size()>=3);
    int dataLen = rawDataList[2].toInt();
    //+9：检验增加user checksum和checksum data两段后的长度，+7：保持对老工程的兼容
    Q_ASSERT((dataLen+9==rawDataList.size())||(dataLen+7==rawDataList.size()));

    quint8 id = rawDataList[0].toInt();
    QString chnName = rawDataList[1];
    bool enable = rawDataList[3].toInt();
    int delay = rawDataList[4].toInt();
    int times = rawDataList[5].toInt();
    QString comment = rawDataList[6];
    QByteArray ba;
    if(dataLen+7==rawDataList.size())
    {
        for(int i =7;i<rawDataList.size();++i)
        {
            ba.push_back(rawDataList[i].toInt());
        }
    }
    else
    {
        m_useUserChecksum=rawDataList[7].toInt();
        m_checksumData=rawDataList[8].toInt();
        for(int i =9;i<rawDataList.size();++i)
        {
            ba.push_back(rawDataList[i].toInt());
        }
    }

    m_id = id;
    setChnName(chnName);
    m_comment = comment;
    m_delay = delay;
    m_times = times;
    m_message = ba;
    setEnable(enable);
}
