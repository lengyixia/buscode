#include "Service_2A.h"
#include "ui_service_2A.h"

Service_2A::Service_2A(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_2A)
{
    ui->setupUi(this);
    ui->cmbTransmissionMode0x2A->setCurrentIndex(item->serviceData.at(0));
    //初始化用户自定义数据，待添加


    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_2A::~Service_2A()
{
    delete ui;
}



