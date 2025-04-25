#include "configvectorsizedialog.h"
#include "ui_configvectorsizedialog.h"

ConfigVectorSizeDialog::ConfigVectorSizeDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ConfigVectorSizeDialog)
{
    ui->setupUi(this);
}

ConfigVectorSizeDialog::~ConfigVectorSizeDialog()
{
    delete ui;
}

int ConfigVectorSizeDialog::getSpinBoxValue()
{
    int ret = -1;
    if(exec()!=QDialog::Accepted) return ret;
    ret = ui->spinBox->value();
    return ret;
}
