#include "Service_FC.h"
#include "ui_Service_FC.h"

Service_FC::Service_FC(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_FC)
{
    ui->setupUi(this);
    ui->leServiceName0xFC->setText(item->Name);
    ui->leReqId0xFC->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0xFC->setText(QString::number(item->intermalResponseId,16));



}

Service_FC::~Service_FC()
{
    delete ui;
}
