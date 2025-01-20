#include "controlgroupbox.h"
#include "ui_controlgroupbox.h"
#include "PanelView.h"


int ControlGroupBox::m_GroupBoxNumber = -1;

ControlGroupBox::ControlGroupBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ControlGroupBox)
{
    ui->setupUi(this);
    this->p_CenterWidget = new QWidget(this);
    this->p_CenterWidgetLayout = new QGridLayout(p_CenterWidget);
    this->p_CenterWidgetLayout->setContentsMargins(0, 0, 0, 0);
    this->p_CenterWidgetLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
    this->p_CenterWidgetLayout->setSpacing(2);
    this->p_CenterWidget->setLayout(this->p_CenterWidgetLayout);
    this->p_ScrollArea = ui->scrollArea->widget();
    ui->scrollArea->setWidget(this->p_CenterWidget);
    ui->scrollArea->setWidgetResizable(true);

    m_GroupBoxNumber++;

    auto name=tr("GroupBox")+QString::number(m_GroupBoxNumber);
    this->setModuleName(name);
    this->setText(name);
    this->setModuleType(ItemType::ControlGroupBox,signalType::noSiganl,component::nothing);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->scrollArea->setCursor(Qt::ArrowCursor);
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

int ControlGroupBox::getLeftMargin() const
{
    return 0;
}

int ControlGroupBox::getRightMargin() const
{
    return 0;
}

int ControlGroupBox::getTopMargin() const
{
    return 0;
}

int ControlGroupBox::getBottomMargin() const
{
    return 0;
}

int ControlGroupBox::getHorizontalSpacing() const
{
    return 0;
}

int ControlGroupBox::getVerticalSpacing() const
{
    return 0;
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
    this->setStyleSheet("#"+this->objectName()+tr("{background-color:rgb(%1,%2,%3);}")
                        .arg(this->m_BkgColor.red()).arg(this->m_BkgColor.green()).arg(this->m_BkgColor.blue()));
}

void ControlGroupBox::setLeftMargin(int leftMargin)
{
    int l, t, r, b;
    this->p_CenterWidgetLayout->getContentsMargins(&l, &t, &r, &b);
    this->p_CenterWidgetLayout->setContentsMargins(leftMargin, t, r, b);
    this->p_CenterWidgetLayout->update();
}

void ControlGroupBox::setRightMargin(int rightMargin)
{
    int l, t, r, b;
    this->p_CenterWidgetLayout->getContentsMargins(&l, &t, &r, &b);
    this->p_CenterWidgetLayout->setContentsMargins(l, t, rightMargin, b);
    this->p_CenterWidgetLayout->update();
}

void ControlGroupBox::setTopMargin(int topMargin)
{
    int l, t, r, b;
    this->p_CenterWidgetLayout->getContentsMargins(&l, &t, &r, &b);
    this->p_CenterWidgetLayout->setContentsMargins(l, topMargin, r, b);
    this->p_CenterWidgetLayout->update();
}

void ControlGroupBox::setBottomMargin(int bottomMargin)
{
    int l, t, r, b;
    this->p_CenterWidgetLayout->getContentsMargins(&l, &t, &r, &b);
    this->p_CenterWidgetLayout->setContentsMargins(l, t, r, bottomMargin);
    this->p_CenterWidgetLayout->update();
}

void ControlGroupBox::setHorizontalSpacing(int horizonSpacing)
{
    this->p_CenterWidgetLayout->setHorizontalSpacing(horizonSpacing);
    this->p_CenterWidgetLayout->update();
}

void ControlGroupBox::setVerticalSpacing(int verticalSpacing)
{
    this->p_CenterWidgetLayout->setVerticalSpacing(verticalSpacing);
    this->p_CenterWidgetLayout->update();
}

void ControlGroupBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Settings"));
    editor->editInt("MaxColumn", tr("Max Column"), this->m_MaxColumn, 1, 1);
    editor->editInt("LeftMargin", tr("Left Margin"), 0, 1, 0);
    editor->editInt("RightMargin", tr("Right Margin"), 0, 1, 0);
    editor->editInt("TopMargin", tr("Top Margin"), 0, 1, 0);
    editor->editInt("BottomMargin", tr("Bottom Margin"), 0, 1, 0);
    editor->editInt("HorizontalSpacing", tr("Horizontal Spacing"), 0, 1, 0);
    editor->editInt("VerticalSpacing", tr("Vertical Spacing"), 0, 1, 0);
    editor->editColor("BackgroundColor", "Background Color", this->m_BkgColor);

}

void ControlGroupBox::setMaxColumn(int column)
{
    this->m_MaxColumn = column;
    int ret = refreshFrontFreeSpace();
    if(ret == -1)
    {
        this->setProperty("Column", m_MaxControlColumn);
        this->m_MaxColumn = m_MaxControlColumn;
    }
    qDebug() << "setMaxColumn" << column;
}

int ControlGroupBox::getMaxColumn() const
{
    return m_MaxColumn;
}

