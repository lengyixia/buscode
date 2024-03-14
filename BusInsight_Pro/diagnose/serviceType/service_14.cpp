#include "Service_14.h"
#include "ui_Service_14.h"

Service_14::Service_14(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_14)
{
    ui->setupUi(this);
    ui->leServiceName0x14->setText(item->Name);
    ui->rbFunctionalRequest0x14->setChecked(item->isFunctionalRequest);
    ui->leReqId0x14->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x14->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x14->setPlainText(item->getDisplayData().toHex(' '));
    ui->rbPreDefinedClear0x14->setChecked(!item->userDataEnable) ;
    ui->rbCustomDTCGroup0x14->setChecked(item->userDataEnable);
    ui->cmbPreDefinedClearType0x14->setCurrentIndex(item->serviceData.at(0));
    ui->leCustomDTCGroup0x14->setText(item->userDefineData.toHex());
}

Service_14::~Service_14()
{
    delete ui;
}
