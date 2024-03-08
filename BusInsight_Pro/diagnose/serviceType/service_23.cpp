#include "Service_23.h"
#include "ui_Service_23.h"

Service_23::Service_23(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_23)
{
    ui->setupUi(this);
    ui->leServiceName0x23->setText(item->Name);
    ui->rbFunctionalRequest0x23->setChecked(item->isFunctionalRequest);
    ui->leReqId0x23->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x23->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x23->setPlainText(item->getDisplayData().toHex(' '));

    ui->cmbMemoryAddrLength0x23->setCurrentIndex((item->serviceData.at(0)&0x0f)-1);
    ui->cmbMemorySizeLength0x23->setCurrentIndex((item->serviceData.at(0)>>4&0x0f)-1);

    //初始化用户数据
}

Service_23::~Service_23()
{
    delete ui;
}
