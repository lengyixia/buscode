#include "programesettingdialog.h"
#include "ui_programesettingdialog.h"

ProgrameSettingDialog::ProgrameSettingDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ProgrameSettingDialog)
{
    ui->setupUi(this);
}

ProgrameSettingDialog::~ProgrameSettingDialog()
{
    delete ui;
}
