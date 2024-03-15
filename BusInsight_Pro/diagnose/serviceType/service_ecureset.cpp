#include "service_ecureset.h"
#include "ui_service_ecureset.h"

Service_ECUReset::Service_ECUReset(ModelItem *item, QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_ECUReset)
{
    ui->setupUi(this);
    ui->cmbResetType0x11->setCurrentIndex((item->serviceData.at(0)&0x7f));
    ui->ckSuppressPosRes0x11->setChecked(item->serviceData.at(0)&0x80);

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_ECUReset::~Service_ECUReset()
{
    delete ui;
}



void Service_ECUReset::on_cmbResetType0x11_currentIndexChanged(int index)
{
    QByteArray arr;
    char ch=index;
    if(ui->ckSuppressPosRes0x11->isChecked())
        ch|=0x80;
    arr.append(ch);
    setServiceData(arr);
}


void Service_ECUReset::on_ckSuppressPosRes0x11_toggled(bool checked)
{
    char index=ui->cmbResetType0x11->currentIndex();
    if(checked)
        index|=0x80;
    QByteArray arr;
    arr.append(index);
    setServiceData(arr);
}

