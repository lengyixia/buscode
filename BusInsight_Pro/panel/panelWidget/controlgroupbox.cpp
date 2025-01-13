#include "controlgroupbox.h"
#include "ui_controlgroupbox.h"


int ControlGroupBox::m_GroupBoxNumber = -1;

ControlGroupBox::ControlGroupBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ControlGroupBox)
{
    ui->setupUi(this);
    this->p_CenterWidget = new QWidget(this);
    this->p_CenterWidgetLayout = new QGridLayout(p_CenterWidget);
    this->p_CenterWidgetLayout->setContentsMargins(0, 0, 0, 0);
    this->p_CenterWidgetLayout->setSpacing(2);
    this->p_CenterWidget->setLayout(this->p_CenterWidgetLayout);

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

QLayout* ControlGroupBox::getControlLayout()
{
    return this->p_CenterWidgetLayout;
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
    this->p_CenterWidget->setStyleSheet("#"+this->p_CenterWidget->objectName()+tr("{background-color:rgb(%1,%2,%3);}")
                                        .arg(this->m_BkgColor.red()).arg(this->m_BkgColor.green()).arg(this->m_BkgColor.blue()));
}

void ControlGroupBox::addItemToGroupBox(PanelWidgetBase *prePanelWidBase, PanelWidgetBase *panelWidBase)
{
    if(!this->m_ControlList.isEmpty())
    {
        if(prePanelWidBase == nullptr)
        {
            this->p_CenterWidgetLayout->addWidget(panelWidBase);
            m_ControlList.append(panelWidBase);
            return;
        }
        for(auto it=this->m_ControlList.begin(); it!=this->m_ControlList.end(); it++)
        {
            this->p_CenterWidgetLayout->removeWidget(*it);
            this->p_CenterWidgetLayout->addWidget(*it);
            if(*it==prePanelWidBase)
            {
                m_ControlList.insert(it, panelWidBase);
                this->p_CenterWidgetLayout->addWidget(panelWidBase);
            }
        }
        return;
    }
    m_ControlList.append(panelWidBase);
    this->p_CenterWidgetLayout->addWidget(panelWidBase);
}

void ControlGroupBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Settings"));
    editor->editInt("Column", tr("Column"), this->m_Column, 1, 1);
    editor->editInt("LeftMargin", tr("LeftMargin"), 0, 1, 0);
    editor->editInt("RightMargin", tr("RightMargin"), 0, 1, 0);
    editor->editInt("TopMargin", tr("TopMargin"), 0, 1, 0);
    editor->editInt("BottomMargin", tr("BottomMargin"), 0, 1, 0);
    editor->editInt("HorizontalSpacing", tr("HorizontalSpacing"), 0, 1, 0);
    editor->editInt("VerticalSpacing", tr("VerticalSpacing"), 0, 1, 0);

}
