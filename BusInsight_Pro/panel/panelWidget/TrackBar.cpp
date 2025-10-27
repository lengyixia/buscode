#include"lasaLog.h"
#include "TrackBar.h"
#include "ui_TrackBar.h"
#include "TrackBarFlatUI.h"
#include"lasaLog.h"
#include"globalconstants.h"
#include"someiphelp.h"
#include "arxmllib.h"
#include "arxmlhandle.h"
#include<QSizePolicy>
#include<QDir>
#include<QSettings>

int TrackBar::sm_widgetCount=-1;
TrackBar::TrackBar(QWidget *parent) : PanelWidgetBase(parent), ui(new Ui::TrackBar)
{
    ui->setupUi(this);
    this->initForm();
    ++sm_widgetCount;
    auto name=tr("TrackBar")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::TrackBar,signalType::signalContinuous,component::SendData);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->label_text->setCursor(Qt::ArrowCursor);
    ui->horizontalSlider1->setCursor(Qt::ArrowCursor);
    setOrientation((int)Qt::Horizontal);
    ui->doubleSpinBox->setValue(0.0);
    ui->horizontalSlider1->setValue(0);
    ui->horizontalSlider1->setMaximum(100);
    ui->horizontalSlider1->setMinimum(0);
}

TrackBar::~TrackBar()
{
    delete ui;
}

void TrackBar::setText(const QString &text)
{
    ui->label_text->setText(text);
    PanelWidgetBase::setText(text);
}

void TrackBar::setTextColor(const QColor &color)
{
    /// @date: 2025.02.10 change by mahg
    /// @brief:改进性能：只在构造时调用一次，防止鼠标一进一出颜色改变
    // PanelWidgetBase::setTextColor(color);
    // auto palette=ui->label->palette();
    // palette.setColor(QPalette::WindowText,color);
    // ui->label->setPalette(palette);
    // ui->label_text->setPalette(palette);
    // ui->doubleSpinBox->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
    //改为
    PanelWidgetBase::setTextColor(color);
    ui->doubleSpinBox->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
    ui->label_text->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
}

void TrackBar::setTextFont(const QFont &font)
{
    ui->label_text->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void TrackBar::setOrientation(int orientation)
{
    if(m_orientation==orientation)
        return;
    m_orientation=orientation;
    switch (orientation)
    {
    case (int)Qt::Horizontal:
    {
        if(ui->horizontalSlider1->orientation()==Qt::Horizontal)
            return;
        auto preGeo{geometry()};
        ui->horizontalSlider1->setOrientation(Qt::Horizontal);
        ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Bottom);
        ui->horizontalSlider1->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
        ui->verticalLayout_2->setStretch(0,0);
        ui->verticalLayout_2->setStretch(1,1);
        setGeometry(preGeo.x(),preGeo.y(),preGeo.height(),preGeo.width());
        break;
    }
    case (int)Qt::Vertical:
    {
        if(ui->horizontalSlider1->orientation()==Qt::Vertical)
            return;
        auto preGeo{geometry()};
        setGeometry(preGeo.x(),preGeo.y(),preGeo.height(),preGeo.width());
        ui->horizontalSlider1->setOrientation(Qt::Vertical);
        ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Left);
        ui->horizontalSlider1->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Expanding);
        ui->verticalLayout_2->setStretch(0,1);
        ui->verticalLayout_2->setStretch(1,0);

        break;
    }
    default:
    {
        sawarn<<"unknow type";
    }
    }
}

int TrackBar::getOrientation() const
{
    return m_orientation;
}

void TrackBar::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    auto orientation{attri->getAttriValue("orientation").toInt()};
    if(orientation==2)
    {
        ui->horizontalSlider1->setOrientation(Qt::Vertical);
        ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Left);
        ui->horizontalSlider1->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Expanding);
        ui->verticalLayout_2->setStretch(0,1);
        ui->verticalLayout_2->setStretch(1,0);
        m_orientation=orientation;

    }
    ui->horizontalSlider1->setValue(attri->getAttriValue("curValue").toInt());

}

void TrackBar::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("orientation",m_orientation);
    attri->setAttribute("curValue",ui->horizontalSlider1->value());
}

void TrackBar::saveCustomComponentPara(const QString &customComponentName)
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName);
    const QString fileName = QDir::homePath() + "/AppData/Local/SapaProject/"+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    settings.beginGroup(customComponentName);
    settings.setValue("orientation",m_orientation);
    settings.setValue("curValue",ui->horizontalSlider1->value());
    settings.endGroup();
}

void TrackBar::loadCustomComponentPara(const QString &customComponentName)
{
    const QString fileName = QDir::homePath() + "/AppData/Local/SapaProject/"+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    auto componentList{settings.value("panelComponentList").toStringList()};
    if(!componentList.contains(customComponentName))
    {
        return;
    }
    settings.beginGroup(customComponentName);
    //基本参数
    auto orientation{settings.value("orientation",1).toInt()};
    if(orientation==2)
    {
        ui->horizontalSlider1->setOrientation(Qt::Vertical);
        ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Left);
        ui->horizontalSlider1->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Expanding);
        ui->verticalLayout_2->setStretch(0,1);
        ui->verticalLayout_2->setStretch(1,0);
        m_orientation=orientation;
    }
    ui->horizontalSlider1->setValue(settings.value("curValue").toInt());
    settings.endGroup();
    repaint();
    PanelWidgetBase::loadCustomComponentPara(customComponentName);
}

void TrackBar::displayRealValue(double trueValue)
{
    if(m_sig.m_vname.contains("Flex"))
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
            auto rawvalue=signal->convertPhysicalToRaw(trueValue);
            auto phyvalue=signal->convertRawToPhysical((long long)rawvalue);
            ui->doubleSpinBox->blockSignals(true);
            ui->doubleSpinBox->setValue(phyvalue);
            ui->doubleSpinBox->blockSignals(false);

            ui->horizontalSlider1->blockSignals(true);
            ui->horizontalSlider1->setCurValue(phyvalue);
            ui->horizontalSlider1->blockSignals(false);
        }
        else
        {
            auto network=AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_sig.m_vname);
            if(!network)
                return;
            auto signal=network->findSignalByName(m_sig.m_sigName);
            if(!signal)
                return;
            auto rawvalue=signal->physicalToRawValue(trueValue);
            auto phyvalue=signal->rawToPhysicalValue((long long)rawvalue);
            ui->doubleSpinBox->blockSignals(true);
            ui->doubleSpinBox->setValue(phyvalue);
            ui->doubleSpinBox->blockSignals(false);

            ui->horizontalSlider1->blockSignals(true);
            ui->horizontalSlider1->setCurValue(phyvalue);
            ui->horizontalSlider1->blockSignals(false);
        }
    }
    else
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
            auto rawvalue=signal->convertPhysicalToRaw(trueValue);
            auto phyvalue=signal->convertRawToPhysical((long long)rawvalue);
            ui->doubleSpinBox->blockSignals(true);
            ui->doubleSpinBox->setValue(phyvalue);
            ui->doubleSpinBox->blockSignals(false);

            ui->horizontalSlider1->blockSignals(true);
            ui->horizontalSlider1->setCurValue(phyvalue);
            ui->horizontalSlider1->blockSignals(false);
        }
        else
        {
            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
            if(!network) return;
            auto sig = network->findSignalByName(m_sig.m_sigName);
            if(!sig) return;
            auto rawvalue = sig->physicalToRawValue(trueValue);
            auto phyvalue = sig->rawToPhysicalValue((long long)rawvalue); //去除末尾小数点进行转换
            ui->doubleSpinBox->blockSignals(true);
            ui->doubleSpinBox->setValue(phyvalue);
            ui->doubleSpinBox->blockSignals(false);

            ui->horizontalSlider1->blockSignals(true);
            ui->horizontalSlider1->setCurValue(phyvalue);
            ui->horizontalSlider1->blockSignals(false);
        }
    }

}

void TrackBar::copyControl(PanelWidgetBase *control)
{
    this->setOrientation(dynamic_cast<TrackBar*>(control)->getOrientation());
    this->m_sig = dynamic_cast<TrackBar*>(control)->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        ui->horizontalSlider1->blockSignals(true);
        ui->doubleSpinBox->blockSignals(true);
        this->updateAppearanceBySignal(this->m_sig);
        ui->horizontalSlider1->blockSignals(false);
        ui->doubleSpinBox->blockSignals(false);
    }
    this->setText(dynamic_cast<TrackBar*>(control)->getText());
    this->setTextColor(dynamic_cast<TrackBar*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<TrackBar*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<TrackBar*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void TrackBar::setSomeipvalue(const double val)
{
    SomeIPElement element(m_sig.m_cpp->type,val);
    auto compumethod=m_sig.m_cpp->computhed;
    compumethod->convertRawToPhysical(element);
    double phyValue=getVariantValue(element.getValue());
    ui->doubleSpinBox->blockSignals(true);
    ui->doubleSpinBox->setValue(phyValue);
    ui->doubleSpinBox->blockSignals(false);
    double maxSlider=ui->horizontalSlider1->maximum();
    double minSlider=ui->horizontalSlider1->minimum();
    double maxPhy=m_sig.m_maxPhyValue;
    double minPhy=m_sig.m_minPhyValue;
    int value=((phyValue-minPhy)/(maxPhy-minPhy))*(maxSlider-minSlider);
    ui->horizontalSlider1->blockSignals(true);
    ui->horizontalSlider1->setValue(value);
    ui->horizontalSlider1->setCurValue(value);
    ui->horizontalSlider1->blockSignals(false);
}

void TrackBar::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal);
    if(!m_sig.m_fieldName.isEmpty())
    {
        ui->horizontalSlider1->setDecimals(m_sig.decimalNumber);
        ui->doubleSpinBox->setRange(m_sig.m_minPhyValue,m_sig.m_maxPhyValue);
        ui->doubleSpinBox->setValue(m_sig.defaultValue);
        ui->doubleSpinBox->setDecimals(m_sig.decimalNumber);
    }
    else if(!m_sig.m_sigName.isEmpty())
    {
        if(m_sig.m_maxPhyValue!=0)
        {
            /// @date: 2024.08.26 change by jyq
            /// @brief:此处出现死循环，阻止其信号发射
            auto value = (m_sig.defaultValue/m_sig.m_maxPhyValue)*100;
            ui->horizontalSlider1->blockSignals(true);
            ui->horizontalSlider1->setValue(value);
            ui->horizontalSlider1->blockSignals(false);

            ui->horizontalSlider1->setCurValue(m_sig.defaultValue);
            ui->horizontalSlider1->setDecimals(m_sig.decimalNumber);
        }
        ui->doubleSpinBox->setValue(m_sig.defaultValue);
        ui->doubleSpinBox->setRange(m_sig.m_minPhyValue,m_sig.m_maxPhyValue);
        ui->doubleSpinBox->setDecimals(m_sig.decimalNumber);
        ui->label->setText(m_sig.m_unit);
    }
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
    if(!m_sig.m_fieldName.isEmpty())
        emit sigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
}

void TrackBar::updateAppearanceBySysVar()
{
    if(m_sysVar->m_max!=0)
    {
        auto value = (m_sysVar->value().toDouble()/m_sysVar->m_max.toDouble())*100;
        ui->horizontalSlider1->blockSignals(true);
        ui->horizontalSlider1->setValue(value);
        ui->horizontalSlider1->setCurValue(m_sysVar->value().toDouble());
        ui->horizontalSlider1->blockSignals(false);
    }

    ui->horizontalSlider1->setMinimum(m_sysVar->m_min.toDouble());
    ui->horizontalSlider1->setMaximum(m_sysVar->m_max.toDouble());

    ui->horizontalSlider1->setDecimals(6);
    ui->doubleSpinBox->setValue(m_sysVar->value().toDouble());
    ui->doubleSpinBox->setRange(m_sysVar->m_min.toDouble(),m_sysVar->m_max.toDouble());
    ui->doubleSpinBox->setDecimals(6);
    //setText(m_sysVar->m_name);
}

void TrackBar::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void TrackBar::setInputValue(const double phyValue)
{
    ui->doubleSpinBox->blockSignals(true);
    ui->doubleSpinBox->setValue(phyValue);
    ui->doubleSpinBox->blockSignals(false);
    if(!m_sig.m_sigName.isEmpty()||!m_sig.m_fieldName.isEmpty())
    {
        double maxSlider=ui->horizontalSlider1->maximum();
        double minSlider=ui->horizontalSlider1->minimum();
        double maxPhy=m_sig.m_maxPhyValue;
        double minPhy=m_sig.m_minPhyValue;
        int value=((phyValue-minPhy)/(maxPhy-minPhy))*(maxSlider-minSlider);
        ui->horizontalSlider1->blockSignals(true);
        ui->horizontalSlider1->setValue(value);
        ui->horizontalSlider1->setCurValue(value);
        ui->horizontalSlider1->blockSignals(false);
    }
    if(m_sysVar!=nullptr)
    {
        double minValue=0;
        double maxValue=0;
        double maxSlider=ui->horizontalSlider1->maximum();
        double minSlider=ui->horizontalSlider1->minimum();
        if(m_sysVar->m_min.type()==QVariant::Type::Invalid)
            return;
        else if(m_sysVar->m_min.type()==QVariant::Type::Double)
        {
            minValue=m_sysVar->m_min.toDouble();
            maxValue=m_sysVar->m_max.toDouble();
        }
        else if(m_sysVar->m_min.type()==QVariant::Type::Bool)
        {
            minValue=m_sysVar->m_min.toBool();
            maxValue=m_sysVar->m_max.toBool();
        }
        else if(m_sysVar->m_min.type()==QVariant::Type::Int)
        {
            minValue=m_sysVar->m_min.toInt();
            maxValue=m_sysVar->m_max.toInt();
        }
        else if(m_sysVar->m_min.type()==QVariant::Type::UInt)
        {
            minValue=m_sysVar->m_min.toUInt();
            maxValue=m_sysVar->m_max.toUInt();
        }
        else
            return;
        ui->horizontalSlider1->blockSignals(true);
        int value=((phyValue-minValue)/(maxValue-minValue))*(maxSlider-minSlider);
        ui->horizontalSlider1->setValue(value);
        ui->horizontalSlider1->setCurValue(value);
        ui->horizontalSlider1->blockSignals(false);
    }
}

void TrackBar::initForm()
{
    FlatUI::Instance()->setSliderQss(ui->horizontalSlider1, 8, "#505050", "#1ABC9C", "#1ABC9C");
    ui->horizontalSlider1->setBackground("#1ABC9C");
    ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Bottom);

    QFont font;
    font.setPixelSize(20);
    ui->horizontalSlider1->setValue(20);
    ui->horizontalSlider1->setFont(font);
}

void TrackBar::on_horizontalSlider1_valueChanged(int value)
{
    double trueValue{0};
    if(!m_sig.m_sigName.isEmpty()||!m_sig.m_fieldName.isEmpty())
    {
        if((ui->horizontalSlider1->maximum()-(double)ui->horizontalSlider1->minimum())*(m_sig.m_maxPhyValue-m_sig.m_minPhyValue)==0)
            return;
        trueValue=(((double)value)/((double)ui->horizontalSlider1->maximum()-(double)ui->horizontalSlider1->minimum()))*(m_sig.m_maxPhyValue-m_sig.m_minPhyValue)+m_sig.m_minPhyValue;
    }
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
                para.phyValue=trueValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(trueValue));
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
                para.phyValue=trueValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(trueValue));
            }
        }
        else if(m_sig.m_vname.contains("FlexRay"))
        {
            auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,m_sig.m_vname));
            if(isArxml)
            {
                auto arxmlLib=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlLib(m_sig.m_vname.toUtf8().data());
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
                para.phyValue=trueValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(trueValue));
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
                para.phyValue=trueValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(trueValue));
            }
        }
        else
        {
            qDebug()<<"Not correct protocol!";
            return;
        }
        displayRealValue(trueValue);
    }
    else if(!m_sig.m_fieldName.isEmpty())
    {
        if(!m_sig.m_cpp)
            return;
        auto compumethod=m_sig.m_cpp->computhed;
        if(!compumethod)
            return;
        PanelNeedPara para;
        para.chnName=m_sig.m_vname;
        para.sigName=m_sig.m_pathName;
        para.phyValue=trueValue;
        para.pPanelControl=this;
        QVariant inValue=QVariant::fromValue(&para);
        emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
        SomeIPElement element(m_sig.m_cpp->type,trueValue);
        compumethod->convertPhysicalToRaw(element);
        ElementValue eleValue;
        setElementValue(eleValue,m_sig.m_cpp,getVariantValue(element.getValue()));
        emit sigValueChanged(m_sig.m_serviceId,m_sig.m_fileName,m_sig.m_pathName,m_sig.m_fieldName,eleValue,m_sig.m_instanceName);
        ui->horizontalSlider1->setCurValue(trueValue);
        ui->doubleSpinBox->blockSignals(true);
        ui->doubleSpinBox->setValue(trueValue);
        ui->doubleSpinBox->blockSignals(false);
    }
    else if(m_sysVar!=nullptr)
    {
        if(!m_isRunningMode)
        {
            return;
        }
        ui->doubleSpinBox->blockSignals(true);
        ui->doubleSpinBox->setValue(value);
        ui->horizontalSlider1->setCurValue(value);
        ui->doubleSpinBox->blockSignals(false);
        m_sysVar->setValue(value,this);
    }
}

void TrackBar::on_doubleSpinBox_valueChanged(double trueValue)
{
    if((ui->doubleSpinBox->maximum()-ui->doubleSpinBox->minimum())==0)
        return;
    ui->horizontalSlider1->blockSignals(true);
    ui->horizontalSlider1->setCurValue(trueValue);
    ui->horizontalSlider1->setValue(qRound(((trueValue-ui->doubleSpinBox->minimum()))/(ui->doubleSpinBox->maximum()-ui->doubleSpinBox->minimum())*100));
    ui->horizontalSlider1->blockSignals(false);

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
                para.phyValue=trueValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(trueValue));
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
                para.phyValue=trueValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(trueValue));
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
                para.phyValue=trueValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(trueValue));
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
                para.phyValue=trueValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(trueValue));
            }
        }
        else
        {
            qDebug()<<"Not correct protocol!";
            return;
        }
        displayRealValue(trueValue);
    }
    else if(!m_sig.m_fieldName.isEmpty())
    {
        if(!m_sig.m_cpp)
            return;
        auto compumethod=m_sig.m_cpp->computhed;
        if(!compumethod)
            return;
        PanelNeedPara para;
        para.chnName=m_sig.m_vname;
        para.sigName=m_sig.m_pathName;
        para.phyValue=trueValue;
        para.pPanelControl=this;
        QVariant inValue=QVariant::fromValue(&para);
        emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
        SomeIPElement element(m_sig.m_cpp->type,trueValue);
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
        m_sysVar->setValue(trueValue,this);
    }
}
