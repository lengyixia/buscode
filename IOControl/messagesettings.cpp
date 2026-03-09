#include "messagesettings.h"
#include "ui_messagesettings.h"
#include "signalsettings.h"

MessageSettings::MessageSettings(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MessageSettings)
{
    ui->setupUi(this);
    setWindowTitle("Message Settings");
}

MessageSettings::~MessageSettings()
{
    delete ui;
}

void MessageSettings::on_tb_addMessage_clicked()
{
    int count = ui->tableWidget->rowCount();
    ui->tableWidget->setRowCount(count + 1);
}

void MessageSettings::on_tb_messageSetting_clicked()
{
    SignalSettings settings;
    settings.exec();
}

void MessageSettings::on_tb_deleteMessage_clicked()
{
    int index = ui->tableWidget->currentRow();
    ui->tableWidget->removeRow(index);
}
