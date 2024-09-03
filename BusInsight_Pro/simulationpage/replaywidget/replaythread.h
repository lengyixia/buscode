
#ifndef REPLAYTHREAD_H
#define REPLAYTHREAD_H

#include "replayinfo.h"
#include <handleapi.h>
#include "busdataframe.h"
#include "binlog.h"
#include "blflogparser.h"

#include <QThread>
#include <QMutex>
#include <QQueue>



//日志解析线程，在“ReplayCanWidget”窗口中使用
//主要功能：在独立的线程中，解析用户选择的日志文件
class ReplayParseThread : public QThread
{
    Q_OBJECT
public:
    ReplayParseThread(QQueue<std::shared_ptr<BusDataFrame>> &q,QMutex &m,const ReplayInfo &info,QObject *parent = nullptr);
    ~ReplayParseThread();

    void resetReplayInfo(const ReplayInfo &info);
    void startParse();
    void stopParse();

    int getQueueSize();

protected:
    void run() override;

private:
    bool openLogFile();
    void closeLogFile();
    bool needParse(const VBLCANMessage1 &canMsg,QString& usedchn);
    bool needParse(const VBLCANFDMessage64_1 &canFdMsg,QString& usedchn);
    bool needParse(const VBLLINMessage2 &linMsg,QString& usedchn);
    bool needParse(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg,QString& usedchn);
    bool needParse(PROTOCOL p,bool isTx, const QString& chnName, quint32 id, QString& realName);
    void appendDataToQueue();

    void ReplayAscFrames();
    void ReplayBlfFrames();

private:
    QMutex &m_mutex;
    QQueue<std::shared_ptr<BusDataFrame>> &m_dataQueue;
    QList<std::shared_ptr<BusDataFrame>> m_cacheList;
    ReplayInfo m_replayInfo;
    bool m_running = false;
    HANDLE m_blfFile = INVALID_HANDLE_VALUE;
//    QList<std::shared_ptr<BusDataFrame>> m_cacheList;
    BlfLogParser m_blp;
    AscLogParser m_asp;


};

//日志发送线程
class ReplaySendThread : public QThread
{
    Q_OBJECT
public:
    ReplaySendThread(const ReplayInfo &info,QObject *parent = nullptr);
    ~ReplaySendThread();

    bool canSend();
    void resetReplayInfo(const ReplayInfo &info);
    void startSend();
    void stopSend();

signals:
    void logDataReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataFrames);
    void replayOver(bool isPause);

protected:
    void run() override;

private:
    void sendOneRound();
    void sendLogFrame(std::vector<std::shared_ptr<BusDataFrame>> &dataFrames);
    ReplayParseThread *m_parseThread = nullptr;
    QMutex m_mutex;
    QQueue<std::shared_ptr<BusDataFrame>> m_dataQueue;
    ReplayInfo m_replayInfo;

    bool m_running = false;
    int m_completionTimes = 0;  //完成的次数
};

#endif // REPLAYTHREAD_H







//#ifndef REPLAYTHREAD_H
//#define REPLAYTHREAD_H

//#include "replayinfo.h"
//#include <handleapi.h>
//#include "busdataframe.h"
//#include "binlog.h"
//#include "blflogparser.h"

//#include <QThread>
//#include <QMutex>
//#include <QQueue>

////日志解析线程，在“ReplayCanWidget”窗口中使用
////主要功能：在独立的线程中，解析用户选择的日志文件
//class ReplayParseThread : public QThread
//{
//    Q_OBJECT
//public:
//    ReplayParseThread(QQueue<std::shared_ptr<BusDataFrame>> &q,QMutex &m,const ReplayInfo &info,QObject *parent = nullptr);
//    ~ReplayParseThread();

//    void resetReplayInfo(const ReplayInfo &info);
//    void startParse();
//    void stopParse();

//    int getQueueSize();

//protected:
//    void run() override;

//private:
//    bool openLogFile();
//    void closeLogFile();
//    bool needParse(const VBLCANMessage1 &canMsg);
//    bool needParse(const VBLCANFDMessage64_1 &canFdMsg);
//    bool needParse(const VBLLINMessage2 &linMsg);
//    bool needParse(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg);
//    bool needParse(bool isTx,const QString &vname,quint32 id);
//    void appendDataToQueue();

//    void ReplayAscFrames();
//    void ReplayBlfFrames();

//private:
//    QMutex &m_mutex;
//    QQueue<std::shared_ptr<BusDataFrame>> &m_dataQueue;

//    ReplayInfo m_replayInfo;
//    bool m_running = false;
//    HANDLE m_blfFile = INVALID_HANDLE_VALUE;
//    QList<std::shared_ptr<BusDataFrame>> m_cacheList;
//    BlfLogParser m_blp;
//    AscLogParser m_asp;
//    QStringList vnameList;
//signals:
//    void vnameListUpdated(const QStringList& vnameList);
//};

////日志发送线程
//class ReplaySendThread : public QThread
//{
//    Q_OBJECT
//public:
//    ReplaySendThread(const ReplayInfo &info,QObject *parent = nullptr);
//    ~ReplaySendThread();

//    bool canSend();
//    void resetReplayInfo(const ReplayInfo &info);
//    void startSend();
//    void stopSend();

//signals:
//    void vnameListUpdated1(const QStringList& vnameList);
//    void logDataReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataFrames);
//    void replayOver(bool isPause);

//protected:
//    void run() override;

//private:
//    void sendOneRound();
//    void sendLogFrame(std::vector<std::shared_ptr<BusDataFrame>> &dataFrames);
//    ReplayParseThread *m_parseThread = nullptr;
//    QMutex m_mutex;
//    QQueue<std::shared_ptr<BusDataFrame>> m_dataQueue;
//    ReplayInfo m_replayInfo;

//    bool m_running = false;
//    int m_completionTimes = 0;  //完成的次数
//};

//#endif // REPLAYTHREAD_H
