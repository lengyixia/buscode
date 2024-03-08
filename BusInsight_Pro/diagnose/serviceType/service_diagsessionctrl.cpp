#include "service_diagsessionctrl.h"
#include "ui_service_diagsessionctrl.h"

Service_DiagSessionCtrl::Service_DiagSessionCtrl(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_DiagSessionCtrl)
{
    ui->setupUi(this);
    ui->leServiceName0x10->setText(item->Name);
    ui->rbFunctionalRequest0x10->setChecked(item->isFunctionalRequest);
    ui->leReqId0x10->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x10->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x10->setPlainText(item->getDisplayData().toHex(' '));

    ui->cmbDiagSession0x10->setCurrentIndex((item->serviceData.at(0)&0x7f)-1);
    ui->ckSuppressPosRes0x10->setChecked(item->serviceData.at(0)&0x80);
}

Service_DiagSessionCtrl::~Service_DiagSessionCtrl()
{
    delete ui;
}
