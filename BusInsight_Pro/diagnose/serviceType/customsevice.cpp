#include "customsevice.h"
#include "ui_customsevice.h"

CustomSevice::CustomSevice(ModelItem *info, QWidget *parent)
    : QWidget(parent),ServiceBase(info)
    , ui(new Ui::CustomSevice)
{
    ui->setupUi(this);
    ui->leServiceName0xFF->setText(item->Name);
    ui->rbFunctionalRequest0xFF->setChecked(item->isFunctionalRequest);
    ui->leReqId0xFF->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0xFF->setText(QString::number(item->intermalResponseId,16));
    ui->ckSuppressPosRes0xFF->setChecked(item->noResponse);
    ui->pteRawDataDisplay0xFF->setPlainText(item->getDisplayData().toHex(' '));
}

CustomSevice::~CustomSevice()
{
    delete ui;
}
