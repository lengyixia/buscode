#include "Service_3D.h"
#include "ui_Service_3D.h"

Service_3D::Service_3D(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_3D)
{
    ui->setupUi(this);
    ui->leServiceName0x3D->setText(item->Name);
    ui->rbFunctionalRequest0x3D->setChecked(item->isFunctionalRequest);
    ui->leReqId0x3D->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x3D->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x3D->setPlainText(item->getDisplayData().toHex(' '));

    //初始化用户数据
    ui->pteRawData0x3D->setPlainText(item->userDefineData.toHex());
}

Service_3D::~Service_3D()
{
    delete ui;
}
