#include "service_delay.h"
#include "ui_service_delay.h"

Service_Delay::Service_Delay(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_Delay)
{
    ui->setupUi(this);
    ui->leDelay0xFE->setText(item->serviceData);

    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);
}

Service_Delay::~Service_Delay()
{
    delete ui;
}



void Service_Delay::on_leDelay0xFE_editingFinished()
{
    item->serviceData=ui->leDelay0xFE->text().toLatin1();
}

