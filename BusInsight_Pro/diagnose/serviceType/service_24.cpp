#include "Service_24.h"
#include "ui_Service_24.h"

Service_24::Service_24(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_24)
{
    ui->setupUi(this);
    ui->leServiceName0x24->setText(item->Name);
    ui->rbFunctionalRequest0x24->setChecked(item->isFunctionalRequest);
    ui->leReqId0x24->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x24->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x24->setPlainText(item->getDisplayData().toHex(' '));

    ui->leDataIdentifier0x24->setText(item->serviceData.toHex(' '));

    //初始化用户数据
}

Service_24::~Service_24()
{
    delete ui;
}
