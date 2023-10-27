#ifndef CANREPLAYNODE_H
#define CANREPLAYNODE_H

#include "virtualnode.h"
#include "replayinfo.h"
class QMdiSubWindow;
class TriStateButton;
class ReplaySenderThread;

class CanReplayNode : public VirtualNode
{
    Q_OBJECT
public:
    CanReplayNode(const QString &chnName,QWidget *parent = nullptr);
    ~CanReplayNode();

    void initDisplayBtn() override;

protected:
    void onLeftButtonDoubleClicked() override;

private slots:
    void onStartBtnClicked();
    void onPauseBtnClicked();
    void onStopBtnClicked();

private:
    void setBtnsEnable(bool start,bool pause,bool stop);
    bool startRepLog();
    void pauseRepLog();
    void stopRepLog();

private slots:
    void onCompleteSetting(const ReplayInfo &info,bool isok);
    void onReplayThreadFinish();

private:
    QMdiSubWindow *m_canReplayWindow = nullptr;
    ReplayInfo m_replayInfo;
    ReplaySenderThread *m_senderThread = nullptr;

    TriStateButton *m_startBtn = nullptr;
    TriStateButton *m_pauseBtn = nullptr;
    TriStateButton *m_stopBtn = nullptr;
};

#endif // CANREPLAYNODE_H
