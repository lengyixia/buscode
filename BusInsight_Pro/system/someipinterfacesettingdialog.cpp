#include "someipinterfacesettingdialog.h"
#include "ui_someipinterfacesettingdialog.h"
#include "SettingsManager.h"

SomeIpInterfaceSettingDialog::SomeIpInterfaceSettingDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SomeIpInterfaceSettingDialog)
{
    ui->setupUi(this);
    this->setWindowTitle("SomeIp Settings");

    auto set=SettingsManager::instance()->getSettings();
    set->beginGroup(SomeIpGroup);
    ui->lineEdit->setText(set->value("InterfaceForSomeIp","192.168.99.99").toString());
    ui->spinBox->setValue(set->value("TcpServerPort",32400).toInt());
    ui->spinBox_2->setValue(set->value("UdpPortForTransdata",31400).toInt());
    ui->spinBox_3->setValue(set->value("ClientId",10).toInt());
    ui->checkBox->setChecked(set->value("EnableOptionMap",true).toBool());
    set->endGroup();
}

SomeIpInterfaceSettingDialog::~SomeIpInterfaceSettingDialog()
{
    delete ui;
}



void SomeIpInterfaceSettingDialog::on_pushButton_clicked()
{
    auto set=SettingsManager::instance()->getSettings();
    set->beginGroup(SomeIpGroup);
    set->setValue("InterfaceForSomeIp",ui->lineEdit->text());
    set->setValue("TcpServerPort",ui->spinBox->value());
    set->setValue("UdpPortForTransdata",ui->spinBox_2->value());
    set->setValue("ClientId",ui->spinBox_3->value());
    set->setValue("EnableOptionMap",ui->checkBox->isChecked());
    set->endGroup();
    set->sync();
    accept();
}


void SomeIpInterfaceSettingDialog::on_pushButton_2_clicked()
{
    reject();
}

