#include "Service_35.h"
#include "ui_Service_35.h"

Service_35::Service_35(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_35)
{
    ui->setupUi(this);
    ui->leServiceName0x35->setText(item->Name);
    ui->rbFunctionalRequest0x35->setChecked(item->isFunctionalRequest);
    ui->leReqId0x35->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x35->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x35->setPlainText(item->getDisplayData().toHex(' '));

    ui->pteRawData0x35->setPlainText(item->userDefineData.toHex());
}

Service_35::~Service_35()
{
    delete ui;
}
