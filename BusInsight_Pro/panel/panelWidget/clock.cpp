#include "clock.h"
#include "ui_clock.h"
#include<QMouseEvent>
#include<QMenu>
int Clock::sm_widgetCount=-1;
Clock::Clock(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::Clock)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("LCDDateTime"));
    auto name=(tr("LCDDateTime")+QString::number(sm_widgetCount));
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::Clock,signalType::noSiganl,component::Display);

    //初始化系统时间定时器
    setFormat("yyyy-MM-dd HH:mm:ss");
    timeCureent = new QTimer(this);
    connect(timeCureent, SIGNAL(timeout()), this, SLOT(setDateTime()));

    //初始化计时定时器
    timercount = new QTimer(this);
    connect(timercount, SIGNAL(timeout()), this, SLOT(setCurrentTime()));

    //初始化测量时间计时器
    m_timeDelayStart = new QElapsedTimer();
    //m_timeDelayEnd = new QElapsedTimer();

    //初始化timer
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Clock::startTimer);

    //默认显示为当前时间模式
    startCurrentTime(1000);
}
 /*
//    本地时间
//    connect(timeUpdateTimer, &QTimer::timeout,[=]()
//    {
//            QString currenttime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
//            ui->lcdNumber->display(currenttime);
//    });
//    timercount = new QTimer(this);
//    //计时器
//    connect(timercount, &QTimer::timeout,[&]()
//    {
//        c++;
//        if(c==60)
//        {
//            b++;
//            c=0;
//        }
//        else if(b==60)
//        {
//            a++;
//            b=0;
//        }

//        QString timeString = QString("%1:%2:%3")
//                .arg(a, 2, 10, QChar('0')) // 小时
//                .arg(b, 2, 10, QChar('0')) // 分钟
//                .arg(c, 2, 10, QChar('0')); // 秒
//        qDebug()<<"timeString:"<<timeString;
//        ui->lcdNumber->display(timeString);
//    });
//     timingout=new QTimer(this);
//     connect(timingout, &QTimer::timeout,[&]()
//     {
//         if(d>0)
//         {
//             d--;
//         }
//         else
//             timingout->stop();
//         QString timeString = QString("%1")
//                 .arg(d, 2, 10, QChar('0')); // 毫秒
//         qDebug()<<"timeString:"<<timeString;
//         ui->lcdNumber->display(timeString);
//     });

    */


void Clock::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

Clock::~Clock()
{
    delete ui;
    cleanupTimers();
}

void Clock::cleanupTimers() {
    delete m_timeDelayStart;
    //delete m_timeDelayEnd;
    m_timeDelayStart = nullptr;
   // m_timeDelayEnd = nullptr;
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
        ui->lcdNumber->display(elapsed); // 开始倒计时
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
        ui->lcdNumber->display(elapsed); // 开始倒计时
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
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << mode;
    m_TimerMode = mode;
    switch (m_TimerMode)
    {
    case (int)ClockType::SystemTime :
    {
        ui->label->setText(tr("Current time Mode"));
        clockType = ClockType::SystemTime;
        startCurrentTime(1000);
        break;
    }
    case (int)ClockType::TimerNumber :
    {
        ui->label->setText(tr("Timer Mode"));
        clockType = ClockType::TimerNumber;
        timerStart(1000);
        break;
    }
    case (int)ClockType::Timing :
    {
        ui->label->setText(tr("Timing Mode"));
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

void Clock::timerStart(int interval)
{
    if(timeCureent->isActive())
        timeCureent->stop();

    seconds = 0;
    timercount->start(interval);
}

void Clock::timedelayStart()
{
    if(timercount->isActive())
        timercount->stop();
    if(timeCureent->isActive())
        timeCureent->stop();
    ui->lcdNumber->display(m_DelayTimeStart);
}

void Clock::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Settings"));

    if(clockType == ClockType::SystemTime)
    {
        editor->editEnum(tr("Timer Mode"),tr("CurrentTime"),m_TimeModeMap);
        editor->editEnum(tr("Time Format"),tr("Full format time"),m_TimeFormatMap);
        editor->editEnum(tr("Appearance Format"),tr("Show Dot"),m_TimeFormat2Map);

    }else if(clockType == ClockType::TimerNumber)
    {
        //可以设置计时器步长,单位等
        editor->editEnum(tr("Timer Mode"),tr("Timer"),m_TimeModeMap);

    }else if(clockType == ClockType::Timing)
    {
        //显示延迟开始结束的具体参数设置
        editor->editEnum(tr("Timer Mode"),tr("Timing(ms)"),m_TimeModeMap);
        editor->editEnum(tr("Timing Mode"),tr("Delay Start"),TimingMode);
        editor->editInt(tr("Time"),m_DelayTimeStart,singleStep);
    }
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

    if (dotHide) {
        if (!isHide) {
            str = str.replace(":", " ");
        }

        isHide = !isHide;
    }

    ui->lcdNumber->display(str);
}

void Clock::setCurrentTime()
{
    seconds++;
    ui->lcdNumber->display(seconds);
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

        if (format == "yyyy-MM-dd HH:mm:ss") {
            digitCount = 19;
        } else if (format == "yyyy-MM-dd") {
            digitCount = 10;
        } else if (format == "HH:mm:ss") {
            digitCount = 8;
        }

        ui->lcdNumber->setDigitCount(digitCount);
    }
}

void Clock::setDelayStartTime(int DelayTimeStart)
{
    m_DelayTimeStart = DelayTimeStart;
    ui->lcdNumber->display(m_DelayTimeStart);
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
    if(m_AppearanceFormat)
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
        ui->lcdNumber->display(m_DelayTimeStart);
        ui->label->setText(tr("Delay Start (ms)"));
    }else
    {
        tmType = TimingType::StopAct;
        ui->lcdNumber->display(m_DelayTimeStart);
        ui->label->setText(tr("Delay End (ms)"));
    }
}


