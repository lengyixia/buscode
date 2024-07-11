#include"lasaLog.h"
#include "TrackBar.h"
#include "ui_TrackBar.h"
#include "TrackBarFlatUI.h"
#include"lasaLog.h"

int TrackBar::sm_widgetCount=-1;
TrackBar::TrackBar(QWidget *parent) : PanelWidgetBase(parent), ui(new Ui::TrackBar)
{
    ui->setupUi(this);
    this->initForm();
    ++sm_widgetCount;
    auto name=tr("TrackBar")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);

    setModuleType(ItemType::TrackBar,signalType::signalAll);
    setOrientation(0);//defaul horizontal
    //ui->horizontalSlider1->setCursor(Qt::ArrowCursor);
   // ui->label->setCursor(Qt::ArrowCursor);
}

TrackBar::~TrackBar()
{
    delete ui;
}

void TrackBar::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void TrackBar::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
}

void TrackBar::setOrientation(int orientation)
{
    switch (orientation)
    {
    case 0:
    {
        ui->horizontalSlider1->setOrientation(Qt::Horizontal);
//        ui->horizontalSlider1->setStyleSheet("border:none");
//        auto colorStr=color2String(m_indicatorColor,"RGB");
//        auto qss="QProgressBar::chunk { background-color:"+colorStr+";}";
//        ui->horizontalSlider1->setStyleSheet(qss);
        break;
    }
    case 1:
    {
        ui->horizontalSlider1->setOrientation(Qt::Vertical);
//        ui->horizontalSlider1->setStyleSheet("border:none");
//        auto colorStr=color2String(m_indicatorColor,"RGB");
//        auto qss="QProgressBar::chunk { background-color:"+colorStr+";}";
//        ui->horizontalSlider1->setStyleSheet(qss);
        break;
    }
    default:
    {
        sawarn<<"unknow type";
    }
    }
}

void TrackBar::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    setOrientation( attri->getAttriValue("orientation").toInt());
    ui->horizontalSlider1->setValue(attri->getAttriValue("curValue").toInt());
}

void TrackBar::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("orientation",m_orientation);
    attri->setAttribute("curValue",ui->horizontalSlider1->value());
}

void TrackBar::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->editEnum(tr("Orientation"),tr("Horizontal"),m_orientationMap);
}

void TrackBar::updateAppearanceBySignal(const signalInfo &signal)
{
    ui->horizontalSlider1->setRange(signal.m_minPhyValue,signal.m_maxPhyValue);
    ui->horizontalSlider1->setValue(signal.defaultValue);
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void TrackBar::setvalue(const SigValueInfo &value)
{
    //ui->horizontalSlider1->setValue(value.phyValue);
}

void TrackBar::initForm()
{
    FlatUI::Instance()->setSliderQss(ui->horizontalSlider1, 8, "#505050", "#1ABC9C", "#1ABC9C");
    ui->horizontalSlider1->setBackground("#1ABC9C");
    ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Bottom);

    QFont font;
    font.setPixelSize(20);
    ui->horizontalSlider1->setValue(20);
}

void TrackBar::on_horizontalSlider1_valueChanged(int value)
{
    sabug<<"value:"<<value;
    sabug<<m_sig.m_sigName;
    if(!m_sig.m_sigName.isEmpty())
    {
        emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value,10)) ;
    }
}
