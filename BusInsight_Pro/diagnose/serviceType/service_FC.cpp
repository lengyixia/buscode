#include "Service_FC.h"
#include "ui_service_FC.h"
#include <QFileDialog>

Service_FC::Service_FC(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_FC)
{
    ui->setupUi(this);
    int accessType=item->accessType;
    QString sendKey = "sendKey";
    QString requestSeed = "requestSeed";
    QString ISOSAEReserved = "ISOSAEReserved";
    for(int i=1;i<0x7f;i++)
    {
        QString str = "";
        QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        if (i<=0x42) {
            if(i%2)
            {
                ui->cmbAccessTypeReqSeed0xFC->addItem(base+requestSeed);
            }
            else
            {
                ui->cmbAccessTypeSendKey0xFC->addItem(base+sendKey);
            }
        }
        else if(i>0x42&&i<=0x5e)
        {
            if(i%2)
            {
                ui->cmbAccessTypeReqSeed0xFC->addItem(base+ISOSAEReserved);
            }
            else
            {
                ui->cmbAccessTypeSendKey0xFC->addItem(base+ISOSAEReserved);
            }
        }
        else
        {
            if(i%2)
            {
                ui->cmbAccessTypeReqSeed0xFC->addItem(base);
            }
            else
            {
                ui->cmbAccessTypeSendKey0xFC->addItem(base);
            }
        }
    }

    ui->leDataRecord0xFC->setText(item->dataRecord);
    if(item->isManual)
    {
        ui->cmbLoadKeyBy0xFC->setCurrentIndex(0);
        ui->stkWidget0xFC->setCurrentIndex(0);
        ui->leKey0xFC->setText(QString::fromLatin1(item->key_0XFC.toHex(), item->key_0XFC.toHex().size()));
    }
    else
    {
        ui->cmbLoadKeyBy0xFC->setCurrentIndex(1);
        ui->stkWidget0xFC->setCurrentIndex(1);
        ui->leScriptFileName0xFC->setText(item->DllPath);
    }
    ui->ckSuppressPosRes0xFC->setChecked(item->noResponse);
    ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex((accessType-1)/2);
    ui->cmbAccessTypeSendKey0xFC->setCurrentIndex((accessType-1)/2);
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);
}

Service_FC::~Service_FC()
{
    delete ui;
}

void Service_FC::on_pbLoadAlgrthmScript0xFC_clicked()
{
    QString fileName=QFileDialog::getOpenFileName(this,"打开一个DLL文件",".");
    if(fileName.isEmpty())
    {
        return;
    }
    item->DllPath=fileName;
    ui->leScriptFileName0xFC->setText(item->DllPath);
}

void Service_FC::on_cmbAccessTypeReqSeed0xFC_currentIndexChanged(int index)
{
    ui->cmbAccessTypeSendKey0xFC->setCurrentIndex(index);
    item->accessType=2*index+1;
    qDebug()<<"item->accessType"<<item->accessType;
}

void Service_FC::on_cmbAccessTypeSendKey0xFC_currentIndexChanged(int index)
{
    ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex(index);
    item->accessType=2*index+1;
    qDebug()<<"item->accessType"<<item->accessType;
}

void Service_FC::on_ckSuppressPosRes0xFC_toggled(bool checked)
{
    item->noResponse=checked;
}

void Service_FC::on_leDataRecord0xFC_editingFinished()
{
    QString str=ui->leDataRecord0xFC->text();
    item->dataRecord=str.toLatin1();

}


void Service_FC::on_cmbLoadKeyBy0xFC_currentIndexChanged(int index)
{
    item->isManual=index==0?true:false;
    ui->stkWidget0xFC->setCurrentIndex(index);
    if(index==0)
    {
        item->key_0XFC=QByteArray::fromHex(ui->leKey0xFC->text().toLatin1());
    }
    else
    {
        item->key_0XFC.clear();
        ui->leScriptFileName0xFC->setText(item->DllPath);
    }
}

void Service_FC::on_leKey0xFC_editingFinished()
{
    item->key_0XFC=QByteArray::fromHex(ui->leKey0xFC->text().toLatin1());
}


