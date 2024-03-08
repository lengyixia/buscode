#ifndef LOGVIEWTHREAD_H
#define LOGVIEWTHREAD_H

#include <QThread>
#include "wizbus_basic.h"
#include "binlog.h"
class BusDataFrame;

//供日志查看界面使用
class LogViewThread : public QThread
{
    Q_OBJECT
public:
    LogViewThread(const QString &logpath,QObject *parent = nullptr);

    void setRunning(bool running);
    void setStartPageIdx(int pageIdx);
    void resetLogPath(const QString &logpat);

signals:
    void getLogPage(int page);
    void stopParse(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes,bool ok,const QString &reason);

protected:
    void run() override;

private:
    int getLogCount();
    std::shared_ptr<BusDataFrame> parseObjectToCanFrame(const VBLCANMessage1 &canMsg,qint64 startTimeStamp);
    std::shared_ptr<BusDataFrame> parseObjectToCanFdFrame(const VBLCANFDMessage64_1 &canFdMsg,qint64 startTimeStamp);
    std::shared_ptr<BusDataFrame> parseObjectToLinFdFrame(const VBLLINMessage2 &linMsg,quint64 startTimeStamp);
    std::shared_ptr<BusDataFrame> parseObjectToFxrFrame(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg,quint64 startTimeStamp);
    qint64 calCurrentTime(qint64 cur,qint64 orignalTime);
    qint64 calRelativeTime(qint64 cur);

private:
    bool m_running = true;
    QString m_logPath;
    int m_logCount = -1;

    int m_startIdx = 0;
    qint64 m_lastTime = 0;  //记录第一帧的相对时间
    qint64 m_firstTime = 0;
};

#endif // LOGVIEWTHREAD_H
