#include "logparser.h"
#include <QThread>
#include <QApplication>
#include "conversion.h"


LogParser::LogParser(const QString &fileName, QObject *parent)
    : m_fileName(fileName)
{

}

void LogParser::pushBack(const BusDataFrame& newdata)
{
    allLogData.push_back(newdata);
}

QList<BusDataFrame> LogParser::getQueue()
{
    return allLogData;
}

void LogParser::freeQueue()
{
    allLogData.clear();
}

void LogParser::cancelParse()
{
    m_parseState = ParseStopped;
}

BLFLogParser::BLFLogParser(const QString &fileName, QObject *parent)
    : LogParser(fileName,parent)
    , m_isFirst(false)
{
    if(!allLogData.empty()){
        allLogData.clear();
    }
}

BLFLogParser::~BLFLogParser()
{
//    if (INVALID_HANDLE_VALUE != m_blfFile) {
//        if (BLCloseHandle(m_blfFile)) {
//            qInfo()<<"file close successfully!";
//        } else {
//            qInfo()<<"file close failed!";
//        }
//    }
    qInfo()<<"handle has closed!";
}

bool BLFLogParser::parseObjectToCanFrame(BusDataFrame *frame,const VBLCANMessage1 &canMsg, qint64 StartTimeStamp)
{
    if(canMsg.mDLC>8) return false;

    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    frame->rxMsg->m_Id.canId = canMsg.mID;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->isTx = CAN_MSG_DIR(canMsg.mFlags);
    frame->rxMsg->m_errCode.errCode.codeNumber = WB_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canMsg.mDLC);
    memcpy(frame->rxMsg->data,canMsg.mData,frame->rxMsg->dataLeng);
    return true;
}

bool BLFLogParser::parseObjectToCanFrame(BusDataFrame *frame, const VBLCANErrorFrameExt &canMsg, qint64 StartTimeStamp)
{
    if(canMsg.mDLC>8) return false;

    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    frame->rxMsg->m_Id.canId = canMsg.mID;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->isTx = CAN_MSG_DIR(canMsg.mFlags);
    frame->rxMsg->m_errCode.errCode.codeNumber = emErrorCode(canMsg.mFlagsExt);
    frame->rxMsg->dataLeng = dlc2DataSize(canMsg.mDLC);
    memcpy(frame->rxMsg->data,canMsg.mData,frame->rxMsg->dataLeng);
    return true;
}

bool BLFLogParser::parseObjectToCanFdFrame(BusDataFrame *frame, const VBLCANFDErrorFrame64 &canFdMsg, qint64 StartTimeStamp)
{
    if(canFdMsg.mDLC>15) return false;

    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000;
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    frame->rxMsg->m_Id.canId = canFdMsg.mID;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->option.CanOption.option =canFdMsg.mExtFlags;
    if(canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData) frame->rxMsg->option.CanOption.option |= 0x40;
    frame->rxMsg->isTx = canFdMsg.mFlags;
    frame->rxMsg->m_errCode.errCode.codeNumber = emErrorCode(canFdMsg.mErrorCodeExt);
    frame->rxMsg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
    memcpy(frame->rxMsg->data,canFdMsg.mData,frame->rxMsg->dataLeng);
    return true;
}

bool BLFLogParser::parseObjectToCanFdFrame(BusDataFrame *frame,const VBLCANFDMessage64_1 &canFdMsg, qint64 StartTimeStamp)
{
    if(canFdMsg.mDLC>15) return false;

    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000;
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    frame->rxMsg->m_Id.canId = canFdMsg.mID;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    if(canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData) frame->rxMsg->option.CanOption.option |= 0x40;
    frame->rxMsg->isTx = canFdMsg.mDir;
    frame->rxMsg->m_errCode.errCode.codeNumber = WB_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
    memcpy(frame->rxMsg->data,canFdMsg.mData,frame->rxMsg->dataLeng);
    return true;
}

bool BLFLogParser::parseObjectToFlexRayFrame(BusDataFrame *frame, const VBLFLEXRAYVFrReceiveMsgEx &flexRayMsg, qint64 StartTimeStamp)
{
    frame->absolutTime = flexRayMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->vChnName = QString("FlexRay-%1").arg(static_cast<int>(flexRayMsg.mChannel));
    frame->rxMsg->m_Id.flexrayId.slotId = flexRayMsg.mFrameId;
    frame->rxMsg->option.FrOption.cycleCount = flexRayMsg.mCycle;
    frame->rxMsg->protocol = BusFLEXRAY;
    frame->rxMsg->isTx = (flexRayMsg.mDir != 0);
    frame->rxMsg->m_errCode.errCode.codeNumber = WB_SUCCESS;
    frame->rxMsg->dataLeng = flexRayMsg.mDataCount;
    memcpy(frame->rxMsg->data,flexRayMsg.mDataBytes,frame->rxMsg->dataLeng);
    return frame;
}

bool BLFLogParser::parseObjectToLinFrame(BusDataFrame *frame, const VBLLINMessage &linMsg, qint64 StartTimeStamp)
{
    frame->absolutTime = linMsg.mHeader.mObjectTimeStamp / 1000;
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vChnName = QString("LIN-%1").arg(static_cast<int>(linMsg.mChannel));
    frame->rxMsg->m_Id.linId.linId = linMsg.mID;
    frame->rxMsg->protocol = BusLIN;
    frame->rxMsg->option.LinOption.needAddChecksum = 1;
    frame->rxMsg->isTx = linMsg.mDir;
    frame->rxMsg->m_errCode.errCode.codeNumber = WB_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(linMsg.mDLC);
    memcpy(frame->rxMsg->data,linMsg.mData,frame->rxMsg->dataLeng);
    return true;
}

bool BLFLogParser::parseFileToList()
{
    QByteArray arr=m_fileName.toLatin1();
    HANDLE blfFile = BLCreateFile(arr.data(),GENERIC_READ);
    VBLFileStatisticsEx m_Statistic = {sizeof (m_Statistic)};
    BLGetFileStatisticsEx(blfFile,&m_Statistic);

    BOOL bSuccess = true;

    VBLCANMessage1 canFrm;
    VBLCANFDMessage64_1 canFdFrm;
    VBLFLEXRAYVFrReceiveMsgEx flexrayFrm;
    VBLLINMessage linFrm;
    VBLObjectHeaderBase base;

    /// @date: 2025.10.22 change by mahg
    /// @brief:添加CAN错误帧的存储
    VBLCANErrorFrameExt m_canErrFrm;
    /// @date: 2025.10.22 change by mahg
    /// @brief:添加CAN FD错误帧的存储
    VBLCANFDErrorFrame64 m_canFdErrFrm;

    m_parseState = ParseRunning;

    QDate day(m_Statistic.mMeasurementStartTime.wYear, m_Statistic.mMeasurementStartTime.wMonth
              , m_Statistic.mMeasurementStartTime.wDay);
    QTime time(m_Statistic.mMeasurementStartTime.wHour, m_Statistic.mMeasurementStartTime.wMinute
               , m_Statistic.mMeasurementStartTime.wSecond,m_Statistic.mMeasurementStartTime.wMilliseconds);
    QDateTime dateTime(day,time); // 设置日期时间
    qint64 StartTimeStamp = dateTime.toMSecsSinceEpoch(); // 获取时间戳（毫秒为单位）
    bool send = false;
    while (m_running) {
        if(m_parseState == ParseStopped)
            break;

        if(!(bSuccess && BLPeekObject(blfFile,&base)))
        {
            if(!send)
                emit resolvedDate(getQueue(),true);
            m_running = false;
            break;
        }

        BusDataFrame dataframe;

        switch(base.mObjectType) {
        case BL_OBJ_TYPE_CAN_ERROR_EXT:
        {
            m_canErrFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile, &m_canErrFrm.mHeader.mBase, sizeof(m_canErrFrm));
            parseObjectToCanFrame(&dataframe,m_canErrFrm,StartTimeStamp);
            bSuccess = bSuccess && BLFreeObject(blfFile, &m_canErrFrm.mHeader.mBase);
            break;
        }
        case BL_OBJ_TYPE_CAN_MESSAGE:
        {
            canFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFrm.mHeader.mBase, sizeof(canFrm));
            parseObjectToCanFrame(&dataframe,canFrm,StartTimeStamp);
            bSuccess = bSuccess && BLFreeObject(blfFile, &canFrm.mHeader.mBase);
            break;
        }
        case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
        {
            canFdFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm.mHeader.mBase, sizeof(canFdFrm));
            parseObjectToCanFdFrame(&dataframe,canFdFrm,StartTimeStamp);
            bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm.mHeader.mBase);
            break;
        }
        case BL_OBJ_TYPE_CAN_FD_ERROR_64:
        {
            m_canFdErrFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile, &m_canFdErrFrm.mHeader.mBase, sizeof(m_canFdErrFrm));
            parseObjectToCanFdFrame(&dataframe,m_canFdErrFrm,StartTimeStamp);
            bSuccess = bSuccess && BLFreeObject(blfFile, &m_canFdErrFrm.mHeader.mBase);
            break;
        }

        case BL_OBJ_TYPE_FR_RCVMESSAGE_EX:
        {
            flexrayFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile,&flexrayFrm.mHeader.mBase,sizeof(flexrayFrm));
            parseObjectToFlexRayFrame(&dataframe,flexrayFrm,StartTimeStamp);
            bSuccess = bSuccess && BLFreeObject(blfFile,&flexrayFrm.mHeader.mBase);
            break;
        }
        case BL_OBJ_TYPE_LIN_MESSAGE2:
        {
            linFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile,&linFrm.mHeader.mBase,sizeof(linFrm));
            parseObjectToLinFrame(&dataframe,linFrm,StartTimeStamp);
            bSuccess = bSuccess && BLFreeObject(blfFile,&linFrm.mHeader.mBase);
            break;
        }
        default:
            /* skip all other objects */
            bSuccess = bSuccess && BLSkipObject(blfFile, &base);
            break;
        }
        pushBack(dataframe);
        if(getQueue().size() > 100000)
        {
           emit resolvedDate(getQueue(),true);
           send = true;
        }
    }

    if(m_parseState == ParseRunning)
        emit readFinish();
    m_parseState = ParseStopped;
    m_running=false;
    BLCloseHandle(blfFile);
    return true;
}

qint64 BLFLogParser::calCurrentTime(qint64 cur,qint64 orignalTime)
{
    return orignalTime +  cur;
}

qint64 BLFLogParser::calRelativeTime(qint64 cur)
{
    qint64 ret = 0;
    ret = cur - m_lastTime;
    m_lastTime = cur;
    return ret;
}

ASCLogParser::ASCLogParser(const QString &fileName, QObject *parent)
     :LogParser(fileName,parent)
{
    ascFile = new QFile(m_fileName);
    if (!ascFile->open(QIODevice::ReadOnly)) {
        return;
    }
    stream = new QTextStream(ascFile) ;

    if(!allLogData.empty()){
        allLogData.clear();
    }
    qInfo()<<"stream file load";
}

ASCLogParser::~ASCLogParser()
{
    if (stream != nullptr) {
        delete stream;
    }
    if (ascFile != nullptr && ascFile->isOpen()) {
        ascFile->close();
        delete ascFile;
        ascFile = nullptr;
    }
}

bool ASCLogParser::parseFileToList()
{
 return false;
}
