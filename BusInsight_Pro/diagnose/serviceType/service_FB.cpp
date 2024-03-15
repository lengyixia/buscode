#include "Service_FB.h"
#include "ui_service_FB.h"

Service_FB::Service_FB(ModelItem* item,QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_FB)
{
    ui->setupUi(this);

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

}

Service_FB::~Service_FB()
{
    delete ui;
}



