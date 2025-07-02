#include "service_28.h"
#include "ui_service_28.h"

Service_28::Service_28(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_28)
{
    ui->setupUi(this);

    for(int i=0x06;i<=0x7f;i++)
    {
        QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        ui->cmbControlType0x28->addItem(base);
    }
    ui->cmbControlType0x28->blockSignals(true);
    ui->cmbControlType0x28->setCurrentIndex(item->serviceData.at(0)&0x7f);
    ui->cmbControlType0x28->blockSignals(false);
    ui->ckSuppressPosRes0x28->blockSignals(true);
    ui->ckSuppressPosRes0x28->setChecked(item->serviceData.at(0)&0x80);
    ui->ckSuppressPosRes0x28->blockSignals(false);

    ui->cbNormalComm0x28->blockSignals(true);
    ui->cbNormalComm0x28->setChecked(item->userDefineData.at(0)&0x01);
    ui->cbNormalComm0x28->blockSignals(false);
    ui->cbNetworkManagement0x28->blockSignals(true);
    ui->cbNetworkManagement0x28->setChecked(item->userDefineData.at(0)&0x02);
    ui->cbNetworkManagement0x28->blockSignals(false);
    ui->rbAllNetworks0x28->blockSignals(true);
    ui->rbAllNetworks0x28->setChecked(((item->userDefineData.at(0)>>4)&0x0f)==0);
    ui->rbAllNetworks0x28->blockSignals(false);
    ui->rbThisNetwork0x28->blockSignals(true);
    ui->rbThisNetwork0x28->setChecked(((item->userDefineData.at(0)>>4)&0x0f)==0xf);
    ui->rbThisNetwork0x28->blockSignals(false);
    ui->rbThisNetwork0x28->blockSignals(true);
    ui->rbSpecificNetwork0x28->setChecked(((item->userDefineData.at(0)>>4)&0x0f)>0&&((item->userDefineData.at(0)>>4)&0x0f)<0xf);
    ui->rbThisNetwork0x28->blockSignals(false);
    //初始化用户数据

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_28::~Service_28()
{
    delete ui;
}



void Service_28::on_cmbControlType0x28_currentIndexChanged(int index)
{
    QByteArray arr;
    char ch=index;
    if(ui->ckSuppressPosRes0x28->isChecked())
        ch|=0x80;
    arr.append(ch);
    setServiceData(arr);
}


void Service_28::on_ckSuppressPosRes0x28_toggled(bool checked)
{
    char index=ui->cmbControlType0x28->currentIndex();
    if(checked)
        index|=0x80;
    QByteArray arr;
    arr.append(index);
    setServiceData(arr);
}


void Service_28::on_cbNormalComm0x28_toggled(bool checked)
{
    if(checked)
        item->userDefineData[0]=item->userDefineData.at(0)|(1<<1);
    else
        item->userDefineData[0]=item->userDefineData.at(0)&~(1<<1);
    noticfyChange();
}


void Service_28::on_cbNetworkManagement0x28_toggled(bool checked)
{
    if(checked)
        item->userDefineData[0]=item->userDefineData.at(0)|(1<<0);
    else
        item->userDefineData[0]=item->userDefineData.at(0)&~(1<<0);

    noticfyChange();
}


void Service_28::on_rbAllNetworks0x28_clicked()
{
    item->userDefineData[0]=item->userDefineData.at(0)&0x0f;
    noticfyChange();
}


void Service_28::on_rbThisNetwork0x28_clicked()
{
    item->userDefineData[0]=item->userDefineData.at(0)|0xf0;
    noticfyChange();
}


void Service_28::on_rbSpecificNetwork0x28_clicked()
{
    item->userDefineData[0]=(item->userDefineData.at(0)&0x0f)|((ui->cbSpecificNetwork0x28->currentIndex()+1)<<4);
    noticfyChange();
}


void Service_28::on_cbSpecificNetwork0x28_currentIndexChanged(int index)
{
    item->userDefineData[0]=(item->userDefineData.at(0)&0x0f)|((index+1)<<4);
    noticfyChange();
}

