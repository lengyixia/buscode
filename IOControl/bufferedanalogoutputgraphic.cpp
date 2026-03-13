#include "bufferedanalogoutputgraphic.h"
#include "ui_bufferedanalogoutputgraphic.h"
#include "customyticker.h"
#include "iodeviceinfo.h"
#include "signalemiter.h"

BufferedAnalogOutputGraphic::BufferedAnalogOutputGraphic(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::BufferedAnalogOutputGraphic)
{
    ui->setupUi(this);
    initCustomPlot();
    p_timer = new QTimer(this);
    connect(p_timer, &QTimer::timeout, this, &BufferedAnalogOutputGraphic::flushGraph);
    auto signalEmiter = IODeviceInfo::getInstance().getSignalEmiter();
    connect(signalEmiter, &SignalEmiter::aoStateChanged, this, &BufferedAnalogOutputGraphic::onAoStateChanged);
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

void BufferedAnalogOutputGraphic::on_pb_control_clicked()
{
    if (m_runningState)
    {
        QList<tagAOValue> outputList;
        outputList.append({0, 0});
        outputList.append({1, 0});
        outputList.append({2, 0});
        outputList.append({3, 0});
        IODeviceInfo::getInstance().AoOutput(outputList);
        p_timer->stop();
        ui->pb_control->setText("Stop");
    }
    else
    {
        int outputMode0 = ui->cb_mode0->currentIndex();
        int outputMode1 = ui->cb_mode1->currentIndex();
        int outputMode2 = ui->cb_mode2->currentIndex();
        int outputMode3 = ui->cb_mode3->currentIndex();

        QList<tagSAOOutputPara> outputParaList;
        if (ui->gb_channel0->isChecked())
        {
            tagSAOOutputPara para;
            para.index = 0;
            para.para.baseVoltage = 0;
            switch (outputMode0) {
            case 0:
            {
                para.para.rangeVoltage = 5;
                para.para.mode = AOOutputMode::LINE;
                break;
            }
            case 1:
            {
                para.para.rangeVoltage = ui->sp_amplitude0->value();
                para.para.frequency = ui->sp_frequence0->value();
                para.para.mode = AOOutputMode::SINE;
                break;
            }
            case 2:
            {
                para.para.rangeVoltage = ui->sp_amplitude0->value();
                para.para.frequency = ui->sp_frequence0->value();
                para.para.duty = ui->sp_dutCycle0->value();
                para.para.mode = AOOutputMode::SQUARE;
                break;
            }
            }
            outputParaList.push_back(para);
        }
        if (ui->gb_channel1->isChecked())
        {
            tagSAOOutputPara para;
            para.index = 1;
            para.para.baseVoltage = 0;
            switch (outputMode1) {
            case 0:
            {
                para.para.rangeVoltage = ui->sp_outputValue1->value();
                para.para.mode = AOOutputMode::LINE;
                break;
            }
            case 1:
            {
                para.para.rangeVoltage = ui->sp_amplitude1->value();
                para.para.frequency = ui->sp_frequence1->value();
                para.para.mode = AOOutputMode::SINE;
                break;
            }
            case 2:
            {
                para.para.rangeVoltage = ui->sp_amplitude1->value();
                para.para.frequency = ui->sp_frequence1->value();
                para.para.duty = ui->sp_dutCycle1->value();
                para.para.mode = AOOutputMode::SQUARE;
                break;
            }
            }
            outputParaList.push_back(para);
        }
        if (ui->gb_channel2->isChecked())
        {
            tagSAOOutputPara para;
            para.index = 2;
            para.para.baseVoltage = 0;
            switch (outputMode2) {
            case 0:
            {
                para.para.rangeVoltage = ui->sp_outputValue2->value();
                para.para.mode = AOOutputMode::LINE;
                break;
            }
            case 1:
            {
                para.para.rangeVoltage = ui->sp_amplitude2->value();
                para.para.frequency = ui->sp_frequence2->value();
                para.para.mode = AOOutputMode::SINE;
                break;
            }
            case 2:
            {
                para.para.rangeVoltage = ui->sp_amplitude2->value();
                para.para.frequency = ui->sp_frequence2->value();
                para.para.duty = ui->sp_dutCycle2->value();
                para.para.mode = AOOutputMode::SQUARE;
                break;
            }
            }
            outputParaList.push_back(para);
        }
        if (ui->gb_channel3->isChecked())
        {
            tagSAOOutputPara para;
            para.index = 3;
            para.para.baseVoltage = 0;
            switch (outputMode3) {
            case 0:
            {
                para.para.rangeVoltage = ui->sp_outputValue3->value();
                para.para.mode = AOOutputMode::LINE;
                break;
            }
            case 1:
            {
                para.para.rangeVoltage = ui->sp_amplitude3->value();
                para.para.frequency = ui->sp_frequence3->value();
                para.para.mode = AOOutputMode::SINE;
                break;
            }
            case 2:
            {
                para.para.rangeVoltage = ui->sp_amplitude3->value();
                para.para.frequency = ui->sp_frequence3->value();
                para.para.duty = ui->sp_dutCycle3->value();
                para.para.mode = AOOutputMode::SQUARE;
                break;
            }
            }
            outputParaList.push_back(para);
        }
        IODeviceInfo::getInstance().setAoOutPutPara(outputParaList);

        QList<tagAOValue> outputList;
        outputList.append({0, ui->gb_channel0->isChecked()});
        outputList.append({1, ui->gb_channel0->isChecked()});
        outputList.append({2, ui->gb_channel0->isChecked()});
        outputList.append({3, ui->gb_channel0->isChecked()});
        IODeviceInfo::getInstance().AoOutput(outputList);

        if (ui->cb_pollingType->currentIndex())
        {
            p_timer->start(ui->le_periodic->text().toUInt());
        }
        else
        {
            p_timer->stop();
            flushGraph();
        }
    }
    ui->pb_control->setText("Start");
}

void BufferedAnalogOutputGraphic::flushGraph()
{
    QList<c_uint8_t> indexList;
    if (ui->gb_channel0->isChecked())
        indexList.append(0);
    if (ui->gb_channel1->isChecked())
        indexList.append(1);
    if (ui->gb_channel2->isChecked())
        indexList.append(2);
    if (ui->gb_channel3->isChecked())
        indexList.append(3);
    IODeviceInfo::getInstance().UpLoadValue(Type::AO, indexList);
}

void BufferedAnalogOutputGraphic::onAoStateChanged(c_uint64_t timeStmp, const QList<tagAOValue> &value)
{

}

void BufferedAnalogOutputGraphic::on_cb_pollingType_currentIndexChanged(int index)
{
    ui->stackedWidget_17->setCurrentIndex(index);
}
