#include "service_84.h"
#include "ui_Service_84.h"

Service_84::Service_84(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_84)
{
    ui->setupUi(this);

    ui->leServiceName0x84->setText(item->Name);
    ui->rbFunctionalRequest0x84->setChecked(item->isFunctionalRequest);
    ui->leReqId0x84->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x84->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x84->setPlainText(item->getDisplayData().toHex(' '));

    ui->pteRawData0x84->setPlainText(item->userDefineData.toHex());
}

Service_84::~Service_84()
{
    delete ui;
}
