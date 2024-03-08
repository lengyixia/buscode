#include "Service_2A.h"
#include "ui_Service_2A.h"

Service_2A::Service_2A(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_2A)
{
    ui->setupUi(this);
    ui->leServiceName0x2A->setText(item->Name);
    ui->rbFunctionalRequest0x2A->setChecked(item->isFunctionalRequest);
    ui->leReqId0x2A->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x2A->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x2A->setPlainText(item->getDisplayData().toHex(' '));

    ui->cmbTransmissionMode0x2A->setCurrentIndex(item->serviceData.at(0));
    //初始化用户自定义数据，待添加

}

Service_2A::~Service_2A()
{
    delete ui;
}
