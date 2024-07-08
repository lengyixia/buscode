#include "groupbox.h"
#include "ui_groupbox.h"

int GroupBox::sm_widgetCount=-1;
GroupBox::GroupBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::GroupBox)
{
    ui->setupUi(this);

    scrollAreaWidget = new QWidget();
    scrollAreaLayout = new QVBoxLayout(scrollAreaWidget);
    scrollAreaWidget->setLayout(scrollAreaLayout);

    ui->scrollArea->setWidget(scrollAreaWidget);
    ui->scrollArea->setWidgetResizable(true);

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

void GroupBox::updateAppearanceBySignal(const signalInfo &)
{
    addItemToGroupBox();
}

void GroupBox::addItem(PanelSignalForm *psf)
{
    scrollAreaLayout->addWidget(psf);
    connect(psf, &PanelSignalForm::sigValueChanged, this, &GroupBox::sigValueChanged);
}

void GroupBox::removeAllItems()
{
    QLayoutItem* item;
    while ((item = scrollAreaLayout->takeAt(0)) != nullptr)
    {
        delete item->widget();
        delete item;
    }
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
    if(!m_groupBox.isEmpty())
    {
        QString vname;
        quint32 id;
        const auto& itemList = m_groupBox.constBegin().value();
        PanelSignalForm *sigForm = nullptr;
        for(auto item : itemList)
        {
            SignalInfo sigInfo;
            vname = item.m_vname;
            id = item.m_msgId;
            sigInfo.m_msgId = item.m_msgId;
            sigInfo.m_vname = item.m_vname;
            sigInfo.m_sigName = item.m_sigName;
            sigInfo.m_valueList = item.m_valueList;
            sigInfo.m_unit = item.m_unit;
            sigInfo.m_minPhyValue = item.m_minPhyValue;
            sigInfo.m_maxPhyValue = item.m_maxPhyValue;
            QString tmp = item.defaultText;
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
        //一个信号组为同一帧信号
        emit sigSendBand(vname,id);
    }
}

void GroupBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);

    if(!m_groupBox.isEmpty())
    {
        const auto& itemList = m_groupBox.constBegin().value();
        for (const auto& item : itemList) {
            editor->showStrList(item.m_sigName,item.m_valueList.at(0),item.m_valueList);
        }
    }

    removeAllItems();
    addItemToGroupBox();
}
