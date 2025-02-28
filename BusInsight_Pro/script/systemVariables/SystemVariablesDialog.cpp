#include "SystemVariablesDialog.h"
#include "ui_SystemVariablesDialog.h"

SystemVariablesDialog::SystemVariablesDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SystemVariablesDialog)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint);
}

SystemVariablesDialog::~SystemVariablesDialog()
{
    delete ui;
}
