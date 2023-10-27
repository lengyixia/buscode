#include "canreplaynode.h"
#include <QDebug>
#include "replaydialog.h"
#include <QMdiSubWindow>
#include <QScrollArea>
#include "tristatebutton.h"
#include <QButtonGroup>
#include <QMessageBox>
#include "replaythread.h"

CanReplayNode::CanReplayNode(const QString &chnName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("Replay");
}

CanReplayNode::~CanReplayNode()
{
    if(m_senderThread)
    {
        m_senderThread->setRunning(false);
        m_senderThread->wait();
    }
}

void CanReplayNode::initDisplayBtn()
{
    int margin = (BusNode::m_normNodeSize.width() - BusNode::m_displayBtnSize.width()*3)/4;
    int y = BusNode::m_normNodeSize.height() - BusNode::m_displayBtnSize.height() - 20;
    int x = margin;

    m_startBtn = new TriStateButton(":/resource/simulation/btn_play.png",BusNode::m_displayBtnSize,m_centerWidget);
    m_startBtn->move(x,y);
    m_startBtn->setToolTip("播放");

    x += margin + BusNode::m_displayBtnSize.width();
    m_pauseBtn = new TriStateButton(":/resource/simulation/btn_pause.png",BusNode::m_displayBtnSize,m_centerWidget);
    m_pauseBtn->move(x,y);
    m_pauseBtn->setToolTip("暂停");

    x += margin + BusNode::m_displayBtnSize.width();
    m_stopBtn = new TriStateButton(":/resource/simulation/btn_stop.png",BusNode::m_displayBtnSize,m_centerWidget);
    m_stopBtn->move(x,y);
    m_stopBtn->setToolTip("终止");

    setBtnsEnable(true,false,false);
    connect(m_startBtn,&TriStateButton::clicked,this,&CanReplayNode::onStartBtnClicked);
    connect(m_pauseBtn,&TriStateButton::clicked,this,&CanReplayNode::onPauseBtnClicked);
    connect(m_stopBtn,&TriStateButton::clicked,this,&CanReplayNode::onStopBtnClicked);
}

void CanReplayNode::onLeftButtonDoubleClicked()
{
    QWidget *centerwidget = static_cast<QWidget*>(this->parent());
    //QMdiSubWindow *w = new QMdiSubWindow(centerwidget);
    //w->setWindowFlags(w->windowFlags() & ~Qt::WindowMinMaxButtonsHint);
    if(!m_canReplayWindow)
    {
        m_canReplayWindow = new QMdiSubWindow(centerwidget);
        m_canReplayWindow->setWindowFlags(m_canReplayWindow->windowFlags() & ~Qt::WindowMinMaxButtonsHint);
        ReplayDialog *rd = new ReplayDialog(Channel(Channel::CanChannel,m_chnName));
        connect(rd,&ReplayDialog::completeSetting,this,&CanReplayNode::onCompleteSetting);
        m_canReplayWindow->setWidget(rd);
        m_canReplayWindow->setWindowTitle(this->getName());
        m_canReplayWindow->setFixedSize(rd->size() + QSize(20,80));
    }

    QScrollArea *area = static_cast<QScrollArea*>(centerwidget->parent());
    QSize size = area->size();
    m_canReplayWindow->move(size.width()/2 - m_canReplayWindow->width()/2,size.height()/2 - m_canReplayWindow->height()/2);
    m_canReplayWindow->show();
    m_canReplayWindow->widget()->show();
}

void CanReplayNode::onStartBtnClicked()
{
    if(!startRepLog()) return;
    setBtnsEnable(false,true,true);
}

void CanReplayNode::onPauseBtnClicked()
{
    pauseRepLog();
    setBtnsEnable(true,false,true);
}

void CanReplayNode::onStopBtnClicked()
{
    stopRepLog();
    setBtnsEnable(true,false,false);
}

void CanReplayNode::setBtnsEnable(bool start, bool pause, bool stop)
{
    m_startBtn->setEnabled(start);
    m_pauseBtn->setEnabled(pause);
    m_stopBtn->setEnabled(stop);
}

bool CanReplayNode::startRepLog()
{
    if(m_replayInfo.filePath.isEmpty())
    {
        QMessageBox::critical(this, "错误", "请先添加日志文件后再使用");
        return false;
    }

    Q_ASSERT(m_senderThread);
    if(!m_senderThread->canSend())
    {
        QMessageBox::information(this, "提示", "正在解析日志文件中");
        return false;
    }

    m_senderThread->setRunning(true);
    m_senderThread->start();
    return true;
}

void CanReplayNode::pauseRepLog()
{
    Q_ASSERT(m_senderThread);
    m_senderThread->setRunning(false);
    m_senderThread->wait();
}

void CanReplayNode::stopRepLog()
{
    Q_ASSERT(m_senderThread);
    m_senderThread->setRunning(false);
    m_senderThread->wait();
}

void CanReplayNode::onCompleteSetting(const ReplayInfo &info,bool isok)
{
    m_canReplayWindow->close();
    if(!isok || m_replayInfo == info) return;

    m_replayInfo = info;
    if(!m_senderThread)
    {
        m_senderThread = new ReplaySenderThread(m_replayInfo,this);
        connect(m_senderThread,&ReplaySenderThread::finished,this,&CanReplayNode::onReplayThreadFinish,Qt::QueuedConnection);
    }
    else
    {
        m_senderThread->setRunning(false);
        m_senderThread->wait();
        m_senderThread->resetReplayInfo(m_replayInfo);
    }

    m_senderThread->startParse();
    setBtnsEnable(true,false,false);
}

void CanReplayNode::onReplayThreadFinish()
{
    qDebug() << "线程结束";
//    qDebug() << m_replayThread->getErrorStr();
//    if(m_replayThread->getErrorStr()=="播放完成")
//    {
//        setBtnsEnable(true,false,false);
//    }
}
