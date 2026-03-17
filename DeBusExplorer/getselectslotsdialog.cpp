#include "getselectslotsdialog.h"
#include "ui_getselectslotsdialog.h"

GetSelectSlotsDialog::GetSelectSlotsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::GetSelectSlotsDialog)
{
    ui->setupUi(this);
}

void GetSelectSlotsDialog::setSlotsNum(int num)
{
    ui->widget->setPortNum(num, 0x9ef2bb, 0x777877, "Input Mode", "Output Mode");
}

GetSelectSlotsDialog::~GetSelectSlotsDialog()
{
    delete ui;
}
