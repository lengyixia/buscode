#include "AnalogGauge.h"
#include "ui_AnalogGauge.h"
#include"lasaLog.h"
int AnalogGauge::sm_widgetCount=-1;
AnalogGauge::AnalogGauge(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::AnalogGauge)
{
    ui->setupUi(this);
    ui->widget->setValue(40);
    ui->widget->setRange(20,60);

    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("Analog Gauge"));
    PanelWidgetBase::setText(tr("Analog Gauge")+QString::number(sm_widgetCount));
    ui->groupBox->setTitle(getText());
}

AnalogGauge::~AnalogGauge()
{
    delete ui;
}

QColor AnalogGauge::getIndicatorColor() const
{
    return ui->widget->getPointerColor();
}

void AnalogGauge::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

void AnalogGauge::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->groupBox->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->groupBox->setPalette(palette);
}

void AnalogGauge::setLowerRange(const int lowerRange)
{
    ui->widget->setLowerRange(lowerRange);
}

void AnalogGauge::setUpperRange(const int upperRange)
{
    ui->widget->setUpperRange(upperRange);
}

void AnalogGauge::setScaleAngle(const int scaleAngle)
{
    auto sideAngle=(360-scaleAngle)/2;
    ui->widget->setStartAngle(sideAngle);
    ui->widget->setEndAngle(sideAngle);
    ui->widget->repaint();
}

void AnalogGauge::setIndicatorColor(const QColor &indicatorColor)
{
    ui->widget->setPointerColor(indicatorColor);
}

int AnalogGauge::getScaleAngle() const
{
    return 360-2*ui->widget->getStartAngle();
}

void AnalogGauge::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->editInt(tr("Lower Range"),ui->widget->getLowerRange(),1,20,60);
    editor->editInt(tr("Upper Range"),ui->widget->getUpperRange(),1,20,60);
    editor->editInt(tr("Scale Angle"),getScaleAngle(),10,0,360);
    editor->editColor(tr("Indicator Color"),getIndicatorColor());
}

void AnalogGauge::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {
            auto editor=new PanelPropertyEditorDialog(this);
            connect(editor, &PanelPropertyEditorDialog::openPanelSiganelSelect,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::openPanelSiganelSelect);
            addPropToEditor(editor);
            editor->move(QCursor::pos());
            editor->resize(300,600);
            editor->show();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }
    PanelWidgetBase::mousePressEvent(event);
}
