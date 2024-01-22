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

    //跳过不需要显示的数据
    for(int i =0;i<m_startIdx;++i)
    {
        BLPeekObject(blfFile,&base);
        BLSkipObject(blfFile,&base);
    }
    m_lastTime = 0;

    bool bSuccess = true;
    VBLCANMessage1 canFrm1;
    VBLCANMessage2 canFrm2;
    VBLCANFDMessage64_1 canFdFrm1;
    VBLCANFDMessage64_2 canFdFrm2;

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
                    dataframe = parseObjectToCanFrame(canFrm1);
                    bSuccess = bSuccess && BLFreeObject(blfFile, &canFrm1.mHeader.mBase);
                }
                else if(base.mHeaderVersion == 2)
                {
                    canFrm2.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFrm2.mHeader.mBase, sizeof(canFrm2));
                    dataframe = parseObjectToCanFrame(canFrm2);
                    bSuccess = bSuccess && BLFreeObject(blfFile, &canFrm2.mHeader.mBase);
                }
                break;
            }
            case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
            {
                if(base.mHeaderVersion == 1)
                {
                    canFdFrm1.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm1.mHeader.mBase, sizeof(canFdFrm1));
                    dataframe = parseObjectToCanFdFrame(canFdFrm1);
                    bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm1.mHeader.mBase);
                }
                else if(base.mHeaderVersion == 2)
                {
                    canFdFrm2.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm2.mHeader.mBase, sizeof(canFdFrm2));
                    dataframe = parseObjectToCanFdFrame(canFdFrm2);
                    bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm2.mHeader.mBase);
                }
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

std::shared_ptr<BusDataFrame> LogViewThread::parseObjectToCanFrame(const VBLCANMessage1 &canMsg)
{
    if(canMsg.mDLC>8) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vname = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    //frame->msgname    //由fillSigInfo填写
    frame->id = canMsg.mID;
    frame->frametype = BusDataFrame::FrameType::Can;
    frame->iscanfd = false;
    frame->isbrs = false;
    frame->istx = CAN_MSG_DIR(canMsg.mFlags);
    frame->info = "Success";
    frame->datalen = dlc2DataSize(canMsg.mDLC);
    frame->data = QByteArray((char *)canMsg.mData,frame->datalen);
    return frame;
}

std::shared_ptr<BusDataFrame> LogViewThread::parseObjectToCanFrame(const VBLCANMessage2 &canMsg)
{
    if(canMsg.mDLC>8) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = canMsg.mHeader.mOriginalTimeStamp / 1000000;
    frame->vname = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    //frame->msgname    //由fillSigInfo填写
    frame->id = canMsg.mID;
    frame->frametype = BusDataFrame::FrameType::Can;
    frame->iscanfd = false;
    frame->isbrs = false;
    frame->istx = CAN_MSG_DIR(canMsg.mFlags);
    frame->info = "Success";
    frame->datalen = dlc2DataSize(canMsg.mDLC);
    frame->data = QByteArray((char *)canMsg.mData,frame->datalen);
    return frame;
}

std::shared_ptr<BusDataFrame> LogViewThread::parseObjectToCanFdFrame(const VBLCANFDMessage64_1 &canFdMsg)
{
    if(canFdMsg.mDLC>15) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vname = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    //frame->msgname    //由fillSigInfo填写
    frame->id = canFdMsg.mID;
    frame->frametype = BusDataFrame::FrameType::Can;
    frame->iscanfd = true;
    frame->isbrs = (canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData);
    frame->istx = canFdMsg.mDir;
    frame->info = "Success";
    frame->datalen = dlc2DataSize(canFdMsg.mDLC);
    frame->data = QByteArray((char *)canFdMsg.mData,frame->datalen);
    return frame;
}

std::shared_ptr<BusDataFrame> LogViewThread::parseObjectToCanFdFrame(const VBLCANFDMessage64_2 &canFdMsg)
{
    if(canFdMsg.mDLC>15) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = canFdMsg.mHeader.mOriginalTimeStamp / 1000000;
    frame->vname = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));;
    //frame->msgname    //由fillSigInfo填写
    frame->id = canFdMsg.mID;
    frame->frametype = BusDataFrame::FrameType::Can;
    frame->iscanfd = true;
    frame->isbrs = (canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData);
    frame->istx = canFdMsg.mDir;
    frame->info = "Success";
    frame->datalen = dlc2DataSize(canFdMsg.mDLC);
    frame->data = QByteArray((char *)canFdMsg.mData,frame->datalen);
    return frame;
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
