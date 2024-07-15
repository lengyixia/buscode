#include "ProgressBar.h"
#include "ui_ProgressBar.h"
#include"lasaLog.h"
#include<QMenu>
#include<QMouseEvent>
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
}

ProgressBar::~ProgressBar()
{
    sabug<<"~ProgressBar()";
    delete ui;
}

void ProgressBar::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void ProgressBar::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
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
    switch (orientation)
    {
    case 0:
    {
        if(ui->progressBar->orientation()==Qt::Horizontal)
            return;
//        //auto preHeight=height();
//        ui->progressBar->setOrientation(Qt::Horizontal);
//        ui->progressBar->setStyleSheet("border:none");
//        auto colorStr=color2rgb(m_indicatorColor,"RGB");
//        auto qss="QProgressBar::chunk { background-color:"+colorStr+";}";
//        ui->progressBar->setStyleSheet(qss);
////        auto barGeo=ui->progressBar->geometry();
////        barGeo.setHeight(20);
////        ui->progressBar->setGeometry(barGeo);
////        setHeight(30);
////        setWidth(preHeight);
        auto rect=this->rect();
        ui->progressBar->hide();
        ui->progressBar->setOrientation(Qt::Horizontal);
        this->resize(rect.height(),rect.width());
        ui->progressBar->show();


//        ui->progressBar->resize(this->size());
        qDebug()<<this->size();
        break;
    }
    case 1:
    {
        if(ui->progressBar->orientation()==Qt::Vertical)
            return;
        auto preWidth=width();
        ui->progressBar->setOrientation(Qt::Vertical);
        ui->progressBar->setStyleSheet("border:none");
        auto colorStr=color2rgb(m_indicatorColor,"RGB");
        auto qss="QProgressBar::chunk { background-color:"+colorStr+";}";
        ui->progressBar->setStyleSheet(qss);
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

int ProgressBar::getOrientation() const
{
    return ui->progressBar->orientation();
}

void ProgressBar::setDecimalPlace(const int &place)
{
    //ui->progressBar->setFormat(QString("%1%").arg(QString::number(m_pi,'f',place)));
    m_decimalPlace=place;
}

int ProgressBar::getDecimalPlace() const
{
    return m_decimalPlace;
}

void ProgressBar::setIndicatorColor(const QColor &color)
{
    auto colorStr=color2rgb(color,"RGB");
    auto qss="QProgressBar::chunk { background-color:"+colorStr+";}";
    // sabug<<"qss:"<<qss;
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
    PanelWidgetBase::loadCfg(attri);
    setOrientation( attri->getAttriValue("orientation").toInt());
    setDecimalPlace( attri->getAttriValue("decimalPlace").toInt());
    m_indicatorColor.setRgb(attri->getAttriValue("indicatorColor").toInt());
    setIndicatorColor(m_indicatorColor);
    // sabug<<"m_indicatorColor:"<<m_indicatorColor;
    ui->progressBar->setValue(attri->getAttriValue("curValue").toInt());
}

void ProgressBar::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("orientation",m_orientation);
    attri->setAttribute("decimalPlace",m_decimalPlace);
    attri->setAttribute("indicatorColor",m_indicatorColor.rgb());
    attri->setAttribute("curValue",ui->progressBar->value());
}

void ProgressBar::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    editor->editEnum(tr("Value Pos"),tr("Inside"),m_valuePosMap);
    editor->editEnum(tr("Orientation"),tr("Horizontal"),m_orientationMap);
    editor->editInt(tr("Decimal Place"),m_decimalPlace,1,0,6);
    editor->editColor(tr("Indicator Color"),m_indicatorColor);
}

void ProgressBar::updateAppearanceBySignal(const signalInfo &signal)
{
    ui->progressBar->setRange(signal.m_minPhyValue,signal.m_maxPhyValue);
    ui->progressBar->setValue(signal.defaultValue);
}

void ProgressBar::setvalue(const SigValueInfo &value)
{
    ui->progressBar->setValue(value.phyValue);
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



