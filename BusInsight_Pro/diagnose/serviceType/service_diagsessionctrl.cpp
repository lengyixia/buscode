#include "service_diagsessionctrl.h"
#include "ui_service_diagsessionctrl.h"

Service_DiagSessionCtrl::Service_DiagSessionCtrl(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_DiagSessionCtrl)
{
    ui->setupUi(this);
    for(int i=0x06;i<=0x7f;i++)
    {
        QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        ui->cmbDiagSession0x10->addItem(base);
    }
    ui->cmbDiagSession0x10->setCurrentIndex((item->serviceData.at(0)&0x7f)-1);
    ui->ckSuppressPosRes0x10->setChecked(item->serviceData.at(0)&0x80);

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_DiagSessionCtrl::~Service_DiagSessionCtrl()
{
    delete ui;
}




void Service_DiagSessionCtrl::on_cmbDiagSession0x10_currentIndexChanged(int index)
{
    QByteArray arr;
    char ch=index+1;
    if(ui->ckSuppressPosRes0x10->isChecked())
        ch|=0x80;
    arr.append(ch);
    setServiceData(arr);
}


void Service_DiagSessionCtrl::on_ckSuppressPosRes0x10_toggled(bool checked)
{
    char index=ui->cmbDiagSession0x10->currentIndex()+1;
    if(checked)
        index|=0x80;
    QByteArray arr;
    arr.append(index);
    setServiceData(arr);
}

