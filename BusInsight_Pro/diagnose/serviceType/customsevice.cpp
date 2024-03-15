#include "customsevice.h"
#include "ui_customsevice.h"


CustomSevice::CustomSevice(ModelItem *item, QWidget *parent)
    :ServiceBase(item,parent)
    , ui(new Ui::CustomSevice)
{
    ui->setupUi(this);
    ui->serviceName->setText(item->Name);

    ui->ckSuppressPosRes0xFF->setChecked(item->noResponse);

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);

    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);

}

CustomSevice::~CustomSevice()
{
    delete ui;
}

void CustomSevice::on_ckSuppressPosRes0xFF_toggled(bool checked)
{
    item->noResponse= checked;
}

