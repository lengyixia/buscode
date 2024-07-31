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
    //    ui->widget->setTitle(name);

    ui->widget->setCursor(Qt::ArrowCursor);
    ui->widget->setAnimation(true);

    ui->widget->setCursor(Qt::ArrowCursor);
    ui->label->setCursor(Qt::ArrowCursor);
    this->initForm();
}

Thermometer::~Thermometer()
{
    delete ui;

}

void Thermometer::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void Thermometer::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    ui->widget->setTitleColor(color);
}

void Thermometer::initForm()
{

    ui->widget->setTickPosition(RulerTemp::TickPosition_Right);
    ui->widget->setBarPosition(RulerTemp::BarPosition_Left);
    ui->widget->setAnimation(true);
    ui->widget->setBarColor(QColor(255, 107, 107));
    ui->widget->setAnimation(true);

}


void Thermometer::updateValue(double tmp)
{

    ui->widget->setValue(tmp);
}

void Thermometer::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal)
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void Thermometer::setvalue(const SigValueInfo &value)
{
    m_tmp=value.phyValue;
    updateValue(m_tmp);

}


