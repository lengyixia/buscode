#include "Service_3e.h"
#include "ui_service_3e.h"

Service_3e::Service_3e(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_3e)
{
    ui->setupUi(this);

    for (int i = 0x01;i <= 0x7F;i++) {
        QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        ui->cmbSubFunction0x3E->addItem(base);
    }
    ui->cmbSubFunction0x3E->setCurrentIndex(item->serviceData.at(0));
    ui->ckSuppressPosRes0x3E->setChecked(item->serviceData.at(0)&0x80);

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_3e::~Service_3e()
{
    delete ui;
}



void Service_3e::on_cmbSubFunction0x3E_currentIndexChanged(int index)
{
    char in=index;
    if(ui->ckSuppressPosRes0x3E->isChecked())
        in|=0x80;
    QByteArray arr;
    arr.append(in);

    setServiceData(arr);
}


void Service_3e::on_ckSuppressPosRes0x3E_toggled(bool checked)
{
    char in=ui->cmbSubFunction0x3E->currentIndex();
    if(checked)
        in|=0x80;
    QByteArray arr;
    arr.append(in);

    setServiceData(arr);
}

