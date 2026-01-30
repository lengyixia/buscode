#include "aboutdialog.h"
#include "ui_aboutdialog.h"

#define APP_VERSION "V1.0.0"

AboutDialog::AboutDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AboutDialog)
{
    ui->setupUi(this);
    ui->label_2->setText(APP_VERSION);

}

AboutDialog::~AboutDialog()
{
    delete ui;
}
