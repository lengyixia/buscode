#include "totalmessage.h"
#include <QMutexLocker>
/// @date: 2023.08.30 change by name
/// @brief:
TotalMessage::TotalMessage()
{

}

TotalMessage::~TotalMessage()
{

}

QSharedPointer<XFrameData> TotalMessage::GetFlexrayFrame(const FibexFrameKey &frameKey, ASAM::FIBEX::Fibex *pNetwork, const int bus)
{
    XFrameData fd(frameKey, pNetwork, bus);
    return GetFrame(fd,false);
}

QSharedPointer<XFrameData> TotalMessage::GetCanFrame(const quint32 msgId, Vector::DBC::Network *pNetwork, const int bus)
{
    XFrameData fd(msgId, pNetwork, bus);
    return GetFrame(fd,false);
}

QSharedPointer<XFrameData> TotalMessage::GetLDFFrame(const quint32 msgId, ASAM::LDF::LdfNetwork *pNetwork, const int bus)
{
    XFrameData fd(msgId, pNetwork, bus);
    return GetFrame(fd,false);
}

QSharedPointer<XFrameData> TotalMessage::GetFrame(const XFrameData &fd, bool isFromconfig)
{
    QString frameName = fd.name();
    QMutexLocker mutexLocker(&m_mutex);
    if (!m_totalMsgs.contains(frameName)) {
        QSharedPointer<XFrameData> pt;
        pt.reset(new XFrameData(fd));
        m_totalMsgs.insert(frameName, qMakePair(0,pt));
    }
    else
    {
        /// @date: 2023.01.10 change by mahg
        /// @brief:当多个节点配置该帧时first改变
        m_totalMsgs[frameName].first++;
        /// @date: 2022.12.28 change by mahg
        /// @brief:如果是读取的配置文件的数据，使用配置文件的数据替换
        if(isFromconfig)
        {
            auto pt=m_totalMsgs[frameName].second;
            pt->setData(fd.data());
            pt->setBus(fd.bus());
            pt->setCycleTime(fd.cycleTime());
            pt->setDelayTime(fd.delayTime());
            pt->setEnable(fd.isEnable());
            pt->setChannel(fd.channel());

            //已经设定的参数的物理值
            pt->m_modifiers.swap((const_cast<XFrameData&>(fd)).m_modifiers);
        }
    }

    return m_totalMsgs[frameName].second;
}

void TotalMessage::removeTotalMessageByName(const QString &frameName)
{
    if(!m_totalMsgs.contains(frameName))
        return;
    auto& pair=m_totalMsgs[frameName];
    if(pair.first)
        pair.first--;
    else
    {
        m_totalMsgs.remove(frameName);
    }
}

int TotalMessage::getMessageNums(const QString & str)
{
    if(!m_totalMsgs.contains(str))
        return -1;
    auto& pair=m_totalMsgs[str];
    return pair.first;
}
