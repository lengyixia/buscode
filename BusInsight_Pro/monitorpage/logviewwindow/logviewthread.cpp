#include "logviewthread.h"
#include <QDebug>
#include "utils.h"
#include "conversion.h"
#include <QElapsedTimer>
#include "busdataframe.h"

const int CountPerPage = 10000;

LogViewThread::LogViewThread(const QString &logpath, QObject *parent)
    : QThread(parent)
{
    resetLogPath(logpath);
}

void LogViewThread::setRunning(bool running)
{
    m_running = running;
}

void LogViewThread::setStartPageIdx(int pageIdx)
{
    m_startIdx = pageIdx * CountPerPage;
}

void LogViewThread::resetLogPath(const QString &logpath)
{
    m_logCount = -1;
    m_logPath = logpath;
}

void LogViewThread::run()
{
    std::vector<std::shared_ptr<BusDataFrame>> dataframes;

    //获取整个日志有多少条消息
    if((m_logCount = getLogCount()) == -1)
    {
        emit stopParse(dataframes,false,"解析失败");
        return;
    }

    //告诉界面一共有多少页
    Q_ASSERT(m_startIdx < m_logCount);
    emit getLogPage((m_logCount/CountPerPage)+1);

    //尝试打开文件
    HANDLE blfFile = INVALID_HANDLE_VALUE;
    VBLObjectHeaderBase base;
    blfFile = BLCreateFile(m_logPath.toLatin1().data(),GENERIC_READ);
    if(blfFile==INVALID_HANDLE_VALUE)
    {
        emit stopParse(dataframes,false,"读数据时打开文件失败");
        return;
    }

    /// @date: 2024.02.28 change by jyq
    /// @brief:获取blf录制时间
    VBLFileStatisticsEx test = {sizeof (test)};
    BLGetFileStatisticsEx(blfFile,&test);
    QDateTime dateTime(QDate(test.mMeasurementStartTime.wYear, test.mMeasurementStartTime.wMonth
                             , test.mMeasurementStartTime.wDay),
                       QTime(test.mMeasurementStartTime.wHour, test.mMeasurementStartTime.wMinute
                             , test.mMeasurementStartTime.wSecond,test.mMeasurementStartTime.wMilliseconds)); // 设置日期时间
    qint64 StartTimeStamp = dateTime.toMSecsSinceEpoch(); // 获取时间戳（毫秒为单位）

    //跳过不需要显示的数据
    for(int i =0;i<m_startIdx;++i)
    {
        BLPeekObject(blfFile,&base);
        BLSkipObject(blfFile,&base);
    }
    m_lastTime = 0;

    bool bSuccess = true;
    VBLCANMessage1 canFrm1;
    VBLCANFDMessage64_1 canFdFrm1;
    VBLLINMessage2 linFrm;
    VBLFLEXRAYVFrReceiveMsgEx fxrFrm;

    //开始解析数据
    for(int i =0;i<CountPerPage;++i)
    {
        if(!(bSuccess && BLPeekObject(blfFile,&base)))
        {
            m_running = false;
            qDebug() << "读完";
            break;
        }

        //目前数据不带展开项，等模型补充完全后，自动完成
        std::shared_ptr<BusDataFrame> dataframe;
        switch (base.mObjectType)
        {
            case BL_OBJ_TYPE_CAN_MESSAGE:
            {
                if(base.mHeaderVersion == 1)
                {
                    canFrm1.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFrm1.mHeader.mBase, sizeof(canFrm1));
                    dataframe = parseObjectToCanFrame(canFrm1,StartTimeStamp);
                    bSuccess = bSuccess && BLFreeObject(blfFile, &canFrm1.mHeader.mBase);
                }
                break;
            }
            case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
            {
                if(base.mHeaderVersion == 1)
                {
                    canFdFrm1.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm1.mHeader.mBase, sizeof(canFdFrm1));
                    dataframe = parseObjectToCanFdFrame(canFdFrm1,StartTimeStamp);
                    bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm1.mHeader.mBase);
                }

                break;
            }
            case BL_OBJ_TYPE_LIN_MESSAGE2:
            {
                linFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile,&linFrm.mHeader.mBase,sizeof(linFrm));
                dataframe = parseObjectToLinFdFrame(linFrm,StartTimeStamp);
                bSuccess = bSuccess && BLFreeObject(blfFile,&linFrm.mHeader.mBase);
                break;
            }
            case BL_OBJ_TYPE_FR_RCVMESSAGE_EX:
            {
                fxrFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile,&fxrFrm.mHeader.mBase,sizeof(fxrFrm));
                dataframe = parseObjectToFxrFrame(fxrFrm,StartTimeStamp);
                bSuccess = bSuccess && BLFreeObject(blfFile,&fxrFrm.mHeader.mBase);
                break;
            }
            default:
            {
                continue;
            }
        }
        if(dataframe) dataframes.push_back(dataframe);
    }
    BLCloseHandle(blfFile);
    emit stopParse(dataframes,true,"解析完成");
}

int LogViewThread::getLogCount()
{
    if(m_logCount != -1) return m_logCount;

    int count = 0;
    HANDLE blfFile = INVALID_HANDLE_VALUE;
    VBLObjectHeaderBase base;
    blfFile = BLCreateFile(m_logPath.toLatin1().data(),GENERIC_READ);
    if(blfFile==INVALID_HANDLE_VALUE) return -1;
    while(BLPeekObject(blfFile,&base) && BLSkipObject(blfFile,&base))
    {
        ++count;
    }
    BLCloseHandle(blfFile);
    return count;
}

std::shared_ptr<BusDataFrame> LogViewThread::parseObjectToCanFrame(const VBLCANMessage1 &canMsg, qint64 startTimeStamp)
{
    if(canMsg.mDLC>8) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime,startTimeStamp);
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    frame->rxMsg->m_Id.canId = canMsg.mID;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->isTx = CAN_MSG_DIR(canMsg.mFlags);
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canMsg.mDLC);
    memcpy(frame->rxMsg->data,canMsg.mData,frame->rxMsg->dataLeng);
    return frame;
}

std::shared_ptr<BusDataFrame> LogViewThread::parseObjectToCanFdFrame(const VBLCANFDMessage64_1 &canFdMsg, qint64 startTimeStamp)
{
    if(canFdMsg.mDLC>15) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->currentTime = calCurrentTime(frame->absolutTime,startTimeStamp);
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
    return frame;
}

std::shared_ptr<BusDataFrame> LogViewThread::parseObjectToLinFdFrame(const VBLLINMessage2 &linMsg, quint64 startTimeStamp)
{
    auto frame = std::make_shared<BusDataFrame>();
    frame->absolutTime = linMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->currentTime = calCurrentTime(frame->absolutTime,startTimeStamp);
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vChnName = QString("LIN-%1").arg(static_cast<int>(linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mLinSynchFieldEvent.mLinBusEvent.mChannel));
    frame->rxMsg->m_Id.linId.linId = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mID;
    frame->rxMsg->protocol = BusLIN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    frame->rxMsg->isTx = linMsg.mDir;
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mDLC;
    memcpy(frame->rxMsg->data,linMsg.mData,frame->rxMsg->dataLeng);
    return frame;
}

std::shared_ptr<BusDataFrame> LogViewThread::parseObjectToFxrFrame(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg, quint64 startTimeStamp)
{
    auto frame = std::make_shared<BusDataFrame>();
    frame->absolutTime = fxrMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime,startTimeStamp);
    frame->vChnName = QString("FlexRay-%1").arg(static_cast<int>(fxrMsg.mChannel));
    frame->rxMsg->m_Id.flexrayId.slotId = fxrMsg.mFrameId;
    frame->rxMsg->option.FrOption.cycleCount = fxrMsg.mCycle;
    frame->rxMsg->protocol = BusFLEXRAY;
    frame->rxMsg->isTx = (fxrMsg.mDir != 0);
    frame->rxMsg->m_errCode.errCode = WB_SUCCESS;
    frame->rxMsg->dataLeng = fxrMsg.mDataCount;
    memcpy(frame->rxMsg->data,fxrMsg.mDataBytes,frame->rxMsg->dataLeng);
    return frame;
}

qint64 LogViewThread::calCurrentTime(qint64 cur,qint64 orignalTime)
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

qint64 LogViewThread::calRelativeTime(qint64 cur)
{
    qint64 ret = 0;
    if(m_lastTime != 0)
    {
        ret = cur - m_lastTime;
    }
    m_lastTime = cur;
    return ret;
}
