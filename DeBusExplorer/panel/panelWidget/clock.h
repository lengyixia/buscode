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
    Q_PROPERTY(int TimingMode READ getTimingMode WRITE setTimingMode)
    Q_PROPERTY(int Time READ getDelayStartTime WRITE setDelayStartTime)
    Q_PROPERTY(int TimeFormat READ getTimeFormat WRITE setTimeFormat)
    Q_PROPERTY(int AppearanceFormat READ getTimeFormat2 WRITE setTimeFormat2)

public:
    explicit Clock(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    void setTimingType(TimingType type);
    ~Clock();

    /// @date: 2024.08.23 change by jyq
    /// @brief:clock组件三种模式，分别为只显示系统时间模式，计时器模式，延迟开始或延迟结束模式
    ClockType getType(){return clockType;}

    /// @date: 2024.08.23 change by jyq
    /// @brief:clock控制发送或结束类型
    TimingType getTimingType() {return tmType;}

   int getmode() const;
   void setmode(const int &mode);

   void stratTimerCount(bool state);
   void timerStart(int interval);  //计时器功能

   void timerStop();
   void timedelayStart();  //延迟开始结束功能

   void cleanupTimers();

   int getDelayStartTime() const;
   int getTimeFormat() const;
   int getTimeFormat2() const;

   void startTimer();
   void stopTimer();
   void startFunc();

   int getTimingMode() const;

   virtual void loadCfg(const PAttriArray &attri) override;
   virtual void saveCfg(PAttriArray& attri) override;
   virtual void copyControl(PanelWidgetBase* control) override;
   void saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;
   void loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;
   bool getisHide() const;
   void setisHide(bool hide);

private:
    Ui::Clock *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;

    void resizeEvent(QResizeEvent *event) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    QTimer *timeCureent= nullptr;
    QElapsedTimer* elapesedTime; 
    QTimer *timercount=nullptr;

    ClockType clockType = ClockType::SystemTime;
    TimingType tmType = TimingType::StartAct;

    QTimer* timer = nullptr;
    QElapsedTimer *m_timeDelayStart = nullptr;
    int m_DelayTimeStart = 5000;
    double singleStep = 100;

    bool dotHide;
    QString format;
    bool isHide;
    int digitCount;
    int seconds = 0;
    int m_TimerMode;
    int m_TimeFormat;
    int m_AppearanceFormat;
    int m_TimingMode;
    QMap<QString,int> m_TimeModeMap={{tr("CurrentTime"),0},{tr("Timer"),1},{tr("Timing(ms)"),2}};
    QMap<QString,int> m_TimeFormatMap={{tr("Full format time"),0},{tr("Only Day"),1},{tr("Only Time"),2}};
    QMap<QString,int> m_TimeFormat2Map={{tr("Hide Dot"),0},{tr("Show Dot"),1}};
    QMap<QString,int> TimingMode={{tr("Delay Start"),0},{tr("Delay End"),1}};


public Q_SLOTS:
    void startCurrentTime(int interval = 1000);
    void setDateTime();
    void setCurrentTime();
    void setDotHide(bool dotHide);
    void setFormat(const QString &format);
    void setDelayStartTime(int DelayTimeStart);
    void setTimeFormat(int TimeFormat);
    void setTimeFormat2(int TimeFormat2);
    void setTimingMode(int TimingMode);
};


