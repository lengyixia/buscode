#include "Service_23.h"
#include "ui_service_23.h"

Service_23::Service_23(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_23)
{
    ui->setupUi(this);

    ui->cmbMemoryAddrLength0x23->blockSignals(true);
    ui->cmbMemoryAddrLength0x23->setCurrentIndex((item->serviceData.at(0)&0x0f)-1);
    ui->cmbMemoryAddrLength0x23->blockSignals(false);
    ui->cmbMemorySizeLength0x23->blockSignals(true);
    ui->cmbMemorySizeLength0x23->setCurrentIndex((item->serviceData.at(0)>>4&0x0f)-1);
    ui->cmbMemorySizeLength0x23->blockSignals(false);

    //初始化用户数据
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);

    ui->leMemorySize0x23->blockSignals(true);
    ui->leMemorySize0x23->setText(item->userDefineData.toHex());
    ui->leMemorySize0x23->blockSignals(false);

    ui->memoryAddr->blockSignals(true);
    ui->memoryAddr->setText(item->serviceData.right(item->serviceData.size()-1).toHex());
    ui->memoryAddr->blockSignals(false);

}

Service_23::~Service_23()
{
    delete ui;
}


void Service_23::on_cmbMemoryAddrLength0x23_currentIndexChanged(int index)
{
    char ch=((index+1)&0xf)|((ui->cmbMemorySizeLength0x23->currentIndex()+1)<<4);
    QByteArray arr;
    arr.append(ch);
    QByteArray text=QByteArray::fromHex(ui->memoryAddr->text().trimmed().toLatin1());

    while(text.size()<index+1)
        text.prepend((char)0x00);
    arr.append(text.left(index+1));
    setServiceData(arr);
}

void Service_23::on_memoryAddr_editingFinished()
{
    char leng=ui->cmbMemoryAddrLength0x23->currentIndex()+1;
    char ch=(leng&0xf)|((ui->cmbMemorySizeLength0x23->currentIndex()+1)<<4);
    QByteArray arr;
    arr.append(ch);
    QByteArray text=QByteArray::fromHex(ui->memoryAddr->text().trimmed().toLatin1());
    while(text.size()<leng)
        text.prepend((char)0x00);
    arr.append(text.left(leng));
    setServiceData(arr);
}


void Service_23::on_cmbMemorySizeLength0x23_currentIndexChanged(int index)
{
    char leng=ui->cmbMemoryAddrLength0x23->currentIndex()+1;
    char ch=(leng&0xf)|((index+1)<<4);
    changServiceData(ch,0);

    QByteArray text=QByteArray::fromHex(ui->leMemorySize0x23->text().trimmed().toLatin1());
    while(text.size()<index+1)
        text.prepend((char)0x00);
    setUserDefineDataArray(text.left(index+1));
}


void Service_23::on_leMemorySize0x23_editingFinished()
{
   char leng=ui->cmbMemorySizeLength0x23->currentIndex()+1;
   QByteArray text=QByteArray::fromHex(ui->leMemorySize0x23->text().trimmed().toLatin1());
   while(text.size()<leng)
       text.prepend((char)0x00);
   setUserDefineDataArray(text.left(leng));
}

