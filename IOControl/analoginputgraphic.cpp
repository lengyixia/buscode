#include "analoginputgraphic.h"
#include "ui_analoginputgraphic.h"
#include "qcustomplot.h"
#include "customyticker.h"

AnalogInputGraphic::AnalogInputGraphic(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::AnalogInputGraphic)
{
    ui->setupUi(this);
    // 对绘图区域进行初始化
    ui->customPlot->plotLayout()->clear();

    connect(ui->customPlot, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    QCPLayoutGrid *mainLayout = new QCPLayoutGrid;
    ui->customPlot->plotLayout()->addElement(0, 0, mainLayout);

    // 根据通道数量添加绘图区域内的子控件
    int channelCount = 2;
    QMap<int, QPair<float, float>> rangeMap = {
        { 0, { -10, 10 }}, { 1, { -5, 5 }}, { 2, { -2.5, 2.5 }}, { 3, { 0, 5 }}, { 4, { 0, 10 }}
    };
    // 根据范围获取到量程对应的刻度
    auto rangePair = rangeMap[ui->cb_range0->currentIndex()];
    auto rangePair1 = rangeMap[ui->cb_range1->currentIndex()];
    for (int i = 0; i < channelCount; ++i)
    {
        // 2.1 创建通道的坐标轴容器（仅显示左侧Y轴）
        QCPAxisRect *axisRect = new QCPAxisRect(ui->customPlot, true);
        axisRect->setMinimumMargins(QMargins(6,6,6,6));
        axisRect->setMinimumSize(150, 150);

        axisRect->setMargins(QMargins(60, 10, 10, 30));
        // 禁用轴矩形的自动边距调整
        axisRect->setAutoMargins(QCP::msNone);
        QCPAxis *xAxis = axisRect->axis(QCPAxis::atBottom);
        xAxis->setLabel("Time(ms)");
        xAxis->setVisible(true);      //显示顶轴，才可以显示标签

        QCPAxis *yAxis = axisRect->axis(QCPAxis::atLeft);
        QSharedPointer<CustomAxisTicker> yTicker = QSharedPointer<CustomAxisTicker>(new CustomAxisTicker(CustomAxisTicker::YRangeType(ui->cb_range0->currentIndex())));
        yAxis->setTicker(yTicker); // 绑定到Y轴（QCustomPlot自动管理内存）
        yAxis->setRange(i == 0? rangePair.first: rangePair1.first, i == 0? rangePair.second: rangePair1.second);

        auto graph = ui->customPlot->addGraph(xAxis, yAxis);

        connect(axisRect->axis(QCPAxis::atBottom),QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged),this,[this](const QCPRange &range){
            for(auto rect : ui->customPlot->axisRects())
            {
                rect->axis(QCPAxis::atBottom)->setRange(range);
            }
        });
        connect(xAxis, SIGNAL(rangeChanged(QCPRange)),this, SLOT(rangeChangedTrigger(QCPRange)));
        graphMap.insert(QString("Channel_%1").arg(i), graph); // 存储graph当数据来时根据索引访问Graph添加数据
        rectMap.insert(QString("Channel_%1").arg(i), axisRect);
        mainLayout->addElement(i, 0, axisRect);
    }
    ui->customPlot->replot();
}

AnalogInputGraphic::~AnalogInputGraphic()
{
    delete ui;
}

void AnalogInputGraphic::on_cb_range0_currentIndexChanged(int index)
{
    QMap<int, QPair<float, float>> rangeMap = {
        { 0, { -10, 10 }}, { 1, { -5, 5 }}, { 2, { -2.5, 2.5 }}, { 3, { 0, 10 }}, { 4, { 0, 5 }}
    };
    auto rangePair = rangeMap[ui->cb_range0->currentIndex()];
    QCPAxisRect *axisRect = rectMap["Channel_0"];
    if (!axisRect)
        return;
    QCPAxis *yAxis = axisRect->axis(QCPAxis::atLeft);
    if (!yAxis)
        return;
    auto customTicker{static_cast<CustomAxisTicker*>(yAxis->ticker().data())};
    if (!customTicker)
        return;
    customTicker->setRangeType(CustomAxisTicker::YRangeType(index));
    yAxis->setRange(rangePair.first, rangePair.second + 1);
    ui->customPlot->replot();
}

void AnalogInputGraphic::on_cb_range1_currentIndexChanged(int index)
{
    QMap<int, QPair<float, float>> rangeMap = {
        { 0, { -10, 10 }}, { 1, { -5, 5 }}, { 2, { -2.5, 2.5 }}, { 3, { 0, 10 }}, { 4, { 0, 5 }}
    };
    auto rangePair = rangeMap[ui->cb_range1->currentIndex()];
    QCPAxisRect *axisRect = rectMap["Channel_1"];
    if (!axisRect)
        return;
    QCPAxis *yAxis = axisRect->axis(QCPAxis::atLeft);
    if (!yAxis)
        return;
    auto customTicker{static_cast<CustomAxisTicker*>(yAxis->ticker().data())};
    if (!customTicker)
        return;
    customTicker->setRangeType(CustomAxisTicker::YRangeType(index));
    yAxis->setRange(rangePair.first, rangePair.second + 1);
    ui->customPlot->replot();
}

void AnalogInputGraphic::mouseWheelTrigger(QWheelEvent *event)
{
    if(event->angleDelta().y() > 0 && m_divDouble <= 0.006) {
        ui->customPlot->setInteractions(ui->customPlot->interactions() & ~(QCP::iRangeZoom));
    } else {
        ui->customPlot->setInteractions(ui->customPlot->interactions() | QCP::iRangeZoom);
    }

}
