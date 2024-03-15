#include "Service_2e.h"
#include "ui_Service_2e.h"

Service_2e::Service_2e(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_2e)
{
    ui->setupUi(this);

   //初始化用户输入的数据
    ui->dataId->setText(item->serviceData.toHex());
    ui->dataRecord->setText(item->userDefineData.toHex());
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_2e::~Service_2e()
{
    delete ui;
}



void Service_2e::on_dataId_editingFinished()
{
    QString str=ui->dataId->text();
    item->serviceData=QByteArray::fromHex(str.toLatin1());

    noticfyChange();
}


void Service_2e::on_dataRecord_editingFinished()
{
    QString str=ui->dataRecord->text();
    item->userDefineData=QByteArray::fromHex(str.toLatin1());

    noticfyChange();
}

