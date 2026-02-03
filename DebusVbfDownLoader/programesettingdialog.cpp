#include "programesettingdialog.h"
#include "ui_programesettingdialog.h"
#include <QFileDialog>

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

void ProgrameSettingDialog::on_pushButton_clicked()
{
    accept();
}


void ProgrameSettingDialog::on_toolButton_configLoggingPath_clicked()
{
    ui->lineEdit_loggingPath->setText(QFileDialog::getExistingDirectory(this,
                                                                           "Please select a dictory",
                                                                           "",
                                                                           QFileDialog::ShowDirsOnly));
}

