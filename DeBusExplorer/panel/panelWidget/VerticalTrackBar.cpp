#include"lasaLog.h"
#include "VerticalTrackBar.h"
#include "ui_VerticalTrackBar.h"
#include "TrackBarFlatUI.h"
#include"lasaLog.h"
#include"globalconstants.h"
#include"someiphelp.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"
#include<QSizePolicy>
#include<QDir>
#include<QSettings>

int VerticalTrackBar::sm_widgetCount=-1;
VerticalTrackBar::VerticalTrackBar(QWidget *parent) : PanelWidgetBase(parent), ui(new Ui::VerticalTrackBar)
{
    ui->setupUi(this);
    this->initForm();
    ++sm_widgetCount;
    auto name=tr("VerticalTrackBar")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::VerticalTrackBar,selectContinuous,component::SendData);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->label_text->setCursor(Qt::ArrowCursor);
    ui->horizontalSlider1->setCursor(Qt::ArrowCursor);
    ui->doubleSpinBox->setValue(0.0);
    ui->horizontalSlider1->setValue(0);
    ui->horizontalSlider1->setMaximum(100);
    ui->horizontalSlider1->setMinimum(0);
    ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Left);
}

VerticalTrackBar::~VerticalTrackBar()
{
    delete ui;
}

void VerticalTrackBar::setText(const QString &text)
{
    ui->label_text->setText(text);
    PanelWidgetBase::setText(text);
}

void VerticalTrackBar::setTextColor(const QColor &color)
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

void VerticalTrackBar::setTextFont(const QFont &font)
{
    ui->label_text->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void VerticalTrackBar::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    auto orientation{attri->getAttriValue("orientation").toInt()};
    if(orientation==2)
    {
        ui->horizontalSlider1->setOrientation(Qt::Vertical);
        ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Left);
        ui->horizontalSlider1->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Expanding);

    }
    ui->horizontalSlider1->setValue(attri->getAttriValue("curValue").toInt());
}

void VerticalTrackBar::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("curValue",ui->horizontalSlider1->value());
}

void VerticalTrackBar::saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName)
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName, parentModuleName);
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    settings.beginGroup(customComponentName);
    settings.setValue("curValue",ui->horizontalSlider1->value());
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
}

void VerticalTrackBar::loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName)
{
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    auto componentList{settings.value("panelComponentList").toStringList()};
    if(!componentList.contains(customComponentName))
    {
        return;
    }
    settings.beginGroup(customComponentName);
    //基本参数
    ui->horizontalSlider1->setValue(settings.value("curValue").toInt());
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
    repaint();
    PanelWidgetBase::loadCustomComponentPara(customComponentName, parentModuleName);
}


void VerticalTrackBar::copyControl(PanelWidgetBase *control)
{
    this->m_sig = dynamic_cast<VerticalTrackBar*>(control)->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setText(dynamic_cast<VerticalTrackBar*>(control)->getText());
    this->setTextColor(dynamic_cast<VerticalTrackBar*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<VerticalTrackBar*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<VerticalTrackBar*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void VerticalTrackBar::refreshSomeIpData()
{
    double phyvalue{m_sig.m_cpp->getPhyValue().getValueNum()};
    ui->doubleSpinBox->blockSignals(true);
    ui->doubleSpinBox->setValue(phyvalue);
    ui->doubleSpinBox->blockSignals(false);

    ui->horizontalSlider1->blockSignals(true);
    if(!m_sig.m_sigName.isEmpty()||!m_sig.m_fieldName.isEmpty())
    {
        double maxSlider=ui->horizontalSlider1->maximum();
        double minSlider=ui->horizontalSlider1->minimum();
        double maxPhy=m_sig.m_maxPhyValue;
        double minPhy=m_sig.m_minPhyValue;
        int value=((phyvalue-minPhy)/(maxPhy-minPhy))*(maxSlider-minSlider);
        ui->horizontalSlider1->setValue(value);
        ui->horizontalSlider1->setCurValue(phyvalue);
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
        int value=((phyvalue-minValue)/(maxValue-minValue))*(maxSlider-minSlider);
        ui->horizontalSlider1->setValue(value);
        ui->horizontalSlider1->setCurValue(phyvalue);
        ui->horizontalSlider1->blockSignals(false);
    }
}

void VerticalTrackBar::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal);
    if(!m_sig.m_sigName.isEmpty())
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
        ui->horizontalSlider1->setUnit(m_sig.m_unit);
        ui->doubleSpinBox->setValue(m_sig.defaultValue);
        ui->doubleSpinBox->setRange(m_sig.m_minPhyValue,m_sig.m_maxPhyValue);
        ui->doubleSpinBox->setDecimals(m_sig.decimalNumber);
        ui->label->setText(m_sig.m_unit);
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
    }

    if(!m_sig.m_fieldName.isEmpty())
    {
        ui->doubleSpinBox->setRange(m_sig.m_minPhyValue,m_sig.m_maxPhyValue);
        ui->doubleSpinBox->setValue(m_sig.defaultValue);
        ui->doubleSpinBox->setDecimals(m_sig.decimalNumber);
        emit someIpSigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
    }
}

void VerticalTrackBar::updateAppearanceBySysVar()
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

void VerticalTrackBar::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void VerticalTrackBar::setInputValue(const unsigned long long rawvalue)
{
    double phyValue{calculatePhysicalValueFromRawvalue(rawvalue)};
    ui->doubleSpinBox->blockSignals(true);
    ui->doubleSpinBox->setValue(phyValue);
    ui->doubleSpinBox->blockSignals(false);

    ui->horizontalSlider1->blockSignals(true);
    if(!m_sig.m_sigName.isEmpty()||!m_sig.m_fieldName.isEmpty())
    {
        double maxSlider=ui->horizontalSlider1->maximum();
        double minSlider=ui->horizontalSlider1->minimum();
        double maxPhy=m_sig.m_maxPhyValue;
        double minPhy=m_sig.m_minPhyValue;
        int value=((phyValue-minPhy)/(maxPhy-minPhy))*(maxSlider-minSlider);
        ui->horizontalSlider1->setValue(value);
        ui->horizontalSlider1->setCurValue(phyValue);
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
        int value=((phyValue-minValue)/(maxValue-minValue))*(maxSlider-minSlider);
        ui->horizontalSlider1->setValue(value);
        ui->horizontalSlider1->setCurValue(phyValue);
        ui->horizontalSlider1->blockSignals(false);
    }
}

void VerticalTrackBar::initForm()
{
    FlatUI::Instance()->setSliderQss(ui->horizontalSlider1, 8, "#505050", "#1ABC9C", "#1ABC9C");
    ui->horizontalSlider1->setBackground("#1ABC9C");
    ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Bottom);

    QFont font;
    font.setPixelSize(20);
    ui->horizontalSlider1->setValue(20);
    ui->horizontalSlider1->setFont(font);
}

void VerticalTrackBar::on_horizontalSlider1_valueChanged(int value)
{
    double phyvalue{(double)value};
    if(!m_sig.m_sigName.isEmpty()||!m_sig.m_fieldName.isEmpty())
    {
        if((ui->horizontalSlider1->maximum()-ui->horizontalSlider1->minimum())*(m_sig.m_maxPhyValue-m_sig.m_minPhyValue)==0)
                return;
        phyvalue=(((double)value)/((double)ui->horizontalSlider1->maximum()-(double)ui->horizontalSlider1->minimum()))*(m_sig.m_maxPhyValue-m_sig.m_minPhyValue)+m_sig.m_minPhyValue;
    }
//    if(m_sysVar!=nullptr)
//    {
//        double minValue=0;
//        double maxValue=0;
//        if(m_sysVar->m_min.type()==QVariant::Type::Invalid)
//            return;
//        else if(m_sysVar->m_min.type()==QVariant::Type::Double)
//        {
//            minValue=m_sysVar->m_min.toDouble();
//            maxValue=m_sysVar->m_max.toDouble();
//        }
//        else if(m_sysVar->m_min.type()==QVariant::Type::Bool)
//        {
//            minValue=m_sysVar->m_min.toBool();
//            maxValue=m_sysVar->m_max.toBool();
//        }
//        else if(m_sysVar->m_min.type()==QVariant::Type::Int)
//        {
//            minValue=m_sysVar->m_min.toInt();
//            maxValue=m_sysVar->m_max.toInt();
//        }
//        else if(m_sysVar->m_min.type()==QVariant::Type::UInt)
//        {
//            minValue=m_sysVar->m_min.toUInt();
//            maxValue=m_sysVar->m_max.toUInt();
//        }
//        else
//            return;
//        phyvalue=(((double)value)/((double)ui->horizontalSlider1->maximum()-(double)ui->horizontalSlider1->minimum()))*(maxValue-minValue)+minValue;
//    }
    unsigned long long rawvalue{0};
    if (!m_sig.m_sigName.isEmpty())
    {
        if(m_sig.m_vname.contains("CAN"))
        {
            auto isloadArxml{AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,m_sig.m_vname))};
            if (isloadArxml)
            {
                auto handle{AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(m_sig.m_vname)};
                if (!handle) return;
                auto signal{handle->getCanSignalByName(m_sig.m_sigName.toUtf8().data())};
                if (!signal) return;
                rawvalue = signal->convertPhysicalToRaw(phyvalue);
            }
            else
            {
                auto network{AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname)};
                if (!network) return;
                auto signal{network->findSignalByName(m_sig.m_sigName)};
                if (!signal) return;
                rawvalue = signal->physicalToRawValue(phyvalue);
            }

        }
        else if(m_sig.m_vname.contains("FlexRay")){
            auto isloadArxml{AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,m_sig.m_vname))};
            if (isloadArxml)
            {
                auto handle{AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(m_sig.m_vname)};
                if (!handle) return;
                auto signal{handle->getFlexraySignalByName(m_sig.m_sigName.toUtf8().data())};
                if (!signal) return;
                rawvalue = signal->convertPhysicalToRaw(phyvalue);
            }
            else
            {
                auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_sig.m_vname);
                if( !network) return;
                auto signal = network->findSignalByName(m_sig.m_sigName);
                if( !signal) return;
                rawvalue = signal->physicalToRawValue(phyvalue);
            }
        }
        else
        {
            qDebug()<<"Not correct protocol!";
            return;
        }
        emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(phyvalue));
        PanelNeedPara para;
        para.rawvalue=rawvalue;
        para.chnName=m_sig.m_vname;
        para.sigName=m_sig.m_sigName;
        para.msgId=m_sig.m_msgId;
        para.pPanelControl=this;
        QVariant inValue=QVariant::fromValue(&para);
        emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
    }
    else if(!m_sig.m_fieldName.isEmpty())
    {
        sendSomeIpValue(phyvalue);
    }
    else if(m_sysVar!=nullptr)
    {
        m_sysVar->setValue(value,this);
    }
    ui->doubleSpinBox->blockSignals(true);
    ui->doubleSpinBox->setValue(phyvalue);
    ui->horizontalSlider1->setCurValue(phyvalue);
    ui->doubleSpinBox->blockSignals(false);
}

void VerticalTrackBar::on_doubleSpinBox_valueChanged(double trueValue)
{
    if((ui->doubleSpinBox->maximum()-ui->doubleSpinBox->minimum())==0)
        return;
    double phyvalue{trueValue};
    unsigned long long rawvalue{0};
    if (!m_sig.m_sigName.isEmpty())
    {
        if(m_sig.m_vname.contains("CAN"))
        {
            auto isloadArxml{AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,m_sig.m_vname))};
            if (isloadArxml)
            {
                auto handle{AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(m_sig.m_vname)};
                if (!handle) return;
                auto signal{handle->getCanSignalByName(m_sig.m_sigName.toUtf8().data())};
                if (!signal) return;
                rawvalue = signal->convertPhysicalToRaw(phyvalue);
            }
            else
            {
                auto network{AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname)};
                if (!network) return;
                auto signal{network->findSignalByName(m_sig.m_sigName)};
                if (!signal) return;
                rawvalue = signal->physicalToRawValue(phyvalue);
            }

        }
        else if(m_sig.m_vname.contains("FlexRay")){
            auto isloadArxml{AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,m_sig.m_vname))};
            if (isloadArxml)
            {
                auto handle{AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(m_sig.m_vname)};
                if (!handle) return;
                auto signal{handle->getFlexraySignalByName(m_sig.m_sigName.toUtf8().data())};
                if (!signal) return;
                rawvalue = signal->convertPhysicalToRaw(phyvalue);
            }
            else
            {
                auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_sig.m_vname);
                if( !network) return;
                auto signal = network->findSignalByName(m_sig.m_sigName);
                if( !signal) return;
                rawvalue = signal->physicalToRawValue(phyvalue);
            }
        }
        else
        {
            qDebug()<<"Not correct protocol!";
            return;
        }
        emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(phyvalue));
        PanelNeedPara para;
        para.rawvalue=rawvalue;
        para.chnName=m_sig.m_vname;
        para.sigName=m_sig.m_sigName;
        para.msgId=m_sig.m_msgId;
        para.pPanelControl=this;
        QVariant inValue=QVariant::fromValue(&para);
        emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
    }
    else if(!m_sig.m_fieldName.isEmpty())
    {
        sendSomeIpValue(phyvalue);
    }
    else if(m_sysVar!=nullptr)
    {
        m_sysVar->setValue(trueValue,this);
    }
    ui->horizontalSlider1->blockSignals(true);
    ui->horizontalSlider1->setCurValue(trueValue);
    ui->horizontalSlider1->setValue(qRound(((trueValue-ui->doubleSpinBox->minimum()))/(ui->doubleSpinBox->maximum()-ui->doubleSpinBox->minimum())*100));
    ui->horizontalSlider1->blockSignals(false);
}
