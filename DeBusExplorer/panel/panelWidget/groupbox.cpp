#include "groupbox.h"
#include "ui_groupbox.h"
#include "panelsiganaldisplaydialog.h"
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
    connect(psf,SIGNAL(sigValueChanged(quint32,const QString&,const QString&,const QString&)),this,SIGNAL(sigValueChanged(quint32,const QString&,const QString&,const QString&)));
}

void GroupBox::removeAllItems()
{
    if(!m_groupBox.isEmpty())
    {
        emit deleSigHasBand(m_groupBox.constBegin().value().first().m_vname,m_groupBox.constBegin().value().first().m_msgId,m_groupBox.firstKey());
    }
    QLayoutItem* item;
    while ((item = scrollAreaLayout->takeAt(0)) != nullptr)
    {
        delete item->widget();
        delete item;
    }
}

void GroupBox::copyControl(PanelWidgetBase *control)
{
    this->m_groupBox = dynamic_cast<GroupBox*>(control)->getGroupBox();
    if(!m_groupBox.isEmpty())
    {
        setText(m_groupBox.firstKey());
        addItemToGroupBox();
    }
    this->setText(dynamic_cast<GroupBox*>(control)->getText());
    this->setTextColor(dynamic_cast<GroupBox*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<GroupBox*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<GroupBox*>(control)->getBackgroundColor());

    PanelWidgetBase::copyControl(control);
}

QMap<QString,QList<signalInfo>> GroupBox::getGroupBox()
{
    return m_groupBox;
}

void GroupBox::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void GroupBox::setTextColor(const QColor &color)
{
    /// @date: 2025.02.10 change by mahg
    /// @brief:见trackbar
    // PanelWidgetBase::setTextColor(color);
    // auto palette=ui->label->palette();
    // palette.setColor(QPalette::WindowText,color);
    // ui->label->setPalette(palette);
    //改为
    PanelWidgetBase::setTextColor(color);
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
}

void GroupBox::addItemToGroupBox()
{
    removeAllItems();
    if(!m_groupBox.isEmpty())
    {
        QString vname;
        quint32 id=0;
        QString framename;
        const auto& itemList = m_groupBox.constBegin().value();
        sabug<<"itemList.length():"<<itemList.length();
        PanelSignalForm *sigForm = nullptr;
        for(auto& item : itemList)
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
        
        if(vname.contains("CAN"))
        {
            //一个信号组为同一帧信号
            emit sigSendBand(vname,id,m_groupBox.firstKey());
        }
        else if(vname.contains("FlexRay"))
        {
            //flexray组直接发送帧名称
            emit sigSendBand(vname,id,framename);
        }
    }
}

void GroupBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    //editor->insertSplitLine(tr("Module Setting"));
    if(!m_groupBox.isEmpty())
    {
        auto& itemList = m_groupBox.begin().value();
        for (auto& item : itemList)
        {
            if(item.m_sigName.isEmpty())                        //避免选择父节点崩溃
                return;
            if(item.m_valueList.isEmpty())
                item.m_valueList.append(QString::number(item.decimalNumber));
            editor->showStrList(item.m_sigName,item.m_sigName,item.m_valueList.at(0),item.m_valueList);
        }
    }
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
