#include "radiobutton.h"
#include "ui_radiobutton.h"
#include<QMouseEvent>
#include<QMenu>
#include <QObject>
#include <QScrollArea>

#include"PanelView.h"
#include"PanelWindow.h"
#include"someiphelp.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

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
    ui->radioButton->installEventFilter(this);
    ui->label->installEventFilter(this);
    connect(ui->radioButton,&QRadioButton::clicked,this,[=](){
        QList<PanelWidgetBase *> panelList;
        if(!m_sig.m_sigName.isEmpty())
            panelList=PanelWindow::getSignalControlAssociation(m_sig.m_sigName);
        if(!m_sig.m_pathName.isEmpty())
            panelList=PanelWindow::getSignalControlAssociation(m_sig.m_pathName);
        for(auto panel:panelList)
        {
            if(panel!=this)
            {
                if(!dynamic_cast<RadioButton*>(panel))
                    continue;
                if(m_value!=dynamic_cast<RadioButton*>(panel)->getCurValue())
                    dynamic_cast<RadioButton*>(panel)->resetButtonStatus();
                else
                    dynamic_cast<RadioButton*>(panel)->setButtonStatus();
            }
        }
        auto value=this->m_value;
        if(!m_sig.m_sigName.isEmpty())
        {
            if(m_sig.m_vname.contains("CAN"))
            {
                auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,m_sig.m_vname));
                if(isArxml)
                {
                    auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(m_sig.m_vname);
                    if(!arxmlLib||!arxmlLib->getArxmlHandle())
                        return;
                    auto arxmlHandle=arxmlLib->getArxmlHandle();
                    auto signal=arxmlHandle->getCanSignalByName(m_sig.m_sigName.toUtf8().data());
                    if(!signal)
                        return;
                    PanelNeedPara para;
                    para.sigName=m_sig.m_sigName;
                    para.chnName=m_sig.m_vname;
                    para.msgId=m_sig.m_msgId;
                    para.phyValue=value;
                    para.pPanelControl=this;
                    QVariant inValue=QVariant::fromValue(&para);
                    emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                    emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value));
                }
                else
                {
                    auto network=AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
                    if(!network)
                        return;
                    auto sig=network->findSignalByName(m_sig.m_sigName);
                    if(!sig)
                        return;
                    PanelNeedPara para;
                    para.sigName=m_sig.m_sigName;
                    para.chnName=m_sig.m_vname;
                    para.msgId=m_sig.m_msgId;
                    para.phyValue=value;
                    para.pPanelControl=this;
                    QVariant inValue=QVariant::fromValue(&para);
                    emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                    emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value));
                }
            }
            else if(m_sig.m_vname.contains("FlexRay"))
            {
                auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,m_sig.m_vname));
                if(isArxml)
                {
                    auto arxmlLib=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlLib(m_sig.m_vname);
                    if(!arxmlLib||!arxmlLib->getArxmlHandle())
                        return;
                    auto arxmlHandle=arxmlLib->getArxmlHandle();
                    auto signal=arxmlHandle->getFlexraySignalByName(m_sig.m_sigName.toUtf8().data());
                    if(!signal)
                        return;
                    PanelNeedPara para;
                    para.sigName=m_sig.m_sigName;
                    para.chnName=m_sig.m_vname;
                    para.msgId=m_sig.m_msgId;
                    para.phyValue=value;
                    para.pPanelControl=this;
                    QVariant inValue=QVariant::fromValue(&para);
                    emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                    emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value));
                }
                else
                {
                    auto network=AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_sig.m_vname);
                    if(!network)
                        return;
                    auto sig=network->findSignalByName(m_sig.m_sigName);
                    if(!sig)
                        return;
                    PanelNeedPara para;
                    para.sigName=m_sig.m_sigName;
                    para.chnName=m_sig.m_vname;
                    para.msgId=m_sig.m_msgId;
                    para.phyValue=value;
                    para.pPanelControl=this;
                    QVariant inValue=QVariant::fromValue(&para);
                    emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                    emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value));
                }
            }
            else
            {
                qDebug()<<"Not correct protocol!";
                return;
            }
        }
        if(nullptr!=m_sysVar)
        {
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
            if(!m_sig.m_cpp)
                return;
            auto compumethod=m_sig.m_cpp->computhed;
            if(!compumethod)
                return;
            PanelNeedPara para;
            para.sigName=m_sig.m_pathName;
            para.chnName=m_sig.m_vname;
            para.msgId=m_sig.m_msgId;
            para.phyValue=value;
            para.pPanelControl=this;
            QVariant inValue=QVariant::fromValue(&para);
            emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
            SomeIPElement element(m_sig.m_cpp->type,m_value);
            compumethod->convertPhysicalToRaw(element);
            ElementValue eleValue;
            setElementValue(eleValue,m_sig.m_cpp,getVariantValue(element.getValue()));
            emit sigValueChanged(m_sig.m_serviceId,m_sig.m_fileName,m_sig.m_pathName,m_sig.m_fieldName,eleValue,m_sig.m_instanceName);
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

void RadioButton::resetButtonStatus()
{
    ui->radioButton->blockSignals(true);
    ui->radioButton->setChecked(false);
    ui->radioButton->blockSignals(false);
}

void RadioButton::setButtonStatus()
{
    ui->radioButton->blockSignals(true);
    ui->radioButton->setChecked(true);
    ui->radioButton->blockSignals(false);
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
//        emit ui->radioButton->clicked(true);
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
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setText(dynamic_cast<RadioButton*>(control)->getText());
    this->setTextColor(dynamic_cast<RadioButton*>(control)->getTextColor());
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

void RadioButton::setInputValue(const double phyValue)
{
    ui->radioButton->blockSignals(true);
    bool checkState=phyValue==m_value?true:false;
    ui->radioButton->setChecked(checkState);
    ui->radioButton->blockSignals(false);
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
    {
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
        PanelWindow::establishSignalControlAssociation(m_sig.m_sigName, this);
    }
    if(!m_sig.m_pathName.isEmpty())
    {
        emit sigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
        PanelWindow::establishSignalControlAssociation(m_sig.m_pathName, this);
    }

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
    if (event->type()==QEvent::MouseButtonPress||event->type()==QEvent::MouseButtonDblClick)
    {
        QMouseEvent *mouseEvent=dynamic_cast<QMouseEvent*>(event);
        if (!mouseEvent||mouseEvent->button()!=Qt::LeftButton)
            return PanelWidgetBase::eventFilter(watched, event);
        if (ui->radioButton->isChecked())
        {
            emit ui->radioButton->clicked(true);
            return true;
        }
        ui->radioButton->setChecked(true);
        emit ui->radioButton->clicked(true);
        return true;
    }
    return PanelWidgetBase::eventFilter(watched, event);
}



