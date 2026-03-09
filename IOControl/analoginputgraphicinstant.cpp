#include "analoginputgraphicinstant.h"
#include "ui_analoginputgraphicinstant.h"
#include "iodeviceinfo.h"

AnalogInputGraphicInstant::AnalogInputGraphicInstant(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::AnalogInputGraphicInstant)
{
    ui->setupUi(this);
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
