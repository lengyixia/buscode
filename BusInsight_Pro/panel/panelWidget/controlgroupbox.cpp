#include "controlgroupbox.h"
#include "ui_controlgroupbox.h"
#include "PanelView.h"


int ControlGroupBox::m_GroupBoxNumber = -1;

ControlGroupBox::ControlGroupBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ControlGroupBox)
{
    ui->setupUi(this);
    this->p_CenterWidget = ui->widget;

    m_GroupBoxNumber++;

    auto name=tr("GroupBox")+QString::number(m_GroupBoxNumber);
    this->setModuleName(name);
    this->setText(name);
    this->setModuleType(ItemType::ControlGroupBox,signalType::noSiganl,component::nothing);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->widget->setCursor(Qt::ArrowCursor);
}

ControlGroupBox::~ControlGroupBox()
{
    delete ui;
}

QColor ControlGroupBox::getTextColor() const
{
    return QColor();
}

QColor ControlGroupBox::getBackGroundColor() const
{
    return QColor();
}

QFont ControlGroupBox::getTextFont() const
{
    return QFont();
}

void ControlGroupBox::setCenterWidgetSize(const QSize& sz)
{
    ui->widget->resize(sz);
    ui->widget->updateGeometry();
}

void ControlGroupBox::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void ControlGroupBox::setTextColor(const QColor &color)
{
    QPalette palette = ui->label->palette();
    palette.setColor(QPalette::WindowText, color);
    ui->label->setPalette(palette);
    PanelWidgetBase::setTextColor(color);

}

void ControlGroupBox::setTextFont(const QFont& textFont)
{
    this->m_TitleFont = textFont;
    ui->label->setFont(this->m_TitleFont);
}

void ControlGroupBox::setBackGroundColor(const QColor &bkgColor)
{
    this->m_BkgColor = bkgColor;
    ui->widget->setStyleSheet("#"+ui->widget->objectName()+tr("{background-color:rgb(%1,%2,%3); border: 1px solid gray;border-radius: 5px;}")
                        .arg(this->m_BkgColor.red()).arg(this->m_BkgColor.green()).arg(this->m_BkgColor.blue()));
}

void ControlGroupBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Settings"));
    editor->editInt("LeftMargin", tr("Left Margin"), 0, 1, 0);
    editor->editInt("RightMargin", tr("Right Margin"), 0, 1, 0);
    editor->editInt("TopMargin", tr("Top Margin"), 0, 1, 0);
    editor->editInt("BottomMargin", tr("Bottom Margin"), 0, 1, 0);
    editor->editInt("HorizontalSpacing", tr("Horizontal Spacing"), 0, 1, 0);
    editor->editInt("VerticalSpacing", tr("Vertical Spacing"), 0, 1, 0);
    editor->editColor("BackgroundColor", "Background Color", this->m_BkgColor);

}


