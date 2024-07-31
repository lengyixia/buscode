#include "StaticText.h"
#include "ui_StaticText.h"
#include "lasaLog.h"
int StaticText::sm_widgetCount=-1;

StaticText::StaticText(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::StaticText)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("StaticText")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::StaticText,signalType::signalAll,component::Display);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->label->setWordWrap(true);
    //    ui->label->adjustSize();
    //    ui->label->setContentsMargins(0,0,0,0);
    //    ui->label->setMinimumSize(0,0);
    //    this->setMinimumSize(0,0);

}

StaticText::~StaticText()
{
    delete ui;
}

QColor StaticText::getTextColor() const
{
    return PanelWidgetBase::getTextColor();
}

QColor StaticText::getBackgroundColor() const
{
    return m_backgroundColor;
}

QFont StaticText::getTextFont() const
{
    return ui->label->font();
}

int StaticText::getTextAlign() const
{
    return ui->label->alignment();
}

void StaticText::loadCfg(const PAttriArray &attri)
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

void StaticText::saveCfg(PAttriArray &attri)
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

void StaticText::setBackgroundColor(QColor backgroundColor)
{
    ui->label->setStyleSheet(tr("background-color:%1;").arg(color2rgb(backgroundColor,"rgba")));
}

void StaticText::setText(const QString &text)
{
    PanelWidgetBase::setText(text);
    ui->label_text->setText(text);
}

void StaticText::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    //    auto palette=ui->label->palette();
    //    palette.setColor(QPalette::Text,color);
    //    ui->label->setPalette(palette);
    //    ui->label->repaint();
    ui->label_text->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));

}

void StaticText::setTextFont(const QFont &textFont)
{
    ui->label_text->setFont(textFont);
    ui->label->setFont(textFont);
}

void StaticText::setTextAlign(const int &textAlign)
{
    ui->label->setAlignment((Qt::Alignment)textAlign);
}

void StaticText::setRotationAngle(const int &rotationAngle)
{
    m_rotationAngle = rotationAngle;
}

void StaticText::setUnitFont(const QFont &UnitFont)
{
    ui->label_unit->setFont(UnitFont);
}

void StaticText::setUnitColor(const QColor &unitColor)
{
    m_unitColor = unitColor;
    ui->label_unit->setStyleSheet(tr("color:%1;").arg(color2rgb(unitColor)));
}

void StaticText::updateLabel()
{
    //sabug<<"StaticText::updateLabel()";
    auto palette=ui->label->palette();
    palette.setColor(QPalette::Window,m_backgroundColor);
    ui->label->setPalette(palette);
}

void StaticText::updateAppearanceBySignal(const signalInfo &signal)
{
    setText(signal.m_sigName);
    ui->label_text->setText(signal.m_sigName);
    ui->label->setText(QString::number(signal.defaultValue,'f',m_decimalPointNum));
    ui->label_unit->setText(signal.m_unit);
}

void StaticText::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    editor->editFont(tr("Text Font"),getTextFont());
    editor->editFont(tr("Unit Font"),ui->label_unit->font());
    editor->editColor(tr("Unit Color"),m_unitColor);
    editor->editEnum(tr("Text Align"),tr("Left"),QMap<QString,int>{{tr("Left"),(int)Qt::AlignLeft|Qt::AlignVCenter},{tr("Right"),(int)Qt::AlignRight|Qt::AlignVCenter},{tr("Horizontal Center"),(int)Qt::AlignCenter}});
    //editor->editInt(tr("Rotation Angle"),m_rotationAngle);
}

void StaticText::setvalue(const SigValueInfo &value)
{
     ui->label->setText(QString::number(value.phyValue,'f',m_decimalPointNum));
    //setLabelText(value.phyValue);
}

