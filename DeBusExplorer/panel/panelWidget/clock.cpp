#include "clock.h"
#include "ui_clock.h"
#include"globalconstants.h"
#include<QMouseEvent>
#include<QMenu>
#include<QDir>
#include<QSettings>
int Clock::sm_widgetCount=-1;
Clock::Clock(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::Clock)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=(tr("Clock")+QString::number(sm_widgetCount));
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::Clock,selectInvalid,component::Display);

    //初始化系统时间定时器
    setFormat("yyyy-MM-dd HH:mm:ss");
    timeCureent = new QTimer(this);
    connect(timeCureent, SIGNAL(timeout()), this, SLOT(setDateTime()));

    //初始化计时定时器
    timercount = new QTimer(this);
    connect(timercount, SIGNAL(timeout()), this, SLOT(setCurrentTime()));

    //初始化测量时间计时器
    m_timeDelayStart = new QElapsedTimer();

    //初始化timer
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Clock::startTimer);

    m_TimeFormat = 0;
    //默认显示为当前时间模式
    startCurrentTime(1000);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->label_timer->setCursor(Qt::ArrowCursor);
    ui->label->setFont(m_textFont);
//    ui->label_timer->setScaledContents(true);//保证比例
//    ui->label->setScaledContents(true);
}


void Clock::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void Clock::setTextColor(const QColor &color)
{
    /// @date: 2025.02.10 change by mahg
    /// @brief:见trackbar
    // PanelWidgetBase::setTextColor(color);
    // auto palette=ui->label->palette();
    // palette.setColor(QPalette::WindowText,color);
    // ui->label->setPalette(palette);
    //改为
    PanelWidgetBase::setTextColor(color);
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
}

void Clock::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void Clock::setTimingType(TimingType type)
{
    this->tmType = type;
}

Clock::~Clock()
{
    delete ui;
    cleanupTimers();
}

void Clock::cleanupTimers() {
    delete m_timeDelayStart;
    m_timeDelayStart = nullptr;
}

int Clock::getDelayStartTime() const
{
    return m_DelayTimeStart;
}

void Clock::startFunc()
{
    if(tmType == TimingType::StartAct)
    {
        ui->label->setText("Delay Start (ms)");

    }else if(tmType == TimingType::StopAct)
    {
        ui->label->setText("Delay End (ms)");
    }
    m_timeDelayStart->restart();
    timer->start(10);
}

int Clock::getTimingMode() const
{
    return m_TimingMode;
}

void Clock::loadCfg(const PAttriArray &attri)
{
    int clockModeValue = attri->getAttriValue("clockMode").toInt();
    clockType = static_cast<ClockType>(clockModeValue);
    int timingModeValue = attri->getAttriValue("timingMode").toInt();
    tmType = static_cast<TimingType>(timingModeValue);
    m_DelayTimeStart = attri->getAttriValue("timingTime").toInt();
    setmode((int)clockType);
    PanelWidgetBase::loadCfg(attri);
}

void Clock::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("clockMode",(int)clockType);
    attri->setAttribute("timingMode",(int)tmType);
    attri->setAttribute("timingTime",(int)m_DelayTimeStart);
}

void Clock::copyControl(PanelWidgetBase *control)
{
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }

    this->setTimingType(dynamic_cast<Clock*>(control)->getTimingType());
    this->setDelayStartTime(dynamic_cast<Clock*>(control)->getDelayStartTime());
    this->setTimeFormat(dynamic_cast<Clock*>(control)->getTimeFormat());
    this->setTimingMode(dynamic_cast<Clock*>(control)->getTimingMode());
    this->setmode(dynamic_cast<Clock*>(control)->getmode());
    this->setText(dynamic_cast<Clock*>(control)->getText());
    this->setTextColor(dynamic_cast<Clock*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<Clock*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<Clock*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void Clock::saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName, parentModuleName);
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    settings.beginGroup(customComponentName);
    settings.setValue("clockMode",(int)clockType);
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
}

void Clock::loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
{
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    auto componentList{settings.value("panelComponentList").toStringList()};
    if(!componentList.contains(customComponentName))
    {
        return;
    }
    settings.beginGroup(customComponentName);
    //基本参数
    int clockModeValue = settings.value("clockMode",0).toInt();
    clockType = static_cast<ClockType>(clockModeValue);
    setmode((int)clockType);
    settings.endGroup();
    PanelWidgetBase::loadCustomComponentPara(customComponentName, parentModuleName);
}

bool Clock::getisHide() const
{
    return dotHide;
}

void Clock::setisHide(bool hide)
{
    dotHide = hide;
}

int Clock::getTimeFormat2() const
{
    return m_AppearanceFormat;
}

void Clock::startTimer()
{
    if(tmType == TimingType::StartAct)
    {
        int elapsed = m_DelayTimeStart - m_timeDelayStart->elapsed(); // 以毫秒为单位
        if (elapsed < 0)
        {
            elapsed = 0; // 避免显示负时间
        }
//        ui->lcdNumber->display(elapsed); // 开始倒计时
            QString timeString = QString::number(elapsed);
           ui->label_timer->setText(timeString);
        if (m_timeDelayStart->hasExpired(m_DelayTimeStart))
        {
            emit StartSendData(true);
            ui->label->setText("Start");
            timer->stop(); // 停止定时器
        }
    }else if(tmType == TimingType::StopAct)
    {
        int elapsed = m_DelayTimeStart - m_timeDelayStart->elapsed(); // 以毫秒为单位
        if (elapsed < 0)
        {
            elapsed = 0; // 避免显示负时间
        }
//        ui->lcdNumber->display(elapsed); // 开始倒计时
         QString timeString = QString::number(elapsed);
        ui->label_timer->setText(timeString);
        if (m_timeDelayStart->hasExpired(m_DelayTimeStart))
        {
            emit StartSendData(false);
            ui->label->setText("End");
            timer->stop(); // 停止定时器
        }
    }
    else
    {
        return;
    }
}

void Clock::stopTimer()
{
    timer->stop();
}

int Clock::getTimeFormat() const
{
    return m_TimeFormat;
}

int Clock::getmode() const
{
    return m_TimerMode;
}

void Clock::setmode(const int &mode)
{
    m_TimerMode = mode;
    switch (m_TimerMode)
    {
    case (int)ClockType::SystemTime :
    {
        ui->label->setText("Current time Mode");
        clockType = ClockType::SystemTime;
        startCurrentTime(1000);
        break;
    }
    case (int)ClockType::TimerNumber :
    {
        ui->label->setText("Timer Mode");
        clockType = ClockType::TimerNumber;
        if(timeCureent->isActive())
            timeCureent->stop();
//        ui->lcdNumber->display(seconds);
         QString timeString = QString::number(seconds);
        ui->label_timer->setText(timeString);
        break;
    }
    case (int)ClockType::Timing :
    {
        ui->label->setText("Timing Mode");
        clockType = ClockType::Timing;
        timedelayStart();
        break;
    }
    default:
    {
        return;
    }

    }
}

void Clock::stratTimerCount(bool state)
{
    if(state)
        timerStart(1000);
    else
        timerStop();
}

void Clock::timerStart(int interval)
{
    if(timeCureent->isActive())
        timeCureent->stop();

    seconds = 0;
    timercount->start(interval);
}

void Clock::timerStop()
{
    seconds = 0;
    timercount->stop();
}

void Clock::timedelayStart()
{
    if(timercount->isActive())
        timercount->stop();
    if(timeCureent->isActive())
        timeCureent->stop();
     QString timeString = QString::number(m_DelayTimeStart);
    ui->label_timer->setText(timeString);
}

void Clock::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));

    if(clockType == ClockType::SystemTime)
    {
        QString timerFormatStr;
        switch (m_TimeFormat)
        {
        case 0:
            timerFormatStr = "Full format time";
            break;
        case 1:
            timerFormatStr = "Only Day";
            break;
        case 2:
            timerFormatStr = "Only Time";
            break;
        }
        editor->editEnum("Timer Mode",tr("Timer Mode"),tr("CurrentTime"),m_TimeModeMap);
        editor->editEnum("TimeFormat",tr("Time Format"),timerFormatStr,m_TimeFormatMap);

    }else if(clockType == ClockType::TimerNumber)
    {
        //可以设置计时器步长,单位等
        editor->editEnum("Timer Mode",tr("Timer Mode"),tr("Timer"),m_TimeModeMap);
    }else if(clockType == ClockType::Timing)
    {
        //显示延迟开始结束的具体参数设置
        editor->editEnum("Timer Mode",tr("Timer Mode"),tr("Timing(ms)"),m_TimeModeMap);
        QString timing;
        if (tmType == TimingType::StartAct)
        {
            timing = tr("Delay Start");
        } else if (tmType == TimingType::StopAct)
        {
            timing = tr("Delay End");
        } else {
            timing = tr("Delay Start");
        }
        editor->editEnum("TimingMode",tr("Timing Mode"),timing,TimingMode);
        editor->editInt("Time",tr("Time"),m_DelayTimeStart,singleStep);
    }
}

void Clock::resizeEvent(QResizeEvent *event)
{
    PanelWidgetBase::resizeEvent(event);

    int width = event->size().width();

    // 根据窗口的大小计算字体大小
    int newFontSize = std::min(std::max(width / 15, 5), 50);

    // 设置新的字体大小
    QFont font = ui->label_timer->font();
    font.setPointSize(newFontSize);
    ui->label_timer->setFont(font);
}

void Clock::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void Clock::startCurrentTime(int interval)
{
    if(timercount->isActive())
        timercount->stop();

    setDateTime();

    if(!timeCureent->isActive())
        timeCureent->start(interval);
}

void Clock::setDateTime()
{
    QDateTime now = QDateTime::currentDateTime();
    QString str = now.toString(format);

//    ui->lcdNumber->display(str);
    ui->label_timer->setText(str);
}

void Clock::setCurrentTime()
{
    seconds++;
//    ui->lcdNumber->display(seconds);
    QString timeString = QString::number(seconds);
    ui->label_timer->setText(timeString);
}

void Clock::setDotHide(bool dotHide)
{
    if (this->dotHide != dotHide) {
        this->dotHide = dotHide;
    }
}

void Clock::setFormat(const QString &newformat)
{
    if (format != newformat)
    {
        format = newformat;
    }
}

void Clock::setDelayStartTime(int DelayTimeStart)
{
    m_DelayTimeStart = DelayTimeStart;
//    ui->lcdNumber->display(m_DelayTimeStart);
    QString timeString = QString::number(m_DelayTimeStart);
    ui->label_timer->setText(timeString);
}

void Clock::setTimeFormat(int TimeFormat)
{
    m_TimeFormat = TimeFormat;
    if(m_TimeFormat == 0)
    {
        setFormat("yyyy-MM-dd HH:mm:ss");
    }
    else if(m_TimeFormat == 1)
    {
        setFormat("yyyy-MM-dd");
    }
    else
    {
        setFormat("HH:mm:ss");
    }
}

void Clock::setTimeFormat2(int TimeFormat2)
{
    m_AppearanceFormat = TimeFormat2;
    if(!m_AppearanceFormat)
        setDotHide(true);
    else
        setDotHide(false);
}

void Clock::setTimingMode(int TimingMode)
{
    m_TimingMode = TimingMode;
    if(m_TimingMode == 0)
    {
        tmType = TimingType::StartAct;
//        ui->lcdNumber->display(m_DelayTimeStart);
        QString timeString = QString::number(m_DelayTimeStart);
        ui->label_timer->setText(timeString);
//        ui->label->setText(tr("Delay Start (ms)"));
    }else
    {
        tmType = TimingType::StopAct;
//        ui->lcdNumber->display(m_DelayTimeStart);
        QString timeString = QString::number(m_DelayTimeStart);
        ui->label_timer->setText(timeString);
//        ui->label->setText(tr("Delay End (ms)"));
    }
}


