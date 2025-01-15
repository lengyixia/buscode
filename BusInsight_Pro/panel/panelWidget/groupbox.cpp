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
    scrollAreaLayout->setContentsMargins(0, 0, 0, 0);
    scrollAreaLayout->setSpacing(2);
    scrollAreaWidget->setLayout(scrollAreaLayout);

    ui->scrollArea->setWidget(scrollAreaWidget);
    ui->scrollArea->setWidgetResizable(true);

    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("SignalGroup"));
    auto name=(tr("SignalGroup")+QString::number(sm_widgetCount));
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::GroupBox,signalType::signalGroup,component::SendData);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->scrollArea->setCursor(Qt::ArrowCursor);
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
    return ui->label->font();
}

void GroupBox::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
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
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void GroupBox::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
}

void GroupBox::addItemToGroupBox()
{
    if(!m_groupBox.isEmpty())
    {
        QString vname;
        quint32 id;
        QString framename;
        const auto& itemList = m_groupBox.constBegin().value();
        PanelSignalForm *sigForm = nullptr;
        for(auto item : itemList)
        {
            vname = item.m_vname;
            framename = item.flexFrameName;
            id = item.m_msgId;
            QString tmp = item.defaultText;
            if(item.m_valueList.size() == 1)
            {
                sigForm = new PanelSignalForm(SignalType::SignalContinuous,item,nullptr,tmp);
            }
            else
            {
                sigForm = new PanelSignalForm(SignalType::SignalDiscrete,item,nullptr,item.defaultText,item.defaultText);
            }
            addItem(sigForm);
        }
        
        if(getMsgType() == msgType::canMsg)
        {
            //一个信号组为同一帧信号
            emit sigSendBand(vname,id,m_groupBox.keys().first());
        }else if(getMsgType() == msgType::FlexMsg)
        {
            //flexray组直接发送帧名称
            emit sigSendBand(vname,id,framename);
        }
    }
}

void GroupBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    if(!m_groupBox.isEmpty())
    {
        const auto& itemList = m_groupBox.constBegin().value();
        for (const auto& item : itemList)
        {
           if(item.m_sigName.isEmpty())                        //避免选择父节点崩溃
               return;
            editor->showStrList(item.m_sigName,item.m_sigName,item.m_valueList.at(0),item.m_valueList);
        }
    }

//    removeAllItems();
    addItemToGroupBox();
}

void GroupBox::customInstallFilter(bool install)
{
    Q_UNUSED(install)
}

void GroupBox::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

bool GroupBox::eventFilter(QObject *watched, QEvent *event)
{
    Q_UNUSED(watched)
    PanelWidgetBase::event(event);
    return false;
}
