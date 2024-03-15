#include "service_scrtyaccess.h"
#include "ui_service_scrtyaccess.h"

Service_ScrtyAccess::Service_ScrtyAccess(ModelItem *item, QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_ScrtyAccess)
{
    ui->setupUi(this);
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);

}

Service_ScrtyAccess::~Service_ScrtyAccess()
{
    delete ui;
}



