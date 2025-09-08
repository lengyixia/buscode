#include "customsevice.h"
#include "ui_customsevice.h"

#include "diagnosewindow.h"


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
    if(item->m_window->m_enableNad7f)
    {
        ui->ckEnableNad7f->show();
    }
    else
    {
        ui->ckEnableNad7f->hide();
    }
    ui->ckEnableNad7f->setCheckState(item->enableNadfd?Qt::Checked:Qt::Unchecked);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
    connect(item->m_window,&DiagnoseWindow::notifyCustomCheckBoxStateChanged,this,&CustomSevice::on_1checkBoxStateChanged);
}

CustomSevice::~CustomSevice()
{
    delete ui;
}

void CustomSevice::on_ckSuppressPosRes0xFF_toggled(bool checked)
{
    item->noResponse= checked;
}


void CustomSevice::on_ckEnableNad7f_toggled(bool checked)
{
    item->enableNadfd=checked;
}

void CustomSevice::on_1checkBoxStateChanged(bool checked)
{
    if(checked)
        ui->ckEnableNad7f->show();
    else
        ui->ckEnableNad7f->hide();
}
