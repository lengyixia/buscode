#include "Service_2C.h"
#include "ui_service_2C.h"

Service_2C::Service_2C(ModelItem* item,QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_2C)
{
    ui->setupUi(this);


    ui->cmbDefineByIdentifier0x2C->blockSignals(true);
    ui->cmbDefineByIdentifier0x2C->setCurrentIndex(item->serviceData.at(0)-1);
    ui->cmbDefineByIdentifier0x2C->blockSignals(false);
    ui->cmbDidNumberUpper0x2C->blockSignals(true);
    ui->cmbDidNumberUpper0x2C->setCurrentIndex(uchar(item->serviceData.at(1))-0XF2);
    ui->cmbDidNumberUpper0x2C->blockSignals(false);
    ui->cmbDidNumberLower0x2C->blockSignals(true);
    for(int i=0;i<=0xff;i++)
    {
        QString ch=QString("%1").arg(i,2,10,QChar('0'));
        ch=ch.toUpper();
        ui->cmbDidNumberLower0x2C->addItem(ch);
    }
    ui->cmbDidNumberLower0x2C->setCurrentIndex(item->serviceData.at(2));
    ui->cmbDidNumberLower0x2C->blockSignals(false);
    //初始化用户自定义数据
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_2C::~Service_2C()
{
    delete ui;
}



void Service_2C::on_cmbDefineByIdentifier0x2C_currentIndexChanged(int index)
{
    DEFINITION_TYPE type = static_cast<DEFINITION_TYPE>(index + 1);
    QByteArray arr;
    arr.append(type);
    arr.append(ui->cmbDidNumberUpper0x2C->currentIndex()+0xf2);
    arr.append(ui->cmbDidNumberLower0x2C->currentIndex());
    setServiceData(arr);
    switch(type) {
    case defineByIdentifier:
    case defineByMemoryAddress:
        ui->lbDataRecords0x2C->setVisible(true);
        ui->userRawData->setVisible(true);
        {
            QString text;
            QTextDocument *document=ui->userRawData->document();
            for(auto textBlock=document->begin();textBlock!=document->end();textBlock=textBlock.next()){
                text.append(textBlock.text());
            }
            text.remove(QRegExp("\\s"));
            setUserDefineDataArray(QByteArray::fromHex(text.toLatin1()));
        }
        break;
    case clearDynamicallyDefinedDataIdentifier:
        ui->lbDataRecords0x2C->setVisible(false);
        ui->userRawData->setVisible(false);
        setUserDefineDataArray(QByteArray());
        break;
    default:
        break;
    }
}


void Service_2C::on_cmbDidNumberUpper0x2C_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDefineByIdentifier0x2C->currentIndex()+1);
    arr.append(index+0xf2);
    arr.append(ui->cmbDidNumberLower0x2C->currentIndex());
    setServiceData(arr);
}


void Service_2C::on_cmbDidNumberLower0x2C_currentIndexChanged(int index)
{
    QByteArray arr;
    arr.append(ui->cmbDefineByIdentifier0x2C->currentIndex()+1);
    arr.append(ui->cmbDidNumberUpper0x2C->currentIndex()+0xf2);
    arr.append(index);
    setServiceData(arr);
}

