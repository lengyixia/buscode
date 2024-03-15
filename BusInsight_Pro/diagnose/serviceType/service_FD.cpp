#include "Service_FD.h"
#include "ui_service_FD.h"

Service_FD::Service_FD(ModelItem* item,QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_FD)
{
    ui->setupUi(this);

    //初始化
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

}

Service_FD::~Service_FD()
{
    delete ui;

}


