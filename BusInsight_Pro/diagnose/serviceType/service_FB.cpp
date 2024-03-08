#include "Service_FB.h"
#include "ui_Service_FB.h"

Service_FB::Service_FB(ModelItem* item,QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_FB)
{
    ui->setupUi(this);
    ui->leServiceName0xFB->setText(item->Name);
    ui->leReqId0xFB->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0xFB->setText(QString::number(item->intermalResponseId,16));
}

Service_FB::~Service_FB()
{
    delete ui;
}
