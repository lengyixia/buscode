#include "programesettingdialog.h"
#include "ui_programesettingdialog.h"
#include <QFileDialog>

ProgrameSettingDialog::ProgrameSettingDialog(ProgrammeSettings& set, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ProgrameSettingDialog), prosettings(set)
{
    ui->setupUi(this);
    ui->lineEdit_loggingPath->setText(prosettings.logDir);
}


ProgrameSettingDialog::~ProgrameSettingDialog()
{
    delete ui;
}

void ProgrameSettingDialog::on_pushButton_clicked()
{
    prosettings.logDir=ui->lineEdit_loggingPath->text();
    accept();
}


void ProgrameSettingDialog::on_toolButton_configLoggingPath_clicked()
{
    ui->lineEdit_loggingPath->setText(QFileDialog::getExistingDirectory(this,
                                                                           "Please select a dictory",
                                                                           "",
                                                                           QFileDialog::ShowDirsOnly));
}

