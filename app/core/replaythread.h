#ifndef REPLAYTHREAD_H
#define REPLAYTHREAD_H

#include <QThread>
#include "replayinfo.h"
#include <handleapi.h>
#include "busdataframe.h"
#include "binlog.h"
#include <QMutex>
#include <QQueue>

//日志解析线程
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
    bool openLogFile(bool closeCur);
    bool needParse(bool isTx);
    void appendDataToQueue();
    void parseObjectToCanFrame(const VBLCANMessage2 &canMsg);
    void parseObjectToCanFdFrame(const VBLCANFDMessage64 &canFdMsg);

private:
    QMutex &m_mutex;
    QQueue<std::shared_ptr<BusDataFrame>> &m_dataQueue;

    ReplayInfo m_replayInfo;
    bool m_running = false;
    HANDLE m_blfFile = INVALID_HANDLE_VALUE;
    QList<std::shared_ptr<BusDataFrame>> m_cacheList;
    int m_completionTimes = 0;  //完成的次数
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
    void startParse();

signals:
    void logDataReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);

protected:
    void run() override;

private:
    ReplayParseThread *m_parseThread = nullptr;
    QMutex m_mutex;
    QQueue<std::shared_ptr<BusDataFrame>> m_dataQueue;
    ReplayInfo m_replayInfo;

    bool m_running = false;
};

#endif // REPLAYTHREAD_H
