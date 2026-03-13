#include "analoginputgraphicinstant.h"
#include "ui_analoginputgraphicinstant.h"
#include "iodeviceinfo.h"
#include "signalemiter.h"
#include "customyticker.h"

AnalogInputGraphicInstant::AnalogInputGraphicInstant(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::AnalogInputGraphicInstant)
{
    ui->setupUi(this);
    initCustomPlot();
    auto signalEmiter = IODeviceInfo::getInstance().getSignalEmiter();
    connect(signalEmiter, &SignalEmiter::aiStateChanged, this, &AnalogInputGraphicInstant::updataGraphData);
}

AnalogInputGraphicInstant::~AnalogInputGraphicInstant()
{
    delete ui;
}

void AnalogInputGraphicInstant::on_pb_control_clicked()
{
    if (m_runningState)
    {
        ui->pb_control->setText("Start");
    }
    else
    {
        // 设置AI采集频率
        IODeviceInfo::getInstance().setAIAcquisitionFrq(ui->le_dataRollingRate->text().toUInt());

        // 设置AI采集电平范围
        QList<tagSAIVolRange> saiVolRanges;
        saiVolRanges.push_back({0, AIVolRange(ui->cb_range0->currentIndex())});
        saiVolRanges.push_back({1, AIVolRange(ui->cb_range1->currentIndex())});
        IODeviceInfo::getInstance().setAIVoltageRange(saiVolRanges);

        // 启动AI采集
        QList<tagAIEnable> aiEnables;
        aiEnables.push_back({0, ui->gb_channel0->isChecked()});
        aiEnables.push_back({1, ui->gb_channel1->isChecked()});
        IODeviceInfo::getInstance().setEnableAIAutoAcquisition(aiEnables);
        ui->pb_control->setText("Stop");
    }
}

void AnalogInputGraphicInstant::updataGraphData(c_uint64_t timeStamp, const QList<tagAIValue> &value)
{
    for (const auto &aiVlaue: value)
    {
        auto ioIndex = aiVlaue.index;
        m_graphList[ioIndex]->addData(timeStamp, aiVlaue.value[0]);
        displayLatestData(timeStamp);
    }
}

void AnalogInputGraphicInstant::initCustomPlot()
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
    m_graphList.push_back(ui->customPlot0->addGraph());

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
    m_graphList.push_back(ui->customPlot1->addGraph());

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
    m_graphList.push_back(ui->customPlot2->addGraph());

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
    m_graphList.push_back(ui->customPlot3->addGraph());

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
    m_graphList.push_back(ui->customPlot4->addGraph());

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
    m_graphList.push_back(ui->customPlot5->addGraph());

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
    m_graphList.push_back(ui->customPlot6->addGraph());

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
    m_graphList.push_back(ui->customPlot7->addGraph());
}

void AnalogInputGraphicInstant::displayLatestData(c_uint64_t currentX)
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
        ui->customPlot0->replot();
        ui->customPlot1->replot();
        ui->customPlot2->replot();
        ui->customPlot3->replot();
        ui->customPlot4->replot();
        ui->customPlot5->replot();
        ui->customPlot6->replot();
        ui->customPlot7->replot();
    }
}
