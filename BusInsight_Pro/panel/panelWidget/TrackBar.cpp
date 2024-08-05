#include"lasaLog.h"
#include "TrackBar.h"
#include "ui_TrackBar.h"
#include "TrackBarFlatUI.h"
#include"lasaLog.h"
#include<QSizePolicy>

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
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
    ui->label_text->setPalette(palette);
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
        auto hLayout{new QHBoxLayout };
        hLayout->addWidget(ui->horizontalSlider1,1);
        hLayout->addWidget(ui->label,0);
        hLayout->setSpacing(2);
        auto layout{new QVBoxLayout};
        layout->addLayout(hLayout,0);
        ui->label_text->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
        layout->addWidget(ui->label_text,0);
        layout->insertSpacerItem(2,new QSpacerItem(20,20,QSizePolicy::Expanding,QSizePolicy::Expanding));
        layout->setSpacing(0);
        layout->setContentsMargins(4,4,4,4);
        delete this->layout();
        setLayout(layout);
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
        auto layout{new QVBoxLayout{this}};
        layout->addWidget(ui->label,0);
        layout->addWidget(ui->horizontalSlider1,1);
        layout->addWidget(ui->label_text,0);
        //ui->label->setAlignment(Qt::AlignBottom|Qt::AlignLeft);
        ui->label_text->setAlignment(Qt::AlignTop|Qt::AlignLeft);
        layout->setSpacing(2);
        layout->setContentsMargins(4,4,4,4);
        delete this->layout();
        this->setLayout(layout);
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
    if(ui->horizontalSlider1->orientation()==Qt::Horizontal)
    {
        editor->editEnum("Orientation",tr("Orientation"),tr("Horizontal"),m_orientationMap);
    }
    else
    {
        editor->editEnum("Orientation",tr("Orientation"),tr("Vertical"),m_orientationMap);
    }

}

void TrackBar::updateAppearanceBySignal(const signalInfo &signal)
{
    ui->horizontalSlider1->setMaximum((int)m_sig.m_maxPhyValue);
    ui->horizontalSlider1->setMaximum((int)m_sig.m_minPhyValue);
    ui->horizontalSlider1->setRange(m_sig.m_minPhyValue,signal.m_maxPhyValue);
    ui->horizontalSlider1->setValue(m_sig.defaultValue);
    ui->horizontalSlider1->setUnit(m_sig.m_unit);
    auto valueStr=QString::number(m_sig.defaultValue);
    ui->label->setText(valueStr+m_sig.m_unit);
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void TrackBar::setvalue(const SigValueInfo &value)
{
    //ui->horizontalSlider1->setValue(value.phyValue);
}

void TrackBar::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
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
    setHeight(40);
}

void TrackBar::on_horizontalSlider1_valueChanged(int value)
{
    auto valueStr=QString::number(value);
    ui->label->setText(valueStr+m_sig.m_unit);
    if(!m_sig.m_sigName.isEmpty())
    {
        emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(value,10)) ;
    }
}

