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

ReplayParseThread::ReplayParseThread(QQueue<std::shared_ptr<BusDataFrame> > &q, QMutex &m,const ReplayInfo &info, QObject *parent)
    : QThread(parent)
    , m_mutex(m)
    , m_dataQueue(q)
    , m_replayInfo(info)
{

}

ReplayParseThread::~ReplayParseThread()
{
    resetReplayInfo(ReplayInfo());
}

void ReplayParseThread::resetReplayInfo(const ReplayInfo &info)
{
    stopParse();
    m_replayInfo = info;
    if(m_blfFile != INVALID_HANDLE_VALUE)
    {
        BLCloseHandle(m_blfFile);
        m_blfFile=INVALID_HANDLE_VALUE;
    }
    m_cacheList.clear();
    m_completionTimes = 0;
}

void ReplayParseThread::startParse()
{
    m_running = true;
    this->start();
}

void ReplayParseThread::stopParse()
{
    m_running = false;
    this->wait();
}

int ReplayParseThread::getQueueSize()
{
    QMutexLocker guard(&m_mutex);
    return m_dataQueue.size();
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
    bool isTx = CAN_MSG_DIR(canMsg.mFlags);
    if(!needParse(isTx)) return;

    std::shared_ptr<BusDataFrame> frame(new BusDataFrame);
    frame->id = canMsg.mID;
    frame->frametype = BusDataFrame::FrameType::Can;
    frame->datalen = dlc2DataSize(canMsg.mDLC);
    frame->data = QByteArray((char *)canMsg.mData,frame->datalen);
    frame->iscanfd = false;
    frame->vname = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    frame->time = canMsg.mHeader.mObjectTimeStamp / 1000;
    //qDebug() << __LINE__ << canMsg.mHeader.mObjectTimeStamp;
    frame->istx = isTx;
    frame->showTime = static_cast<double>(canMsg.mHeader.mObjectTimeStamp)/1000000000;

//    msg->m_Id.canId = canMsg.mID;
//    msg->dataLeng =
//    memcpy(msg->data,canMsg.mData,64);
//    msg->option.CanOption.option = 0x00;
//    sprintf(msg->PortName,"CAN-%d",static_cast<int>(canMsg.mChannel));
//    msg->m_timestamp.stamp.time_t = canMsg.mHeader.mObjectTimeStamp / 1000000000;
//    msg->m_timestamp.stamp.millisecond = (canMsg.mHeader.mObjectTimeStamp % 1000000000) / 1000000;
//    msg->m_timestamp.stamp.microsecond = (canMsg.mHeader.mObjectTimeStamp % 1000000) / 1000;
//    msg->isTx = CAN_MSG_DIR(canMsg.mFlags);

    QMutexLocker guard(&m_mutex);
    m_cacheList.push_back(frame);
}

void ReplayParseThread::parseObjectToCanFdFrame(const VBLCANFDMessage64 &canFdMsg)
{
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

//    QMutexLocker guard(&m_mutex);
//    m_cacheList.push_back(msg);
}

void ReplayParseThread::run()
{
    if(!openLogFile(false)) m_running = false;

    BOOL bSuccess = true;
    VBLCANMessage2 canFrm;
    VBLCANFDMessage64 canFdFrm;
    VBLObjectHeaderBase base;

    while(m_running && m_completionTimes < m_replayInfo.cycles)
    {
        if(m_cacheList.size() >= CacheSize)
        {
            if(getQueueSize() < MaxDataQueSize) appendDataToQueue();
            else
            {
                QThread::usleep(100);
                continue;
            }
        }

        if(!(bSuccess && BLPeekObject(m_blfFile,&base)))
        {
            ++m_completionTimes;
            if(m_completionTimes>=m_replayInfo.cycles) break;
            else
            {
                if(!openLogFile(true)) break;
            }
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

    m_running = false;
    qDebug() << "解析结束";
}

bool ReplayParseThread::openLogFile(bool closeCur)
{
    if(!closeCur && m_blfFile != INVALID_HANDLE_VALUE) return true;

    if(m_blfFile!=INVALID_HANDLE_VALUE)
    {
        BLCloseHandle(m_blfFile);
        m_blfFile = INVALID_HANDLE_VALUE;
    }

    m_blfFile = BLCreateFile(m_replayInfo.filePath.toLatin1().data(),GENERIC_READ);
    if(m_blfFile == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    return true;
}

bool ReplayParseThread::needParse(bool isTx)
{
    if(!isTx && m_replayInfo.dir==1) return false;
    if(isTx && m_replayInfo.dir==2) return false;
    return true;
}

// ↑解析线程
///////////////////////////////////////////////////\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\
// ↓发送线程

ReplaySendThread::ReplaySendThread(const ReplayInfo &info, QObject *parent)
    : QThread(parent)
    , m_replayInfo(info)
{
    m_parseThread = new ReplayParseThread(m_dataQueue,m_mutex,m_replayInfo,this);
}

ReplaySendThread::~ReplaySendThread()
{
    resetReplayInfo(ReplayInfo());
}

bool ReplaySendThread::canSend()
{
    if(m_parseThread->getQueueSize()>=MaxDataQueSize) return true;
    return false;
}

void ReplaySendThread::resetReplayInfo(const ReplayInfo &info)
{
    m_parseThread->stopParse();
    this->stopSend();

    m_parseThread->resetReplayInfo(info);
    m_dataQueue.clear();
    m_replayInfo = info;
}

void ReplaySendThread::startSend()
{
    m_running = true;
    this->start();
}

void ReplaySendThread::stopSend()
{
    m_running = false;
    this->wait();
}

void ReplaySendThread::startParse()
{
    m_parseThread->startParse();
}

void ReplaySendThread::run()
{
    quint64 lTime = 0;
    {
        QMutexLocker guard(&m_mutex);
        if(m_dataQueue.empty()) return;
        lTime = m_dataQueue.head()->time * 1000;
    }

    std::vector<std::shared_ptr<BusDataFrame>> frames;    //一毫秒发送一次这个数组
    qint64 elapse = 0;
    quint64 sum = 0;
    quint64 sendtime = 0;   //每到1000就发送数据
    int speed = m_replayInfo.speed;
    QElapsedTimer timer;
    timer.start();

    while(m_running)
    {
        //解析线程结束，队列中也没有数据了
        if(!m_parseThread->isRunning() && !m_parseThread->getQueueSize()) break;

        elapse = timer.nsecsElapsed();
        if(elapse < 100000) continue;//0.1毫秒
        timer.restart();

        sum += elapse;
        sendtime += elapse;

        {
            QMutexLocker guard(&m_mutex);
            while(!m_dataQueue.empty())
            {
                quint64 rTime = m_dataQueue.head()->time*1000;
                //if(lTime + sum * 1000 >= rTime)
                if(lTime + sum * speed  >= rTime)
                {
                    frames.push_back(m_dataQueue.head());
                    m_dataQueue.pop_front();
                }
                else break;
            }
        }

        if(sendtime > 1000000)//1毫秒
        {
            //emit AppSingleton<CanObject>::instance().readyRead(frames);
            //qDebug() << frames.size() << "," << m_parseThread->getQueueSize();
            emit logDataReadyRead(frames);
            frames.clear();
            sendtime = 0;
        }
    }

    m_running = false;
    qDebug() << "发送结束";
}
