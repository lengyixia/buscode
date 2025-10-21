#include "doublespinbox.h"
#include "ui_doublespinbox.h"
#include "someiphelp.h"
#include "arxmlhandle.h"
#include "arxmllib.h"

int DoubleSpinBox::sm_widgetCount=-1;
DoubleSpinBox::DoubleSpinBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::DoubleSpinBox)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=(tr("SpinBox")+QString::number(sm_widgetCount));
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::SpinBox,signalType::signalAll,component::SendData);
    ui->doubleSpinBox->installEventFilter(this);

    ui->doubleSpinBox->setCursor(Qt::ArrowCursor);
}

DoubleSpinBox::~DoubleSpinBox()
{
    delete ui;
}

void DoubleSpinBox::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void DoubleSpinBox::setTextColor(const QColor &color)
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

QColor DoubleSpinBox::getTextColor() const
{
    return PanelWidgetBase::getTextColor();
}

QColor DoubleSpinBox::getBackgroundColor() const
{
    return m_backgroundColor;
}

QFont DoubleSpinBox::getTextFont() const
{
    return ui->label->font();
}

void DoubleSpinBox::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void DoubleSpinBox::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_SingleStep = attri->getAttriValue("singleStep").toDouble();
    m_currentValue = attri->getAttriValue("currentValue").toDouble();
    m_digit = attri->getAttriValue("Mdigit").toInt();
    ui->doubleSpinBox->setSingleStep(m_SingleStep);
    if(m_currentValue != m_sig.defaultValue)
        ui->doubleSpinBox->setValue(m_currentValue);
    else
        ui->doubleSpinBox->setValue(m_sig.defaultValue);
}

void DoubleSpinBox::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("currentValue",m_currentValue);
    attri->setAttribute("singleStep",m_SingleStep);
    attri->setAttribute("Mdigit",m_digit);
}

int DoubleSpinBox::getDecimalPlaces(double factor) const
{
    // 将 double 转换为字符串
    std::ostringstream out;
    out << std::setprecision(16) << factor; // 设定精度为16位
    std::string factorStr = out.str();

    // 找到小数点的位置
    size_t decimalPos = factorStr.find('.');
    if (decimalPos == std::string::npos) {
        // 如果没有小数点，返回 0
        return 0;
    }

    // 计算小数点后面的位数
    size_t decimalPlaces = factorStr.length() - decimalPos - 1;

    // 去掉末尾的零
    while (factorStr.back() == '0') {
        factorStr.pop_back();
        decimalPlaces--;
    }

    return decimalPlaces;
}

void DoubleSpinBox::displayRealValue(double trueValue)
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
        auto phyvalue=signal->convertRawToPhysical((long long)rawvalue);  //去除末尾小数点进行转换
        ui->doubleSpinBox->blockSignals(true);
        ui->doubleSpinBox->setValue(phyvalue);
        ui->doubleSpinBox->blockSignals(false);
        m_currentValue = phyvalue;
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
        if(!network) return;
        auto sig = network->findSignalByName(m_sig.m_sigName);
        if(!sig) return;
        auto rawvalue = sig->physicalToRawValue(trueValue);
        auto phyvalue = sig->rawToPhysicalValue((long long)rawvalue);  //去除末尾小数点进行转换
        ui->doubleSpinBox->blockSignals(true);
        ui->doubleSpinBox->setValue(phyvalue);
        ui->doubleSpinBox->blockSignals(false);
        m_currentValue = phyvalue;
    }
}

void DoubleSpinBox::copyControl(PanelWidgetBase *control)
{
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty()||!this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setSingleStep(dynamic_cast<DoubleSpinBox*>(control)->getSingleStep());
   // this->setMaximumValue(dynamic_cast<DoubleSpinBox*>(control)->getMaximumValue());
    //this->setMininumValue(dynamic_cast<DoubleSpinBox*>(control)->getMininumValue());
    this->setDigit(dynamic_cast<DoubleSpinBox*>(control)->getDigit());
    this->setText(dynamic_cast<DoubleSpinBox*>(control)->getText());
    this->setTextColor(dynamic_cast<DoubleSpinBox*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<DoubleSpinBox*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<DoubleSpinBox*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void DoubleSpinBox::setSomeipvalue(const double val)
{
    SomeIPElement element(m_sig.m_cpp->type,val);
    auto compumethod=m_sig.m_cpp->computhed;
    compumethod->convertRawToPhysical(element);
    double phyValue=getVariantValue(element.getValue());
    ui->doubleSpinBox->blockSignals(true);
    ui->doubleSpinBox->setValue(phyValue);
    ui->doubleSpinBox->blockSignals(false);
    m_currentValue = phyValue;
}

void DoubleSpinBox::setSingleStep(double SingleStep)
{
    m_SingleStep = SingleStep;
    ui->doubleSpinBox->setSingleStep(m_SingleStep);
}

void DoubleSpinBox::setMaximumValue(double MaxinumValue)
{
    m_MaximumValue = MaxinumValue;
    ui->doubleSpinBox->setMaximum(m_MaximumValue);
}

void DoubleSpinBox::setMininumValue(double MinimumValue)
{
    m_MinimumValue = MinimumValue;
    ui->doubleSpinBox->setMinimum(m_MinimumValue);
}

void DoubleSpinBox::setDigit(int digit)
{
    m_digit = digit;
    ui->doubleSpinBox->setDecimals(m_digit);
}

void DoubleSpinBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    if(m_sig.m_sigName.isEmpty())
    {
        editor->insertSplitLine(tr("Module Setting"));
        editor->editDouble("SingleStep",tr("Single Step"),m_SingleStep);
        editor->editDouble("MaximumValue",tr("Maximum Value"),m_sig.m_maxPhyValue,m_SingleStep);
        editor->editDouble("MinimumValue",tr("Minimum Value"),m_sig.m_minPhyValue,m_SingleStep);
    }else
    {
        if(m_sig.type == signalType::signalDiscrete)
        {
            m_SingleStep = m_SingleStep > 1 ? m_SingleStep : 1;
            auto factorDecimalPlaces = getDecimalPlaces(m_sig.defaultValue);
            m_digit = factorDecimalPlaces > m_digit ? factorDecimalPlaces : m_digit;
        }
        else
        {
            m_SingleStep = m_SingleStep > 0.1 ? m_SingleStep : 0.1;
            auto factorDecimalPlaces = getDecimalPlaces(m_sig.defaultValue);
            m_digit = factorDecimalPlaces > m_digit ? factorDecimalPlaces : m_digit;
        }
        editor->insertSplitLine(tr("Module Setting"));
        editor->editDouble("SingleStep",tr("Single Step"),m_SingleStep,m_SingleStep);
        editor->editInt("Effective decimal places",tr("Effective decimal places"),m_digit);
        editor->editDouble("MaximumValue",tr("Maximum Value"),m_sig.m_maxPhyValue > m_MaximumValue ? m_sig.m_maxPhyValue : m_MaximumValue,m_SingleStep);
        editor->editDouble("MinimumValue",tr("Minimum Value"),m_sig.m_minPhyValue < m_MinimumValue ? m_sig.m_minPhyValue : m_MinimumValue,m_SingleStep);
        ui->doubleSpinBox->setSingleStep(m_SingleStep);
        ui->doubleSpinBox->setMaximum(m_sig.m_maxPhyValue > m_MaximumValue ? m_sig.m_maxPhyValue : m_MaximumValue);
        ui->doubleSpinBox->setMinimum(m_sig.m_minPhyValue < m_MinimumValue ? m_sig.m_minPhyValue : m_MinimumValue);
        ui->doubleSpinBox->setDecimals(m_digit);
    }
}

void DoubleSpinBox::customInstallFilter(bool install)
{
    Q_UNUSED(install)
}

void DoubleSpinBox::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void DoubleSpinBox::setInputValue(const double phyValue)
{
    ui->doubleSpinBox->blockSignals(true);
    ui->doubleSpinBox->setValue(phyValue);
    ui->doubleSpinBox->blockSignals(false);
    m_currentValue = phyValue;
}

bool DoubleSpinBox::eventFilter(QObject *watched, QEvent *event)
{
    if(event->type()==QEvent::MouseButtonRelease)
        PanelWidgetBase::mouseReleaseEvent((QMouseEvent*)event);
    return watched->event(event);
}

void DoubleSpinBox::on_doubleSpinBox_textChanged(const QString &arg1)
{
    // 使用正则表达式直接匹配数值部分
    QString pattern = "^\\d+\\.?\\d*";
    QRegularExpression re(pattern);
    QRegularExpressionMatch match = re.match(arg1);

    // 如果匹配成功，提取数值部分
    QString numericValue = match.hasMatch() ? match.captured(0) : arg1;
    m_currentValue=numericValue.toDouble();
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
                para.phyValue=m_currentValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_currentValue));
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
                para.phyValue=m_currentValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_currentValue));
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
                para.phyValue=m_currentValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_currentValue));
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
                para.phyValue=m_currentValue;
                para.pPanelControl=this;
                QVariant inValue=QVariant::fromValue(&para);
                emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
                emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_currentValue));
            }
        }
        else
        {
            qDebug()<<"Not correct protocol!";
            return;
        }
        displayRealValue(m_currentValue);
    }
    if(!m_sig.m_fieldName.isEmpty())
    {
        if(!m_sig.m_cpp)
            return;
        PanelNeedPara para;
        para.phyValue=m_currentValue;
        para.chnName=m_sig.m_vname;
        para.sigName=m_sig.m_pathName;
        para.pPanelControl=this;
        QVariant inValue=QVariant::fromValue(&para);
        emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eventType::ePanelInputControl,inValue);
        auto compumethod = m_sig.m_cpp->computhed;
        if(!compumethod)
            return;
        SomeIPElement element(m_sig.m_cpp->type,m_currentValue);
        compumethod->convertPhysicalToRaw(element);
        ElementValue eleValue;
        setElementValue(eleValue, m_sig.m_cpp,getVariantValue(element.getValue()));
        emit sigValueChanged(m_sig.m_serviceId,m_sig.m_fileName,m_sig.m_pathName,m_sig.m_fieldName,eleValue,m_sig.m_instanceName);
        ui->doubleSpinBox->blockSignals(true);
        ui->doubleSpinBox->setValue(m_currentValue);
        ui->doubleSpinBox->blockSignals(false);
    }
    else if(nullptr!=m_sysVar)
    {
        if(!m_isRunningMode)
        {
            return;
        }
        m_sysVar->setValue(m_currentValue,this);
    }

}

void DoubleSpinBox::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal)

    if(!m_sig.m_sigName.isEmpty())
    {
        if(m_sig.type == signalType::signalDiscrete)
        {
            m_SingleStep = m_SingleStep > 1 ? m_SingleStep : 1;
            auto factorDecimalPlaces = getDecimalPlaces(m_sig.defaultValue);
            m_digit = factorDecimalPlaces > m_digit ? factorDecimalPlaces : m_digit;
        }
        else
        {
            m_SingleStep = m_SingleStep > 0.1 ? m_SingleStep : 0.1;
            auto factorDecimalPlaces = getDecimalPlaces(m_sig.defaultValue);
            m_digit = factorDecimalPlaces > m_digit ? factorDecimalPlaces : m_digit;
        }
        ui->label_2->setText(m_sig.m_unit);
        ui->doubleSpinBox->setMaximum(m_sig.m_maxPhyValue);
        ui->doubleSpinBox->setMinimum(m_sig.m_minPhyValue);
        m_MaximumValue=m_sig.m_maxPhyValue;
        m_MinimumValue=m_sig.m_minPhyValue;
        ui->doubleSpinBox->setDecimals(m_digit);
        ui->doubleSpinBox->setValue(m_sig.defaultValue);
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
    }
    else if(!m_sig.m_fieldName.isEmpty())
    {
        if(m_sig.type == signalType::signalDiscrete)
        {
            m_SingleStep = m_SingleStep > 1 ? m_SingleStep : 1;
            auto factorDecimalPlaces = getDecimalPlaces(m_sig.defaultValue);
            m_digit = factorDecimalPlaces > m_digit ? factorDecimalPlaces : m_digit;
        }
        else
        {
            m_SingleStep = m_SingleStep > 0.1 ? m_SingleStep : 0.1;
            auto factorDecimalPlaces = getDecimalPlaces(m_sig.defaultValue);
            m_digit = factorDecimalPlaces > m_digit ? factorDecimalPlaces : m_digit;
        }

        ui->label_2->setText(m_sig.m_unit);
        ui->doubleSpinBox->setMaximum(m_sig.m_maxPhyValue);
        ui->doubleSpinBox->setMinimum(m_sig.m_minPhyValue);
        m_MaximumValue=m_sig.m_maxPhyValue;
        m_MinimumValue=m_sig.m_minPhyValue;
        ui->doubleSpinBox->setDecimals(m_digit);
        ui->doubleSpinBox->setValue(m_sig.defaultValue);

        emit sigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
    }
    else
    {
        ui->doubleSpinBox->setMaximum(m_MaximumValue);
        ui->doubleSpinBox->setMinimum(m_MinimumValue);
    }
}

void DoubleSpinBox::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
    double m_MaximumValue=m_sysVar->m_max.toDouble();
    double m_MinimumValue=m_sysVar->m_min.toDouble();
    ui->doubleSpinBox->setMaximum(m_MaximumValue);
    ui->doubleSpinBox->setMinimum(m_MinimumValue);
    ui->doubleSpinBox->setValue(m_sysVar->value().toDouble());
}
