#include "Service_87.h"
#include "ui_Service_87.h"

Service_87::Service_87(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_87)
{
    ui->setupUi(this);
    ui->leServiceName0x87->setText(item->Name);
    ui->rbFunctionalRequest0x87->setChecked(item->isFunctionalRequest);
    ui->leReqId0x87->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x87->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x87->setPlainText(item->getDisplayData().toHex(' '));

    ui->pteRawData0x87->setPlainText(item->userDefineData.toHex());
}

Service_87::~Service_87()
{
    delete ui;
}
