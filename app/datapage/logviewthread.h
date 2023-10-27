#ifndef LOGVIEWTHREAD_H
#define LOGVIEWTHREAD_H

#include <QThread>
#include "wizbus_basic.h"
#include "binlog.h"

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
    void stopParse(const QList<QVariant> &datas,bool ok,const QString &reason);
    //void updateProgress(int value);

protected:
    void run() override;

private:
    int getLogCount();
    bool parseObjectToCanData(const VBLCANMessage2 &canMsg,QList<QVariant> &data);
    bool parseObjectToCanFdData(const VBLCANFDMessage64 &canFdMsg,QList<QVariant> &data);


private:
    bool m_running = true;
    QString m_logPath;
    int m_logCount = -1;

    int m_startIdx = 0;
};

#endif // LOGVIEWTHREAD_H
