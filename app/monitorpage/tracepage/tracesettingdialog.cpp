#include "tracesettingdialog.h"
#include "ui_tracesettingdialog.h"

TraceSettingDialog::TraceSettingDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TraceSettingDialog)
{
    ui->setupUi(this);
    //connect()
}

TraceSettingDialog::~TraceSettingDialog()
{
    delete ui;
}
