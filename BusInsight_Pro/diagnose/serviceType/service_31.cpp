#include "Service_31.h"
#include "ui_service_31.h"

Service_31::Service_31(ModelItem *item, QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_31)
{
    ui->setupUi(this);
    for(int i=0x04;i<=0x7f;i++)
    {
        QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        ui->cmbRoutineControlType0x31->addItem(base);
    }
    ui->cmbRoutineControlType0x31->setCurrentIndex(item->serviceData.at(0)&0x7f);
    ui->ckSuppressPosRes0x31->setChecked(item->serviceData.at(0)&0x80);

    ui->leRoutineIdentifier0x31->setText(item->serviceData.right(item->serviceData.size()-1).toHex());
    //初始化用户数据

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_31::~Service_31()
{
    delete ui;
}


void Service_31::on_cmbRoutineControlType0x31_currentIndexChanged(int index)
{
    char ch=index;
    if(ui->ckSuppressPosRes0x31->isChecked())
        ch|=0x80;

    changServiceData(ch,0);
}


void Service_31::on_ckSuppressPosRes0x31_toggled(bool checked)
{
    char index=ui->cmbRoutineControlType0x31->currentIndex();
    if(checked)
        index|=0x80;
    changServiceData(index,0);
}


void Service_31::on_leRoutineIdentifier0x31_editingFinished()
{
    QByteArray data=QByteArray::fromHex(ui->leRoutineIdentifier0x31->text().trimmed().toLatin1());
    if(data.size()<2)
        data.prepend((char)0x00);
    data.resize(2);

    char index=ui->cmbRoutineControlType0x31->currentIndex();
    if(ui->ckSuppressPosRes0x31->isChecked())
        index|=0x80;
    QByteArray arr;
    arr.append(index);
    arr.append(data);
    setUserDefineDataArray(arr);
}

