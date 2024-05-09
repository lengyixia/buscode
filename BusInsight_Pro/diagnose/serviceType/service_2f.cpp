#include "Service_2f.h"
#include "ui_service_2f.h"

Service_2f::Service_2f(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_2f)
{
    ui->setupUi(this);
    ui->leDataIdentifier0x2F->setText(item->serviceData.toHex());

    ui->ckDataIdentifier0x2F->setChecked(item->otherBool1);
    ui->ckControlMaskBits0x2F->setChecked(item->otherBool2);
    ui->ckControlMaskBits0x2F->setEnabled(item->otherBool1);
    ui->labelControlEnableMask0x2F->setVisible(item->otherBool1);
    ui->cmbIoControlParameter0x2F->setVisible(item->otherBool1);
    ui->pteControlState0x2F->setVisible(item->otherBool1);
    ui->userRawData->setVisible(item->otherBool1);
    ui->labelIoControlParameter0x2F->setVisible(item->otherBool1);
    ui->cmbIoControlParameter0x2F->setCurrentIndex(item->comboxIndex);
    //初始化用户输入的数据     
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);

}

Service_2f::~Service_2f()
{
    delete ui;
}



void Service_2f::on_leDataIdentifier0x2F_editingFinished()
{
    QString str=ui->leDataIdentifier0x2F->text();
    item->serviceData=QByteArray::fromHex(str.toLatin1());

    noticfyChange();
}



void Service_2f::on_ckDataIdentifier0x2F_toggled(bool checked)
{
    item->otherBool1=checked;
    ui->ckControlMaskBits0x2F->setEnabled(checked);
    ui->labelControlEnableMask0x2F->setVisible(checked);
    ui->cmbIoControlParameter0x2F->setVisible(checked);
    ui->labelIoControlParameter0x2F->setVisible(checked);
    ui->pteControlState0x2F->setVisible(checked&&ui->cmbIoControlParameter0x2F->currentIndex()==3);
    ui->labelControlState0x2F->setVisible(checked&&ui->cmbIoControlParameter0x2F->currentIndex()==3);

    ui->userRawData->setVisible(checked&&ui->ckControlMaskBits0x2F->isChecked());
    ui->labelControlEnableMask0x2F->setVisible(checked&&ui->ckControlMaskBits0x2F->isChecked());
    noticfyChange();
}


void Service_2f::on_ckControlMaskBits0x2F_toggled(bool checked)
{
    item->otherBool2=checked;
    ui->userRawData->setVisible(checked);
    ui->labelControlEnableMask0x2F->setVisible(checked);
    noticfyChange();
}


void Service_2f::on_cmbIoControlParameter0x2F_currentIndexChanged(int index)
{
    item->comboxIndex=index;
    ui->pteControlState0x2F->setVisible(index==3);
    ui->labelControlState0x2F->setVisible(index==3);
    noticfyChange();
}


void Service_2f::on_pteControlState0x2F_textChanged()
{
    QPlainTextEdit * rawdata=qobject_cast<QPlainTextEdit *>(sender());
    QString text;
    QTextDocument *document=rawdata->document();
    for(auto textBlock=document->begin();textBlock!=document->end();textBlock=textBlock.next()){
        text.append(textBlock.text());
    }
    text.remove(QRegExp("\\s"));
    item->userDefineData2=QByteArray::fromHex(text.toLatin1());

    noticfyChange();
}

