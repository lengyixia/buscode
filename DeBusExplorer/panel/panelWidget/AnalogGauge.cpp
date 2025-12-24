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
    setModuleType(ItemType::AnalogGauge,signalType::signalAll,component::Display);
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
    /// @date: 2024.07.24 change by mahg
    /// @brief:根据数据库中不同的范围设定每大格不同的计数单位
    int maxPhyValue=signal.m_maxPhyValue;
    int minPhyValue=signal.m_minPhyValue;
    if(maxPhyValue > 50000)
    {
        maxPhyValue = 50000;
    }
    if(maxPhyValue>=10000) //以千计数
    {
       int v= maxPhyValue/10; //一共10格
       int n=(v/1000+1)*1000;
       maxPhyValue=n*10;
    }
    else if(maxPhyValue>=1000)//1000-1000之间  以百计数
        {
        int v=maxPhyValue/10;
        int n=(v/100+1)*100;
        maxPhyValue=n*10;
    }
    else //小于1000，以10计数
        {
        int v=maxPhyValue/10;
        int n=(v/10+1)*10;
        maxPhyValue=n*10;
    }

    if(minPhyValue < 0)
    {
        minPhyValue = 0;
    }
    double value = signal.defaultValue;
    if(value > maxPhyValue)
    {
        value = maxPhyValue;
    }
    if(value < minPhyValue)
    {
        value = minPhyValue;
    }

    ui->widget->setRange(m_sig.m_minPhyValue,m_sig.m_maxPhyValue);
    ui->widget->setValue(value);
    ui->widget->setUnit(signal.m_unit);
    setLowerRange(m_sig.m_minPhyValue*0.2);
    setUpperRange(m_sig.m_maxPhyValue*0.8);
    if(!m_sig.m_fieldName.isEmpty())
    {
        emit someIpSigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
    }
    ui->widget->repaint();
}

void AnalogGauge::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
    int maxPhyValue=m_sysVar->m_max.toDouble();
    if(maxPhyValue>=10000) //以千计数
    {
       int v= maxPhyValue/10; //一共10格
       int n=(v/1000+1)*1000;
       maxPhyValue=n*10;
    }
    else if(maxPhyValue>=1000)//1000-1000之间  以百计数
        {
        int v=maxPhyValue/10;
        int n=(v/100+1)*100;
        maxPhyValue=n*10;
    }
    else //小于1000，以10计数
        {
        int v=maxPhyValue/10;
        int n=(v/10+1)*10;
        maxPhyValue=n*10;
    }

    ui->widget->setRange(m_sysVar->m_min.toDouble(),m_sysVar->m_max.toDouble());
    ui->widget->setValue(m_sysVar->value().toDouble());
    ui->widget->setUnit("");
    setLowerRange(m_sysVar->m_max.toDouble()*0.2);
    setUpperRange(m_sysVar->m_max.toDouble()*0.8);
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

void AnalogGauge::saveCustomComponentPara(const QString &customComponentName)
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName);
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    settings.beginGroup(customComponentName);
    settings.setValue("lowerRange",ui->widget->getLowerRange());
    settings.setValue("upperRange",ui->widget->getUpperRange());
    settings.setValue("scaleAngle",getScaleAngle());
    settings.setValue("indicatorColor",ui->widget->getPointerColor().rgb());
    settings.endGroup();
}

void AnalogGauge::loadCustomComponentPara(const QString &customComponentName)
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
    setLowerRange(settings.value("lowerRange").toInt());
    setUpperRange(settings.value("upperRange").toInt());
    setScaleAngle(settings.value("scaleAngle").toInt());
    QColor tmp;
    tmp.setRgb(settings.value("indicatorColor").toInt());
    setIndicatorColor(tmp);
    settings.endGroup();
    PanelWidgetBase::loadCustomComponentPara(customComponentName);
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
