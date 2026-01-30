#include "activemessageconfigdialog.h"
#include "ui_activemessageconfigdialog.h"

ActiveMessageConfigDialog::ActiveMessageConfigDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ActiveMessageConfigDialog)
{
    ui->setupUi(this);
}

ActiveMessageConfigDialog::~ActiveMessageConfigDialog()
{
    delete ui;
}
