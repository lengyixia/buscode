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
    PanelWidgetBase::setText(tr("time")+QString::number(sm_widgetCount));
    ui->groupBox->setTitle(getText());
    //创建一个新的定时器来每秒更新时间
    timeUpdateTimer = new QTimer(this);
    //本地时间
    connect(timeUpdateTimer, &QTimer::timeout,[=]()
    {
            QString currenttime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            ui->lcdNumber->display(currenttime);
    });
    timercount = new QTimer(this);
    //计时器
    connect(timercount, &QTimer::timeout,[&]()
    {
        c++;
        if(c==60)
        {
            b++;
            c=0;
        }
        else if(b==60)
        {
            a++;
            b=0;
        }

        QString timeString = QString("%1:%2:%3")
                .arg(a, 2, 10, QChar('0')) // 小时
                .arg(b, 2, 10, QChar('0')) // 分钟
                .arg(c, 2, 10, QChar('0')); // 秒
        qDebug()<<"timeString:"<<timeString;
        ui->lcdNumber->display(timeString);
    });
     timingout=new QTimer(this);
     connect(timingout, &QTimer::timeout,[&]()
     {
         if(d>0)
         {
             d--;
         }
         else
             timingout->stop();
         QString timeString = QString("%1")
                 .arg(d, 2, 10, QChar('0')); // 毫秒
         qDebug()<<"timeString:"<<timeString;
         ui->lcdNumber->display(timeString);
     });
}

void Clock::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

Clock::~Clock()
{
    delete ui;
    if (timeUpdateTimer)
    {
        timeUpdateTimer->stop();
        delete timeUpdateTimer;
        timeUpdateTimer = nullptr;
    }
    if (timercount)
    {
        timercount->stop();
        delete timercount;
        timercount = nullptr;
    }
}

void Clock::addPropToEditor(PanelPropertyEditorDialog *editor)
{
   PanelWidgetBase::addPropToEditor(editor);
   editor->insertSplitLine(tr("Mode"));
   editor->editStr(tr("Mode group"),"display");
//   editor->editStr(tr("CurrentTime"),"display");
//   editor->editStr(tr("Timer"),"display");
//   editor->insertSplitLine(tr("Timing"));
//   editor->editInt(tr("delayedstart"),0);
}
//本地时间
void Clock::timeshow()
{
    sabug<<"收到的值："<<m_timerIsRunning;
    if (m_timerIsRunning)
    {
        timercount->stop();
        timingout->stop();//屏蔽其他计时干扰
        timeUpdateTimer->start(1000); // 每秒触发一次timeout信号
    }
    else
    {
        timeUpdateTimer->stop();
    }
    n_timerIsRunning=false;
}


//计时器
void Clock::timershow()
{
    sabug<<"收到的值:"<<n_timerIsRunning;
    if(n_timerIsRunning)
    {
        timeUpdateTimer->stop();
        timingout->stop();
        timercount->start(1000); // 每秒更新一次
    }
    else
    {
        timercount->stop();
    }
    m_timerIsRunning=false;
}
//定时器
void Clock::timingshow(int &timing)
{
    sabug<<"收到的值:"<<timing;
    d=timing;
    timingout->start(1);
    t_timerIsRunning=false;
}

void Clock::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {
            PanelPropertyEditorDialog editor(this);
            addPropToEditor(&editor);
            editor.move(QCursor::pos());
            editor.resize(300,600);
            editor.exec();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }

    PanelWidgetBase::mousePressEvent(event);
}

