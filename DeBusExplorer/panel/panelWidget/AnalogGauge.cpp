#include "AnalogGauge.h"
#include "ui_AnalogGauge.h"
#include"lasaLog.h"
#include"globalconstants.h"
#include<QDir>
#include<QSettings>

int AnalogGauge::sm_widgetCount=-1;
AnalogGauge::AnalogGauge(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::AnalogGauge)
{
    ui->setupUi(this);
    ui->widget->setRange(0,300);
    ui->widget->setValue(150);
    setTextFont(m_textFont);
    ++sm_widgetCount;
    auto name=tr("AnalogGauge")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::AnalogGauge,SelectType::selectContinuous,component::Display);
    ui->widget->setTitle(name);

    ui->widget->setCursor(Qt::ArrowCursor);
    ui->widget->setAnimation(false);
}

AnalogGauge::~AnalogGauge()
{
    delete ui;
}

QColor AnalogGauge::getIndicatorColor() const
{
    return ui->widget->getPointerColor();
}

void AnalogGauge::setText(const QString &text)
{
    ui->widget->setTitle(text);
    PanelWidgetBase::setText(text);
}

void AnalogGauge::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    ui->widget->setTitleColor(color);
    ui->widget->setScaleColor(color);
    ui->widget->setTextColor(color);
}

void AnalogGauge::setTextFont(const QFont &font)
{
    ui->widget->setTitleFont(font);
    ui->widget->update();
    PanelWidgetBase::setTextFont(font);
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
    this->m_LowerRange = lowerRange;
}

void AnalogGauge::setUpperRange(const int upperRange)
{   
    ui->widget->setUpperRange(upperRange);
    this->m_UpperRange = upperRange;
}

void AnalogGauge::setScaleAngle(const int scaleAngle)
{
    auto sideAngle=(360-scaleAngle)/2;
    ui->widget->setStartAngle(sideAngle);
    ui->widget->setEndAngle(sideAngle);
    ui->widget->repaint();
    this->m_scaleAngle = scaleAngle;
}

void AnalogGauge::setIndicatorColor(const QColor &indicatorColor)
{
    ui->widget->setPointerColor(indicatorColor);
    this->m_iniColor = indicatorColor;
}

int AnalogGauge::getScaleAngle() const
{
    return 360-2*ui->widget->getStartAngle();
}

void AnalogGauge::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    if(!m_sig.m_sigName.isEmpty()||!m_sig.m_fieldName.isEmpty())
    {
        editor->editDouble("LowerRange",tr("Lower Range"),ui->widget->getLowerRange(),1,m_sig.m_minPhyValue,m_sig.m_maxPhyValue);
        editor->editDouble("UpperRange",tr("Upper Range"),ui->widget->getUpperRange(),1,m_sig.m_minPhyValue,m_sig.m_maxPhyValue);
    }
    else
    {
        editor->editInt("LowerRange",tr("Lower Range"),ui->widget->getLowerRange(),1,0,60);
        editor->editInt("UpperRange",tr("Upper Range"),ui->widget->getUpperRange(),1,200,300);
    }
    editor->editInt("ScaleAngle",tr("Scale Angle"),getScaleAngle(),10,0,270);
    editor->editColor("IndicatorColor",tr("Indicator Color"),getIndicatorColor());
}

void AnalogGauge::updateAppearanceBySignal(const signalInfo &signal)
{    
    double step{(signal.m_maxPhyValue-signal.m_minPhyValue)/10};//单个刻度大小
    int zeroCount{0};
    while(step>10)
    {
        step/=10;
        ++zeroCount;
    }
    step=std::ceil(step);//向上取整
    if(step>2&&step<5)
    {
        step=5;
    }
    else if(step>5)
    {
        step=10;
    }
    while(zeroCount>0)
    {
        step*=10;
        --zeroCount;
    }
    auto lowerRange{std::floor(signal.m_minPhyValue/step)*step};//最小值向下对刻度取整
    double upperRange{step*10+lowerRange};
    ui->widget->setRange(lowerRange,upperRange);
    ui->widget->setValue(signal.defaultValue);
    ui->widget->setUnit(signal.m_unit);
    setLowerRange(upperRange*0.2);
    setUpperRange(upperRange*0.8);
    if(!m_sig.m_fieldName.isEmpty())
    {
        emit someIpSigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
    }
    ui->widget->repaint();
}

void AnalogGauge::updateAppearanceBySysVar()
{
    double step{(m_sysVar->m_max.toDouble()-m_sysVar->m_min.toDouble())/10};//单个刻度大小
    int zeroCount{0};
    while(step>10)
    {
        step/=10;
        ++zeroCount;
    }
    step=std::ceil(step);//向上取整
    if(step>2&&step<5)
    {
        step=5;
    }
    else if(step>5)
    {
        step=10;
    }
    while(zeroCount>0)
    {
        step*=10;
        --zeroCount;
    }
    auto lowerRange{std::floor(m_sysVar->m_min.toDouble()/step)*step};//最小值向下对刻度取整
    double upperRange{step*10+lowerRange};

    ui->widget->setRange(lowerRange,upperRange);
    ui->widget->setValue(m_sysVar->value().toDouble());
    ui->widget->setUnit("");
    setLowerRange(upperRange*0.2);
    setUpperRange(upperRange*0.8);
    ui->widget->repaint();
}

void AnalogGauge::refreshBySysVar()
{
    setText(m_sysVar->m_name);
    ui->widget->setValue(m_sysVar->value().toDouble());
}

void AnalogGauge::setvalue(const SigValueInfo &value)
{
    ui->widget->setValue(value.phyValue);
    ui->widget->setUnit(value.unit);
}

void AnalogGauge::copyControl(PanelWidgetBase *control)
{
    this->m_sig = dynamic_cast<AnalogGauge*>(control)->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setLowerRange(dynamic_cast<AnalogGauge*>(control)->getLowerRange());
    this->setUpperRange(dynamic_cast<AnalogGauge*>(control)->getUpperRange());
    this->setScaleAngle(dynamic_cast<AnalogGauge*>(control)->getScaleAngle());
    this->setIndicatorColor(dynamic_cast<AnalogGauge*>(control)->getIndicatorColor());
    this->setText(dynamic_cast<AnalogGauge*>(control)->getText());
    this->setTextColor(dynamic_cast<AnalogGauge*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<AnalogGauge*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<AnalogGauge*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void AnalogGauge::saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName, parentModuleName);
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    settings.beginGroup(customComponentName);
    settings.setValue("lowerRange",ui->widget->getLowerRange());
    settings.setValue("upperRange",ui->widget->getUpperRange());
    settings.setValue("scaleAngle",getScaleAngle());
    settings.setValue("indicatorColor",ui->widget->getPointerColor().rgb());
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
}

void AnalogGauge::loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
{
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    auto componentList{settings.value("panelComponentList").toStringList()};
    if(!componentList.contains(customComponentName))
    {
        return;
    }
    settings.beginGroup(customComponentName);
    //基本参数
    setLowerRange(settings.value("lowerRange").toInt());
    setUpperRange(settings.value("upperRange").toInt());
    setScaleAngle(settings.value("scaleAngle").toInt());
    QColor tmp;
    tmp.setRgb(settings.value("indicatorColor").toInt());
    setIndicatorColor(tmp);
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
    PanelWidgetBase::loadCustomComponentPara(customComponentName, parentModuleName);
}

void AnalogGauge::refreshSomeIpData()
{
    ui->widget->setValue(m_sig.m_cpp->getPhyValue().getValueNum());
    ui->widget->setUnit(m_sig.m_unit);
}

void AnalogGauge::customInstallFilter(bool install)
{

}

void AnalogGauge::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}
