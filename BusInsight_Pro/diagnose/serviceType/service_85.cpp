#include "Service_85.h"
#include "ui_service_85.h"

Service_85::Service_85(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_85)
{
    ui->setupUi(this);
    for(int i=0x03;i<=0x7f;i++)
    {
        QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        ui->cmbDTCSettingType0x85->addItem(base);
    }
    ui->cmbDTCSettingType0x85->setCurrentIndex(item->serviceData.at(0)&0x7f);
    ui->ckSuppressPosRes0x85->setChecked(item->serviceData.at(0)&0x80);

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_85::~Service_85()
{
    delete ui;
}



void Service_85::on_cmbDTCSettingType0x85_currentIndexChanged(int index)
{
    QByteArray arr;
    char ch=index;
    if(ui->ckSuppressPosRes0x85->isChecked())
        ch|=0x80;
    arr.append(ch);
    setServiceData(arr);
}


void Service_85::on_ckSuppressPosRes0x85_toggled(bool checked)
{
    char index=ui->cmbDTCSettingType0x85->currentIndex();
    if(checked)
        index|=0x80;
    QByteArray arr;
    arr.append(index);
    setServiceData(arr);
}

