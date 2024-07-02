#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include"lasaLog.h"
#include<QTimer>
#include<QTime>
namespace Ui {
class Clock;
}

class Clock : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int CurrentTime READ getTime WRITE setTime MEMBER m_time)
    Q_PROPERTY(int Timer READ getTimer WRITE setTimer MEMBER m_timer)
    Q_PROPERTY(int delayed start READ getTiming WRITE setTiming MEMBER m_timing)
public:
    explicit Clock(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~Clock();
//本地时间
    int getTime() const
    {
        return m_time;
    }

    void setTime(int &time)
    {
        if(m_timerIsRunning)
        {
            m_timerIsRunning=false;
        }
        else
        {
            m_timerIsRunning=true;
        }
        m_time=time;
        timeshow(time);
    }
//计时器
    int getTimer() const
    {
        return m_timer;
    }

    void setTimer(int &timer)
    {
        if(n_timerIsRunning)
        {
            n_timerIsRunning=false;
        }
        else
        {
            n_timerIsRunning=true;
        }
        m_timer=timer;
        timershow(timer);
    }
//定时器
    int getTiming() const
    {
        return m_timing;
    }

    void setTiming(int &timing)
    {
        if(t_timerIsRunning)
        {
            t_timerIsRunning=false;
        }
        else
        {
            t_timerIsRunning=true;
        }
        m_timing=timing;
        timingshow(timing);
    }
protected:
    void mousePressEvent(QMouseEvent *event) override;
private:
    Ui::Clock *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;
    int a=0,b=0,c=0;
    int d=0,e=0;
    int m_time;
    int m_timer;
    int m_timing;
    bool m_timerIsRunning=false;
    bool n_timerIsRunning=false;
    bool t_timerIsRunning=false;
    QTimer *timeUpdateTimer= nullptr;
    QTimer *timercount=nullptr;
    QTimer *timingout=nullptr;
private slots:
    void timeshow(int &time);
    void timershow(int &timer);
    void timingshow(int &timing);
};


