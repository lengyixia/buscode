#include "Service_36.h"
#include "ui_Service_36.h"

Service_36::Service_36(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_36)
{
    ui->setupUi(this);
    ui->leServiceName0x36->setText(item->Name);
    ui->rbFunctionalRequest0x36->setChecked(item->isFunctionalRequest);
    ui->leReqId0x36->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x36->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x36->setPlainText(item->getDisplayData().toHex(' '));

    ui->pteRawData0x36->setPlainText(item->userDefineData.toHex());
}

Service_36::~Service_36()
{
    delete ui;
}
