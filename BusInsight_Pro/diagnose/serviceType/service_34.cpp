#include "Service_34.h"
#include "ui_Service_34.h"

Service_34::Service_34(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_34)
{
    ui->setupUi(this);
    ui->leServiceName0x34->setText(item->Name);
    ui->rbFunctionalRequest0x34->setChecked(item->isFunctionalRequest);
    ui->leReqId0x34->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x34->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x34->setPlainText(item->getDisplayData().toHex(' '));

    ui->pteRawData0x34->setPlainText(item->userDefineData.toHex());

}

Service_34::~Service_34()
{
    delete ui;
}
