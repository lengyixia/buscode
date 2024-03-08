#include "Service_22.h"
#include "ui_service_22.h"

Service_22::Service_22(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_22)
{
    ui->setupUi(this);
    ui->leServiceName0x22->setText(item->Name);
    ui->rbFunctionalRequest0x22->setChecked(item->isFunctionalRequest);
    ui->leReqId0x22->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x22->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x22->setPlainText(item->getDisplayData().toHex(' '));

    //用户定义数据初始化
}

Service_22::~Service_22()
{
    delete ui;
}
