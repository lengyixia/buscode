#include "Service_2e.h"
#include "ui_Service_2e.h"

Service_2e::Service_2e(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_2e)
{
    ui->setupUi(this);
    ui->leServiceName0x2E->setText(item->Name);
    ui->rbFunctionalRequest0x2E->setChecked(item->isFunctionalRequest);
    ui->leReqId0x2E->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x2E->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x2E->setPlainText(item->getDisplayData().toHex(' '));

   //初始化用户输入的数据
    ui->leDataIdentifier0x2E->setText(item->serviceData.toHex());
    ui->leDataRecord0x2E->setText(item->userDefineData.toHex());
}

Service_2e::~Service_2e()
{
    delete ui;
}
