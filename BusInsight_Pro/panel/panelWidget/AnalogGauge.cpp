#include "AnalogGauge.h"
#include "ui_AnalogGauge.h"
#include"lasaLog.h"
int AnalogGauge::sm_widgetCount=-1;
AnalogGauge::AnalogGauge(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::AnalogGauge)
{
    ui->setupUi(this);
    ui->widget->setRange(0,300);
    ui->widget->setValue(150);

    ++sm_widgetCount;
    auto name=tr("AnalogGauge")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::AnalogGauge,signalType::signalAll,component::Display);
    ui->label->setText(name);
    ui->widget->setCursor(Qt::ArrowCursor);
    ui->label->setCursor(Qt::ArrowCursor);
    m_enterBorderWidth=1;
    m_leaveBorderWidth=0;
    //connect(&m_testTimer,&QTimer::timeout,[&](){sabug<<objectName()<<pos();});
    //m_testTimer.start(1000);
}

AnalogGauge::~AnalogGauge()
{
    sabug;
    delete ui;
}

QColor AnalogGauge::getIndicatorColor() const
{
    return ui->widget->getPointerColor();
}

void AnalogGauge::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void AnalogGauge::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    //ui->label->setStyleSheet("color:"+color2rgb(color)+";");
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
}

void AnalogGauge::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    setLowerRange(attri->getAttriValue("lowerRange").toInt());
    setUpperRange(attri->getAttriValue("upperRange").toInt());
    setScaleAngle(attri->getAttriValue("scaleAngle").toInt());
    QColor tmp;
    tmp.setRgb(attri->getAttriValue("indicatorColor").toInt());
    setIndicatorColor(tmp);
}

void AnalogGauge::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("lowerRange",ui->widget->getLowerRange());
    attri->setAttribute("upperRange",ui->widget->getUpperRange());
    attri->setAttribute("scaleAngle",getScaleAngle());
    attri->setAttribute("indicatorColor",ui->widget->getPointerColor().rgb());
}

void AnalogGauge::setLowerRange(const int lowerRange)
{
    ui->widget->setLowerRange(lowerRange);
}

void AnalogGauge::setUpperRange(const int upperRange)
{
    ui->widget->setUpperRange(upperRange);
}

void AnalogGauge::setScaleAngle(const int scaleAngle)
{
    auto sideAngle=(360-scaleAngle)/2;
    ui->widget->setStartAngle(sideAngle);
    ui->widget->setEndAngle(sideAngle);
    ui->widget->repaint();
}

void AnalogGauge::setIndicatorColor(const QColor &indicatorColor)
{
    ui->widget->setPointerColor(indicatorColor);
}

int AnalogGauge::getScaleAngle() const
{
    return 360-2*ui->widget->getStartAngle();
}

void AnalogGauge::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    if(!m_sig.m_sigName.isEmpty())
    {
        editor->editDouble(tr("Lower Range"),ui->widget->getLowerRange(),1,m_sig.m_minPhyValue,m_sig.m_maxPhyValue);
        editor->editDouble(tr("Upper Range"),ui->widget->getUpperRange(),1,m_sig.m_minPhyValue,m_sig.m_maxPhyValue);
    }
    else
    {
        editor->editInt(tr("Lower Range"),ui->widget->getLowerRange(),1,0,60);
        editor->editInt(tr("Upper Range"),ui->widget->getUpperRange(),1,200,300);
    }
    editor->editInt(tr("Scale Angle"),getScaleAngle(),10,0,270);
    editor->editColor(tr("Indicator Color"),getIndicatorColor());
}

void AnalogGauge::updateAppearanceBySignal(const signalInfo &signal)
{
    ui->widget->setRange(signal.m_minPhyValue,signal.m_maxPhyValue);
    ui->widget->setValue(signal.defaultValue);
    ui->widget->setUnit(signal.m_unit);
    ui->widget->repaint();
}

void AnalogGauge::setvalue(const SigValueInfo &value)
{
    ui->widget->setValue(value.phyValue);
    ui->widget->setUnit(value.unit);
}

void AnalogGauge::customInstallFilter(bool install)
{

}
