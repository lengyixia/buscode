#include "replaythread.h"
#include <QDebug>
#include "binlog.h"
#include <string.h>
#include "conversion.h"
#include <QElapsedTimer>
#include <QMutexLocker>
#include <QFile>

static const int MaxDataQueSize = 5000;
static const int CacheSize = 2000;

ReplayParseThread::ReplayParseThread(QQueue<std::shared_ptr<BusDataFrame> > &q, QMutex &m,const ReplayInfo &info, QObject *parent)
    : QThread(parent)
    , m_mutex(m)
    , m_dataQueue(q)
    , m_replayInfo(info)
    , m_blp(0)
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
}

void ReplayParseThread::startParse()
{
    m_running = true;
    this->start(QThread::HighPriority);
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

void ReplayParseThread::ReplayBlfFrames()
{
    if(!openLogFile()) m_running = false;
    BOOL bSuccess = true;
    VBLCANMessage1 canFrm1;
    VBLCANFDMessage64_1 canFdFrm1;
    VBLLINMessage2 linFrm;
    VBLFLEXRAYVFrReceiveMsgEx fxrFrm;
    VBLObjectHeaderBase base;

    while(m_running)
    {
        if(m_cacheList.size() >= CacheSize)
        {
            if(getQueueSize() < MaxDataQueSize)
                appendDataToQueue();
            else
            {
                QThread::msleep(100);
                continue;
            }
        }

        if(!(bSuccess && BLPeekObject(m_blfFile,&base)))
        {
            closeLogFile();
            break;
        }

        std::shared_ptr<BusDataFrame> dataframe;
        QString chn;
        switch (base.mObjectType)
        {
        case BL_OBJ_TYPE_CAN_MESSAGE:
        {
            canFrm1.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFrm1.mHeader.mBase, sizeof(canFrm1));
            if(needParse(canFrm1,chn))
            {
                dataframe = m_blp.parseObjectToCanFrame(canFrm1);
            }
            bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFrm1.mHeader.mBase);
            break;
        }
        case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
        {
            canFdFrm1.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFdFrm1.mHeader.mBase, sizeof(canFdFrm1));

            if(needParse(canFdFrm1,chn))
            {
                dataframe = m_blp.parseObjectToCanFdFrame(canFdFrm1);

            }
            bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFdFrm1.mHeader.mBase);
            break;
        }
        case BL_OBJ_TYPE_LIN_MESSAGE2:
        {
            linFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(m_blfFile,&linFrm.mHeader.mBase,sizeof(linFrm));
            if(needParse(linFrm,chn))
            {
                dataframe = m_blp.parseObjectToLinFrame(linFrm);
            }
            bSuccess = bSuccess && BLFreeObject(m_blfFile,&linFrm.mHeader.mBase);
            break;
        }
        case BL_OBJ_TYPE_FR_RCVMESSAGE_EX:
        {
            fxrFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(m_blfFile,&fxrFrm.mHeader.mBase,sizeof(fxrFrm));
            if(needParse(fxrFrm,chn))
            {
                dataframe = m_blp.parseObjectToFxrFrame(fxrFrm);
            }
            bSuccess = bSuccess && BLFreeObject(m_blfFile,&fxrFrm.mHeader.mBase);

            //跳过一帧
            BLPeekObject(m_blfFile, &base);
            BLSkipObject(m_blfFile, &base);
            break;
        }
        default:
        {
            bSuccess = bSuccess && BLSkipObject(m_blfFile, &base);
            break;
        }
        }
        if(dataframe)
        {
            if(m_replayInfo.isOnline)
            {
                dataframe->vChnName=chn;
            }
            m_cacheList.push_back(dataframe);
        }
    }
    if(!m_cacheList.isEmpty()) appendDataToQueue();
    m_running = false;
    qDebug() << "解析结束";
}

void ReplayParseThread::ReplayAscFrames()
{
    QFile m_file;
    m_file.setFileName(m_replayInfo.filePath);
    if(!m_file.open(QIODevice::ReadOnly))
    {
        qInfo() << "open file failed";
        return;
    }

    // 获取文件行数
    int lineCount = 0;
    QTextStream in(&m_file);
    while (!in.atEnd())
    {
        in.readLine();
        ++lineCount;
    }

    m_file.seek(0);
    std::shared_ptr<BusDataFrame> dataframe = nullptr;
    qint64 linesRead = 1;
    char buf[1024] = {0};
    while (m_running && linesRead < lineCount &&
           m_file.pos() != m_file.size()) {
        if(m_cacheList.size() >= CacheSize)
        {
            if(getQueueSize() < MaxDataQueSize) appendDataToQueue();
            else
            {
                QThread::msleep(100);
                continue;
            }
        }
        if(m_file.readLine(buf, sizeof(buf))==-1)
            break;
        QString str = QString::fromLocal8Bit(buf);
        linesRead++;

        dataframe = m_asp.parseObjectToFrame(str);
        QString chn;
        if(dataframe && needParse(dataframe->getProtocol(),dataframe->rxMsg->isTx, dataframe->vChnName, dataframe->getId(),chn))
        {
            qInfo() << "data frame vname : "<<dataframe->vChnName;
            if(m_replayInfo.isOnline)
            {
                dataframe->vChnName = chn;
            }

            m_cacheList.push_back(dataframe);
        }
    }

   if(!m_cacheList.isEmpty()) appendDataToQueue();
    m_running = false;
    qDebug() << "解析结束";
}

void ReplayParseThread::run()
{
    if(m_replayInfo.filePath.endsWith("asc",Qt::CaseInsensitive))
    {
        ReplayAscFrames();
    }else if(m_replayInfo.filePath.endsWith("blf",Qt::CaseInsensitive))
    {
        ReplayBlfFrames();
    }else if(m_replayInfo.filePath.endsWith("bin",Qt::CaseInsensitive))
    {

    }else
    {
        qInfo() << "log format not supported!";
        return;
    }
}

bool ReplayParseThread::openLogFile()
{
    if(m_blfFile != INVALID_HANDLE_VALUE) return true;

    m_blfFile = BLCreateFile(m_replayInfo.filePath.toLatin1().data(),GENERIC_READ);
    if(m_blfFile == INVALID_HANDLE_VALUE)
    {
        return false;
    }

    //获取第一帧时间并初始化BlfLogParser
    VBLFileStatisticsEx test = {sizeof (test)};
    BLGetFileStatisticsEx(m_blfFile,&test);
    QDateTime dateTime(QDate(test.mMeasurementStartTime.wYear, test.mMeasurementStartTime.wMonth
                             , test.mMeasurementStartTime.wDay),
                       QTime(test.mMeasurementStartTime.wHour, test.mMeasurementStartTime.wMinute
                             , test.mMeasurementStartTime.wSecond,test.mMeasurementStartTime.wMilliseconds)); // 设置日期时间
    qint64 startTimeStamp = dateTime.toMSecsSinceEpoch() * 1000; // 获取时间戳（毫秒为单位）
    m_blp = BlfLogParser(startTimeStamp);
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

bool ReplayParseThread::needParse(const VBLCANMessage1 &canMsg, QString &usedchn)
{
    bool isTx = CAN_MSG_DIR(canMsg.mFlags);
    QString vName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    quint32 id = canMsg.mID;
    return needParse(PROTOCOL::BusCAN,isTx,vName,id,usedchn);
}

bool ReplayParseThread::needParse(const VBLCANFDMessage64_1 &canFdMsg,QString& usedchn)
{
    bool isTx = canFdMsg.mDir;
    QString vName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    quint32 id = canFdMsg.mID;
    return needParse(PROTOCOL::BusCAN,isTx,vName,id,usedchn);
}

bool ReplayParseThread::needParse(const VBLLINMessage2 &linMsg, QString &usedchn)
{
    bool isTx = linMsg.mDir;
    QString vName = QString("LIN-%1").arg(static_cast<int>(linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mLinSynchFieldEvent.mLinBusEvent.mChannel));
    quint32 id = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mID;
    return needParse(PROTOCOL::BusLIN,isTx,vName,id,usedchn);
}

bool ReplayParseThread::needParse(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg, QString &usedchn)
{
    bool isTx = (fxrMsg.mDir != 0);
    QString vName = QString("FlexRay-%1").arg(static_cast<int>(fxrMsg.mChannel));
    quint32 id = fxrMsg.mFrameId;
    return needParse(PROTOCOL::BusFLEXRAY,isTx,vName,id,usedchn);
}

bool ReplayParseThread::needParse(PROTOCOL p, bool isTx, const QString &name, quint32 id, QString& realName)
{
    switch (p) {
    case BusCAN:
    {
        auto && chnSlelect=m_replayInfo.canCahnSelect;
        auto vName=chnSlelect.userMap.value(name);
        if(vName.isEmpty())
        {
            if(chnSlelect.defhn=="ignore")
                return false;
            else
                vName=chnSlelect.defhn;
        }
        else
            if(vName=="ignore")
                return false;
        realName=vName;
    }
        break;
    case BusLIN:
    {
        auto && chnSlelect=m_replayInfo.linCahnSelect;
        auto vName=chnSlelect.userMap.value(name);
        if(vName.isEmpty())
        {
            if(chnSlelect.defhn=="ignore")
                return false;
            else
                vName=chnSlelect.defhn;
        }
        else
            if(vName=="ignore")
                return false;
        realName=vName;
    }
        break;
    case BusFLEXRAY:
    {
        auto && chnSlelect=m_replayInfo.frCahnSelect;
        auto vName=chnSlelect.userMap.value(name);
        if(vName.isEmpty())
        {
            if(chnSlelect.defhn=="ignore")
                return false;

            else
                vName=chnSlelect.defhn;
        }
        else
            if(vName=="ignore")
                return false;
        realName=vName;
    }
        break;
    default:
        break;
    }

    //处理dir
    if(!isTx && m_replayInfo.dir==1) return false;
    if(isTx && m_replayInfo.dir==2) return false;

    //处理filter
    //if(m_replayInfo.isInclude && !m_replayInfo.filterIdSet.contains(id)) return false;
    //if(!m_replayInfo.isInclude && m_replayInfo.filterIdSet.contains(id)) return false;
    if(m_replayInfo.isInclude != m_replayInfo.filterIdSet.contains(id)) return false;

    return true;
}

// ↑解析线程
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
    qDebug() << "发送结束" << m_parseThread->getQueueSize();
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
        else lTime = m_dataQueue.head()->absolutTime * 1000;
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
                quint64 rTime = m_dataQueue.head()->absolutTime*1000;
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
            sendLogFrame(frames);
            sendtime = 0;
        }
    }

    //如果frames中还有缓存，需要发送出去
    if(frames.size()!=0)
        sendLogFrame(frames);
}

void ReplaySendThread::sendLogFrame(std::vector<std::shared_ptr<BusDataFrame> > &dataFrames)
{
    if(m_replayInfo.isOnline)
    {
        for(auto &frame : dataFrames)
        {
            frame->sendMessage();
        }
    }
    else
    {
        emit logDataReadyRead(dataFrames);
    }
    dataFrames.clear();
}








//#include "replaythread.h"
//#include <QDebug>
//#include "binlog.h"
//#include <string.h>
//#include "conversion.h"
//#include <QElapsedTimer>
//#include <QMutexLocker>
//#include <QFile>

//static const int MaxDataQueSize = 5000;
//static const int CacheSize = 2000;

//ReplayParseThread::ReplayParseThread(QQueue<std::shared_ptr<BusDataFrame> > &q, QMutex &m,const ReplayInfo &info, QObject *parent)
//    : QThread(parent)
//    , m_mutex(m)
//    , m_dataQueue(q)
//    , m_replayInfo(info)
//    , m_blp(0)
//{
//    qDebug()<<"ReplayParseThread";
//}

//ReplayParseThread::~ReplayParseThread()
//{
//    resetReplayInfo(ReplayInfo());
//}

//void ReplayParseThread::resetReplayInfo(const ReplayInfo &info)
//{
//    stopParse();
//    m_replayInfo = info;
//    closeLogFile();
//    m_cacheList.clear();
//}

//void ReplayParseThread::startParse()
//{
//    m_running = true;
//    this->start(QThread::HighPriority);
//}

//void ReplayParseThread::stopParse()
//{
//    m_running = false;
//    this->wait();
//}

//int ReplayParseThread::getQueueSize()
//{
//    QMutexLocker guard(&m_mutex);
//    return m_dataQueue.size();
//}

//void ReplayParseThread::appendDataToQueue()
//{
//    if(m_cacheList.size()==0) return;
//    QMutexLocker guard(&m_mutex);
//    m_dataQueue.append(m_cacheList);
//    m_cacheList.clear();
//}

//void ReplayParseThread::ReplayBlfFrames()
//{
//    vnameList.clear();
//    if(!openLogFile()) m_running = false;
//    BOOL bSuccess = true;
//    VBLCANMessage1 canFrm1;
//    VBLCANFDMessage64_1 canFdFrm1;
//    VBLLINMessage2 linFrm;
//    VBLFLEXRAYVFrReceiveMsgEx fxrFrm;
//    VBLObjectHeaderBase base;

//    while(m_running)
//    {
//        if(m_cacheList.size() >= CacheSize)
//        {
//            if(getQueueSize() < MaxDataQueSize) appendDataToQueue();
//            else
//            {
//                QThread::usleep(100);
//                continue;
//            }
//        }

//        if(!(bSuccess && BLPeekObject(m_blfFile,&base)))
//        {
//            closeLogFile();
//            break;
//        }

//        std::shared_ptr<BusDataFrame> dataframe;
//        switch (base.mObjectType)
//        {
//        case BL_OBJ_TYPE_CAN_MESSAGE:
//        {
//            canFrm1.mHeader.mBase = base;
//            bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFrm1.mHeader.mBase, sizeof(canFrm1));
//            if(needParse(canFrm1)) dataframe = m_blp.parseObjectToCanFrame(canFrm1);
//            bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFrm1.mHeader.mBase);
//            break;
//        }
//        case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
//        {
//            canFdFrm1.mHeader.mBase = base;
//            bSuccess = bSuccess && BLReadObjectSecure(m_blfFile, &canFdFrm1.mHeader.mBase, sizeof(canFdFrm1));
//            if(needParse(canFdFrm1)) dataframe = m_blp.parseObjectToCanFdFrame(canFdFrm1);
//            bSuccess = bSuccess && BLFreeObject(m_blfFile, &canFdFrm1.mHeader.mBase);
//            break;
//        }
//        case BL_OBJ_TYPE_LIN_MESSAGE2:
//        {
//            linFrm.mHeader.mBase = base;
//            bSuccess = bSuccess && BLReadObjectSecure(m_blfFile,&linFrm.mHeader.mBase,sizeof(linFrm));
//            if(needParse(linFrm)) dataframe = m_blp.parseObjectToLinFrame(linFrm);
//            bSuccess = bSuccess && BLFreeObject(m_blfFile,&linFrm.mHeader.mBase);
//            break;
//        }
//        case BL_OBJ_TYPE_FR_RCVMESSAGE_EX:
//        {
//            fxrFrm.mHeader.mBase = base;
//            bSuccess = bSuccess && BLReadObjectSecure(m_blfFile,&fxrFrm.mHeader.mBase,sizeof(fxrFrm));
//            if(needParse(fxrFrm)) dataframe = m_blp.parseObjectToFxrFrame(fxrFrm);
//            bSuccess = bSuccess && BLFreeObject(m_blfFile,&fxrFrm.mHeader.mBase);

//            //跳过一帧
//            BLPeekObject(m_blfFile, &base);
//            BLSkipObject(m_blfFile, &base);
//            break;
//        }
//        default:
//        {
//            bSuccess = bSuccess && BLSkipObject(m_blfFile, &base);
//            break;
//        }
//        }
//        if(dataframe)
//        {
//            if(m_replayInfo.isOnline)
//            {
//                dataframe->vChnName = m_replayInfo.channelMap[dataframe->vChnName];
//            }
//            m_cacheList.push_back(dataframe);
//        }
//    }
//    emit vnameListUpdated(vnameList);
//    if(!m_cacheList.isEmpty()) appendDataToQueue();
//    m_running = false;
//    qDebug() << "解析结束";
//}

//void ReplayParseThread::ReplayAscFrames()
//{
//    QFile m_file;
//    m_file.setFileName(m_replayInfo.filePath);
//    if(!m_file.open(QIODevice::ReadOnly))
//    {
//        qInfo() << "open file failed";
//        return;
//    }

//    // 获取文件行数
//    int lineCount = 0;
//    QTextStream in(&m_file);
//    while (!in.atEnd())
//    {
//        in.readLine();
//        ++lineCount;
//    }

//    m_file.seek(0);
//    std::shared_ptr<BusDataFrame> dataframe = nullptr;
//    qint64 linesRead = 1;
//    char buf[1024] = {0};
//    while (m_running && linesRead < lineCount &&
//           m_file.pos() != m_file.size() &&
//           m_file.readLine(buf, sizeof(buf)) != -1) {
//        QString str = QString::fromLocal8Bit(buf);
//        linesRead++;

//        dataframe = m_asp.parseObjectToFrame(str);

//        if(dataframe && needParse(dataframe->rxMsg->isTx, dataframe->vChnName, dataframe->getId()))
//        {
//            qInfo() << "data frame vname : "<<dataframe->vChnName;
//            if(m_replayInfo.isOnline)
//            {
//                dataframe->vChnName = m_replayInfo.channelMap[dataframe->vChnName];
//            }

//            m_cacheList.push_back(dataframe);
//        }

//        if(m_cacheList.size() >= CacheSize)
//        {
//            if(getQueueSize() < MaxDataQueSize) appendDataToQueue();
//            else
//            {
//                QThread::usleep(100);
//                continue;
//            }
//        }
//    }

//    if(!m_cacheList.isEmpty()) appendDataToQueue();
//    m_running = false;
//    qDebug() << "解析结束";
//}

//void ReplayParseThread::run()
//{
//    if(m_replayInfo.filePath.endsWith("asc",Qt::CaseInsensitive))
//    {
//        ReplayAscFrames();
//    }else if(m_replayInfo.filePath.endsWith("blf",Qt::CaseInsensitive))
//    {
//        ReplayBlfFrames();
//    }else if(m_replayInfo.filePath.endsWith("bin",Qt::CaseInsensitive))
//    {

//    }else
//    {
//        qInfo() << "log format not supported!";
//        return;
//    }
//}

//bool ReplayParseThread::openLogFile()
//{
//    if(m_blfFile != INVALID_HANDLE_VALUE) return true;

//    m_blfFile = BLCreateFile(m_replayInfo.filePath.toLatin1().data(),GENERIC_READ);
//    if(m_blfFile == INVALID_HANDLE_VALUE)
//    {
//        return false;
//    }

//    //获取第一帧时间并初始化BlfLogParser
//    VBLFileStatisticsEx test = {sizeof (test)};
//    BLGetFileStatisticsEx(m_blfFile,&test);
//    QDateTime dateTime(QDate(test.mMeasurementStartTime.wYear, test.mMeasurementStartTime.wMonth
//                             , test.mMeasurementStartTime.wDay),
//                       QTime(test.mMeasurementStartTime.wHour, test.mMeasurementStartTime.wMinute
//                             , test.mMeasurementStartTime.wSecond,test.mMeasurementStartTime.wMilliseconds)); // 设置日期时间
//    qint64 startTimeStamp = dateTime.toMSecsSinceEpoch() * 1000; // 获取时间戳（毫秒为单位）
//    m_blp = BlfLogParser(startTimeStamp);
//    return true;
//}

//void ReplayParseThread::closeLogFile()
//{
//    if(m_blfFile != INVALID_HANDLE_VALUE)
//    {
//        BLCloseHandle(m_blfFile);
//        m_blfFile=INVALID_HANDLE_VALUE;
//    }
//}

//bool ReplayParseThread::needParse(const VBLCANMessage1 &canMsg)
//{
//    bool isTx = CAN_MSG_DIR(canMsg.mFlags);
//    QString vName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
//    if(!vnameList.contains(vName))
//        vnameList.append(vName);
//    quint32 id = canMsg.mID;
//    return needParse(isTx,vName,id);
//}

//bool ReplayParseThread::needParse(const VBLCANFDMessage64_1 &canFdMsg)
//{
//    bool isTx = canFdMsg.mDir;
//    QString vName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
//    quint32 id = canFdMsg.mID;
//    return needParse(isTx,vName,id);
//}

//bool ReplayParseThread::needParse(const VBLLINMessage2 &linMsg)
//{
//    bool isTx = linMsg.mDir;
//    QString vName = QString("LIN-%1").arg(static_cast<int>(linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mLinSynchFieldEvent.mLinBusEvent.mChannel));
//    quint32 id = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mID;
//    return needParse(isTx,vName,id);
//}

//bool ReplayParseThread::needParse(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg)
//{
//    bool isTx = (fxrMsg.mDir != 0);
//    QString vName = QString("FlexRay-%1").arg(static_cast<int>(fxrMsg.mChannel));
//    quint32 id = fxrMsg.mFrameId;
//    return needParse(isTx,vName,id);
//}

//bool ReplayParseThread::needParse(bool isTx,const QString &vname,quint32 id)
//{
//    //处理dir
//    if(!isTx && m_replayInfo.dir==1) return false;
//    if(isTx && m_replayInfo.dir==2) return false;

//    //处理mapping
//    if(m_replayInfo.isOnline && !m_replayInfo.channelMap.contains(vname)) return false;

//    //处理filter
//    //if(m_replayInfo.isInclude && !m_replayInfo.filterIdSet.contains(id)) return false;
//    //if(!m_replayInfo.isInclude && m_replayInfo.filterIdSet.contains(id)) return false;
//    if(m_replayInfo.isInclude != m_replayInfo.filterIdSet.contains(id)) return false;

//    return true;
//}

//// ↑解析线程
/////////////////////////////////////////////////////\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\
//// ↓发送线程

//ReplaySendThread::ReplaySendThread(const ReplayInfo &info, QObject *parent)
//    : QThread(parent)
//    , m_replayInfo(info)
//{
//    m_parseThread = new ReplayParseThread(m_dataQueue,m_mutex,m_replayInfo,this);
////    connect(m_parseThread, &ReplayParseThread::vnameListUpdated, [&](const QStringList & vnameList){qDebug()<<"lala1199"<<vnameList;});
//    connect(m_parseThread,&ReplayParseThread::vnameListUpdated,this,&ReplaySendThread::vnameListUpdated1);
//}

//ReplaySendThread::~ReplaySendThread()
//{
//    resetReplayInfo(ReplayInfo());
//}

//bool ReplaySendThread::canSend()
//{
//    if(m_parseThread->getQueueSize()>=MaxDataQueSize || !m_parseThread->isRunning()) return true;
//    return false;
//}

//void ReplaySendThread::resetReplayInfo(const ReplayInfo &info)
//{
//    m_parseThread->stopParse();
//    this->stopSend();

//    m_parseThread->resetReplayInfo(info);
//    m_dataQueue.clear();
//    m_replayInfo = info;
//    m_completionTimes = 0;
//}

//void ReplaySendThread::startSend()
//{
//    m_running = true;
//    this->start();
//}

//void ReplaySendThread::stopSend()
//{
//    m_parseThread->stopParse();
//    m_running = false;
//    this->wait();
//}

//void ReplaySendThread::run()
//{
//    while(m_running && m_completionTimes < m_replayInfo.cycles)
//    {
//        sendOneRound();
//    }

//    m_running = false;
//    qDebug() << "发送结束" << m_parseThread->getQueueSize();
//    bool ispause = false;
//    if(m_parseThread->getQueueSize()) ispause = true;
//    emit replayOver(ispause);
//}

//void ReplaySendThread::sendOneRound()
//{
//    m_parseThread->startParse();
//    while(!canSend() && m_running)
//    {
//        QThread::msleep(500);
//    }

//    quint64 lTime = 0;
//    {
//        QMutexLocker guard(&m_mutex);
//        if(m_dataQueue.isEmpty()) m_running = false;
//        else lTime = m_dataQueue.head()->absolutTime * 1000;
//    }

//    std::vector<std::shared_ptr<BusDataFrame>> frames;    //一毫秒发送一次这个数组
//    qint64 elapse = 0;
//    quint64 sum = 0;
//    quint64 sendtime = 0;   //每到1000就发送数据
//    int speed = m_replayInfo.speed;
//    QElapsedTimer timer;
//    timer.start();

//    while(m_running)
//    {
//        //解析线程结束，队列中也没有数据了
//        if(!m_parseThread->isRunning() && !m_parseThread->getQueueSize())
//        {
//            ++m_completionTimes;
//            break;
//        }

//        elapse = timer.nsecsElapsed();
//        if(elapse < 100000) continue;//0.1毫秒
//        timer.restart();

//        sum += (elapse * speed);
//        sendtime += elapse;

//        {
//            QMutexLocker guard(&m_mutex);
//            while(!m_dataQueue.empty())
//            {
//                quint64 rTime = m_dataQueue.head()->absolutTime*1000;
//                //if(lTime + sum * 1000 >= rTime)
////                qDebug() << QString("lTime : %1,rTime : %2,sum : %3,speed : %4,queuesize : %5")
////                            .arg(lTime).arg(rTime).arg(sum).arg(speed).arg(m_dataQueue.size());
//                if(lTime + sum  >= rTime)
//                {
//                    frames.push_back(m_dataQueue.head());
//                    m_dataQueue.pop_front();
//                }
//                else break;
//            }
//        }

//        if(sendtime > 1000000)//1毫秒
//        {
//            sendLogFrame(frames);
//            sendtime = 0;
//        }
//    }

//    //如果frames中还有缓存，需要发送出去
//    if(frames.size()!=0)
//        sendLogFrame(frames);
//}

//void ReplaySendThread::sendLogFrame(std::vector<std::shared_ptr<BusDataFrame> > &dataFrames)
//{
//    if(m_replayInfo.isOnline)
//    {
//        for(auto &frame : dataFrames)
//        {
//            frame->sendMessage();
//        }
//    }
//    else
//    {
//        emit logDataReadyRead(dataFrames);
//    }
//    dataFrames.clear();
//}
