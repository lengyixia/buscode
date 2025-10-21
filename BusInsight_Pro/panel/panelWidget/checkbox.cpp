#include "checkbox.h"
#include "ui_checkbox.h"
#include "someiphelp.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

int CheckBox::sm_widgetCount=-1;
CheckBox::CheckBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::CheckBox)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("CheckBox")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::CheckBox,signalType::signalAll,component::SendData);
    ui->checkBox->setCursor(Qt::ArrowCursor);
    ui->label->setCursor(Qt::ArrowCursor);
    connect(ui->checkBox,&QCheckBox::stateChanged,this,&CheckBox::CheckBoxState);
    setMouseTracking(true);
}

void CheckBox::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void CheckBox::setTextColor(const QColor &color)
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

void CheckBox::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void CheckBox::setSomeipvalue(const double val)
{
    SomeIPElement element(m_sig.m_cpp->type,val);
    auto compumethod=m_sig.m_cpp->computhed;
    compumethod->convertRawToPhysical(element);
    double phyValue=getVariantValue(element.getValue());
    Qt::CheckState state;
    if(m_uncheckedValue==phyValue)
        state=Qt::Unchecked;
    else if(m_checkedValue==phyValue)
        state=Qt::Checked;
    else return;
    ui->checkBox->blockSignals(true);
    ui->checkBox->setCheckState(state);
    ui->checkBox->blockSignals(false);
}

void CheckBox::setcheckedValue(const int &checkedValue)
{
    m_checkedValue=checkedValue;
    if(ui->checkBox->isChecked())
    {
        if (!m_sig.m_sigName.isEmpty())
        {
            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
                   if(!network) return;
                   auto sig = network->findSignalByName(m_sig.m_sigName);
                   if(!sig) return;
            auto phyvalue =sig->rawToPhysicalValue(m_checkedValue);
            emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, QString::number(phyvalue));
        }
        if (!m_sig.m_fieldName.isEmpty())
        {
            if(!m_sig.m_cpp)
                return;
            auto compumethod=m_sig.m_cpp->computhed;
            if(!compumethod)
                return;
            SomeIPElement element(m_sig.m_cpp->type,m_checkedValue);
            compumethod->convertPhysicalToRaw(element);
            ElementValue eleValue;
            setElementValue(eleValue,m_sig.m_cpp,getVariantValue(element.getValue()));
            emit sigValueChanged(m_sig.m_serviceId,m_sig.m_fileName,m_sig.m_pathName,m_sig.m_fieldName,eleValue,m_sig.m_instanceName);
        }
    }
}

void CheckBox::setuncheckedValue(const int &uncheckedValue)
{
    m_uncheckedValue=uncheckedValue;
    if(!ui->checkBox->isChecked())
    {
        if (!m_sig.m_sigName.isEmpty())
        {
            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
                   if(!network) return;
                   auto sig = network->findSignalByName(m_sig.m_sigName);
                   if(!sig) return;
            auto phyvalue =sig->rawToPhysicalValue(m_uncheckedValue);
            emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, QString::number(phyvalue));
        }
        if (!m_sig.m_fieldName.isEmpty())
        {
            if(!m_sig.m_cpp)
                return;
            auto compumethod=m_sig.m_cpp->computhed;
            if(!compumethod)
                return;
            SomeIPElement element(m_sig.m_cpp->type,m_uncheckedValue);
            compumethod->convertPhysicalToRaw(element);
            ElementValue eleValue;
            setElementValue(eleValue,m_sig.m_cpp,getVariantValue(element.getValue()));
            emit sigValueChanged(m_sig.m_serviceId,m_sig.m_fileName,m_sig.m_pathName,m_sig.m_fieldName,eleValue,m_sig.m_instanceName);
        }
    }
}

void CheckBox::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_checkedValue=attri->getAttriValue("checkedValue").toInt();
    m_uncheckedValue=attri->getAttriValue("uncheckedValue").toInt();
    if (!m_sig.m_sigName.isEmpty())
    {
        auto valueStr = (ui->checkBox->isChecked()) ? m_checkedValue : m_uncheckedValue;
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
               if(!network) return;
               auto sig = network->findSignalByName(m_sig.m_sigName);
               if(!sig) return;
        auto phyvalue =  sig->rawToPhysicalValue(valueStr);
        emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, QString::number(phyvalue));
    }
}

void CheckBox::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("checkedValue",m_checkedValue);
    attri->setAttribute("uncheckedValue",m_uncheckedValue);
}



CheckBox::~CheckBox()
{
    delete ui;
}

void CheckBox::copyControl(PanelWidgetBase *control)
{
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setcheckedValue(dynamic_cast<CheckBox*>(control)->getcheckedValue());
    this->setuncheckedValue(dynamic_cast<CheckBox*>(control)->getuncheckedValue());
    this->setText(dynamic_cast<CheckBox*>(control)->getText());
    this->setTextColor(dynamic_cast<CheckBox*>(control)->getTextColor());
    this->setTextFont(control->getTextFont());
    this->setBackgroundColor(dynamic_cast<CheckBox*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void CheckBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    if(m_type==signalType::signalDiscrete)//离散量
    {
        editor->editCheck("CheckedValue",tr("Checked Value"),m_map,CheckMap[m_checkedValue]);
        editor->editCheck("UnCheckedValue",tr("UnChecked Value"),m_map,CheckMap[m_uncheckedValue]);
    }
    else
    {
        editor->editInt("CheckedValue",tr("Checked Value"),m_checkedValue,1);
        editor->editInt("UnCheckedValue",tr("UnChecked Value"),m_uncheckedValue,1);
    }
}

void CheckBox::updateAppearanceBySignal(const signalInfo &signal)
{
    m_checkedValue=0;
    m_uncheckedValue=0;
    CheckMap.clear();
    m_type=signal.type;
    m_map=signal.m_valueList;
    if(m_type==signalType::signalDiscrete)
    {
        if(!m_map.isEmpty())
        {
            for(int i =0;i<m_map.size();i++)
            {
                QString item=m_map.at(i);
                int endIndex = item.indexOf(']');
                if (endIndex != -1)
                {
                    // 提取数字部分（包括'['但不包括']'）
                    QString numberPart = item.mid(1, endIndex - 1);
                    CheckMap[numberPart.toInt()]=item;
                }
            }
        }
        else
        {
            for(int i=signal.m_minPhyValue;i<=signal.m_maxPhyValue;i++)
            {
                CheckMap[i]=QString::number(i);
                m_map<<CheckMap[i];
            }
        }
    }
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
    if(!m_sig.m_fieldName.isEmpty())
        emit sigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
}

void CheckBox::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
}

void CheckBox::customInstallFilter(bool install)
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

void CheckBox::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void CheckBox::setInputValue(const double phyValue)
{
    Qt::CheckState state;
    if(m_uncheckedValue==phyValue)
        state=Qt::Unchecked;
    else if(m_checkedValue==phyValue)
        state=Qt::Checked;
    else return;
    ui->checkBox->blockSignals(true);
    ui->checkBox->setCheckState(state);
    ui->checkBox->blockSignals(false);
}

void CheckBox::CheckBoxState(int state)
{
    if (!m_sig.m_sigName.isEmpty())
    {
        if(m_sig.m_vname.contains("CAN"))
        {
            auto valueStr=(state==Qt::Checked)?m_checkedValue:m_uncheckedValue;
            auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,m_sig.m_vname));
            if(isArxml)
            {
                auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(m_sig.m_vname);
                if(!arxmlLib||!arxmlLib->getArxmlHandle())
                    return;
                auto arxmlHanlde=arxmlLib->getArxmlHandle();
                auto signal=arxmlHanlde->getCanSignalByName(m_sig.m_sigName.toUtf8().data());
                if(!signal)
                    return;
                PanelNeedPara para;
                para.chnName=m_sig.m_vname;
                para.sigName=m_sig.m_sigName;
                para.msgId=m_sig.m_msgId;
                para.phyValue=valueStr;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, QString::number(valueStr));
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
                para.chnName=m_sig.m_vname;
                para.sigName=m_sig.m_sigName;
                para.msgId=m_sig.m_msgId;
                para.phyValue=valueStr;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, QString::number(valueStr));
            }
        }
        else if(m_sig.m_vname.contains("FlexRay")){
            auto valueStr = (state == Qt::Checked) ? m_checkedValue : m_uncheckedValue;
            auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,m_sig.m_vname));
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
                para.chnName=m_sig.m_vname;
                para.sigName=m_sig.m_sigName;
                para.msgId=m_sig.m_msgId;
                para.phyValue=valueStr;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, QString::number(valueStr));
            }
            else
            {
                auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_sig.m_vname);
                if(!network) return;
                auto sig = network->findSignalByName(m_sig.m_sigName);
                if(!sig) return;
                PanelNeedPara para;
                para.chnName=m_sig.m_vname;
                para.sigName=m_sig.m_sigName;
                para.msgId=m_sig.m_msgId;
                para.phyValue=valueStr;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, QString::number(valueStr));
            }
        }
        else
        {
            qDebug()<<"Not correct protocol!";
            return;
        }
    }
    if (!m_sig.m_fieldName.isEmpty())
    {
        if(!m_sig.m_cpp)
            return;
        auto valueStr=(state == Qt::Checked)?m_checkedValue:m_uncheckedValue;
        auto compumethod=m_sig.m_cpp->computhed;
        if(!compumethod)
            return;
        PanelNeedPara para;
        para.chnName=m_sig.m_vname;
        para.sigName=m_sig.m_pathName;
        para.msgId=m_sig.m_msgId;
        para.phyValue=valueStr;
        para.pPanelControl=this;
        QVariant inValue=QVariant::fromValue(&para);
        AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
        SomeIPElement element(m_sig.m_cpp->type,valueStr);
        compumethod->convertPhysicalToRaw(element);
        ElementValue eleValue;
        setElementValue(eleValue,m_sig.m_cpp,getVariantValue(element.getValue()));
        emit sigValueChanged(m_sig.m_serviceId,m_sig.m_fileName,m_sig.m_pathName,m_sig.m_fieldName,eleValue,m_sig.m_instanceName);
    }
    else if(nullptr!=m_sysVar)
    {
        if(!m_isRunningMode)
        {
            return;
        }
        m_sysVar->setValue((state == Qt::Checked) ? m_checkedValue : m_uncheckedValue,this);
    }
}

bool CheckBox::eventFilter(QObject *watched, QEvent *event)
{
    if(event->type()==QEvent::MouseButtonPress||event->type()==QEvent::MouseButtonDblClick)
    {
        if(((QMouseEvent*)event)->button()==Qt::LeftButton)
        {
            if(ui->checkBox->isChecked())
            {
                ui->checkBox->setChecked(false);
            }
            else
            {
                ui->checkBox->setChecked(true);
            }
        }
    }
    return watched->event(event);
}


