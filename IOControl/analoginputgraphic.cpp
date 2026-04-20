#include "analoginputgraphic.h"
#include "ui_analoginputgraphic.h"
#include "qcustomplot.h"
#include "customyticker.h"
#include "iodeviceinfo.h"
#include "signalemiter.h"
#include "Debus_Types.h"

AnalogInputGraphic::AnalogInputGraphic(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::AnalogInputGraphic)
{
    ui->setupUi(this);
    initCustomplot();
    auto signalEmiter = IODeviceInfo::getInstance().getSignalEmiter();
    connect(signalEmiter, &SignalEmiter::aiStateChanged, this, &AnalogInputGraphic::updataGraphData);
}

AnalogInputGraphic::~AnalogInputGraphic()
{
    delete ui;
}

void AnalogInputGraphic::initCustomplot()
{
    QSharedPointer<QCPAxisTickerFixed> ticker = QSharedPointer<QCPAxisTickerFixed>(new QCPAxisTickerFixed);
    ticker->setTickStep(100);
    ui->customPlot0->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot0->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot0->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot0->replot();
    ui->customPlot0->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->customPlot0->xAxis->setTicker(ticker);
    ui->customPlot0->xAxis->setRange(0, 1000);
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
    m_graphList.push_back(ui->customPlot0->addGraph());

    ui->customPlot1->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot1->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot1->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot1->replot();
    ui->customPlot1->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->customPlot1->xAxis->setTicker(ticker);
    ui->customPlot1->xAxis->setRange(0, 1000);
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
    m_graphList.push_back(ui->customPlot1->addGraph());

    ui->customPlot2->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot2->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot2->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot2->replot();
    ui->customPlot2->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->customPlot2->xAxis->setTicker(ticker);
    ui->customPlot2->xAxis->setRange(0, 1000);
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
    m_graphList.push_back(ui->customPlot2->addGraph());

    ui->customPlot3->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot3->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot3->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot3->replot();
    ui->customPlot3->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->customPlot3->xAxis->setTicker(ticker);
    ui->customPlot3->xAxis->setRange(0, 1000);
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
    m_graphList.push_back(ui->customPlot3->addGraph());

    ui->customPlot4->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot4->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot4->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot4->replot();
    ui->customPlot4->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->customPlot4->xAxis->setTicker(ticker);
    ui->customPlot4->xAxis->setRange(0, 1000);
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
    m_graphList.push_back(ui->customPlot4->addGraph());

    ui->customPlot5->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot5->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot5->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot5->replot();
    ui->customPlot5->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->customPlot5->xAxis->setTicker(ticker);
    ui->customPlot5->xAxis->setRange(0, 1000);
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
    m_graphList.push_back(ui->customPlot5->addGraph());

    ui->customPlot6->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot6->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot6->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot6->replot();
    ui->customPlot6->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->customPlot6->xAxis->setTicker(ticker);
    ui->customPlot6->xAxis->setRange(0, 1000);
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
    m_graphList.push_back(ui->customPlot6->addGraph());

    ui->customPlot7->yAxis->setTicker(QSharedPointer<CustomAxisTicker>(new CustomAxisTicker));
    ui->customPlot7->axisRect(0)->setMargins(QMargins(30, 20, 30, 20));
    ui->customPlot7->axisRect(0)->setAutoMargins(QCP::msNone);
    ui->customPlot7->replot();
    ui->customPlot7->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->customPlot7->xAxis->setTicker(ticker);
    ui->customPlot7->xAxis->setRange(0, 1000);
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
    m_graphList.push_back(ui->customPlot7->addGraph());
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
    // 设置电平范围
    QList<tagSAIVolRange> saiVolRanges;
    saiVolRanges.push_back({0, AIVolRange(ui->cb_range0->currentIndex())});
    saiVolRanges.push_back({1, AIVolRange(ui->cb_range1->currentIndex())});
    saiVolRanges.push_back({2, AIVolRange(ui->cb_range2->currentIndex())});
    saiVolRanges.push_back({3, AIVolRange(ui->cb_range3->currentIndex())});
    saiVolRanges.push_back({4, AIVolRange(ui->cb_range4->currentIndex())});
    saiVolRanges.push_back({5, AIVolRange(ui->cb_range5->currentIndex())});
    saiVolRanges.push_back({6, AIVolRange(ui->cb_range6->currentIndex())});
    saiVolRanges.push_back({7, AIVolRange(ui->cb_range7->currentIndex())});

    // 设置采集频率
    IODeviceInfo::getInstance().setAIAcquisitionFrq(ui->le_convertClockRate->text().toUInt());

    // 设置段参数
    IODeviceInfo::getInstance().setAIAutoAcquisitionPara(ui->le_sectionCount->text().toUInt(), ui->le_sectionLength->text().toUInt());

    // 使能AI
    QList<tagAIEnable> aiEnables;
    aiEnables.push_back({0, ui->gb_channel0->isChecked()});
    aiEnables.push_back({1, ui->gb_channel1->isChecked()});
    aiEnables.push_back({2, ui->gb_channel2->isChecked()});
    aiEnables.push_back({3, ui->gb_channel3->isChecked()});
    aiEnables.push_back({4, ui->gb_channel4->isChecked()});
    aiEnables.push_back({5, ui->gb_channel5->isChecked()});
    aiEnables.push_back({6, ui->gb_channel6->isChecked()});
    aiEnables.push_back({7, ui->gb_channel7->isChecked()});
    IODeviceInfo::getInstance().setAIEnable(aiEnables);

    IODeviceInfo::getInstance().setEnableAIAutoAcquisition(aiEnables);
}

void AnalogInputGraphic::updataGraphData(c_uint64_t timeStamp, const QList<DeBusDevice::tagAIValue> &value)
{
    for (const auto &aiVlaue: value)
    {
        int xStep = (1.0 / ui->le_convertClockRate->text().toUInt()) * 1000;
        auto ioIndex = aiVlaue.index;
        auto dataNum = aiVlaue.valueNumber;
        for (int i = 0; i < dataNum; i++)
        {
            c_uint64_t currentX = (timeStamp += xStep);
            m_graphList[ioIndex]->addData(currentX, aiVlaue.value[i]);
            displayLatestData(currentX);
        }
    }
}

void AnalogInputGraphic::displayLatestData(c_uint64_t currentX)
{
    if (m_lastX > currentX)
    {
        m_lastX = currentX;
        const int graphCount = m_graphList.size();
        for (int i = 0; i < graphCount; ++i)
        {
            if (m_graphList[i] != nullptr)
            {
                m_graphList[i]->data().clear();
            }
        }
    }
    else if (currentX - m_lastX >= 100)
    {
        m_lastX = currentX;
        for (int i = 0; i < m_axisRectList.size(); ++i)
        {
            QCPAxis *axis = m_axisRectList[i]->axis(QCPAxis::atBottom, 0);
            if (axis == nullptr) continue;

            double range = axis->range().size();
            // currentX 是 timeStamp，直接加 1ms 调整范围
            axis->setRange(currentX + 1, range, Qt::AlignRight);
        }
        ui->customPlot0->replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
        ui->customPlot1->replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
        ui->customPlot2->replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
        ui->customPlot3->replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
        ui->customPlot4->replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
        ui->customPlot5->replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
        ui->customPlot6->replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
        ui->customPlot7->replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
    }
}
