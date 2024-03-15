#include "service_84.h"
#include "ui_service_84.h"

Service_84::Service_84(ModelItem *item, QWidget *parent)
  : ServiceBase(item,parent)
    , ui(new Ui::Service_84)
{
    ui->setupUi(this);
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_84::~Service_84()
{
    delete ui;
}


