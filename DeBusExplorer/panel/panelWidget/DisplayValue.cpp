#include "DisplayValue.h"
#include "ui_DisplayValue.h"
#include "lasaLog.h"
#include"globalconstants.h"
#include<QDir>
#include<QSettings>

int DisplayValue::sm_widgetCount=-1;

DisplayValue::DisplayValue(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::DisplayValue)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("TextDisplay")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText("Text Display");
    setModuleType(ItemType::DisplayValue,selectAll,component::Display);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->label->setWordWrap(true);
    ui->label_text->setCursor(Qt::ArrowCursor);
    ui->label_unit->setCursor(Qt::ArrowCursor);
}

DisplayValue::~DisplayValue()
{
    delete ui;
}

QColor DisplayValue::getTextColor() const
{
    return PanelWidgetBase::getTextColor();
}

//QColor DisplayValue::getBackgroundColor() const
//{
//    return m_backgroundColor;
//}

QFont DisplayValue::getTextFont() const
{
    return ui->label->font();
}

QFont DisplayValue::getUnitFont() const
{
    return ui->label_unit->font();
}

QColor DisplayValue::getUnitColor() const
{
    return m_unitColor;
}

int DisplayValue::getTextAlign() const
{
    return ui->label->alignment();
}

void DisplayValue::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    ui->label->setFont(m_textFont);
    ui->label_text->setFont(m_textFont);
    auto unitFont=ui->label_unit->font();
    unitFont.setPointSize(attri->getAttriValue("unitFontPointSize").toInt());
    unitFont.setBold(attri->getAttriValue("unitFontBold").toBool());
    unitFont.setFamily(attri->getAttriValue("unitFontFamily").toString());
    ui->label_unit->setFont(unitFont);
    m_unitColor.setRgb(attri->getAttriValue("unitColor").toInt());
    setUnitColor(m_unitColor);
    ui->label->setAlignment((Qt::Alignment)attri->getAttriValue("textAlignment").toInt());
    m_rotationAngle=attri->getAttriValue("rotationAngle").toInt();
}

void DisplayValue::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("unitFontPointSize",ui->label_unit->font().pointSize());
    attri->setAttribute("unitFontBold",ui->label_unit->font().bold());
    attri->setAttribute("unitFontFamily",ui->label_unit->font().family());
    attri->setAttribute("unitColor",m_unitColor.rgb());
    attri->setAttribute("textAlignment",(int)ui->label->alignment());
    attri->setAttribute("rotationAngle",m_rotationAngle);
}

void DisplayValue::saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName, parentModuleName);
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    settings.beginGroup(parentModuleName);
    settings.beginGroup(customComponentName);
    settings.setValue("unitFontPointSize",ui->label_unit->font().pointSize());
    settings.setValue("unitFontBold",ui->label_unit->font().bold());
    settings.setValue("unitFontFamily",ui->label_unit->font().family());
    settings.setValue("unitColor",m_unitColor.rgb());
    settings.setValue("textAlignment",(int)ui->label->alignment());
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
}

void DisplayValue::loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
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
    ui->label->setFont(m_textFont);
    ui->label_text->setFont(m_textFont);
    auto unitFont=ui->label_unit->font();
    unitFont.setPointSize(settings.value("unitFontPointSize").toInt());
    unitFont.setBold(settings.value("unitFontBold").toBool());
    unitFont.setFamily(settings.value("unitFontFamily").toString());
    ui->label_unit->setFont(unitFont);
    m_unitColor.setRgb(settings.value("unitColor").toInt());
    setUnitColor(m_unitColor);
    ui->label->setAlignment((Qt::Alignment)settings.value("textAlignment").toInt());
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
    PanelWidgetBase::loadCustomComponentPara(customComponentName, parentModuleName);
}

void DisplayValue::refreshSomeIpData()
{
    double phyvalue{m_sig.m_cpp->getPhyValue().getValueNum()};
    if(m_sig.type==ItemOfSignalType::signalDiscrete&&m_signalValueListMap!=nullptr)
    {
        ui->label->setText(m_signalValueListMap->value((qRound(phyvalue))));
    }
    else
    {
        ui->label->setText(QString::number(phyvalue,'f',m_sig.decimalNumber));
    }
}

void DisplayValue::copyControl(PanelWidgetBase *control)
{
    this->setUnitFont(dynamic_cast<DisplayValue*>(control)->getUnitFont());
    this->setUnitColor(dynamic_cast<DisplayValue*>(control)->getUnitColor());
    this->setTextAlign(dynamic_cast<DisplayValue*>(control)->getTextAlign());
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setText(dynamic_cast<DisplayValue*>(control)->getText());
    this->setTextColor(dynamic_cast<DisplayValue*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<DisplayValue*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<DisplayValue*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

//void DisplayValue::setBackgroundColor(QColor backgroundColor)
//{
//    ui->label->setStyleSheet(tr("background-color:%1;").arg(color2rgb(backgroundColor,"rgba")));
//}

void DisplayValue::setText(const QString &text)
{
    PanelWidgetBase::setText(text);
    ui->label_text->setText(text);
}

void DisplayValue::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    ui->label_text->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
}

void DisplayValue::setTextFont(const QFont &textFont)
{
    PanelWidgetBase::setTextFont(textFont);
    ui->label_text->setFont(textFont);
    ui->label->setFont(textFont);
}

void DisplayValue::setTextAlign(const int &textAlign)
{
    ui->label->setAlignment((Qt::Alignment)textAlign);
}

void DisplayValue::setRotationAngle(const int &rotationAngle)
{
    m_rotationAngle = rotationAngle;
}

void DisplayValue::setUnitFont(const QFont &UnitFont)
{
    ui->label_unit->setFont(UnitFont);
}

void DisplayValue::setUnitColor(const QColor &unitColor)
{
    m_unitColor = unitColor;
    ui->label_unit->setStyleSheet(tr("color:%1;").arg(color2rgb(unitColor)));
}

void DisplayValue::updateLabel()
{
    auto palette=ui->label->palette();
    palette.setColor(QPalette::Window,m_backgroundColor);
    ui->label->setPalette(palette);
}

void DisplayValue::updateAppearanceBySignal(const signalInfo &signal)
{
    if(!signal.m_sigName.isEmpty())
    {
        setText(signal.m_sigName);
        ui->label_text->setText(signal.m_sigName);
        ui->label_unit->setText(signal.m_unit);
    }
    else if(!signal.m_fieldName.isEmpty())
    {
        setText(signal.m_fieldName);
        ui->label_text->setText(signal.m_fieldName);
        emit someIpSigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
    }
    if(m_sig.type==ItemOfSignalType::signalDiscrete)
    {
        m_signalValueListMap=splitSignalValueList(m_sig.m_valueList);
        if(m_signalValueListMap->contains(qRound(signal.defaultValue)))
        {
            ui->label->setText(m_signalValueListMap->value((qRound(signal.defaultValue))));
        }
        else
        {
            ui->label->setText(QString::number(signal.defaultValue,'f',m_sig.decimalNumber));
        }
    }
    else
    {
        if( m_signalValueListMap!=nullptr)
        {
            m_signalValueListMap.clear();
        }
        ui->label->setText(QString::number(signal.defaultValue,'f',m_sig.decimalNumber));
    }
}

void DisplayValue::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("ModuleSetting"));
    //editor->editFont("TextFont",tr("Text Font"),getTextFont());
    editor->editFont("UnitFont",tr("Unit Font"),ui->label_unit->font());
    editor->editColor("UnitColor",tr("Unit Color"),m_unitColor);
    editor->editEnum("TextAlign",tr("Text Align"),alignmap[ui->label->alignment()],QMap<QString,int>{{tr("Left"),(int)Qt::AlignLeft|Qt::AlignVCenter},{tr("Right"),(int)Qt::AlignRight|Qt::AlignVCenter},{tr("Horizontal Center"),(int)Qt::AlignCenter}});
    //editor->editInt(tr("Rotation Angle"),m_rotationAngle);
}

void DisplayValue::setvalue(const SigValueInfo &value)
{
    if(m_sig.type==ItemOfSignalType::signalDiscrete&&m_signalValueListMap!=nullptr)
    {
        if(m_signalValueListMap->contains(qRound(value.phyValue)))
        {
            ui->label->setText(m_signalValueListMap->value((qRound(value.phyValue))));
        }
        else
        {
            ui->label->setText(QString::number(value.phyValue,'f',m_sig.decimalNumber));
        }
    }
    else
    {
        ui->label->setText(QString::number(value.phyValue,'f',m_sig.decimalNumber));
    }
    //setLabelText(value.phyValue);
}

void DisplayValue::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void DisplayValue::updateAppearanceBySysVar()
{
    auto &&text{m_sysVar->value().toString()};
    ui->label_text->setText(text);
    setText(text);
}

void DisplayValue::refreshBySysVar()
{
    auto &&text{m_sysVar->value().toString()};
    ui->label_text->setText(text);
    setText(text);
}

