#include "iosetting.h"
#include "ui_iosetting.h"
#include "iodeviceinfo.h"

IOSetting::IOSetting(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::IOSetting)
{
    ui->setupUi(this);
    queryIODevice();
}

IOSetting::~IOSetting()
{
    delete ui;
}

void IOSetting::queryIODevice()
{
    QStringList ioChannels;
    IODeviceInfo::getInstance().getIOChns(ioChannels);
    if (IODeviceInfo::getInstance().getCurrentDeviceName().isEmpty() && ioChannels.size())
        IODeviceInfo::getInstance().setCurrentDeviceName(ioChannels[0]);
    if (IODeviceInfo::getInstance().getCurrentDeviceName().isEmpty())
        return;
    ui->cb_ioDevice->addItems(ioChannels);
    ui->cb_ioDevice->setCurrentText(IODeviceInfo::getInstance().getCurrentDeviceName());

    // 获取AI采集KB值
    float k, b;
    IODeviceInfo::getInstance().getAICalcCoeff(ui->cb_channelSelectAI->currentIndex(), (AIVolRange)ui->cb_aiRange->currentIndex(), &k, &b);
    ui->le_Offset->setText(QString::number(k));
    ui->le_zeroOffset_2->setText(QString::number(b));

    // 获取AO输出的两个Offset
    c_uint32_t fullRangeOffset, zeroOffset;
    IODeviceInfo::getInstance().getAoCalcPara(ui->cb_channelSelectAO->currentIndex(), ui->cb_aoRange->currentIndex(), &fullRangeOffset, &zeroOffset);
    ui->le_zeroOffset->setText(QString::number(zeroOffset));
    ui->le_fullRangeOffset->setText(QString::number(fullRangeOffset));
}

void IOSetting::on_pb_calibration_clicked()
{
    IODeviceInfo::getInstance().writeAoOutputValue(ui->cb_channelSelectAO->currentIndex(),ui->le_outputValue->text().toUInt());
}

void IOSetting::on_pb_refresh_clicked()
{
    IODeviceInfo::getInstance().setCurrentDeviceName(ui->cb_ioDevice->currentText());
    queryIODevice();
}

void IOSetting::on_pb_Apply_clicked()
{
    IODeviceInfo::getInstance().setCurrentDeviceName(ui->cb_ioDevice->currentText());
    IODeviceInfo::getInstance().setAoCalcPara(ui->cb_channelSelectAO->currentIndex(), ui->cb_aoRange->currentIndex(), ui->le_fullRangeOffset->text().toUInt(), ui->le_zeroOffset_2->text().toUInt());
    IODeviceInfo::getInstance().setAICalcCoeff(ui->cb_channelSelectAI->currentIndex(), AIVolRange(ui->cb_aiRange->currentIndex()), ui->le_Offset->text().toFloat(), ui->le_zeroOffset->text().toFloat());
}
