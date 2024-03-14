#include "Service_2f.h"
#include "ui_service_2f.h"

Service_2f::Service_2f(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_2f)
{
    ui->setupUi(this);
    ui->pteRawDataDisplay0x2F->setPlainText(item->getTxData().toHex(' '));
    ui->leDataIdentifier0x2F->setText(item->serviceData.toHex());
    ui->ckControlMaskBits0x2F->setCheckable(item->otherBool1);

    //初始化用户输入的数据
     
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_2f::~Service_2f()
{
    delete ui;
}



void Service_2f::on_leDataIdentifier0x2F_editingFinished()
{
    QString str=ui->leDataIdentifier0x2F->text();
    item->serviceData=QByteArray::fromHex(str.toLatin1());

    noticfyChange();
}

