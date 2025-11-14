#ifndef XREPLAYWORKER_H
#define XREPLAYWORKER_H

#include <QObject>
#include "replayfilter.h"
#include "framedata.h"
#include <QElapsedTimer>


class IProject;
class XBlock;
class XFrameData;
class GraphicValueChangeDialog;
class LogParser;

enum ReplayState {
    ReplayStop				= 0x00,
    ReplayRunning			= 0x01,
    ReplayPause				= 0x03,
    /// @date: 2023.07.12 change by MAHG
    /// @brief:新增：用于多次回放的场景
    ReplayRestart           = 0x04
};

Q_DECLARE_METATYPE(ReplayState)

class XReplayWorker : public QObject
{
    Q_OBJECT
public:
    XReplayWorker(IProject *p, XBlock *b);
    ~XReplayWorker();

    ReplayState m_replayState = ReplayStop;
//    int setspeed;
    long long timed;


public slots:
    void startReplay();
    void pauseReplay();
    void resumePeplay();
    void stopReplay();

    void loadFramesFromFile(const QString fileName);
    void setReplayConfig(ReplayConfig* filter);
    void setReplayTime();

signals:
    void finished();
    void sigReplayFinished();
    void sigReplayAutoStart();
    void sigFrameEnabled(bool);
    void startParseLog();
    void replayFail();
    void setButtonStatus(ReplayState s);
    void notifyReplayStop();
    void sigStartParse(bool isConvert);
    void restartReplay();

private:
    void sendFrameFromList();
    void processReplayTask();
    void convertFromXFrameToFrame(XFrameData *xfd, FrameData *fd);
    void *convert(QSharedPointer<XBusFrame> &bfPtr, FrameDataWrapper &fdWrapper);

    const int m_clockRate = 1;
    bool isListEmpty;
    bool isParseEnd;
    int m_multiple = 1;
    void stopTxLogData();//停止发送数据
    void pauseTxLogData();//暂停发送数据

#ifndef F_NO_DEBUG
    qint64 m_c1 = 0;
#endif
    IProject *m_pro = nullptr;
    XBlock *m_block = nullptr;

    unsigned long long frontFrameTime;
    LogParser *logParser = nullptr;
    LogParser *oldLogParser = nullptr;
    quint64 m_elapsed = 0;
    quint64 m_baseElapsed = 0;
    QThread *parserThread = nullptr;
    QThread *logTxThread=nullptr;
    quint16 minTimeUnity=1000; //最小时间单位  ns
    ReplayConfig* replayConfig; //控制回放的一些信息

    bool isPausing=false;

    QElapsedTimer timedelay;
    QList<XFrameData> dataList;
    quint16 sendtimes=0;
    bool replayEnable=true;
};

#endif // XREPLAYWORKER_H
