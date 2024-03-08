#include "Service_86.h"
#include "ui_Service_86.h"

Service_86::Service_86(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_86)
{
    ui->setupUi(this);
    ui->leServiceName0x86->setText(item->Name);
    ui->rbFunctionalRequest0x86->setChecked(item->isFunctionalRequest);
    ui->leReqId0x86->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x86->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x86->setPlainText(item->getDisplayData().toHex(' '));

    ui->pteRawData0x86->setPlainText(item->userDefineData.toHex());
}

Service_86::~Service_86()
{
    delete ui;
}
