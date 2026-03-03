#include "signalsettings.h"
#include "ui_signalsettings.h"
#include "signallayoutsettings.h"

SignalSettings::SignalSettings(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SignalSettings)
{
    ui->setupUi(this);
}

SignalSettings::~SignalSettings()
{
    delete ui;
}

void SignalSettings::on_tb_addSignal_clicked()
{
    int count = ui->tableWidget->rowCount();
    ui->tableWidget->setRowCount(count + 1);
}

void SignalSettings::on_tb_setSignal_clicked()
{
    SignalLayoutSettings settings;
    settings.exec();
}

void SignalSettings::on_tb_deleteSignal_clicked()
{
    int index = ui->tableWidget->currentRow();
    ui->tableWidget->removeRow(index);
}
