#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "digitaliosettings.h"
#include "messagesettings.h"
#include "analoginputgraphic.h"
#include "bufferedanalogoutputgraphic.h"
#include "editframedialog.h"
#include "iosetting.h"
#include "iodeviceinfo.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // 获取所有可获取设备，选择第一个设备作为默认使用设备
    QStringList ioChannels;
    IODeviceInfo::getInstance().getIOChns(ioChannels);
    if (ioChannels.size())
        IODeviceInfo::getInstance().setCurrentDeviceName(ioChannels[0]);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_tb_digitalIoput_clicked()
{
    DigitalIoSettings settings;
    settings.exec();
}

void MainWindow::on_tb_analogInput_clicked()
{
    AnalogInputGraphic *graphic = new AnalogInputGraphic;
    graphic->show();
}

void MainWindow::on_tb_analogOutput_clicked()
{
    BufferedAnalogOutputGraphic *graphic = new BufferedAnalogOutputGraphic;
    graphic->show();
}

void MainWindow::on_tb_messageSettings_clicked()
{
    MessageSettings dialog;
    dialog.exec();
}

void MainWindow::on_tb_ioSettings_clicked()
{
    IOSetting iosetting;
    iosetting.exec();
}
