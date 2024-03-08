#include "Service_19.h"
#include "ui_service_19.h"

Service_19::Service_19(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_19)
{
    ui->setupUi(this);
    ui->leServiceName0x19->setText(item->Name);
    ui->rbFunctionalRequest0x19->setChecked(item->isFunctionalRequest);
    ui->leReqId0x19->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x19->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x19->setPlainText(item->getDisplayData().toHex(' '));
    ui->cmbSubFunction0x19->setCurrentIndex(item->serviceData.at(0)&0x7f);
    ui->ckSuppressPosRes0x19->setChecked(item->serviceData.at(0)&0x80);

    //用户数据初始化

}

Service_19::~Service_19()
{
    delete ui;
}
