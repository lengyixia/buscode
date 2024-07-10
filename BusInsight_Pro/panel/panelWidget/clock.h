#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include"lasaLog.h"
#include<QTimer>
#include<QTime>
#include <QElapsedTimer>
namespace Ui {
class Clock;
}
enum class ClockType{
    SystemTime,
    TimerNumber,
    Timing

};
Q_ENUMS(ClockType);

enum class TimngType{
    NoAct,
    StartAct,
    StopAct
};
Q_ENUMS(TimngType);

class Clock : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int Modegroup READ getmode WRITE setmode MEMBER m_mode)
//    Q_PROPERTY(int CurrentTime READ getTime WRITE setTime MEMBER m_time)
//    Q_PROPERTY(int Timer READ getTimer WRITE setTimer MEMBER m_timer)
//    Q_PROPERTY(int delayedstart READ getTimingstart WRITE setTimingstart MEMBER m_timing)
//    Q_PROPERTY(int delayedend READ getTimingend WRITE setTimingend MEMBER m_timing)
public:
    explicit Clock(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~Clock();

   int getmode() const
   {
       return m_mode;
   }

   void setmode(const int &mode)
   {
       m_mode=mode;
       if(mode==1)
       {
           timeshow();
       }
       else if(mode==2)
       {
           timershow();
       }

   }
////本地时间
//    int getTime() const
//    {
//        return m_time;
//    }

//    void setTime(int &time)
//    {
//        if(m_timerIsRunning)
//        {
//            m_timerIsRunning=false;
//        }
//        else
//        {
//            m_timerIsRunning=true;
//        }
//        m_time=time;
//        timeshow(time);
//    }
////计时器
//    int getTimer() const
//    {
//        return m_timer;
//    }

//    void setTimer(int &timer)
//    {
//        if(n_timerIsRunning)
//        {
//            n_timerIsRunning=false;
//        }
//        else
//        {
//            n_timerIsRunning=true;
//        }
//        m_timer=timer;
//        timershow(timer);
//    }
////定时器(延迟开始)
//    int getTimingstart() const
//    {
//        return m_timing;
//    }

//    void setTimingstart(int &timing)
//    {
//        if(t_timerIsRunning)
//        {
//            t_timerIsRunning=false;
//        }
//        else
//        {
//            t_timerIsRunning=true;
//        }
//        m_timing=timing;
//        timingshow(timing);
//    }
//    //定时器（延迟结束）
//    int getTimingend() const
//    {
//        return m_timing;
//    }

//    void setTimingend(int &timing)
//    {
//        if(k_timerIsRunning)
//        {
//            k_timerIsRunning=false;
//        }
//        else
//        {
//            k_timerIsRunning=true;
//        }
//        m_timing=timing;
//        timingshow(timing);
//    }
   void start();

 signals:
   void timeOver();

protected:
    void mousePressEvent(QMouseEvent *event) override;
private:
    Ui::Clock *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;
    int a=0,b=0,c=0;
    int d=0,e=0;
    int m_mode;
    int m_time;
    int m_timer;
    int m_timing;
    bool m_timerIsRunning=false;
    bool n_timerIsRunning=false;
    bool t_timerIsRunning=false;
    bool k_timerIsRunning=false;
    QTimer *timeUpdateTimer= nullptr;
    QElapsedTimer* elapesedTime;
    QTimer *timercount=nullptr;
    QTimer *timingout=nullptr;
    ClockType clockType;
    TimngType tmType;
private slots:
    void timeshow();
    void timershow();
    void timingshow(int &timing);
};


