#include "Service_83.h"
#include "ui_Service_83.h"

Service_83::Service_83(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_83)
{
    ui->setupUi(this);
    ui->leServiceName0x83->setText(item->Name);
    ui->rbFunctionalRequest0x83->setChecked(item->isFunctionalRequest);
    ui->leReqId0x83->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x83->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x83->setPlainText(item->getDisplayData().toHex(' '));

    ui->pteRawData0x83->setPlainText(item->userDefineData.toHex());
}

Service_83::~Service_83()
{
    delete ui;
}
