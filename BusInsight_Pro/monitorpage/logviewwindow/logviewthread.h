#ifndef LOGVIEWTHREAD_H
#define LOGVIEWTHREAD_H

#include <QThread>
#include "wizbus_basic.h"
#include "binlog.h"
class BusDataFrame;

//供日志查看界面使用
//主要功能：解析出日志中所有的总线数据信息
class LogViewThread : public QThread
{
    Q_OBJECT
public:
    LogViewThread(const QString &logpath,QObject *parent = nullptr);

    void setRunning(bool running);
    void setStartPageIdx(int pageIdx);
    void resetLogPath(const QString &logpath);
    void readOneTextPageAscFramesToList();
    void readOneTextPageBlfFramesToList();

signals:
    void getLogPage(int page);
    void stopParse(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes,bool ok,const QString &reason);

protected:
    void run() override;

private:
    quint64 m_orignalAsctime = 0;
    bool m_running = true;
    QString m_logPath;
    int m_startIdx = 0;
};

#endif // LOGVIEWTHREAD_H
