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

    setModuleType(ItemType::TrackBar,signalType::signalAll,component::SendData);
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
    if(m_orientation==orientation)
        return;
    m_orientation=orientation;
    switch (orientation)
    {
    case 0:
    {
        auto preHeight=height();
        ui->verticalSlider2->hide();
        ui->horizontalSlider1->show();
        setHeight(30);
        setWidth(preHeight);
        break;
    }
    case 1:
    {
        auto preWidth=width();
        ui->verticalSlider2->show();
        ui->horizontalSlider1->hide();
        setWidth(30);
        setHeight(preWidth);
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
    setOrientation( attri->getAttriValue("orientation").toInt());
    ui->horizontalSlider1->setValue(attri->getAttriValue("curValue").toInt());
    PanelWidgetBase::loadCfg(attri);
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
    editor->insertSplitLine(tr("Module Setting"));
    if(m_orientation==0)
    {
        editor->editEnum(tr("Orientation"),tr("Horizontal"),m_orientationMap);
    }
    else
    {
        editor->editEnum(tr("Orientation"),tr("Vertical"),m_orientationMap);
    }

}

void TrackBar::updateAppearanceBySignal(const signalInfo &signal)
{
    ui->horizontalSlider1->setMaximum((int)signal.m_maxPhyValue);
    ui->verticalSlider2->setMaximum((int)signal.m_maxPhyValue);
    ui->horizontalSlider1->setMaximum((int)signal.m_minPhyValue);
    ui->verticalSlider2->setMaximum((int)signal.m_minPhyValue);
    ui->horizontalSlider1->setRange(signal.m_minPhyValue,signal.m_maxPhyValue);
    ui->horizontalSlider1->setValue(signal.defaultValue);
    ui->horizontalSlider1->setUnit(signal.m_unit);
    ui->verticalSlider2->setRange(signal.m_minPhyValue,signal.m_maxPhyValue);
    ui->verticalSlider2->setValue(signal.defaultValue);
    ui->verticalSlider2->setUnit(signal.m_unit);
    ui->label_value->setText(QString::number((int)signal.defaultValue)+signal.m_unit);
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
    FlatUI::Instance()->setSliderQss(ui->verticalSlider2, 8, "#505050", "#1ABC9C", "#1ABC9C");
    ui->horizontalSlider1->setBackground("#1ABC9C");
    ui->verticalSlider2->setBackground("#1ABC9C");
    ui->horizontalSlider1->setArrowStyle(TrackBarSliderTip::ArrowStyle_Bottom);
    ui->verticalSlider2->setArrowStyle(TrackBarSliderTip::ArrowStyle_Left);

    QFont font;
    font.setPixelSize(20);
    ui->horizontalSlider1->setValue(20);
    ui->horizontalSlider1->setFont(font);
    ui->verticalSlider2->setValue(20);
    ui->verticalSlider2->setFont(font);
    ui->verticalSlider2->hide();
    setHeight(30);
}

void TrackBar::on_horizontalSlider1_valueChanged(int value)
{
    ui->verticalSlider2->setValue(value);
    auto valueStr=QString::number(value);
    valueStr.resize(4,' ');
    ui->label_value->setText(valueStr+m_sig.m_unit);
    if(!m_sig.m_sigName.isEmpty())
    {
        emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value,10)) ;
    }
}

void TrackBar::on_verticalSlider2_valueChanged(int value)
{
    ui->horizontalSlider1->setValue(value);
    auto valueStr=QString::number(value);
    valueStr.resize(4,' ');
    ui->label_value->setText(valueStr+m_sig.m_unit);
    if(!m_sig.m_sigName.isEmpty())
    {
        emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value,10)) ;
    }
}
