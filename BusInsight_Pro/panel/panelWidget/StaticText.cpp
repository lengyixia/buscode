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
    setModuleType(ItemType::StaticText,signalType::noSiganl);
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

void StaticText::setBackgroundColor(QColor backgroundColor)
{
    m_backgroundColor = backgroundColor;
    updateLabel();
}

void StaticText::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void StaticText::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);

}

void StaticText::setTextFont(const QFont &textFont)
{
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

void StaticText::updateLabel()
{
    //sabug<<"StaticText::updateLabel()";
    auto palette=ui->label->palette();
    palette.setColor(QPalette::Window,m_backgroundColor);
    ui->label->setPalette(palette);
}

void StaticText::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->editFont(tr("Text Font"),getTextFont());
    editor->editColor(tr("Background Color"),m_backgroundColor);
    editor->editEnum(tr("Text Align"),tr("Left"),QMap<QString,int>{{tr("Left"),1},{tr("Right"),2},{tr("Horizontal Center"),4}});
    editor->editInt(tr("Rotation Angle"),m_rotationAngle);
}

