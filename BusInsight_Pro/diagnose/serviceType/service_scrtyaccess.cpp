#include "service_scrtyaccess.h"
#include "ui_service_scrtyaccess.h"

Service_ScrtyAccess::Service_ScrtyAccess(ModelItem *item, QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_ScrtyAccess)
{
    ui->setupUi(this);
    ui->lbSeedAndKeySize0x27->hide();
    ui->spSizeOfKeyAndSeed0x27->hide();
    QString sendKey = "sendKey";
    QString requestSeed = "requestSeed";
    QString ISOSAEReserved = "ISOSAEReserved";
    ui->cmbAccessType0x27->blockSignals(true);
    for(int i=1;i<=0x7f;i++)
    {
        QString str = "";
        QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        if (i <= 0x42) {
            if (i % 2 == 0) {
                str = base + sendKey;
            } else {
                str = base + requestSeed;
            }
        } else if (i > 0x42 && i <= 0x5E) {
            if (i % 2 == 0) {
                str = base + ISOSAEReserved + " " + sendKey;
            } else {
                str = base + ISOSAEReserved + " " + requestSeed;
            }

        } else {
            str = base;
        }
        ui->cmbAccessType0x27->addItem(str);
    }
    ui->cmbAccessType0x27->setCurrentIndex(item->serviceData.at(0)&0x7f);
    ui->cmbAccessType0x27->blockSignals(false);
    ui->ckSuppressPosRes0x27->setChecked(item->serviceData.at(0)&0x80);
    ui->leSeedAndKey0x27->setText(QString(item->userDefineData.toHex()));
    qDebug() << item->userDefineData.size();
    ui->leSeedAndKey0x27->setEnabled(ui->cmbAccessType0x27->currentIndex()!=0);

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);

}

Service_ScrtyAccess::~Service_ScrtyAccess()
{
    delete ui;
}

void Service_ScrtyAccess::on_cmbAccessType0x27_currentIndexChanged(int index)
{
    if(index==0)
    {
        ui->leSeedAndKey0x27->setEnabled(false);
        setUserDefineDataArray(QByteArray());
    }
    else
    {
       ui->leSeedAndKey0x27->setEnabled(true);
       QByteArray data=QByteArray::fromHex(ui->leSeedAndKey0x27->text().toLatin1());
       setUserDefineDataArray(data);
    }
    index|=(ui->ckSuppressPosRes0x27->isChecked()?0x80:0x00);
    QByteArray data;
    data.append(index);
    setServiceData(data);
}


void Service_ScrtyAccess::on_ckSuppressPosRes0x27_toggled(bool checked)
{
    char ch=ui->cmbAccessType0x27->currentIndex();
    if(checked)
        ch|=0x80;
    QByteArray data;
    data.append(ch);
    setServiceData(data);
}


void Service_ScrtyAccess::on_leSeedAndKey0x27_editingFinished()
{
    QByteArray arr=QByteArray::fromHex(ui->leSeedAndKey0x27->text().toLatin1());
    setUserDefineDataArray(arr);
}

