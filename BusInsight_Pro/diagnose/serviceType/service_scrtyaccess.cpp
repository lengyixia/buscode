#include "service_scrtyaccess.h"
#include "ui_service_scrtyaccess.h"

Service_ScrtyAccess::Service_ScrtyAccess(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_ScrtyAccess)
{
    ui->setupUi(this);
    ui->leServiceName0x27->setText(item->Name);
    ui->rbFunctionalRequest0x27->setChecked(item->isFunctionalRequest);
    ui->leReqId0x27->setText(QString::number(item->internalRequestId,16));
    ui->leResponseId0x27->setText(QString::number(item->intermalResponseId,16));
    ui->pteRawDataDisplay0x27->setPlainText(item->getDisplayData().toHex(' '));

}

Service_ScrtyAccess::~Service_ScrtyAccess()
{
    delete ui;
}
