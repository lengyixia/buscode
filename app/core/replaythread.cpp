#include "replaythread.h"
#include <QDebug>
#include "binlog.h"
#include <string.h>
#include "conversion.h"
#include <QElapsedTimer>
#include "canobject.h"
#include <QMutexLocker>

static const int MaxDataQueSize = 5000;
static const int CacheSize = 2000;

ReplayParseThread::ReplayParseThread(QQueue<std::shared_ptr<RxDataMessage>> &q, QMutex &m,ReplayInfo &info, QObject *parent)
    : QThread(parent)
    , m_mutex(m)
    , m_dataQueue(q)
    , m_replayInfo(info)
{
}

ReplayParseThread::~ReplayParseThread()
{
    if(m_blfFile!=INVALID_HANDLE_VALUE)
    {
        BLCloseHandle(m_blfFile);
        m_blfFile=INVALID_HANDLE_VALUE;
    }
}

int ReplayParseThread::getQueueSize()
{
    QMutexLocker guard(&m_mutex);
    return m_dataQueue.size();
}

void ReplayParseThread::resetReplayInfo(const ReplayInfo &info)
{
    m_running = true;
    if(m_blfFile!=INVALID_HANDLE_VALUE)
    {
        BLCloseHandle(m_blfFile);
        m_blfFile=INVALID_HANDLE_VALUE;
    }
    QMutexLocker guard(&m_mutex);
    m_dataQueue.clear();
}

void ReplayParseThread::run()
{
    if(m_blfFile==INVALID_HANDLE_VALUE)
    {
        m_blfFile = BLCreateFile(m_replayInfo.filePath.toLatin1().data(),GENERIC_READ);
        if(m_blfFile == INVALID_HANDLE_VALUE)
        {
            qDebug() << "打开文件失败";
            return;
        }
    }

    bool hasFullQueue = false;
    BOOL bSuccess = true;
    VBLCANMessage2 canFrm;
    VBLCANFDMessage64 canFdFrm;
    VBLObjectHeaderBase base;

    while(m_running)
    {
        if(m_cacheList.size() >= CacheSize)
        {
            if(getQueueSize() < MaxDataQueSize) appendDataToQueue();
            QThread::msleep(1);
        }

        if(!(bSuccess && BLPeekObject(m_blfFile,&base)))
        {
            m_running = false;
            break;
        }

        switch (base.mObjectType)
        {
            case BL_OBJ_TYPE_CAN_MESSAGE:
            {
                canFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFrm.mHeader.mBase, sizeof(canFrm));
                parseObjectToCanFrame(canFrm);
                bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFrm.mHeader.mBase);
                break;
            }
            case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
            {
                canFdFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFdFrm.mHeader.mBase, sizeof(canFdFrm));
                parseObjectToCanFdFrame(canFdFrm);
                bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFdFrm.mHeader.mBase);
                break;
            }
        }
    }
    appendDataToQueue();
}

void ReplayParseThread::appendDataToQueue()
{
    if(m_cacheList.size()==0) return;
    QMutexLocker guard(&m_mutex);
    m_dataQueue.append(m_cacheList);
    m_cacheList.clear();
}

void ReplayParseThread::parseObjectToCanFrame(const VBLCANMessage2 &canMsg)
{
    if(canMsg.mDLC>8) return;
    std::shared_ptr<RxDataMessage> msg(new RxDataMessage);
    msg->m_Id.canId = canMsg.mID;
    msg->dataLeng = dlc2DataSize(canMsg.mDLC);
    memcpy(msg->data,canMsg.mData,64);
    msg->option.CanOption.option = 0x00;
    sprintf(msg->PortName,"CAN-%d",static_cast<int>(canMsg.mChannel));
    msg->m_timestamp.stamp.time_t = canMsg.mHeader.mObjectTimeStamp / 1000000000;
    msg->m_timestamp.stamp.millisecond = (canMsg.mHeader.mObjectTimeStamp % 1000000000) / 1000000;
    msg->m_timestamp.stamp.microsecond = (canMsg.mHeader.mObjectTimeStamp % 1000000) / 1000;
    msg->isTx = CAN_MSG_DIR(canMsg.mFlags);

    QMutexLocker guard(&m_mutex);
    m_cacheList.push_back(msg);
}

void ReplayParseThread::parseObjectToCanFdFrame(const VBLCANFDMessage64 &canFdMsg)
{
    if(canFdMsg.mDLC>15) return;
    std::shared_ptr<RxDataMessage> msg(new RxDataMessage);
    msg->m_Id.canId = canFdMsg.mID;
    msg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
    memcpy(msg->data,canFdMsg.mData,64);
    msg->option.CanOption.option |= 0x80;
    if(canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData) msg->option.CanOption.option |= 0x40;
    sprintf(msg->PortName,"CAN-%d",static_cast<int>(canFdMsg.mChannel));
    msg->m_timestamp.stamp.time_t = canFdMsg.mHeader.mObjectTimeStamp / 1000000000;
    msg->m_timestamp.stamp.millisecond = (canFdMsg.mHeader.mObjectTimeStamp % 1000000000) / 1000000;
    msg->m_timestamp.stamp.microsecond = (canFdMsg.mHeader.mObjectTimeStamp % 1000000) / 1000;
    msg->isTx = canFdMsg.mDir;

    QMutexLocker guard(&m_mutex);
    m_cacheList.push_back(msg);
}

// ↑解析线程
///////////////////////////////
// ↓发送线程

ReplaySenderThread::ReplaySenderThread(ReplayInfo &info,QObject *parent)
    : QThread(parent)
{
    m_parseThread = new ReplayParseThread(m_dataQueue,m_mutex,info,this);
}

ReplaySenderThread::~ReplaySenderThread()
{
    if(m_parseThread)
    {
        m_parseThread->setRunning(false);
        m_parseThread->wait();
    }
}

bool ReplaySenderThread::canSend()
{
    QMutexLocker guard(&m_mutex);
    if(m_dataQueue.size() >= MaxDataQueSize || !m_parseThread->isRunning()) return true;
    return false;
}

void ReplaySenderThread::startParse()
{
    m_parseThread->setRunning(true);
    m_parseThread->start();
}

void ReplaySenderThread::resetReplayInfo(const ReplayInfo &info)
{
    m_parseThread->setRunning(false);
    m_parseThread->wait();
    m_parseThread->resetReplayInfo(info);
}

void ReplaySenderThread::run()
{
    quint64 lTime = 0;
    {
        QMutexLocker guard(&m_mutex);
        if(m_dataQueue.empty()) return;
        lTime = getTimestampFromTSP(m_dataQueue.head()->m_timestamp.stamp) * 1000;
    }

    std::vector<std::shared_ptr<RxDataMessage>> msgs;    //一毫秒发送一次这个数组
    qint64 elapse = 0;
    quint64 sum = 0;
    quint64 sendtime = 0;   //每到1000就发送数据
    QElapsedTimer timer;
    timer.start();

    while(m_running)
    {
        elapse = timer.nsecsElapsed();
        if(elapse < 100000) continue;//0.1毫秒
        timer.restart();

        sum += elapse;
        sendtime += elapse;

        {
            QMutexLocker guard(&m_mutex);
            while(!m_dataQueue.empty())
            {
                quint64 rTime = getTimestampFromTSP(m_dataQueue.head()->m_timestamp.stamp)*1000;
                if(lTime + sum * 1000 >= rTime)
                {
                    msgs.push_back(m_dataQueue.head());
                    m_dataQueue.pop_front();
                }
                else break;
            }
        }

        if(sendtime > 1000000)//1毫秒
        {
            //emit AppSingleton<CanObject>::instance().readyRead(msgs);
            msgs.clear();
            sendtime = 0;

            QMutexLocker guard(&m_mutex);
            if(m_dataQueue.empty())
            {
                ++m_times;
                return;//读完
            }
        }
    }
}

//void ReplaySenderThread::takeDataFromQueue(quint64 lTime)
//{
//    while(m_sendIdx < m_logData.size())
//    {
//        quint64 rTime = m_sendIdx + 1 < m_logData.size() ? getTimestampFromTSP(m_logData[m_sendIdx+1]->m_timestamp.stamp)*1000 : 0;
//        if(lTime + sum*1000 >= rTime)
//        {
//            msgs.push_back(m_logData[m_sendIdx++]);
//        }
//        else
//        {
//            break;
//        }
//    }
//}


//ReplayThread::ReplayThread(const ReplayInfo &info, QObject *parent)
//    : QThread(parent)
//{
//    resetReplayInfo(info);
//}

//ReplayThread::~ReplayThread()
//{
//    qDebug() << __func__;
//}

//QString ReplayThread::getErrorStr()
//{
//    return m_errorStr;
//}

//void ReplayThread::setRunning(bool running)
//{
//    m_running = running;
//}

//bool ReplayThread::getParsing()
//{
//    return m_parsing;
//}

//bool ReplayThread::resetReplayInfo(const ReplayInfo &info)
//{
//    bool needParse = m_replayInfo.filePath != info.filePath;

//    m_errorStr.clear();
//    m_replayInfo = info;
//    m_parsing = needParse;
//    m_running = true;
//    if(m_blfFile!=INVALID_HANDLE_VALUE)
//    {
//        BLCloseHandle(m_blfFile);
//        m_blfFile=INVALID_HANDLE_VALUE;
//    }
//    if(needParse) m_logData.clear();
//    m_times = 0;
//    m_sendIdx = 0;
//    return needParse;
//}

//void ReplayThread::run()
//{
//    if(m_parsing)
//    {
//        if(m_blfFile == INVALID_HANDLE_VALUE)
//        {
//            m_logData.clear();
//            m_blfFile = BLCreateFile(m_replayInfo.filePath.toLatin1().data(),GENERIC_READ);
//            if(m_blfFile == INVALID_HANDLE_VALUE)
//            {
//                m_errorStr = "打开文件失败";
//                return;
//            }
//        }
//        parseLogFile();
//        return;
//    }

//    if(m_times == m_replayInfo.cycles) m_times = 0;

//    //发送数据部分
//    while(m_replayInfo.cycles > m_times && m_running)
//    {
//        if(m_sendIdx >= m_logData.size()) m_sendIdx = 0;
//        if(sendLogFile())
//        {
//            m_errorStr = "播放完成";
//            return;
//        }
//    }

//    if(!m_running)
//    {
//        m_errorStr = "手动停止";
//    }
//}

//void ReplayThread::parseLogFile()
//{
//    BOOL bSuccess = true;
//    VBLCANMessage2 canFrm;
//    VBLCANFDMessage64 canFdFrm;
//    VBLObjectHeaderBase base;

//    while(m_running)
//    {
//        if(!(bSuccess && BLPeekObject(m_blfFile,&base)))
//        {
//            m_errorStr = "读取完成";
//            break;
//        }

//        switch (base.mObjectType)
//        {
//            case BL_OBJ_TYPE_CAN_MESSAGE:
//            {
//                canFrm.mHeader.mBase = base;
//                bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFrm.mHeader.mBase, sizeof(canFrm));
//                parseObjectToCanFrame(canFrm);
//                bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFrm.mHeader.mBase);
//                break;
//            }
//            case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
//            {
//                canFdFrm.mHeader.mBase = base;
//                bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFdFrm.mHeader.mBase, sizeof(canFdFrm));
//                //parseObjectToCanFdFrame(canFdFrm);
//                bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFdFrm.mHeader.mBase);
//                break;
//            }
//        }
//    }

//    if(m_running)
//    {
//        m_parsing = false;
//        BLCloseHandle(m_blfFile);
//        m_blfFile=INVALID_HANDLE_VALUE;
//        m_errorStr = "解析完成";
//    }
//}

//bool ReplayThread::sendLogFile()
//{
//    if(m_sendIdx>=m_logData.size()) return false;
//    quint64 lTime = getTimestampFromTSP(m_logData[m_sendIdx]->m_timestamp.stamp) * 1000;
//    std::vector<std::shared_ptr<RxDataMessage>> msgs;    //一毫秒发送一次这个数组
//    qint64 elapse = 0;
//    quint64 sum = 0;
//    quint64 sendtime = 0;   //每到1000就发送数据
//    QElapsedTimer timer;
//    timer.start();

//    while(m_running)
//    {
//        elapse = timer.nsecsElapsed();
//        if(elapse < 100000) continue;//0.1毫秒
//        timer.restart();

//        sum += elapse;
//        sendtime += elapse;

//        while(m_sendIdx < m_logData.size())
//        {
//            quint64 rTime = m_sendIdx + 1 < m_logData.size() ? getTimestampFromTSP(m_logData[m_sendIdx+1]->m_timestamp.stamp)*1000 : 0;
//            if(lTime + sum*1000 >= rTime)
//            {
//                msgs.push_back(m_logData[m_sendIdx++]);
//            }
//            else
//            {
//                break;
//            }
//        }

//        if(sendtime > 1000000)//1毫秒
//        {
//            emit AppSingleton<CanObject>::instance().readyRead(msgs);
//            if(m_sendIdx >= m_logData.size())
//            {
//                ++m_times;
//                return true;//读完
//            }
//            msgs.clear();
//            sendtime = 0;
//        }
//    }
//    return false;
//}

//void ReplayThread::parseObjectToCanFrame(const VBLCANMessage2 &canMsg)
//{
//    if(canMsg.mDLC>8) return;
//    std::shared_ptr<RxDataMessage> msg(new RxDataMessage);
//    msg->m_Id.canId = canMsg.mID;
//    msg->dataLeng = dlc2DataSize(canMsg.mDLC);
//    memcpy(msg->data,canMsg.mData,64);
//    msg->option.CanOption.option = 0x00;
//    sprintf(msg->PortName,"CAN-%d",static_cast<int>(canMsg.mChannel));
//    msg->m_timestamp.stamp.time_t = canMsg.mHeader.mObjectTimeStamp / 1000000000;
//    msg->m_timestamp.stamp.millisecond = (canMsg.mHeader.mObjectTimeStamp % 1000000000) / 1000000;
//    msg->m_timestamp.stamp.microsecond = (canMsg.mHeader.mObjectTimeStamp % 1000000) / 1000;
//    msg->isTx = CAN_MSG_DIR(canMsg.mFlags);
//    m_logData.push_back(msg);
//}

//void ReplayThread::parseObjectToCanFdFrame(const VBLCANFDMessage64 &canFdMsg)
//{
//    if(canFdMsg.mDLC>15) return;
//    std::shared_ptr<RxDataMessage> msg(new RxDataMessage);
//    msg->m_Id.canId = canFdMsg.mID;
//    msg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
//    memcpy(msg->data,canFdMsg.mData,64);
//    msg->option.CanOption.option |= 0x80;
//    if(canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData) msg->option.CanOption.option |= 0x40;
//    sprintf(msg->PortName,"CAN-%d",static_cast<int>(canFdMsg.mChannel));
//    msg->m_timestamp.stamp.time_t = canFdMsg.mHeader.mObjectTimeStamp / 1000000000;
//    msg->m_timestamp.stamp.millisecond = (canFdMsg.mHeader.mObjectTimeStamp % 1000000000) / 1000000;
//    msg->m_timestamp.stamp.microsecond = (canFdMsg.mHeader.mObjectTimeStamp % 1000000) / 1000;
//    msg->isTx = canFdMsg.mDir;
//    m_logData.push_back(msg);
//}
