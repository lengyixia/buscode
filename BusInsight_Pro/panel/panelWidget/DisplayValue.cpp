#include "DisplayValue.h"
#include "ui_DisplayValue.h"
#include "lasaLog.h"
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
    setModuleType(ItemType::DisplayValue,signalType::signalAll,component::Display);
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
    m_backgroundColor.setRgb(attri->getAttriValue("backgroundColor").toInt());
    setBackgroundColor(m_backgroundColor);
    auto font=ui->label->font();
    font.setPointSize(attri->getAttriValue("textFontPointSize").toInt());
    font.setBold(attri->getAttriValue("textFontBold").toBool());
    font.setFamily(attri->getAttriValue("textFontFamily").toString());
    ui->label->setFont(font);
    ui->label_text->setFont(font);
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
    attri->setAttribute("backgroundColor",m_backgroundColor.rgb());
    attri->setAttribute("textFontPointSize",ui->label->font().pointSize());
    attri->setAttribute("textFontBold",ui->label->font().bold());
    attri->setAttribute("textFontFamily",ui->label->font().family());
    attri->setAttribute("unitFontPointSize",ui->label_unit->font().pointSize());
    attri->setAttribute("unitFontBold",ui->label_unit->font().bold());
    attri->setAttribute("unitFontFamily",ui->label_unit->font().family());
    attri->setAttribute("unitColor",m_unitColor.rgb());
    attri->setAttribute("textAlignment",(int)ui->label->alignment());
    attri->setAttribute("rotationAngle",m_rotationAngle);
}

//void DisplayValue::setBackgroundColor(QColor backgroundColor)
//{
//    ui->label->setStyleSheet(tr("background-color:%1;").arg(color2rgb(backgroundColor,"rgba")));
//}

void DisplayValue::copyControl(PanelWidgetBase *control)
{
    this->setUnitFont(dynamic_cast<DisplayValue*>(control)->getUnitFont());
    this->setUnitColor(dynamic_cast<DisplayValue*>(control)->getUnitColor());
    this->setTextAlign(dynamic_cast<DisplayValue*>(control)->getTextAlign());
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty())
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
    //    auto palette=ui->label->palette();
    //    palette.setColor(QPalette::Text,color);
    //    ui->label->setPalette(palette);
    //    ui->label->repaint();
    ui->label_text->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));

}

void DisplayValue::setTextFont(const QFont &textFont)
{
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
    //sabug<<"DisplayValue::updateLabel()";
    auto palette=ui->label->palette();
    palette.setColor(QPalette::Window,m_backgroundColor);
    ui->label->setPalette(palette);
}

void DisplayValue::updateAppearanceBySignal(const signalInfo &signal)
{
    setText(signal.m_sigName);
    ui->label_text->setText(signal.m_sigName);
    ui->label_unit->setText(signal.m_unit);
    if(m_sig.type==signalType::signalDiscrete)
    {
        m_signalValueListMap=splitSignalValueList(m_sig.m_valueList);
        ui->label->setText(m_signalValueListMap->value((qRound(signal.defaultValue))));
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
    if(m_sig.type==signalType::signalDiscrete&&m_signalValueListMap!=nullptr)
    {
        ui->label->setText(m_signalValueListMap->value((qRound(value.phyValue))));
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

