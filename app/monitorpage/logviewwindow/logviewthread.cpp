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

    if((m_logCount = getLogCount()) == -1)
    {
        emit stopParse(dataframes,false,"解析失败");
        return;
    }

    Q_ASSERT(m_startIdx < m_logCount);
    emit getLogPage((m_logCount/CountPerPage)+1);

    HANDLE blfFile = INVALID_HANDLE_VALUE;
    VBLObjectHeaderBase base;
    blfFile = BLCreateFile(m_logPath.toLatin1().data(),GENERIC_READ);
    if(blfFile==INVALID_HANDLE_VALUE)
    {
        emit stopParse(dataframes,false,"读数据时打开文件失败");
        return;
    }

    for(int i = 0;i<m_startIdx;++i)
    {
        BLPeekObject(blfFile,&base);
        BLSkipObject(blfFile,&base);
    }

    bool bSuccess = true;
    VBLCANMessage2 canFrm;
    VBLCANFDMessage64 canFdFrm;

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
                canFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFrm.mHeader.mBase, sizeof(canFrm));
                if(!parseObjectToCanData(canFrm,dataframe)) continue;
                bSuccess = bSuccess && BLFreeObject(blfFile, &canFrm.mHeader.mBase);
                break;
            }
            case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
            {
                canFdFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm.mHeader.mBase, sizeof(canFdFrm));
                if(!parseObjectToCanFdData(canFdFrm,dataframe)) continue;
                bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm.mHeader.mBase);
                break;
            }
            default:
            {
                continue;
            }
        }
        dataframes.push_back(dataframe);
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

bool LogViewThread::parseObjectToCanData(const VBLCANMessage2 &canMsg,std::shared_ptr<BusDataFrame> &dataframe)
{
    if(canMsg.mDLC>8) return false;
//    //quint64 time = canMsg.mHeader.mObjectTimeStamp;//精确到纳秒
//    QString signame;
//    //QString chnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
//    QString id = Utils::Base::formatHexNum(canMsg.mID);
//    QString frametype = "CAN STD";
//    QString isBrs = "No";
//    QString dir = (CAN_MSG_DIR(canMsg.mFlags) ? "Tx" : "Rx");
//    int datalen = dlc2DataSize(canMsg.mDLC);
//    QString info = "success";
//    QByteArray raw = QByteArray((char*)canMsg.mData,datalen).toHex(' ');

    dataframe.reset(new BusDataFrame);
    dataframe->vname = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    dataframe->id = canMsg.mID;
    dataframe->frametype = BusDataFrame::FrameType::Can;
    dataframe->iscanfd = false;
    dataframe->isbrs = false;
    dataframe->istx = CAN_MSG_DIR(canMsg.mFlags);
    dataframe->info = QString("success");
    dataframe->datalen = dlc2DataSize(canMsg.mDLC);
    dataframe->data = QByteArray((char*)canMsg.mData,dataframe->datalen);
    dataframe->showTime = static_cast<double>(canMsg.mHeader.mObjectTimeStamp) / 1000000000;

    return true;
}

bool LogViewThread::parseObjectToCanFdData(const VBLCANFDMessage64 &canFdMsg,std::shared_ptr<BusDataFrame> &dataframe)
{
    if(canFdMsg.mDLC>15) return false;

    dataframe.reset(new BusDataFrame);
    dataframe->vname = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    dataframe->id = canFdMsg.mID;
    dataframe->frametype = BusDataFrame::FrameType::Can;
    dataframe->iscanfd = true;
    dataframe->isbrs = (canFdMsg.mBtrCfgArb == canFdMsg.mBtrCfgData);
    dataframe->istx = canFdMsg.mDir;
    dataframe->info = QString("success");
    dataframe->datalen = dlc2DataSize(canFdMsg.mDLC);
    dataframe->data = QByteArray((char*)canFdMsg.mData,dataframe->datalen);
    dataframe->showTime = static_cast<double>(canFdMsg.mHeader.mObjectTimeStamp) / 1000000000;

    return true;
}
