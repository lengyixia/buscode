#include "Service_14.h"
#include "ui_service_14.h"

Service_14::Service_14(ModelItem *item, QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_14)
{
    ui->setupUi(this);
    ui->rbPreDefinedClear0x14->setChecked(item->useDataKind==2) ;
    ui->leCustomDTCGroup0x14->setText(item->userDefineData.toHex());
    ui->rbCustomDTCGroup0x14->setChecked(item->useDataKind==1);
    ui->cmbPreDefinedClearType0x14->setCurrentIndex(item->serviceData.at(0));
    ui->leCustomDTCGroup0x14->setText(item->userDefineData.toHex());

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_14::~Service_14()
{
    delete ui;
}


void Service_14::on_rbCustomDTCGroup0x14_clicked()
{
    item->useDataKind=1;
    QByteArray arr=QByteArray::fromHex(ui->leCustomDTCGroup0x14->text().toLatin1());
    setUserDefineDataArray(arr);
    ui->leCustomDTCGroup0x14->setEnabled(true);
}


void Service_14::on_rbPreDefinedClear0x14_clicked()
{
    item->useDataKind=2;
    ui->leCustomDTCGroup0x14->setEnabled(false);
    noticfyChange();
}


void Service_14::on_cmbPreDefinedClearType0x14_currentIndexChanged(int index)
{
    setServiceData(index==0?QByteArrayLiteral("\x00\x00\x00"):QByteArrayLiteral("\xff\xff\xff"));
}


void Service_14::on_leCustomDTCGroup0x14_editingFinished()
{
    setUserDefineDataArray(QByteArray::fromHex(ui->leCustomDTCGroup0x14->text().toLatin1()));
}

