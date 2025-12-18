#include "showdeviceipinfodialog.h"
#include "ui_showdeviceipinfodialog.h"
#include "canconnmanager.h"


ShowDeviceIpInfoDialog::ShowDeviceIpInfoDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ShowDeviceIpInfoDialog)
{
    ui->setupUi(this);
    model=new DeviceIpAddrInfoModel(this);
    ui->showInfoTableView->setModel(model);
    ui->showInfoTableView->setColumnWidth(0,150);
    ui->showInfoTableView->setColumnWidth(1,180);
    ui->showInfoTableView->setColumnWidth(2,150);
    connect(CANConnManager::instance(),&CANConnManager::devIpDetected,this,&ShowDeviceIpInfoDialog::updateDevIpInfo);
    updateDevIpInfo();
}

ShowDeviceIpInfoDialog::~ShowDeviceIpInfoDialog()
{
    delete ui;
}

void ShowDeviceIpInfoDialog::updateDevIpInfo()
{
    auto list= CANConnManager::instance()->getDevIpInfoList();
    model->updateModelData(list);
}

void ShowDeviceIpInfoDialog::on_pushButton_2_clicked()
{
    updateDevIpInfo();
}


void ShowDeviceIpInfoDialog::on_pushButton_clicked()
{
    accept();
}

