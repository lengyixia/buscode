#include "groupbox.h"
#include "ui_groupbox.h"

int GroupBox::sm_widgetCount=-1;
GroupBox::GroupBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::GroupBox)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("GroupBox"));
    auto name=(tr("GroupBox")+QString::number(sm_widgetCount));
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::GroupBox,signalType::signalGroup);
}

GroupBox::~GroupBox()
{
    delete ui;
}

QColor GroupBox::getTextColor() const
{
    return PanelWidgetBase::getTextColor();
}

QColor GroupBox::getBackgroundColor() const
{
    return m_backgroundColor;
}

QFont GroupBox::getTextFont() const
{
    return ui->groupBox->font();
}

void GroupBox::addItem(PanelSignalForm *psf)
{
    QVBoxLayout* groupBoxLayout = dynamic_cast<QVBoxLayout*>(ui->groupBox->layout());
    if (!groupBoxLayout) {
        groupBoxLayout = new QVBoxLayout(ui->groupBox);
        ui->groupBox->setLayout(groupBoxLayout);
    }

    groupBoxLayout->addWidget(psf);
}

void GroupBox::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

void GroupBox::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->groupBox->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->groupBox->setPalette(palette);
}

void GroupBox::addItemToGroupBox()
{
    PanelSignalForm *sigForm = nullptr;
    for(auto item : m_signalGroup)
    {
        SignalInfo sigInfo;
        sigInfo.m_msgId = item.m_msgId;
        sigInfo.m_vname = item.m_vname;
        sigInfo.m_sigName = item.m_sigName;
        sigInfo.m_valueList = item.m_valueList;
        sigInfo.m_unit = item.m_unit;
        sigInfo.m_minPhyValue = item.m_minPhyValue;
        sigInfo.m_maxPhyValue = item.m_maxPhyValue;
        QString tmp = QString::number(item.defaultValue);
        if(item.m_valueList.size() == 1)
        {
            sigForm = new PanelSignalForm(SignalType::SignalContinuous,sigInfo,nullptr,tmp);
        }
        else
        {
            sigForm = new PanelSignalForm(SignalType::SignalDiscrete,sigInfo,nullptr,item.defaultText,item.defaultText);
        }
        addItem(sigForm);
    }
}

void GroupBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
}
