#include "Button.h"
#include "ui_Button.h"
#include "someipmanager.h"
#include"arxmldefine.h"
#include"someiphelp.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

int Button::sm_widgetCount=-1;
Button::Button(QWidget *parent):PanelWidgetBase(parent),
    ui(new Ui::Button)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("Button")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::Button,signalType::signalAll,component::SendData);
    ui->pushButton->installEventFilter(this);
    ui->pushButton->setMouseTracking(true);
    ui->frame->installEventFilter(this);
    ui->frame->setMouseTracking(true);
    setMouseTracking(true);
    m_enterBorderWidth=0;
    m_leaveBorderWidth=0;
    ui->frame->setStyleSheet(QString("background-color:%1;").arg(color2rgb(m_backgroundColor)));
}

Button::~Button()
{
    delete ui;
}

void Button::setText(const QString &text)
{
    ui->pushButton->setText(text);
    PanelWidgetBase::setText(text);
}

void Button::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    ui->pushButton->setStyleSheet(QString("border-width:0px;border-color:transparent;color:%1;").arg(color2rgb(color)));
}

void Button::setBackgroundColor(const QColor &backgroundColor)
{
    PanelWidgetBase::setBackgroundColor(backgroundColor);
    ui->frame->setStyleSheet(QString("background-color:%1;").arg(color2rgb(backgroundColor)));
}

void Button::setTextFont(const QFont &font)
{
    ui->pushButton->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

QFont Button::getFont()
{
    return ui->pushButton->font();
}

void Button::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_pressedValue=attri->getAttriValue("pressedValue").toInt();
    m_releasedValue=attri->getAttriValue("releasedValue").toInt();
    if(!m_sig.m_sigName.isEmpty())
    {
        emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_releasedValue,10)) ;
    }
    auto font=ui->pushButton->font();
    font.setPointSize(attri->getAttriValue("buttonFontPointSize").toInt());
    font.setBold(attri->getAttriValue("buttonFontBold").toBool());
    font.setFamily(attri->getAttriValue("buttonFontFamily").toString());
    ui->pushButton->setFont(font);
    m_buttonBackgroundColor.setRgb(attri->getAttriValue("backgroundColor").toInt());
    setBackgroundColor(m_buttonBackgroundColor);
}

void Button::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("pressedValue",m_pressedValue);
    attri->setAttribute("releasedValue",m_releasedValue);
    attri->setAttribute("buttonFontPointSize",ui->pushButton->font().pointSize());
    attri->setAttribute("buttonFontBold",ui->pushButton->font().bold());
    attri->setAttribute("buttonFontFamily",ui->pushButton->font().family());
}

void Button::setRunningMode(bool mode)
{
    m_isRunningMode=mode;
}

void Button::setFont(const QFont &font)
{
    ui->pushButton->setFont(font);
}

void Button::copyControl(PanelWidgetBase *control)
{

    this->m_sig=control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty()||!this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setPressedValue(dynamic_cast<Button*>(control)->getPressedValue());
    this->setReleasedValue(dynamic_cast<Button*>(control)->getReleasedValue());
    this->setText(dynamic_cast<Button*>(control)->getText());
    this->setTextColor(dynamic_cast<Button*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<Button*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<Button*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void Button::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    if(m_sig.type==signalType::signalDiscrete)
    {
        if(!m_sig.m_valueList.isEmpty())
        {
            if(m_sig.m_valueList.length()==1)
            {
                editor->editCheck("PressedValue",tr("Pressed Value"),m_sig.m_valueList,m_sig.m_valueList.at(0));
                editor->editCheck("ReleasedValue",tr("Released Value"),m_sig.m_valueList,m_sig.m_valueList.at(0));
            }
            else
            {
                editor->editCheck("PressedValue",tr("Pressed Value"),m_sig.m_valueList,ButtonMap[m_pressedValue]);
                editor->editCheck("ReleasedValue",tr("Released Value"),m_sig.m_valueList,ButtonMap[m_releasedValue]);
            }
        }
        else
        {
            editor->editInt("PressedValue",tr("Pressed Value"),m_pressedValue,1);
            editor->editInt("ReleasedValue",tr("Released Value"),m_releasedValue,1);
        }
    }
    else
    {
        editor->editInt("PressedValue",tr("Pressed Value"),m_pressedValue,1);
        editor->editInt("ReleasedValue",tr("Released Value"),m_releasedValue,1);
    }

}

void Button::customInstallFilter(bool install)
{
    if(m_isRunningMode)
    {
       ui->pushButton->removeEventFilter(this);
    }
    else
    {
        if(install)
        {
            ui->pushButton->installEventFilter(this);
        }
        else
        {
            ui->pushButton->removeEventFilter(this);
        }
    }
}

void Button::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

bool Button::eventFilter(QObject *watched, QEvent *event)
{
    if(event->type()==QEvent::MouseButtonPress)
    {
        PanelWidgetBase::mousePressEvent((QMouseEvent*)event);
    }
    else if(event->type()==QEvent::MouseMove)
    {
        PanelWidgetBase::mouseMoveEvent((QMouseEvent*)event);
    }
    else if(event->type()==QEvent::MouseButtonRelease)
    {
        PanelWidgetBase::mouseReleaseEvent((QMouseEvent*)event);
    }
    else
    {
        watched->event(event);
    }
    return true;
}

void Button::on_pushButton_pressed()
{
    if(!m_isRunningMode)
        return;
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
                para.phyValue=m_pressedValue;
                para.pPanelControl=this;
                QVariant invalue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_pressedValue));
            }
            else
            {
                auto network=AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
                if(!network)
                    return;
                auto sig = network->findSignalByName(m_sig.m_sigName);
                if(!sig)
                    return;
                PanelNeedPara para;
                para.sigName=m_sig.m_sigName;
                para.chnName=m_sig.m_vname;
                para.msgId=m_sig.m_msgId;
                para.phyValue=m_pressedValue;
                para.pPanelControl=this;
                QVariant invalue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_pressedValue));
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
                para.phyValue=m_pressedValue;
                para.pPanelControl=this;
                QVariant invalue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_pressedValue));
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
                para.phyValue=m_pressedValue;
                para.pPanelControl=this;
                QVariant invalue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_pressedValue));
            }
        }
        else
        {
            qDebug()<<"Not correct protocol!";
            return;
        }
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
        para.phyValue=m_pressedValue;
        para.pPanelControl=this;
        QVariant invalue=QVariant::fromValue(&para);
        emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
        SomeIPElement element(m_sig.m_cpp->type,m_pressedValue);
        compumethod->convertPhysicalToRaw(element);
        ElementValue eleValue;
        setElementValue(eleValue,m_sig.m_cpp,getVariantValue(element.getValue()));
        emit sigValueChanged(m_sig.m_serviceId,m_sig.m_fileName,m_sig.m_pathName,m_sig.m_fieldName,eleValue,m_sig.m_instanceName);
    }
    else if(m_sysVar!=nullptr)
    {
        if(!m_isRunningMode)
        {
            return;
        }
        m_sysVar->setValue(m_pressedValue);
    }
}

void Button::on_pushButton_released()
{
    if(!m_isRunningMode)
        return;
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
                para.phyValue=m_releasedValue;
                para.pPanelControl=this;
                QVariant invalue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_releasedValue));
            }
            else
            {
                auto network=AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
                if(!network)
                    return;
                auto sig = network->findSignalByName(m_sig.m_sigName);
                if(!sig)
                    return;
                PanelNeedPara para;
                para.sigName=m_sig.m_sigName;
                para.chnName=m_sig.m_vname;
                para.msgId=m_sig.m_msgId;
                para.phyValue=m_releasedValue;
                para.pPanelControl=this;
                QVariant invalue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_releasedValue));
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
                auto signal=arxmlHandle->getCanSignalByName(m_sig.m_sigName.toUtf8().data());
                if(!signal)
                    return;
                PanelNeedPara para;
                para.sigName=m_sig.m_sigName;
                para.chnName=m_sig.m_vname;
                para.msgId=m_sig.m_msgId;
                para.phyValue=m_releasedValue;
                para.pPanelControl=this;
                QVariant invalue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_releasedValue));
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
                para.phyValue=m_releasedValue;
                para.pPanelControl=this;
                QVariant invalue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_releasedValue));
            }
        }
        else
        {
            qDebug()<<"Not correct protocol!";
            return;
        }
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
        para.phyValue=m_releasedValue;
        para.pPanelControl=this;
        QVariant invalue=QVariant::fromValue(&para);
        emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,invalue);
        SomeIPElement element(m_sig.m_cpp->type,m_releasedValue);
        compumethod->convertPhysicalToRaw(element);
        ElementValue eleValue;
        setElementValue(eleValue,m_sig.m_cpp,getVariantValue(element.getValue()));
        emit sigValueChanged(m_sig.m_serviceId,m_sig.m_fileName,m_sig.m_pathName,m_sig.m_fieldName,eleValue,m_sig.m_instanceName);
    }
    else if(m_sysVar!=nullptr)
    {
        if(!m_isRunningMode)
        {
            return;
        }
        m_sysVar->setValue(m_releasedValue);
    }
}

void Button::updateAppearanceBySignal(const signalInfo &signal)
{
    m_pressedValue=1;
    m_releasedValue=0;
    ButtonMap.clear();
    if(m_sig.type==signalType::signalDiscrete)
    {
        for(int i =0;i<m_sig.m_valueList.size();i++)
        {
            QString item=m_sig.m_valueList.at(i);
            int endIndex=item.indexOf(']');
            if (endIndex != -1)
            {
                // 提取数字部分（包括'['但不包括']'）
                QString numberPart = item.mid(1, endIndex - 1);
                ButtonMap[numberPart.toInt()]=item;
            }
        }
    }
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
    if(!m_sig.m_fieldName.isEmpty())
        emit sigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
}

void Button::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
}
