#include "Service_37.h"
#include "ui_Service_37.h"

Service_37::Service_37(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_37)
{
    ui->setupUi(this);

    ui->leServiceName0x37->setText(item->Name);
    ui->rbFunctionalRequest0x37->setChecked(item->isFunctionalRequest);
    ui->leReqId0x37->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x37->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x37->setPlainText(item->getDisplayData().toHex(' '));

    ui->pteRawData0x37->setPlainText(item->userDefineData.toHex());
}

Service_37::~Service_37()
{
    delete ui;
}
