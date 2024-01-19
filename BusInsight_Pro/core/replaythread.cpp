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
    closeLogFile();
    m_cacheList.clear();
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

void ReplayParseThread::parseObjectToCanFrame(const VBLCANMessage1 &canMsg)
{
    if(canMsg.mDLC>8) return;
    bool isTx = CAN_MSG_DIR(canMsg.mFlags);
    QString vname = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    quint32 id = canMsg.mID;
    if(!needParse(isTx,vname,id)) return;

    std::shared_ptr<BusDataFrame> frame(new BusDataFrame);
    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vname = m_replayInfo.channelMap[vname];
    //frame->msgname    //由fillSigInfo填写
    frame->id = id;
    frame->frametype = BusDataFrame::FrameType::Can;
    frame->iscanfd = false;
    frame->isbrs = false;
    frame->istx = isTx;
    frame->info = "Success";
    frame->datalen = dlc2DataSize(canMsg.mDLC);
    frame->data = QByteArray((char *)canMsg.mData,frame->datalen);

    QMutexLocker guard(&m_mutex);
    m_cacheList.push_back(frame);
}

void ReplayParseThread::parseObjectToCanFrame(const VBLCANMessage2 &canMsg)
{
    if(canMsg.mDLC>8) return;
    bool isTx = CAN_MSG_DIR(canMsg.mFlags);
    QString vname = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    quint32 id = canMsg.mID;
    if(!needParse(isTx,vname,id)) return;

    std::shared_ptr<BusDataFrame> frame(new BusDataFrame);
    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = canMsg.mHeader.mOriginalTimeStamp / 1000000;
    frame->vname = m_replayInfo.channelMap[vname];
    //frame->msgname    //由fillSigInfo填写
    frame->id = id;
    frame->frametype = BusDataFrame::FrameType::Can;
    frame->iscanfd = false;
    frame->isbrs = false;
    frame->istx = isTx;
    frame->info = "Success";
    frame->datalen = dlc2DataSize(canMsg.mDLC);
    frame->data = QByteArray((char *)canMsg.mData,frame->datalen);

    QMutexLocker guard(&m_mutex);
    m_cacheList.push_back(frame);
}

void ReplayParseThread::parseObjectToCanFdFrame(const VBLCANFDMessage64_1 &canFdMsg)
{
    if(canFdMsg.mDLC>15) return;
    bool isTx = canFdMsg.mDir;
    QString vname = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    quint32 id = canFdMsg.mID;
    if(!needParse(isTx,vname,id)) return;

    std::shared_ptr<BusDataFrame> frame(new BusDataFrame);
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->vname = vname;
    //frame->msgname    //由fillSigInfo填写
    frame->id = id;
    frame->frametype = BusDataFrame::FrameType::Can;
    frame->iscanfd = true;
    frame->isbrs = (canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData);
    frame->istx = isTx;
    frame->info = "Success";
    frame->datalen = dlc2DataSize(canFdMsg.mDLC);
    frame->data = QByteArray((char *)canFdMsg.mData,frame->datalen);

    QMutexLocker guard(&m_mutex);
    m_cacheList.push_back(frame);
}

void ReplayParseThread::parseObjectToCanFdFrame(const VBLCANFDMessage64_2 &canFdMsg)
{
    if(canFdMsg.mDLC>15) return;
    bool isTx = canFdMsg.mDir;
    QString vname = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    quint32 id = canFdMsg.mID;
    if(!needParse(isTx,vname,id)) return;

    std::shared_ptr<BusDataFrame> frame(new BusDataFrame);
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000000;
    frame->relativeTime = calRelativeTime(frame->absolutTime);
    frame->currentTime = canFdMsg.mHeader.mOriginalTimeStamp / 1000000;
    frame->vname = vname;
    //frame->msgname    //由fillSigInfo填写
    frame->id = id;
    frame->frametype = BusDataFrame::FrameType::Can;
    frame->iscanfd = true;
    frame->isbrs = (canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData);
    frame->istx = isTx;
    frame->info = "Success";
    frame->datalen = dlc2DataSize(canFdMsg.mDLC);
    frame->data = QByteArray((char *)canFdMsg.mData,frame->datalen);

    QMutexLocker guard(&m_mutex);
    m_cacheList.push_back(frame);
}

qint64 ReplayParseThread::calRelativeTime(qint64 cur)
{
    qDebug() << cur << m_lastTime << cur - m_lastTime;
    qint64 ret = 0;
    if(m_lastTime != 0)
    {
        ret = cur - m_lastTime;
    }
    m_lastTime = cur;
    return ret;
}

void ReplayParseThread::run()
{
    if(!openLogFile(false)) m_running = false;
    BOOL bSuccess = true;
    VBLCANMessage1 canFrm1;
    VBLCANMessage2 canFrm2;
    VBLCANFDMessage64_1 canFdFrm1;
    VBLCANFDMessage64_2 canFdFrm2;
    VBLObjectHeaderBase base;
    m_lastTime = 0;

    while(m_running)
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
            closeLogFile();
            break;
        }

        switch (base.mObjectType)
        {
            case BL_OBJ_TYPE_CAN_MESSAGE:
            {
                if(base.mHeaderVersion == 1)
                {
                    canFrm1.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFrm1.mHeader.mBase, sizeof(canFrm1));
                    parseObjectToCanFrame(canFrm1);
                    bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFrm1.mHeader.mBase);
                }
                else if(base.mHeaderVersion == 2)
                {
                    canFrm2.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFrm2.mHeader.mBase, sizeof(canFrm2));
                    parseObjectToCanFrame(canFrm2);
                    bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFrm2.mHeader.mBase);
                }
                break;
            }
            case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
            {
                if(base.mHeaderVersion == 1)
                {
                    canFdFrm1.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFdFrm1.mHeader.mBase, sizeof(canFdFrm1));
                    parseObjectToCanFdFrame(canFdFrm1);
                    bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFdFrm1.mHeader.mBase);
                }
                else if(base.mHeaderVersion == 2)
                {
                    canFdFrm2.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFdFrm2.mHeader.mBase, sizeof(canFdFrm2));
                    parseObjectToCanFdFrame(canFdFrm2);
                    bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFdFrm2.mHeader.mBase);
                }
                break;
            }
        }
    }

    if(!m_cacheList.isEmpty()) appendDataToQueue();
    m_running = false;
    qDebug() << "解析结束";
}

bool ReplayParseThread::openLogFile(bool closeCur)
{
    if(!closeCur && m_blfFile != INVALID_HANDLE_VALUE) return true;

    closeLogFile();

    m_blfFile = BLCreateFile(m_replayInfo.filePath.toLatin1().data(),GENERIC_READ);
    if(m_blfFile == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    return true;
}

void ReplayParseThread::closeLogFile()
{
    if(m_blfFile != INVALID_HANDLE_VALUE)
    {
        BLCloseHandle(m_blfFile);
        m_blfFile=INVALID_HANDLE_VALUE;
    }
}

bool ReplayParseThread::needParse(bool isTx,const QString &vname,quint32 id)
{
    //处理dir
    if(!isTx && m_replayInfo.dir==1) return false;
    if(isTx && m_replayInfo.dir==2) return false;

    //处理mapping
    if(!m_replayInfo.channelMap.contains(vname)) return false;

    //处理filter
    //if(m_replayInfo.isInclude && !m_replayInfo.filterIdSet.contains(id)) return false;
    //if(!m_replayInfo.isInclude && m_replayInfo.filterIdSet.contains(id)) return false;
    if(m_replayInfo.isInclude != m_replayInfo.filterIdSet.contains(id)) return false;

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
    if(m_parseThread->getQueueSize()>=MaxDataQueSize || !m_parseThread->isRunning()) return true;
    return false;
}

void ReplaySendThread::resetReplayInfo(const ReplayInfo &info)
{
    m_parseThread->stopParse();
    this->stopSend();

    m_parseThread->resetReplayInfo(info);
    m_dataQueue.clear();
    m_replayInfo = info;
    m_completionTimes = 0;
}

void ReplaySendThread::startSend()
{
    m_running = true;
    this->start();
}

void ReplaySendThread::stopSend()
{
    m_parseThread->stopParse();
    m_running = false;
    this->wait();
}

void ReplaySendThread::run()
{
    while(m_running && m_completionTimes < m_replayInfo.cycles)
    {
        sendOneRound();
    }

    m_running = false;
    qDebug() << "发送结束";
    bool ispause = false;
    if(m_parseThread->getQueueSize()) ispause = true;
    emit replayOver(ispause);
}

void ReplaySendThread::sendOneRound()
{
    m_parseThread->startParse();
    while(!canSend() && m_running)
    {
        QThread::msleep(500);
    }

    quint64 lTime = 0;
    {
        QMutexLocker guard(&m_mutex);
        if(m_dataQueue.isEmpty()) m_running = false;
        else lTime = m_dataQueue.head()->absolutTime * 1000000;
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
        if(!m_parseThread->isRunning() && !m_parseThread->getQueueSize())
        {
            ++m_completionTimes;
            break;
        }

        elapse = timer.nsecsElapsed();
        if(elapse < 100000) continue;//0.1毫秒
        timer.restart();

        sum += (elapse * speed);
        sendtime += elapse;

        {
            QMutexLocker guard(&m_mutex);
            while(!m_dataQueue.empty())
            {
                quint64 rTime = m_dataQueue.head()->absolutTime*1000000;
                //if(lTime + sum * 1000 >= rTime)
//                qDebug() << QString("lTime : %1,rTime : %2,sum : %3,speed : %4,queuesize : %5")
//                            .arg(lTime).arg(rTime).arg(sum).arg(speed).arg(m_dataQueue.size());
                if(lTime + sum  >= rTime)
                {
                    frames.push_back(m_dataQueue.head());
                    m_dataQueue.pop_front();
                }
                else break;
            }
        }

        if(sendtime > 1000000)//1毫秒
        {
            emit logDataReadyRead(frames);
            frames.clear();
            sendtime = 0;
        }
    }
}
