#ifndef CANREPLAYNODE_H
#define CANREPLAYNODE_H

#include "virtualnode.h"
#include "replayinfo.h"
class QMdiSubWindow;
class TriStateButton;
class ReplaySendThread;
class BusDataFrame;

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
    void onLogDataReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);

private:
    QMdiSubWindow *m_canReplayWindow = nullptr;
    ReplayInfo m_replayInfo;
    ReplaySendThread *m_sendThread = nullptr;

    TriStateButton *m_startBtn = nullptr;
    TriStateButton *m_pauseBtn = nullptr;
    TriStateButton *m_stopBtn = nullptr;
};

#endif // CANREPLAYNODE_H
