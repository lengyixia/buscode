#include "service_ecureset.h"
#include "ui_service_ecureset.h"

Service_ECUReset::Service_ECUReset(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_ECUReset)
{
    ui->setupUi(this);
    ui->leServiceName0x11->setText(item->Name);
    ui->rbFunctionalRequest0x11->setChecked(item->isFunctionalRequest);
    ui->leReqId0x11->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x11->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x11->setPlainText(item->getDisplayData().toHex(' '));

    ui->cmbResetType0x11->setCurrentIndex((item->serviceData.at(0)&0x7f));
    ui->ckSuppressPosRes0x11->setChecked(item->serviceData.at(0)&0x80);
}

Service_ECUReset::~Service_ECUReset()
{
    delete ui;
}
