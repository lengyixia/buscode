#include "digitaliosettings.h"
#include "ui_digitaliosettings.h"
#include "iodeviceinfo.h"
#include <QDebug>

DigitalIoSettings::DigitalIoSettings(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DigitalIoSettings)
{
    ui->setupUi(this);
    setWindowTitle("Digital I/O Page");
    // 后续读取IO信息看IO工作在什么模式，切换对应stackWidget
    ui->stackedWidget->setCurrentIndex(0);
    ui->rb_normalOutput->setChecked(true);
}

DigitalIoSettings::~DigitalIoSettings()
{
    delete ui;
}

void DigitalIoSettings::on_rb_normalOutput_toggled(bool checked)
{
    if (checked)
        ui->stackedWidget->setCurrentIndex(0);
}

void DigitalIoSettings::on_rb_pwmOutput_toggled(bool checked)
{
    if (checked)
        ui->stackedWidget->setCurrentIndex(1);
}

void DigitalIoSettings::on_pb_cancel_clicked()
{
    reject();
}

void DigitalIoSettings::on_pb_apply_clicked()
{
    // 调用接口根据页面信息对设备进行配置
    QString deviceName{IODeviceInfo::getInstance().getCurrentDeviceName()};
    // 设置DIO工作模式
    QList<tagDIOMode> dioModes;
    dioModes.push_back({0, ui->tb_d0->isChecked()});
    dioModes.push_back({1, ui->tb_d1->isChecked()});
    dioModes.push_back({2, ui->tb_d2->isChecked()});
    dioModes.push_back({3, ui->tb_d3->isChecked()});
    dioModes.push_back({4, ui->tb_d4->isChecked()});
    dioModes.push_back({5, ui->tb_d5->isChecked()});
    dioModes.push_back({6, ui->tb_d6->isChecked()});
    dioModes.push_back({7, ui->tb_d7->isChecked()});
    dioModes.push_back({8, ui->tb_d8->isChecked()});
    dioModes.push_back({9, ui->tb_d9->isChecked()});
    dioModes.push_back({10, ui->tb_d10->isChecked()});
    dioModes.push_back({11, ui->tb_d11->isChecked()});
    dioModes.push_back({12, ui->tb_d12->isChecked()});
    dioModes.push_back({13, ui->tb_d13->isChecked()});
    dioModes.push_back({14, ui->tb_d14->isChecked()});
    dioModes.push_back({15, ui->tb_d15->isChecked()});
    int ret = IODeviceInfo::getInstance().setDIOMode(dioModes);
    qDebug() << "setDIOMode" << ret;
    // 使能DI自动采集
    ret = IODeviceInfo::getInstance().setEnableDIAutoAcquisition(true);
    // 设置DO输出电平

}

void DigitalIoSettings::on_pb_save_clicked()
{
    // 调用接口将页面信息保存在设备当中
}
