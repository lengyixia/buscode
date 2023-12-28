#include "replayfilter.h"

ReplayConfig::ReplayConfig():m_isOnLine(false),m_replayCyclys(1),m_timeBetwonTwoCycle(1000)
{

}

void ReplayConfig::addMsg(quint32 id)
{
    m_filterSet.insertOnlyId(id);
}

void ReplayConfig::addMsg(FibexFrameKey msgKey)
{
    m_filterSet.insert(msgKey);
}

void ReplayConfig::removeMsg(quint32 id)
{
    m_filterSet.remove(id);
}

void ReplayConfig::removeMsg(FibexFrameKey msgKey)
{
    m_filterSet.remove(msgKey);
}

void ReplayConfig::clear()
{
    m_filterSet.clear();
}

bool ReplayConfig::contains(quint32 id)
{
    return m_filterSet.contains(id);
}

bool ReplayConfig::contains(const FibexFrameKey &msgKey)
{
    return m_filterSet.contains(msgKey);
}

void ReplayConfig::setReplayMode(const ReplayMode &replayMode)
{
    m_replayMode = replayMode;
}

bool ReplayConfig::isValidMsg(quint32 id, int bus, ReplayMode dir)
{
    bool isDirOk = (dir == m_replayMode || m_replayMode == ReplayRxAndTx);
    if (m_isExCluded) {
        return isDirOk && !m_filterSet.contains(id);
    } else {
        return isDirOk && m_filterSet.contains(id);
    }
}

bool ReplayConfig::isValidMsg(FibexFrameKey msgKey, ReplayMode dir)
{
    bool isDirOk = (dir == m_replayMode || m_replayMode == ReplayRxAndTx);
    if(m_isExCluded) {
        return isDirOk && !m_filterSet.contains(msgKey);
    } else {
        return isDirOk && m_filterSet.contains(msgKey);
    }
}

void ReplayConfig::setIsExCluded(bool isExCluded)
{
    m_isExCluded = isExCluded;
}

bool ReplayConfig::ifNeedSend(const XFrameData &data)
{
    bool ret= checkModeOk(data.isReceived()) ;
    if(!ret)
        return false;
    quint32 id= data.id();
    if(m_isExCluded) //不包含
    {
        if(!data.isFlexRayFrame())
        {

            return !m_filterSet.contains(id);
        }
        else
        {
            if(m_filterSet.contains(id))
                return false;
            FibexFrameKey key(data.id(),data.frOffset(),data.frRepetition());
            if(m_filterSet.contains(key))
                return false;
            return true;
        }
    }
    else
    {
        if(!data.isFlexRayFrame())
        {
           return m_filterSet.contains(id);
        }
        else
        {
           if(m_filterSet.contains(id))
                return true;
           FibexFrameKey key(data.id(),data.frOffset(),data.frRepetition());
           if(m_filterSet.contains(key))
                return true;
           return false;
        }
    }
}

bool ReplayConfig::checkModeOk(bool isRx)
{
    if(m_replayMode==ReplayRxAndTx)
        return true;
    else
    {
        if(m_replayMode==ReplayRx)
            return isRx;
        else
            return !isRx;
    }
}
