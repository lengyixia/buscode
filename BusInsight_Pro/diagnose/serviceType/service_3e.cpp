#include "Service_3e.h"
#include "ui_Service_3e.h"

Service_3e::Service_3e(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_3e)
{
    ui->setupUi(this);
    ui->leServiceName0x3E->setText(item->Name);
    ui->rbFunctionalRequest0x3E->setChecked(item->isFunctionalRequest);
    ui->leReqId0x3E->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x3E->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x3E->setPlainText(item->getDisplayData().toHex(' '));
    ui->cmbSubFunction0x3E->setCurrentIndex(item->serviceData.at(0));
    ui->ckSuppressPosRes0x3E->setChecked(item->serviceData.at(0)&0x80);
}

Service_3e::~Service_3e()
{
    delete ui;
}
