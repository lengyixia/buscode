#include "thermometer.h"
#include "ui_thermometer.h"
#include"rulertemp.h"
#include "qdatetime.h"
#include "qtimer.h"
#include"lasaLog.h"
int Thermometer::sm_widgetCount=-1;
Thermometer::Thermometer(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::Thermometer)
{
    ui->setupUi(this);

    ++sm_widgetCount;
    auto name=tr("Thermometer")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::Thermometer,signalType::signalAll,component::Display);
    ui->widget->setTitle(name);

    ui->widget->setCursor(Qt::ArrowCursor);
    ui->widget->setAnimation(true);


    this->initForm();
}

Thermometer::~Thermometer()
{
    delete ui;

}

void Thermometer::setText(const QString &text)
{
    ui->widget->setTitle(text);
    PanelWidgetBase::setText(text);
}

void Thermometer::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    ui->widget->setTitleColor(color);
}

void Thermometer::initForm()
{

    ui->widget->setAnimation(true);
    ui->widget->setBarColor(QColor(255, 107, 107));
    ui->widget->setAnimation(true);

    //初始化随机数种子
    QTime t = QTime::currentTime();
    qsrand(t.msec() + t.second() * 1000);

    QTimer *timer = new QTimer(this);
    timer->setInterval(2000);
    connect(timer, SIGNAL(timeout()), this, SLOT(updateValue()));
    timer->start();
    updateValue();
}

void Thermometer::updateValue()
{
    ui->widget->setValue(qrand() % 100);
}


