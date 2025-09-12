#include "ProgressBar.h"
#include "ui_ProgressBar.h"
#include"lasaLog.h"
#include"globalconstants.h"
#include<QMenu>
#include<QMouseEvent>
#include<QDir>
#include<QSettings>
int ProgressBar::sm_widgetCount=-1;
ProgressBar::ProgressBar(QWidget *parent) :PanelWidgetBase(parent),
    ui(new Ui::ProgressBar)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("ProgressBar")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);

    setModuleType(ItemType::ProgressBar,signalType::signalAll,component::Display);
    setOrientation(0);//defaul horizontal
    ui->progressBar->setCursor(Qt::ArrowCursor);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->progressBar->setStyleSheet("border:none");
    auto colorStr=color2rgb(m_indicatorColor,"RGB");
    auto qss="QProgressBar::chunk { background-color:"+colorStr+";}";
    ui->progressBar->setStyleSheet(qss);
    ui->progressBar->setRange(0,100);
}

ProgressBar::~ProgressBar()
{
    delete ui;
}

void ProgressBar::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void ProgressBar::setTextColor(const QColor &color)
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

void ProgressBar::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}


void ProgressBar::setValuePos(int alignment)
{
    //    switch (alignment)
    //    {
    //    case 0:
    //    {
    //        //ui->progressBar->setAlignment(Qt::AlignRight);
    //        ui->progressBar->setStyleSheet("border:none");
    //        ui->progressBar->setStyleSheet("text-align: top;");

    //        break;
    //    }
    //    case 1:
    //    {
    //        //ui->progressBar->setAlignment(Qt::AlignHCenter);
    //        ui->progressBar->setStyleSheet("border:none");
    //        ui->progressBar->setStyleSheet("text-align: right;");

    //        break;
    //    }
    //    case 2:
    //    {
    //        //ui->progressBar->setAlignment(Qt::AlignHCenter);
    //        ui->progressBar->setStyleSheet("border:none");
    //        ui->progressBar->setStyleSheet("text-align: bottom;");
    //        break;
    //    }
    //    default:
    //    {
    //        sawarn<<"unknow type";
    //    }
    //    }
}

int ProgressBar::getValuePos() const
{
    return  ui->progressBar->alignment();
}

void ProgressBar::setOrientation(int orientation)
{
    m_orientation=orientation;
    switch (orientation)
    {
    case 0:
    {
        if(ui->progressBar->orientation()==Qt::Horizontal)
            return;
        auto rect=this->rect();
        ui->progressBar->setOrientation(Qt::Horizontal);
        this->resize(rect.height(),rect.width());
        break;
    }
    case 1:
    {
        if(ui->progressBar->orientation()==Qt::Vertical)
            return;
        auto rect=this->rect();
        ui->progressBar->setOrientation(Qt::Vertical);
        this->resize(rect.height(),rect.width());
        break;
    }
    default:
    {
        sawarn<<"unknow type";
    }
    }
}

int ProgressBar::getOrientation() const
{
    return m_orientation;
}

void ProgressBar::setFormat(const int &place)
{
    if(place==0)
    {
        ui->progressBar->setFormat("%p%");
    }
    else
    {
        auto preValue{ui->progressBar->value()};
        ui->progressBar->setFormat(QString("%1").arg(QString::number(preValue,'f',place)));
    }
    m_decimalPlace=place;
    ui->progressBar->update();
}

int ProgressBar::getFormat() const
{
    return m_decimalPlace;
}

void ProgressBar::setIndicatorColor(const QColor &color)
{
    auto colorStr=color2rgb(color,"RGB");
    auto qss="QProgressBar::chunk { background-color:"+colorStr+";}";
    ui->progressBar->setStyleSheet(qss);
    //    ui->progressBar->setBackgroundRole(QPalette::Window);
    //    auto palette=ui->progressBar->palette();
    //    palette.setBrush(QPalette::Window,color);
    //    palette.setColor(QPalette::Window,color);
    //    ui->progressBar->setPalette(palette);
    //    ui->progressBar->repaint();
    m_indicatorColor=color;
}

QColor ProgressBar::getIndicatorColor() const
{
    return m_indicatorColor;
}

void ProgressBar::loadCfg(const PAttriArray &attri)
{    
    setOrientation( attri->getAttriValue("orientation").toInt());
    setFormat( attri->getAttriValue("decimalPlace").toInt());
    m_indicatorColor.setRgb(attri->getAttriValue("indicatorColor").toInt());
    setIndicatorColor(m_indicatorColor);
    ui->progressBar->setValue(attri->getAttriValue("curValue").toInt());
    PanelWidgetBase::loadCfg(attri);
}

void ProgressBar::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("orientation",m_orientation);
    attri->setAttribute("decimalPlace",m_decimalPlace);
    attri->setAttribute("indicatorColor",m_indicatorColor.rgb());
    attri->setAttribute("curValue",ui->progressBar->value());
}

void ProgressBar::copyControl(PanelWidgetBase *control)
{
    this->setOrientation(dynamic_cast<ProgressBar*>(control)->getOrientation());
    this->setFormat(dynamic_cast<ProgressBar*>(control)->getFormat());
    this->setIndicatorColor(dynamic_cast<ProgressBar*>(control)->getIndicatorColor());
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setText(dynamic_cast<ProgressBar*>(control)->getText());
    this->setTextColor(dynamic_cast<ProgressBar*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<ProgressBar*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<ProgressBar*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

void ProgressBar::saveCustomComponentPara(const QString &customComponentName)
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName);
    const QString fileName = QDir::homePath() + "/AppData/Local/SapaProject/"+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    settings.beginGroup(customComponentName);
    settings.setValue("orientation",m_orientation);
    settings.setValue("decimalPlace",m_decimalPlace);
    settings.setValue("indicatorColor",m_indicatorColor.rgb());
    settings.setValue("curValue",ui->progressBar->value());
    settings.endGroup();
}

void ProgressBar::loadCustomComponentPara(const QString &customComponentName)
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
    setOrientation( settings.value("orientation",0).toInt());
    setFormat( settings.value("decimalPlace",0).toInt());
    m_indicatorColor.setRgb(settings.value("indicatorColor",QColor{0,150,0}).toInt());
    setIndicatorColor(m_indicatorColor);
    ui->progressBar->setValue(settings.value("curValue",60).toInt());
    settings.endGroup();
    PanelWidgetBase::loadCustomComponentPara(customComponentName);
}

void ProgressBar::setCurrentValue(const int &currentValue)
{
    uint barvalue=double(currentValue-m_sig.m_minPhyValue)/double(m_sig.m_maxPhyValue-m_sig.m_minPhyValue)*100;
    ui->progressBar->setValue(barvalue);
}

void ProgressBar::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));

    if(ui->progressBar->orientation()==Qt::Horizontal)
    {

        editor->editEnum("Orientation",tr("Orientation"),tr("Horizontal"),m_orientationMap);
    }
    else
    {
        editor->editEnum("Orientation",tr("Orientation"),tr("Vertical"),m_orientationMap);
    }
    editor->editEnum("Format",tr("Format"),m_formatMap.key(m_decimalPlace),m_formatMap);
    editor->editColor("IndicatorColor",tr("Indicator Color"),m_indicatorColor);
//     editor->editInt("CurrentValue",tr("Current Value"),ui->progressBar->value(),1,ui->progressBar->minimum(),ui->progressBar->maximum());

}

void ProgressBar::updateAppearanceBySignal(const signalInfo &signal)
{
    uint value=double(signal.defaultValue-signal.m_minPhyValue)/double(signal.m_maxPhyValue-signal.m_minPhyValue)*100;
    ui->progressBar->setValue(value);
    if(!m_sig.m_fieldName.isEmpty())
    {
        emit sigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
    }
}

void ProgressBar::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
    ui->progressBar->setRange(m_sysVar->m_min.toDouble(),m_sysVar->m_max.toDouble());
    ui->progressBar->setValue(m_sysVar->initialValue().toDouble());
}

void ProgressBar::setvalue(const SigValueInfo &value)
{
    uint barvalue=double(value.phyValue-m_sig.m_minPhyValue)/double(m_sig.m_maxPhyValue-m_sig.m_minPhyValue)*100;
    ui->progressBar->setValue(barvalue);
    if(m_decimalPlace!=0)
    {
     ui->progressBar->setFormat(QString("%1").arg(QString::number(value.phyValue,'f',m_decimalPlace))+value.unit);
    }
}

void ProgressBar::setSomeipvalue(const double val)
{
    uint barvalue=double(val-m_sig.m_minPhyValue)/double(m_sig.m_maxPhyValue-m_sig.m_minPhyValue)*100;
    ui->progressBar->setValue(barvalue);
    if(m_decimalPlace!=0)
    {
     ui->progressBar->setFormat(QString("%1").arg(QString::number(val,'f',m_decimalPlace)));
    }
}

void ProgressBar::refreshBySysVar()
{
    ui->progressBar->setValue(m_sysVar->value().toDouble());
    if(m_decimalPlace!=0)
    {
     ui->progressBar->setFormat(QString("%1").arg(QString::number(m_sysVar->value().toDouble(),'f',m_decimalPlace)));
    }
}

void ProgressBar::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

//QString ProgressBar::color2rgb(const QColor &color, const QString &colorFormat)
//{
//    if (colorFormat == "RGBA")
//    {
//        return QString("rgba(%1,%2,%3,%4)")
//                .arg(color.red())
//                .arg(color.green())
//                .arg(color.blue())
//                .arg(color.alpha());
//    }
//    else if (colorFormat == "RGB")
//    {
//        return QString("rgb(%1,%2,%3)")
//                .arg(color.red())
//                .arg(color.green())
//                .arg(color.blue());
//    }
//    return color.name();
//}



