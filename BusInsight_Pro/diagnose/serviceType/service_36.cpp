#include "Service_36.h"
#include "ui_service_36.h"

Service_36::Service_36(ModelItem *item, QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_36)
{
    ui->setupUi(this);
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_36::~Service_36()
{
    delete ui;
}



