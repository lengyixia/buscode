#include "service_28.h"
#include "ui_Service_28.h"

Service_28::Service_28(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_28)
{
    ui->setupUi(this);
    ui->leServiceName0x28->setText(item->Name);
    ui->rbFunctionalRequest0x28->setChecked(item->isFunctionalRequest);
    ui->leReqId0x28->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x28->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x28->setPlainText(item->getDisplayData().toHex(' '));

    ui->cmbControlType0x28->setCurrentIndex(item->serviceData.at(0)&0x7f);
    ui->ckSuppressPosRes0x28->setChecked(item->serviceData.at(0)&0x80);
    ui->cbNormalComm0x28->setChecked(item->serviceData.at(1)&0x01);
    ui->cbNetworkManagement0x28->setChecked(item->serviceData.at(1)&0x02);

    ui->rbAllNetworks0x28->setChecked(((item->serviceData.at(1)>>4)&0x0f)==0);
    ui->rbThisNetwork0x28->setChecked(((item->serviceData.at(1)>>4)&0x0f)==0xf);
    ui->rbSpecificNetwork0x28->setChecked(((item->serviceData.at(1)>>4)&0x0f)>0&&((item->serviceData.at(1)>>4)&0x0f)<0xf);

    //初始化用户数据
}

Service_28::~Service_28()
{
    delete ui;
}
