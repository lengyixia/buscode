#include "Service_2C.h"
#include "ui_Service_2C.h"

Service_2C::Service_2C(ModelItem* item,QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_2C)
{
    ui->setupUi(this);
    ui->leServiceName0x2C->setText(item->Name);
    ui->rbFunctionalRequest0x2C->setChecked(item->isFunctionalRequest);
    ui->leReqId0x2C->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x2C->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x2C->setPlainText(item->getDisplayData().toHex(' '));

    ui->cmbDefineByIdentifier0x2C->setCurrentIndex(item->serviceData.at(0));
    ui->cmbDidNumberUpper0x2C->setCurrentIndex(item->serviceData.at(1));
    ui->cmbDidNumberLower0x2C->setCurrentIndex(item->serviceData.at(2));


    //初始化用户自定义数据
}

Service_2C::~Service_2C()
{
    delete ui;
}
