#include "logparser.h"
#include "conversion.h"


LogParser::LogParser(const QString &fileName, QObject *parent)
        :m_fileName(fileName)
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

void LogParser::cancelParse()
{
    m_parseState = ParseStopped;
}

BLFLogParser::BLFLogParser(const QString &fileName, QObject *parent)
        :LogParser(fileName,parent)
{

/*
    //    QString message =
//    "year : " + QString::number(m_Statistic.mMeasurementStartTime.wYear) + "\n";
//    message += "month : " + QString::number(m_Statistic.mMeasurementStartTime.wMonth) + "\n";
//    message += "day : " + QString::number(m_Statistic.mMeasurementStartTime.wDay) + "\n";
//    message += "hour : " + QString::number(m_Statistic.mMeasurementStartTime.wHour) + "\n";
//    message += "min : " + QString::number(m_Statistic.mMeasurementStartTime.wMinute) + "\n";
//    message += "sec : " + QString::number(m_Statistic.mMeasurementStartTime.wSecond) + "\n";
//    message += "millisec : " + QString::number(m_Statistic.mMeasurementStartTime.wMilliseconds) + "\n";
*/
    if(!allLogData.empty()){
        allLogData.clear();
    }
}

BLFLogParser::~BLFLogParser()
{
    if (INVALID_HANDLE_VALUE != m_blfFile) {
        if (BLCloseHandle(m_blfFile)) {
            qInfo()<<"file close successfully!";
        } else {
            qInfo()<<"file close failed!";
        }
    }
    qInfo()<<"handle has closed!";
}

bool BLFLogParser::parseObjectToCanFrame(BusDataFrame *frame,const VBLCANMessage1 &canMsg, qint64 StartTimeStamp)
{
    if(canMsg.mDLC>8) return false;

    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    frame->rxMsg->m_Id.canId = canMsg.mID;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->isTx = CAN_MSG_DIR(canMsg.mFlags);
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canMsg.mDLC);
    memcpy(frame->rxMsg->data,canMsg.mData,frame->rxMsg->dataLeng);
    return true;
}

bool BLFLogParser::parseObjectToCanFdFrame(BusDataFrame *frame,const VBLCANFDMessage64_1 &canFdMsg, qint64 StartTimeStamp)
{
    if(canFdMsg.mDLC>15) return false;

    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    frame->rxMsg->m_Id.canId = canFdMsg.mID;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    if(canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData) frame->rxMsg->option.CanOption.option |= 0x40;
    frame->rxMsg->isTx = canFdMsg.mDir;
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
    memcpy(frame->rxMsg->data,canFdMsg.mData,frame->rxMsg->dataLeng);
    return true;
}

bool BLFLogParser::parseObjectToFlexRayFrame(BusDataFrame *frame, const VBLFLEXRAYVFrReceiveMsgEx &flexRayMsg, qint64 StartTimeStamp)
{
    frame->absolutTime = flexRayMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->vChnName = QString("FlexRay-%1").arg(static_cast<int>(flexRayMsg.mChannel));
    frame->rxMsg->m_Id.flexrayId.slotId = flexRayMsg.mFrameId;
    frame->rxMsg->option.FrOption.cycleCount = flexRayMsg.mCycle;
    frame->rxMsg->protocol = BusFLEXRAY;
    frame->rxMsg->isTx = (flexRayMsg.mDir != 0);
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = flexRayMsg.mDataCount;
    memcpy(frame->rxMsg->data,flexRayMsg.mDataBytes,frame->rxMsg->dataLeng);
    return frame;
}

bool BLFLogParser::parseObjectToLinFrame(BusDataFrame *frame, const VBLLINMessage &linMsg, qint64 StartTimeStamp)
{
    frame->absolutTime = linMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->currentTime = calCurrentTime(frame->absolutTime,StartTimeStamp);
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vChnName = QString("LIN-%1").arg(static_cast<int>(linMsg.mChannel));
    frame->rxMsg->m_Id.linId.linId = linMsg.mID;
    frame->rxMsg->protocol = BusLIN;
    frame->rxMsg->option.LinOption.needAddChecksum = 1;
    frame->rxMsg->isTx = linMsg.mDir;
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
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
    m_parseState = ParseRunning;

    QDate day(m_Statistic.mMeasurementStartTime.wYear, m_Statistic.mMeasurementStartTime.wMonth
              , m_Statistic.mMeasurementStartTime.wDay);
    QTime time(m_Statistic.mMeasurementStartTime.wHour, m_Statistic.mMeasurementStartTime.wMinute
               , m_Statistic.mMeasurementStartTime.wSecond,m_Statistic.mMeasurementStartTime.wMilliseconds);
    QDateTime dateTime(day,time); // 设置日期时间
    qint64 StartTimeStamp = dateTime.toMSecsSinceEpoch(); // 获取时间戳（毫秒为单位）

    while (m_running) {

        if(!(bSuccess && BLPeekObject(blfFile,&base)))
        {
            m_running = false;
            qDebug() << "读完";
            break;
        }
        BusDataFrame dataframe;

        switch(base.mObjectType) {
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
    }

    m_parseState = ParseStopped;
    m_running=false;
    BLCloseHandle(blfFile);
    blfFile=INVALID_HANDLE_VALUE;
    return true;
}

qint64 BLFLogParser::calCurrentTime(qint64 cur,qint64 orignalTime)
{
    qint64 ret = 0;
    if(m_firstTime == 0)
    {
        m_firstTime = cur;
        ret = orignalTime;
    }else
    {
        ret = orignalTime +  cur - m_firstTime;
    }

    return ret;
}

qint64 BLFLogParser::calRelativeTime(qint64 cur)
{
    qint64 ret = 0;
    if(m_lastTime != 0)
    {
        ret = cur - m_lastTime;
    }
    m_lastTime = cur;
    return ret;
}
