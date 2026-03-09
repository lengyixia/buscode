#include "analoginputgraphic.h"
#include "ui_analoginputgraphic.h"
#include "qcustomplot.h"
#include "customyticker.h"
#include "iodeviceinfo.h"

AnalogInputGraphic::AnalogInputGraphic(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::AnalogInputGraphic)
{
    ui->setupUi(this);
    initCustomplot();
}

AnalogInputGraphic::~AnalogInputGraphic()
{
    delete ui;
}

void AnalogInputGraphic::initCustomplot()
{
    ui->customPlot0->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot0->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot0->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot0->replot();
    ui->customPlot0->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->customPlot0->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->customPlot1->xAxis->setRange(range);
        ui->customPlot2->xAxis->setRange(range);
        ui->customPlot3->xAxis->setRange(range);
        ui->customPlot4->xAxis->setRange(range);
        ui->customPlot5->xAxis->setRange(range);
        ui->customPlot6->xAxis->setRange(range);
        ui->customPlot7->xAxis->setRange(range);
    });
    connect(ui->customPlot0, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->customPlot1->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot1->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot1->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot1->replot();
    ui->customPlot1->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->customPlot1->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->customPlot0->xAxis->setRange(range);
        ui->customPlot2->xAxis->setRange(range);
        ui->customPlot3->xAxis->setRange(range);
        ui->customPlot4->xAxis->setRange(range);
        ui->customPlot5->xAxis->setRange(range);
        ui->customPlot6->xAxis->setRange(range);
        ui->customPlot7->xAxis->setRange(range);
        ui->customPlot0->replot();
        ui->customPlot2->replot();
        ui->customPlot3->replot();
        ui->customPlot4->replot();
        ui->customPlot5->replot();
        ui->customPlot6->replot();
        ui->customPlot7->replot();
    });
    connect(ui->customPlot1, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->customPlot2->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot2->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot2->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot2->replot();
    ui->customPlot2->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->customPlot2->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->customPlot0->xAxis->setRange(range);
        ui->customPlot1->xAxis->setRange(range);
        ui->customPlot3->xAxis->setRange(range);
        ui->customPlot4->xAxis->setRange(range);
        ui->customPlot5->xAxis->setRange(range);
        ui->customPlot6->xAxis->setRange(range);
        ui->customPlot7->xAxis->setRange(range);
        ui->customPlot0->replot();
        ui->customPlot1->replot();
        ui->customPlot3->replot();
        ui->customPlot4->replot();
        ui->customPlot5->replot();
        ui->customPlot6->replot();
        ui->customPlot7->replot();
    });
    connect(ui->customPlot2, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->customPlot3->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot3->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot3->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot3->replot();
    ui->customPlot3->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->customPlot3->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->customPlot0->xAxis->setRange(range);
        ui->customPlot1->xAxis->setRange(range);
        ui->customPlot2->xAxis->setRange(range);
        ui->customPlot4->xAxis->setRange(range);
        ui->customPlot5->xAxis->setRange(range);
        ui->customPlot6->xAxis->setRange(range);
        ui->customPlot7->xAxis->setRange(range);
        ui->customPlot0->replot();
        ui->customPlot1->replot();
        ui->customPlot2->replot();
        ui->customPlot4->replot();
        ui->customPlot5->replot();
        ui->customPlot6->replot();
        ui->customPlot7->replot();
    });
    connect(ui->customPlot3, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->customPlot4->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot4->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot4->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot4->replot();
    ui->customPlot4->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->customPlot4->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->customPlot0->xAxis->setRange(range);
        ui->customPlot1->xAxis->setRange(range);
        ui->customPlot2->xAxis->setRange(range);
        ui->customPlot3->xAxis->setRange(range);
        ui->customPlot5->xAxis->setRange(range);
        ui->customPlot6->xAxis->setRange(range);
        ui->customPlot7->xAxis->setRange(range);

        ui->customPlot0->replot();
        ui->customPlot1->replot();
        ui->customPlot2->replot();
        ui->customPlot3->replot();
        ui->customPlot5->replot();
        ui->customPlot6->replot();
        ui->customPlot7->replot();
    });
    connect(ui->customPlot4, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->customPlot5->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot5->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot5->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot5->replot();
    ui->customPlot5->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->customPlot5->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->customPlot0->xAxis->setRange(range);
        ui->customPlot1->xAxis->setRange(range);
        ui->customPlot2->xAxis->setRange(range);
        ui->customPlot3->xAxis->setRange(range);
        ui->customPlot4->xAxis->setRange(range);
        ui->customPlot6->xAxis->setRange(range);
        ui->customPlot7->xAxis->setRange(range);

        ui->customPlot0->replot();
        ui->customPlot1->replot();
        ui->customPlot2->replot();
        ui->customPlot3->replot();
        ui->customPlot4->replot();
        ui->customPlot6->replot();
        ui->customPlot7->replot();
    });
    connect(ui->customPlot5, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->customPlot6->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot6->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot6->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot6->replot();
    ui->customPlot6->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->customPlot6->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->customPlot0->xAxis->setRange(range);
        ui->customPlot1->xAxis->setRange(range);
        ui->customPlot2->xAxis->setRange(range);
        ui->customPlot3->xAxis->setRange(range);
        ui->customPlot4->xAxis->setRange(range);
        ui->customPlot5->xAxis->setRange(range);
        ui->customPlot7->xAxis->setRange(range);

        ui->customPlot0->replot();
        ui->customPlot1->replot();
        ui->customPlot2->replot();
        ui->customPlot3->replot();
        ui->customPlot4->replot();
        ui->customPlot5->replot();
        ui->customPlot7->replot();
    });
    connect(ui->customPlot6, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->customPlot7->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot7->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot7->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot7->replot();
    ui->customPlot7->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->customPlot7->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->customPlot0->xAxis->setRange(range);
        ui->customPlot1->xAxis->setRange(range);
        ui->customPlot2->xAxis->setRange(range);
        ui->customPlot3->xAxis->setRange(range);
        ui->customPlot4->xAxis->setRange(range);
        ui->customPlot5->xAxis->setRange(range);
        ui->customPlot6->xAxis->setRange(range);

        ui->customPlot0->replot();
        ui->customPlot1->replot();
        ui->customPlot2->replot();
        ui->customPlot3->replot();
        ui->customPlot4->replot();
        ui->customPlot5->replot();
        ui->customPlot6->replot();
    });
    connect(ui->customPlot7, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));
}

void AnalogInputGraphic::on_cb_range0_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->customPlot0->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot0->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->customPlot0->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot0->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->customPlot0->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->customPlot0->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->customPlot0->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot0->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->customPlot0->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot0->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->customPlot0->replot();
}

void AnalogInputGraphic::on_cb_range1_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->customPlot1->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot1->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->customPlot1->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot1->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->customPlot1->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->customPlot1->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->customPlot1->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot1->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->customPlot1->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot1->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->customPlot1->replot();
}

void AnalogInputGraphic::on_cb_range2_currentIndexChanged(int index)
{

    switch (index) {
    case 0:
    {
        ui->customPlot2->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->customPlot2->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->customPlot2->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->customPlot2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->customPlot2->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->customPlot2->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->customPlot2->replot();
}

void AnalogInputGraphic::on_cb_range3_currentIndexChanged(int index)
{

    switch (index) {
    case 0:
    {
        ui->customPlot3->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->customPlot3->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->customPlot3->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->customPlot3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->customPlot3->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->customPlot3->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->customPlot3->replot();
}

void AnalogInputGraphic::on_cb_range4_currentIndexChanged(int index)
{

    switch (index) {
    case 0:
    {
        ui->customPlot4->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->customPlot4->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->customPlot4->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->customPlot4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->customPlot4->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->customPlot4->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->customPlot4->replot();
}

void AnalogInputGraphic::on_cb_range5_currentIndexChanged(int index)
{

    switch (index) {
    case 0:
    {
        ui->customPlot5->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot5->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->customPlot5->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot5->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->customPlot5->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->customPlot5->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->customPlot5->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot5->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->customPlot5->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot5->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->customPlot5->replot();
}

void AnalogInputGraphic::on_cb_range6_currentIndexChanged(int index)
{

    switch (index) {
    case 0:
    {
        ui->customPlot6->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot6->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->customPlot6->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot6->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->customPlot6->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->customPlot6->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->customPlot6->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot6->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->customPlot6->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot6->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->customPlot6->replot();
}

void AnalogInputGraphic::on_cb_range7_currentIndexChanged(int index)
{

    switch (index) {
    case 0:
    {
        ui->customPlot7->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot7->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->customPlot7->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot7->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->customPlot7->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->customPlot7->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->customPlot7->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->customPlot7->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->customPlot7->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->customPlot7->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->customPlot7->replot();
}

void AnalogInputGraphic::on_pb_control_clicked()
{

}
