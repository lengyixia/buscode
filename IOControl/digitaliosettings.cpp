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
    initPortUI();
}

DigitalIoSettings::~DigitalIoSettings()
{
    delete ui;
}

void DigitalIoSettings::on_pb_cancel_clicked()
{
    reject();
}

void DigitalIoSettings::on_pb_apply_clicked()
{


}

void DigitalIoSettings::on_pb_save_clicked()
{
    // 调用接口将页面信息保存在设备当中
}

void DigitalIoSettings::initPortUI()
{
    // 调用SDK获取端口数量
    int portNum = IODeviceInfo::getInstance().getDIOPortNum();
    ui->wg_portMode->setPortNum(portNum, 0x9ef2bb, 0x777877, "Input Mode", "Output Mode");
    ui->wg_portState->setPortNum(portNum, 0x549164, 0x763029, "High", "Low");

    // 调用SDK获取每个端口工作模式
    QList<c_uint8_t> portModes;
    IODeviceInfo::getInstance().getDIOMode(portModes);
    ui->wg_portMode->setButtonState(portModes);

    // 调用SDK获取每个端口的电平

}

void DigitalIoSettings::on_pb_refresh_clicked()
{

}
