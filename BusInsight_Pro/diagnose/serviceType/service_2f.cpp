#include "Service_2f.h"
#include "ui_Service_2f.h"

Service_2f::Service_2f(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_2f)
{
    ui->setupUi(this);
    ui->leServiceName0x2F->setText(item->Name);
    ui->rbFunctionalRequest0x2F->setChecked(item->isFunctionalRequest);
    ui->leReqId0x2F->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x2F->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x2F->setPlainText(item->getDisplayData().toHex(' '));


    ui->leDataIdentifier0x2F->setText(item->serviceData.toHex());
    ui->ckDataIdentifier0x2F->setChecked(item->userDataEnable);
    ui->ckControlMaskBits0x2F->setCheckable(item->otherBool1);

    //初始化用户输入的数据

}

Service_2f::~Service_2f()
{
    delete ui;
}
