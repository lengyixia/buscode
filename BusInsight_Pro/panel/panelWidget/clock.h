#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include"lasaLog.h"
#include "GlobalDefine.h"
#include<QTimer>
#include<QTime>
#include <QElapsedTimer>
namespace Ui {
class Clock;
}

Q_ENUMS(ClockType);
Q_ENUMS(TimngType);

class Clock : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int TimerMode READ getmode WRITE setmode MEMBER m_mode)
    Q_PROPERTY(int DelayTimeStart READ getDelayStartTime WRITE setDelayStartTime)
    Q_PROPERTY(int DelayTimeEnd READ getDelayEndTime WRITE setDelayEndTime)
    Q_PROPERTY(int TimeFormat READ getTimeFormat WRITE setTimeFormat)
    Q_PROPERTY(int AppearanceFormat READ getTimeFormat2 WRITE setTimeFormat2)

public:
    explicit Clock(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~Clock();

    ClockType getType(){return clockType;}
    TimingType getTimingType() {return tmType;}

   int getmode() const;
   void setmode(const int &mode);

   void timerStart(int interval);  //计时器功能
   void timedelayStart();  //延迟开始结束功能
   void cleanupTimers();
  /*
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
//   void start();
*/

   int getDelayStartTime() const;
   int getDelayEndTime() const;
   int getTimeFormat() const;
   int getTimeFormat2() const;

   void startTimer();
   void startFunc(bool mode);

private:
    Ui::Clock *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;

    QTimer *timeCureent= nullptr;
    QElapsedTimer* elapesedTime; 
    QTimer *timercount=nullptr;

    ClockType clockType = ClockType::SystemTime;
    TimingType tmType = TimingType::NoAct;

    QTimer* timer = nullptr;
    QElapsedTimer *m_timeDelayStart = nullptr;
    QElapsedTimer *m_timeDelayEnd = nullptr;
    int m_DelayTimeStart = 5000;
    int m_DelayTimeEnd = 5000;

    double singleStep = 100;

    bool dotHide;
    QString format;
    bool isHide;
    int digitCount;
    int seconds = 0;
    int m_TimerMode;
    int m_TimeFormat;
    int m_AppearanceFormat;
    QMap<QString,int> m_TimeModeMap={{tr("CurrentTime"),0},{tr("Timer"),1},{tr("Timing(ms)"),2}};
    QMap<QString,int> m_TimeFormatMap={{tr("Full format time"),0},{tr("Only Day"),1},{tr("Only Time"),2}};
    QMap<QString,int> m_TimeFormat2Map={{tr("Hide Dot"),0},{tr("Show Dot"),1}};

public Q_SLOTS:
    void startCurrentTime(int interval = 1000);
    void setDateTime();
    void setCurrentTime();
    void setDotHide(bool dotHide);
    void setFormat(const QString &format);
    void setDelayStartTime(int DelayTimeStart);
    void setDelayEndTime(int DelayTimeEnd);
    void setTimeFormat(int TimeFormat);
    void setTimeFormat2(int TimeFormat2);
};


