#include "service_delay.h"
#include "ui_service_delay.h"

Service_Delay::Service_Delay(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_Delay)
{
    ui->setupUi(this);
    int num=*(int*)item->userDefineData.data();
    ui->leDelay0xFE->setText(QString::number(num));


    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);
}

Service_Delay::~Service_Delay()
{
    delete ui;
}



void Service_Delay::on_leDelay0xFE_editingFinished()
{
    int num=ui->leDelay0xFE->text().toInt();
    QByteArray arr((char*)&num,sizeof(num));
    item->serviceData=arr;
}

