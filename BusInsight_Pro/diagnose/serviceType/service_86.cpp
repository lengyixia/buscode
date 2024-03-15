#include "Service_86.h"
#include "ui_service_86.h"

Service_86::Service_86(ModelItem *item, QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_86)
{
    ui->setupUi(this);

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_86::~Service_86()
{
    delete ui;
}



