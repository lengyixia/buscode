#ifndef REPLAYTHREAD_H
#define REPLAYTHREAD_H

#include <QThread>
#include "replayinfo.h"
#include <handleapi.h>
#include "wizbus_basic.h"
#include "binlog.h"
#include <QMutex>
#include <QQueue>

class ReplayParseThread : public QThread
{
    Q_OBJECT
public:
    ReplayParseThread(QQueue<std::shared_ptr<RxDataMessage>> &q,QMutex &m,ReplayInfo &info,QObject *parent = nullptr);
    ~ReplayParseThread();

    void setRunning(bool running) {m_running = running;}
    bool getRunning() {return m_running;}
    int getQueueSize();
    void resetReplayInfo(const ReplayInfo &info);

protected:
    void run() override;

private:
    void appendDataToQueue();
    void parseObjectToCanFrame(const VBLCANMessage2 &canMsg);
    void parseObjectToCanFdFrame(const VBLCANFDMessage64 &canFdMsg);

private:
    QMutex &m_mutex;
    QQueue<std::shared_ptr<RxDataMessage>> &m_dataQueue;
    ReplayInfo &m_replayInfo;

    bool m_running = true;
    HANDLE m_blfFile = INVALID_HANDLE_VALUE;
    QList<std::shared_ptr<RxDataMessage>> m_cacheList;
};

class ReplaySenderThread : public QThread
{
    Q_OBJECT
public:
    ReplaySenderThread(ReplayInfo &info,QObject *parent = nullptr);
    ~ReplaySenderThread();

    void setRunning(bool running) {m_running = running;}
    bool canSend();
    void startParse();
    void resetReplayInfo(const ReplayInfo &info);

protected:
    void run() override;

private:
    ReplayParseThread *m_parseThread = nullptr;
    QMutex m_mutex;
    QQueue<std::shared_ptr<RxDataMessage>> m_dataQueue;

    bool m_running = true;
    int m_times = 0;
};

//class ReplayThread : public QThread
//{
//    Q_OBJECT
//public:
//    ReplayThread(const ReplayInfo &info,QObject *parent = nullptr);
//    ~ReplayThread();

//    QString getErrorStr();
//    void setRunning(bool running);
//    bool getParsing();
//    bool resetReplayInfo(const ReplayInfo &info);

//protected:
//    void run() override;

//private:
//    void parseLogFile();
//    bool sendLogFile(); //完全发送完成返回true
//    void parseObjectToCanFrame(const VBLCANMessage2 &canMsg);
//    void parseObjectToCanFdFrame(const VBLCANFDMessage64 &canFdMsg);

//private:
//    QString m_errorStr;
//    ReplayInfo m_replayInfo;
//    bool m_parsing = true;
//    bool m_running = true;
//    HANDLE m_blfFile = INVALID_HANDLE_VALUE;
//    QVector<std::shared_ptr<RxDataMessage>> m_logData;

//    int m_times = 0;    //发送完成的轮数
//    int m_sendIdx = 0;  //发送的下标
//};

#endif // REPLAYTHREAD_H
