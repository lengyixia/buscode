#include "blflogparser.h"
#include "busdataframe.h"
#include "conversion.h"


BlfLogParser::BlfLogParser(qint64 recordTime)
    : m_recordTime(recordTime)
    , m_firstTime(0)
    , m_isFirst(true)
{
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToCanFrame(const VBLCANMessage1 &canMsg)
{
    if(canMsg.mDLC>8) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    frame->rxMsg->m_Id.canId = canMsg.mID;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->isTx = CAN_MSG_DIR(canMsg.mFlags);
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canMsg.mDLC);
    memcpy(frame->rxMsg->data,canMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToCanFdFrame(const VBLCANFDMessage64_1 &canFdMsg)
{
    if(canFdMsg.mDLC>15) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    frame->rxMsg->m_Id.canId = canFdMsg.mID;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    if(canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData) frame->rxMsg->option.CanOption.option |= 0x40;
    frame->rxMsg->isTx = canFdMsg.mDir;
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
    memcpy(frame->rxMsg->data,canFdMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToLinFrame(const VBLLINMessage2 &linMsg)
{
    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("LIN-%1").arg(static_cast<int>(linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mLinSynchFieldEvent.mLinBusEvent.mChannel));
    frame->rxMsg->m_Id.linId.linId = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mID;
    frame->rxMsg->protocol = BusLIN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    frame->rxMsg->isTx = linMsg.mDir;
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mDLC;
    memcpy(frame->rxMsg->data,linMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = linMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToFxrFrame(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg)
{
    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("FlexRay-%1").arg(static_cast<int>(fxrMsg.mChannel));
    frame->rxMsg->m_Id.flexrayId.slotId = fxrMsg.mFrameId;
    frame->rxMsg->option.FrOption.cycleCount = fxrMsg.mCycle;
    frame->rxMsg->protocol = BusFLEXRAY;
    frame->rxMsg->isTx = (fxrMsg.mDir != 0);
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = fxrMsg.mDataCount;
    memcpy(frame->rxMsg->data,fxrMsg.mDataBytes,frame->rxMsg->dataLeng);
    frame->absolutTime = fxrMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

qint64 BlfLogParser::calRelativeTime(const QString &key, qint64 absolutTime)
{
    int lastTime = m_lastTimeMap.contains(key) ? m_lastTimeMap[key] : 0;
    int ret = absolutTime - lastTime;
    m_lastTimeMap[key] = absolutTime;
    return ret;
}

qint64 BlfLogParser::calCurrentTime(qint64 absolutTime)
{
    if(m_isFirst)
    {
        m_firstTime = absolutTime;
        m_isFirst = false;
    }
    return m_recordTime + absolutTime - m_firstTime;
}
