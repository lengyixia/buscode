#include "Service_85.h"
#include "ui_Service_85.h"

Service_85::Service_85(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_85)
{
    ui->setupUi(this);
    ui->leServiceName0x85->setText(item->Name);
    ui->rbFunctionalRequest0x85->setChecked(item->isFunctionalRequest);
    ui->leReqId0x85->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x85->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x85->setPlainText(item->getDisplayData().toHex(' '));

    ui->cmbDTCSettingType0x85->setCurrentIndex(item->serviceData.at(0)&0x7f);
    ui->ckSuppressPosRes0x85->setChecked(item->serviceData.at(0)&0x80);
}

Service_85::~Service_85()
{
    delete ui;
}
