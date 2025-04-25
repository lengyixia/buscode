#include "radiobutton.h"
#include "ui_radiobutton.h"
#include<QMouseEvent>
#include<QMenu>
#include <QScrollArea>
#include"PanelView.h"
int RadioButton::sm_widgetCount=-1;
RadioButton::RadioButton(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::RadioButton)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("RadioButton")+QString::number(sm_widgetCount);
    setText(name);
    ui->radioButton->setAutoExclusive(false);
    ui->radioButton->setCursor(Qt::ArrowCursor);
    ui->label->setCursor(Qt::ArrowCursor);
    setTextFont(m_textFont);
    setModuleName(name);
    setModuleType(ItemType::RadioButton,signalType::signalAll,component::SendData);

    connect(ui->radioButton,&QRadioButton::clicked,[=](){
        auto panelList = this->p_BelongPanelView->getSignalControlAssociation(m_sig.m_sigName);
        for(auto panel:panelList)
        {
            if(panel != this)
            {
                dynamic_cast<RadioButton*>(panel)->resetButtonStatus();
            }
        }
        auto value=this->m_value;
        if(!m_sig.m_sigName.isEmpty())
        {
            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
            if(!network) return;
            auto sig = network->findSignalByName(m_sig.m_sigName);
            if(!sig) return;
            auto phyvalue =sig->rawToPhysicalValue(value);
            emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(phyvalue));
        }
        if(nullptr!=m_sysVar)
        {
            sabug<<"m_isRunningMode:"<<m_isRunningMode;
            if(!m_isRunningMode)
            {
                return;
            }
            for(auto component:m_sysVar->m_displayComponentList)
            {
                if(component->getItemType()==ItemType::RadioButton)
                {
                    if(component!=this)
                        dynamic_cast<RadioButton*>(component)->resetButtonStatus();
                }
            }

            m_sysVar->setValue(m_value);
        }
        if(!m_sig.m_fieldName.isEmpty())
        {
            auto cpp = m_sig.m_cpp;
            auto compumethod = cpp->computhed;
            auto compuCategory = compumethod->category;
            switch(compuCategory)
            {
            case Linear_Type:
            {
                QString(compumethod->phyToRawString(QString(m_value).toUtf8().data()).data()).toLongLong();
            }
            TextTable_Type, //映射为文本
            Identical_Type, //raw和物理值完全相同
            }
        }
    });
}
void RadioButton::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void RadioButton::setTextColor(const QColor &color)
{
    /// @date: 2025.02.10 change by mahg
    /// @brief:见trackbar
    // PanelWidgetBase::setTextColor(color);
    // auto palette=ui->radioButton->palette();
    // palette.setColor(QPalette::WindowText,color);
    // ui->label->setPalette(palette);

    //改为
    PanelWidgetBase::setTextColor(color);
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
}

void RadioButton::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void RadioButton::triggerSigValueChanged()
{
    emit ui->radioButton->clicked(true);
}

void RadioButton::resetButtonStatus()
{
    ui->radioButton->setChecked(false);
}

bool RadioButton::getButtonStatus()
{
    return ui->radioButton->isChecked();
}

void RadioButton::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    QString name=attri->getAttriValue("name").toString();
    m_value=attri->getAttriValue("value").toInt();
    ui->radioButton->setText(name);
    ui->radioButton->setChecked(attri->getAttriValue("btnStatus").toBool());
    if(ui->radioButton->isChecked())
    {
        emit ui->radioButton->clicked(true);
    }
}

void RadioButton::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("value",m_value);
    attri->setAttribute("name",ui->radioButton->text());
    attri->setAttribute("btnStatus",ui->radioButton->isChecked());
}

RadioButton::~RadioButton()
{
    delete ui;
}

void RadioButton::copyControl(PanelWidgetBase *control)
{
    this->setButtonValue(dynamic_cast<RadioButton*>(control)->getButtonValue());
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setText(dynamic_cast<RadioButton*>(control)->getText());
    this->setTextColor(dynamic_cast<RadioButton*>(control)->getTextColor());
    qDebug() << dynamic_cast<RadioButton*>(control)->getTextColor();
    this->setTextFont(dynamic_cast<RadioButton*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<RadioButton*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void RadioButton::customInstallFilter(bool install)
{
    if(install)
    {
        ui->label->installEventFilter(this);
    }
    else
    {
        ui->label->removeEventFilter(this);
    }
}

void RadioButton::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    editor->editInt("value", "Button Value", this->m_value, 1, 0, 65535);
}

void RadioButton::updateAppearanceBySignal(const signalInfo &signal)
{
    RadioMap.clear();
    number.clear();
    m_type=signal.type;
    m_analog=signal.m_valueList;
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
    p_BelongPanelView->establishSignalControlAssociation(m_sig.m_sigName, this);
}

void RadioButton::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
}

void RadioButton::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

bool RadioButton::eventFilter(QObject *watched, QEvent *event)
{
    if(event->type()==QEvent::MouseButtonPress||event->type()==QEvent::MouseButtonDblClick)
    {
        if(((QMouseEvent*)event)->button()==Qt::LeftButton)
        {
            ui->radioButton->setChecked(true);
            emit ui->radioButton->clicked(true);
        }

    }
    return watched->event(event);
    //    Q_UNUSED(watched)
    //    PanelWidgetBase::event(event);
    //    return false;
}



