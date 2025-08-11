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

void Thermometer::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void Thermometer::copyControl(PanelWidgetBase *control)
{
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setminValue(dynamic_cast<Thermometer*>(control)->getminValue());
    this->setmaxValue(dynamic_cast<Thermometer*>(control)->getmaxValue());
    this->setText(dynamic_cast<Thermometer*>(control)->getText());
    this->setTextColor(dynamic_cast<Thermometer*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<Thermometer*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<Thermometer*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

int Thermometer::getminValue() const
{
    return ui->widget->getMinValue();
}

int Thermometer::getmaxValue() const
{
    return ui->widget->getMaxValue();
}

void Thermometer::setSomeipvalue(const double val)
{
    ui->widget->setValue(val);
}

void Thermometer::initForm()
{
    ui->widget->setTickPosition(RulerTemp::TickPosition_Right);
    ui->widget->setBarPosition(RulerTemp::BarPosition_Left);
    ui->widget->setAnimation(true);
    ui->widget->setBarColor(QColor(255, 107, 107));
    ui->widget->setAnimation(true);

    ui->widget->setBarBgColor(Qt::blue);
}


void Thermometer::updateValue(double tmp)
{

    ui->widget->setValue(tmp);
}

void Thermometer::setminValue(const int minValue)
{
    ui->widget->setMinValue(minValue);
}

void Thermometer::setmaxValue(const int maxValue)
{
    ui->widget->setMaxValue(maxValue);
}

void Thermometer::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    if(!m_sig.m_sigName.isEmpty())
    {
        editor->editInt("MinValue",tr("Min Value"),ui->widget->getMinValue(),1);
        editor->editInt("MaxValue",tr("Max Value"),ui->widget->getMaxValue(),1);
    }

}
void Thermometer::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal)
//    if(!m_sig.m_sigName.isEmpty())
    //        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
//    if(!m_sig.m_fieldName.isEmpty())
//    {
//        int minPhyValue = -50;
//        int maxPhyValue = 300;
//        if(m_sig.m_minPhyValue > minPhyValue)
//        {
//            minPhyValue = m_sig.m_minPhyValue;
//        }
//        if(m_sig.m_maxPhyValue < maxPhyValue)
//        {
//            maxPhyValue = m_sig.m_maxPhyValue;
//        }
//        int singleStep = (m_sig.m_maxPhyValue - m_sig.m_minPhyValue) / 1000;
//        if(singleStep < 1) singleStep = 2;
//        ui->widget->setAnimationStep(singleStep);
//        ui->widget->setRange(minPhyValue, maxPhyValue);
//        emit sigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
//        ui->widget->setValue(m_sig.defaultValue);
//    }
}

void Thermometer::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
    ui->widget->setMinValue(m_sysVar->m_min.toDouble());
    ui->widget->setMaxValue(m_sysVar->m_max.toDouble());
    ui->widget->setValue(m_sysVar->initialValue().toDouble());
}

void Thermometer::refreshBySysVar()
{
    ui->widget->setValue(m_sysVar->value().toDouble());
}

void Thermometer::setvalue(const SigValueInfo &value)
{
    m_tmp=value.phyValue;
    updateValue(m_tmp);

}

void Thermometer::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}


