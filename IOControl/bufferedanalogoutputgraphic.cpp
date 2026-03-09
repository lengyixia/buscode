#include "bufferedanalogoutputgraphic.h"
#include "ui_bufferedanalogoutputgraphic.h"
#include "customyticker.h"
#include "iodeviceinfo.h"

BufferedAnalogOutputGraphic::BufferedAnalogOutputGraphic(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::BufferedAnalogOutputGraphic)
{
    ui->setupUi(this);
    initCustomPlot();
}

BufferedAnalogOutputGraphic::~BufferedAnalogOutputGraphic()
{
    delete ui;
}

void BufferedAnalogOutputGraphic::initCustomPlot()
{
    ui->widget->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->widget->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->widget->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->widget->replot();
    ui->widget->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->widget->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->widget_2->xAxis->setRange(range);
        ui->widget_3->xAxis->setRange(range);
        ui->widget_4->xAxis->setRange(range);
        ui->widget_2->replot();
        ui->widget_3->replot();
        ui->widget_4->replot();
    });
    connect(ui->widget, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->widget_2->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->widget_2->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->widget_2->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->widget_2->replot();
    ui->widget_2->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->widget_2->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->widget->xAxis->setRange(range);
        ui->widget_3->xAxis->setRange(range);
        ui->widget_4->xAxis->setRange(range);
        ui->widget->replot();
        ui->widget_3->replot();
        ui->widget_4->replot();
    });
    connect(ui->widget_2, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->widget_3->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->widget_3->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->widget_3->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->widget_3->replot();
    ui->widget_3->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->widget_3->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->widget->xAxis->setRange(range);
        ui->widget_2->xAxis->setRange(range);
        ui->widget_4->xAxis->setRange(range);
        ui->widget->replot();
        ui->widget_2->replot();
        ui->widget_4->replot();
    });
    connect(ui->widget_3, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    ui->widget_4->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->widget_4->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->widget_4->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->widget_4->replot();
    ui->widget_4->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(ui->widget_4->xAxis, QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged), this, [this](const QCPRange &range){
        ui->widget->xAxis->setRange(range);
        ui->widget_2->xAxis->setRange(range);
        ui->widget_3->xAxis->setRange(range);
        ui->widget->replot();
        ui->widget_2->replot();
        ui->widget_3->replot();
    });
    connect(ui->widget_4, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    // 获取当前设备每个AO的配置信息
    QList<AOOutputPara> aoParas;
    IODeviceInfo::getInstance().getAoOutPutPara(aoParas);
    if (aoParas.size() < 4)
        return;


    ui->cb_mode0->setCurrentIndex(aoParas[0].mode);


}

void BufferedAnalogOutputGraphic::on_cb_range0_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->widget->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->widget->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->widget->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->widget->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->widget->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->widget->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->widget->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->widget->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->widget->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->widget->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->widget->replot();
}

void BufferedAnalogOutputGraphic::on_cb_range1_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->widget_2->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->widget_2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->widget_2->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->widget_2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->widget_2->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->widget_2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->widget_2->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->widget_2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->widget_2->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->widget_2->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->widget_2->replot();
}

void BufferedAnalogOutputGraphic::on_cb_range2_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->widget_3->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->widget_3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->widget_3->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->widget_3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->widget_3->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->widget_3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->widget_3->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->widget_3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->widget_3->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->widget_3->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->widget_3->replot();
}

void BufferedAnalogOutputGraphic::on_cb_range3_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->widget_4->yAxis->setRange(-10, 10);
        static_cast<CustomAxisTicker*>(ui->widget_4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus10);
    }
    break;
    case 1:
    {
        ui->widget_4->yAxis->setRange(-5, 5);
        static_cast<CustomAxisTicker*>(ui->widget_4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus5);
    }
    break;
    case 2:
    {
        ui->widget_4->yAxis->setRange(-2.5, 2.5);
        static_cast<CustomAxisTicker*>(ui->widget_4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rtPlusMinus2_5);
    }
    break;
    case 3:
    {
        ui->widget_4->yAxis->setRange(0, 10);
        static_cast<CustomAxisTicker*>(ui->widget_4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To10);
    }
    break;
    case 4:
    {
        ui->widget_4->yAxis->setRange(0, 5);
        static_cast<CustomAxisTicker*>(ui->widget_4->yAxis->ticker().data())->setRangeType(CustomAxisTicker::YRangeType::rt0To5);
    }
    break;
    }
    ui->widget_4->replot();
}

void BufferedAnalogOutputGraphic::mouseWheelTrigger(QWheelEvent *event)
{
    QObject *senderObj = sender();
    QCustomPlot *plot = dynamic_cast<QCustomPlot*>(senderObj);
    if (!plot)
        event->ignore();
    plot->setInteractions(plot->interactions() | QCP::iRangeZoom);
}

void BufferedAnalogOutputGraphic::on_cb_mode0_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->stackedWidget->setCurrentIndex(0);
        ui->stackedWidget_3->setCurrentIndex(0);
        ui->stackedWidget_2->setCurrentIndex(0);
        ui->stackedWidget_4->setCurrentIndex(0);
    }
    break;
    case 1:
    {
        ui->stackedWidget->setCurrentIndex(1);
        ui->stackedWidget_3->setCurrentIndex(1);
        ui->stackedWidget_4->setCurrentIndex(1);
        ui->stackedWidget_2->setCurrentIndex(0);
    }
    break;
    case 2:
    {
        ui->stackedWidget->setCurrentIndex(1);
        ui->stackedWidget_3->setCurrentIndex(1);
        ui->stackedWidget_4->setCurrentIndex(1);
        ui->stackedWidget_2->setCurrentIndex(1);
    }
    break;
    }
}

void BufferedAnalogOutputGraphic::on_cb_mode1_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->stackedWidget_6->setCurrentIndex(0);
        ui->stackedWidget_7->setCurrentIndex(0);
        ui->stackedWidget_8->setCurrentIndex(0);
        ui->stackedWidget_5->setCurrentIndex(0);
    }
    break;
    case 1:
    {
        ui->stackedWidget_6->setCurrentIndex(1);
        ui->stackedWidget_7->setCurrentIndex(1);
        ui->stackedWidget_8->setCurrentIndex(1);
        ui->stackedWidget_5->setCurrentIndex(0);
    }
    break;
    case 2:
    {
        ui->stackedWidget_6->setCurrentIndex(1);
        ui->stackedWidget_7->setCurrentIndex(1);
        ui->stackedWidget_8->setCurrentIndex(1);
        ui->stackedWidget_5->setCurrentIndex(1);
    }
    break;
    }
}

void BufferedAnalogOutputGraphic::on_cb_mode2_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->stackedWidget_10->setCurrentIndex(0);
        ui->stackedWidget_11->setCurrentIndex(0);
        ui->stackedWidget_12->setCurrentIndex(0);
        ui->stackedWidget_9->setCurrentIndex(0);
    }
    break;
    case 1:
    {
        ui->stackedWidget_10->setCurrentIndex(1);
        ui->stackedWidget_11->setCurrentIndex(1);
        ui->stackedWidget_12->setCurrentIndex(1);
        ui->stackedWidget_9->setCurrentIndex(0);
    }
    break;
    case 2:
    {
        ui->stackedWidget_10->setCurrentIndex(1);
        ui->stackedWidget_11->setCurrentIndex(1);
        ui->stackedWidget_12->setCurrentIndex(1);
        ui->stackedWidget_9->setCurrentIndex(1);
    }
    break;
    }
}

void BufferedAnalogOutputGraphic::on_cb_mode3_currentIndexChanged(int index)
{
    switch (index) {
    case 0:
    {
        ui->stackedWidget_14->setCurrentIndex(0);
        ui->stackedWidget_15->setCurrentIndex(0);
        ui->stackedWidget_16->setCurrentIndex(0);
        ui->stackedWidget_13->setCurrentIndex(0);
    }
    break;
    case 1:
    {
        ui->stackedWidget_14->setCurrentIndex(1);
        ui->stackedWidget_15->setCurrentIndex(1);
        ui->stackedWidget_16->setCurrentIndex(1);
        ui->stackedWidget_13->setCurrentIndex(0);
    }
    break;
    case 2:
    {
        ui->stackedWidget_14->setCurrentIndex(1);
        ui->stackedWidget_15->setCurrentIndex(1);
        ui->stackedWidget_16->setCurrentIndex(1);
        ui->stackedWidget_13->setCurrentIndex(1);
    }
    break;
    }
}
