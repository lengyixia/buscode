#include"ComboBox.h"
#include"ui_ComboBox.h"
#include"lasaLog.h"
#include"someiphelp.h"
#include "arxmllib.h"
#include "arxmlhandle.h"
#include<QMouseEvent>
#include<QMenu>
#include<QComboBox>

int ComboBox::cm_widgetCount=-1;

ComboBox::ComboBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ComboBox)
{
    ui->setupUi(this);
    ++cm_widgetCount;
    auto name=tr("ComboBox")+QString::number(cm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::ComboBox,signalType::signalDiscrete,component::SendData);
    ui->comboBox->setCursor(Qt::ArrowCursor);
    ui->label->setCursor(Qt::ArrowCursor);
    connect(ui->comboBox,&QComboBox::textActivated,this,&ComboBox::onComboBoxTextChanged);
}

void ComboBox::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void ComboBox::setTextColor(const QColor &color)
{
    /// @date: 2025.02.10 change by mahg
    /// @brief:见trackbar
    // PanelWidgetBase::setTextColor(color);
    // auto palette=ui->label->palette();
    // palette.setColor(QPalette::WindowText ,color);
    // ui->label->setPalette(palette);
    //改为
    PanelWidgetBase::setTextColor(color);
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
}

void ComboBox::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

ComboBox::~ComboBox()
{
    delete ui;
}

void ComboBox::copyControl(PanelWidgetBase *control)
{
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setText(dynamic_cast<ComboBox*>(control)->getText());
    this->setTextColor(dynamic_cast<ComboBox*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<ComboBox*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<ComboBox*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void ComboBox::setSomeipvalue(const double val)
{
    SomeIPElement element(m_sig.m_cpp->type,val);
    auto compumethod=m_sig.m_cpp->computhed;
    compumethod->convertRawToPhysical(element);
    double phyValue=getVariantValue(element.getValue());
    for(auto gearIt=gearMap.begin();gearIt!=gearMap.end();gearIt++)
    {
        auto rawDesc=gearIt.key();
        if(phyValue==gearIt.value().toDouble())
        {
            ui->comboBox->blockSignals(true);
            ui->comboBox->setCurrentText(rawDesc);
            ui->comboBox->blockSignals(false);
        }
    }
}

void ComboBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    if(number.size()!=str.size())
    {
        for(int i=0;i<number.size();++i)
        {
            editor->editStr("","",number.at(i),true);
        }
    }
    else
    {
        for(int i=0;i<number.size();++i)
        {
            editor->editStr(str.at(i),str.at(i),number.at(i),true);
        }
    }
}

void ComboBox::updateAppearanceBySignal(const signalInfo &signal)
{
    ui->comboBox->clear();
    number.clear();
    str.clear();
    maplist=signal.m_valueList;
    if(!maplist.isEmpty())
    {
        for (int i=0;i<maplist.size();++i)
        {
            QString item=maplist.at(i);
            int endIndex = item.indexOf(']');
            if (endIndex != -1) {
                // 提取数字部分（包括'['但不包括']'）
                QString numberPart = item.mid(1, endIndex - 1);
                // 提取字符串部分（']'之后的部分）
                QString stringPart = item.mid(endIndex + 1);
                // 将结果添加到列表中
                number.append(numberPart);
                str.append(stringPart);
            }
        }
        gearMap.clear();
        for(int i=0;i<maplist.size();i++)
        {
            ui->comboBox->addItem(maplist.at(i));
            gearMap[maplist.at(i)] = number.at(i);
        }
    }
    else
    {
        for(int i=signal.m_minPhyValue;i<=signal.m_maxPhyValue;i++)
        {
            ui->comboBox->addItem(QString::number(i));
        }
    }

    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
    if(!m_sig.m_fieldName.isEmpty())
        emit sigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);

}

void ComboBox::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
    ui->comboBox->clear();
    number.clear();
    str.clear();
    maplist.clear();
    for(auto &pair:m_sysVar->m_discreteMapping)
    {
        maplist+=QString{"[%1]%2"}.arg(pair.second).arg(pair.first);
    }
    for (int i=0;i<maplist.size();++i)
    {
        QString item=maplist.at(i);
        int endIndex = item.indexOf(']');
        if (endIndex != -1) {
            // 提取数字部分（包括'['但不包括']'）
            QString numberPart = item.mid(1, endIndex - 1);
            // 提取字符串部分（']'之后的部分）
            QString stringPart = item.mid(endIndex + 1);
            // 将结果添加到列表中
            number.append(numberPart);
            str.append(stringPart);
        }
    }
    gearMap.clear();
    for(int i=0;i<maplist.size();i++)
    {
        if(i>=(number.size()-1))
            break;
        ui->comboBox->addItem(maplist.at(i));
        gearMap[maplist.at(i)] = number.at(i);
    }
}

void ComboBox::decreaseModuleCount(const int &subtrahend)
{
    cm_widgetCount-=subtrahend;
}

void ComboBox::setInputValue(const double phyValue)
{
    for(auto gearIt=gearMap.begin();gearIt!=gearMap.end();gearIt++)
    {
        auto rawDesc=gearIt.key();
        if(phyValue==gearIt.value().toDouble())
        {
            ui->comboBox->blockSignals(true);
            ui->comboBox->setCurrentText(rawDesc);
            ui->comboBox->blockSignals(false);
        }
    }
}

void ComboBox::onComboBoxTextChanged()
{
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
                para.phyValue=gearMap[ui->comboBox->currentText()].toDouble();
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,ui->comboBox->currentText());
            }
            else
            {
                auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
                if(!network) return;
                auto sig = network->findSignalByName(m_sig.m_sigName);
                if(!sig) return;
                PanelNeedPara para;
                para.sigName=m_sig.m_sigName;
                para.chnName=m_sig.m_vname;
                para.msgId=m_sig.m_msgId;
                para.phyValue=gearMap[ui->comboBox->currentText()].toDouble();
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,ui->comboBox->currentText());
            }
        }
        else if(m_sig.m_vname.contains("FlexRay")){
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
                para.phyValue=gearMap[ui->comboBox->currentText()].toDouble();
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,ui->comboBox->currentText());
            }
            else
            {
                auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_sig.m_vname);
                if(!network) return;
                auto sig = network->findSignalByName(m_sig.m_sigName);
                if(!sig) return;
                PanelNeedPara para;
                para.sigName=m_sig.m_sigName;
                para.chnName=m_sig.m_vname;
                para.msgId=m_sig.m_msgId;
                para.phyValue=gearMap[ui->comboBox->currentText()].toDouble();
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,ui->comboBox->currentText());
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
        auto phyvalue=gearMap[ui->comboBox->currentText()].toDouble();
        if(!m_sig.m_cpp) return;
        auto compumethod=m_sig.m_cpp->computhed;
        if(!compumethod) return;
        PanelNeedPara para;
        para.chnName=m_sig.m_vname;
        para.sigName=m_sig.m_pathName;
        para.phyValue=phyvalue;
        para.pPanelControl=this;
        QVariant inValue=QVariant::fromValue(&para);
        emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
        SomeIPElement element(m_sig.m_cpp->type,phyvalue);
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
        m_sysVar->setValue(gearMap[ui->comboBox->currentText()].toDouble(),this);
    }
}
