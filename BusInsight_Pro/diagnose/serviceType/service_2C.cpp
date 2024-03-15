#include "Service_2C.h"
#include "ui_service_2C.h"

Service_2C::Service_2C(ModelItem* item,QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_2C)
{
    ui->setupUi(this);
    ui->cmbDefineByIdentifier0x2C->setCurrentIndex(item->serviceData.at(0));
    ui->cmbDidNumberUpper0x2C->setCurrentIndex(item->serviceData.at(1));
    ui->cmbDidNumberLower0x2C->setCurrentIndex(item->serviceData.at(2));


    //初始化用户自定义数据
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_2C::~Service_2C()
{
    delete ui;
}


