#include "Service_31.h"
#include "ui_service_31.h"

Service_31::Service_31(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_31)
{
    ui->setupUi(this);

    ui->leServiceName0x31->setText(item->Name);
    ui->rbFunctionalRequest0x31->setChecked(item->isFunctionalRequest);
    ui->leReqId0x31->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x31->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x31->setPlainText(item->getDisplayData().toHex(' '));

    ui->cmbRoutineControlType0x31->setCurrentIndex(item->serviceData.at(0)&0x7f);
    ui->ckSuppressPosRes0x31->setChecked(item->serviceData.at(0)&0x80);
    ui->leRoutineIdentifier0x31->setText(item->userDefineData.left(2).toHex());
    ui->pteRawData0x31->setPlainText(item->userDefineData.right(item->userDefineData.size()-2).toHex());

    //初始化用户数据
}

Service_31::~Service_31()
{
    delete ui;
}
