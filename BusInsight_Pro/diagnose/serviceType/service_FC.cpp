#include "Service_FC.h"
#include "ui_service_FC.h"
#include <QFileDialog>

Service_FC::Service_FC(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_FC)
{
    ui->setupUi(this);
    QByteArrayList infoList=item->userDefineData2.split(';');
    QByteArray accType=infoList[0];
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


    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);
    initPageInfo();
    if(!accType.isEmpty())
    {
        ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex((accType.toInt()-1)/2);
        ui->cmbAccessTypeSendKey0xFC->setCurrentIndex((accType.toInt()-1)/2);
    }
    else
    {
        ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex(0);
        ui->cmbAccessTypeSendKey0xFC->setCurrentIndex(0);
    }

    qDebug()<<"item->userDefineData2"<<item->userDefineData2;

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
    ui->leScriptFileName0xFC->setText(fileName);
    updateFocusUserDefineData(4);
}

void Service_FC::on_cmbAccessTypeReqSeed0xFC_currentIndexChanged(int index)
{
    ui->cmbAccessTypeSendKey0xFC->setCurrentIndex(index);
    updateFocusUserDefineData(0);
}

void Service_FC::on_cmbAccessTypeSendKey0xFC_currentIndexChanged(int index)
{
    ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex(index);
    updateFocusUserDefineData(0);
}

void Service_FC::on_ckSuppressPosRes0xFC_toggled(bool checked)
{
    updateFocusUserDefineData(5);
}

void Service_FC::on_leDataRecord0xFC_editingFinished()
{
    updateFocusUserDefineData(2);

}


void Service_FC::on_cmbLoadKeyBy0xFC_currentIndexChanged(int index)
{
    updateFocusUserDefineData(1);
    ui->stkWidget0xFC->setCurrentIndex(index);
}

void Service_FC::on_leKey0xFC_editingFinished()
{
    updateFocusUserDefineData(3);
}

void Service_FC::on_lineEdit_Cariant_editingFinished()
{
    updateFocusUserDefineData(6);
}

void Service_FC::initPageInfo()
{
    QList<QByteArray> infoList=item->userDefineData2.split(';');
    if(infoList.isEmpty())
    {
        return;
    }
    if(infoList[0].isEmpty())
    {
        qDebug()<<"aaaaaaa";
        ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex(0);
        ui->cmbAccessTypeSendKey0xFC->setCurrentIndex(0);
    }
    else
    {
        ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex((infoList[0].toInt()-1)/2);
        ui->cmbAccessTypeSendKey0xFC->setCurrentIndex((infoList[0].toInt()-1)/2);
    }
    if(infoList[1].isEmpty())
    {
        ui->cmbLoadKeyBy0xFC->setCurrentIndex(0);
        ui->stkWidget0xFC->setCurrentIndex(0);
    }
    else
    {
        ui->cmbLoadKeyBy0xFC->setCurrentIndex(!infoList[1].toInt());
        ui->stkWidget0xFC->setCurrentIndex(!infoList[1].toInt());
    }
    if(!infoList[2].isEmpty())
        ui->leDataRecord0xFC->setText(infoList[2].toHex());
    if(!infoList[3].isEmpty())
        ui->leKey0xFC->setText(infoList[3].toHex());
    if(!infoList[4].isEmpty())
        ui->leScriptFileName0xFC->setText(QString(infoList[4]));
    if(infoList[5].isEmpty())
    {
        ui->ckSuppressPosRes0xFC->setCheckState(Qt::Unchecked);
    }
    else
    {
        if(infoList[5].toInt()==0)
        {
            ui->ckSuppressPosRes0xFC->setCheckState(Qt::Unchecked);
        }
        else
        {
            ui->ckSuppressPosRes0xFC->setCheckState(Qt::Checked);
        }
    }
    if(!infoList[6].isEmpty())
    {
        ui->lineEdit_Cariant->setText(QString(infoList[6]));
    }

}

void Service_FC::updateFocusUserDefineData(int index)
{
    QByteArrayList infoList=item->userDefineData2.split(';');
    if(index==-1)
    {
        item->userDefineData2.clear();
        QByteArray arry;
        int accessType=2*(ui->cmbAccessTypeReqSeed0xFC->currentIndex())+1;
        arry.append(QByteArray::number(accessType));
        arry.append(";");
        bool isManual=ui->cmbLoadKeyBy0xFC->currentIndex()==0?true:false;
        arry.append(QByteArray::number(isManual));
        arry.append(";");
        QByteArray dataCord=ui->leDataRecord0xFC->text().toLatin1();
        arry.append(QByteArray::fromHex(dataCord));
        arry.append(";");
        QByteArray keyCord=ui->leKey0xFC->text().toLatin1();
        arry.append(QByteArray::fromHex(keyCord));
        arry.append(";");
        QByteArray fileName=ui->leScriptFileName0xFC->text().toLatin1();
        arry.append(fileName);
        arry.append(";");
        bool isSupress=ui->ckSuppressPosRes0xFC->checkState();
        arry.append(QByteArray::number(isSupress));
        arry.append(";");
        item->userDefineData2.append(arry);
        QByteArray variant=ui->lineEdit_Cariant->text().toLatin1();
        arry.append(variant);
        return;
    }
    if(index==0)
    {
        infoList[0].clear();
        int accessType=2*(ui->cmbAccessTypeReqSeed0xFC->currentIndex())+1;
        infoList[0].append(QByteArray::number(accessType));
    }
    else if(index==1)
    {
        infoList[1].clear();
        bool isManual=ui->cmbLoadKeyBy0xFC->currentIndex()==0?true:false;
        infoList[1].append(QByteArray::number(isManual));
    }
    else if(index==2)
    {
        infoList[2].clear();
        QByteArray dataCord=ui->leDataRecord0xFC->text().toLatin1();
        infoList[2].append(QByteArray::fromHex(dataCord));
    }
    else if(index==3)
    {
        infoList[3].clear();
        QByteArray keyCord=ui->leKey0xFC->text().toLatin1();
        infoList[3].append(QByteArray::fromHex(keyCord));
    }
    else if(index==4)
    {
        infoList[4].clear();
        QByteArray fileName=ui->leScriptFileName0xFC->text().toLatin1();
        infoList[4].append(fileName);
    }
    else if(index==5)
    {
        infoList[5].clear();
        bool isSupress=ui->ckSuppressPosRes0xFC->checkState();
        infoList[5].append(QByteArray::number(isSupress));
    }
    else if(index==6)
    {
        infoList[6].clear();
        QByteArray variant=ui->lineEdit_Cariant->text().toLatin1();
        infoList[6].append(variant);
    }
    item->userDefineData2.clear();
    item->userDefineData2.append(infoList.join(';'));
}


