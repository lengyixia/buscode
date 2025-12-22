#ifndef XSENDWORKER_WIN_H
#define XSENDWORKER_WIN_H

#include "xtrigger.h"
#include "windows.h"

#include <QObject>
#include <QMetaType>

class IProject;
class XBlock;

class XSendWorker : public QObject
{
    Q_OBJECT

public:
    enum TimerState {
        TimerStop				= 0x00,
        TimerRunning			= 0x01,
        TimerStepping			= 0x02,
        TimerPause				= 0x03
    };

    XSendWorker(QList<XFrameData> *pSDC, IProject *p, XBlock *b);
    ~XSendWorker();

    TimerState m_timerState = TimerRunning;

public slots:
    void run();
    void stopThread();
    void setTimerState(TimerState s);

signals:
    void sendFrame(const XBusFrame *, int);
    void finished();
    void error(QString err);

private:
    bool initialWorkThread();
    void resetTriggers();
    void resetCounters();
    void sendDataByTrigger(XFrameData *pSendData, qint64 elapsed);
    void sendDataCyclic(qint64 elapsed);
    void handleTick(int elapsed);

    const int m_clockRate = 1;
    const qint64 MS_TICK_VALUE = 1;

    bool m_abortRun = false;
    int m_stepInterval = 1;
    int m_stepMsCount = 0;
    int m_curCount = 0;
    int m_curCycle = 0;
    int m_Cycles = 0;
    qint64 m_preTickCounter = 0;
    QList<XFrameData> *m_pSendingDataCyclic;
    IProject *pro = NULL;
    XBlock *m_block = NULL;
};

Q_DECLARE_METATYPE(XSendWorker::TimerState)

#endif // XSENDWORKER_WIN_H
