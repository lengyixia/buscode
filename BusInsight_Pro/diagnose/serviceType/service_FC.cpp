#include "Service_FC.h"
#include "ui_service_FC.h"

Service_FC::Service_FC(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_FC)
{
    ui->setupUi(this);


    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);


}

Service_FC::~Service_FC()
{
    delete ui;
}


