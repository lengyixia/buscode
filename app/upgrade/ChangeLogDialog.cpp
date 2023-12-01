#include "ChangeLogDialog.h"
#include "ui_ChangeLogDialog.h"
#include <QPixmap>

ChangeLogDialog::ChangeLogDialog(const QString &disStr, bool siBusin, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ChangeLogDialog)
{
    ui->setupUi(this);
    if (siBusin) {
        ui->lbLogo->setPixmap(QPixmap(QString::fromUtf8(":/images/carToy_64x64.png")));
    } else {
        ui->lbLogo->setPixmap(QPixmap(QString::fromUtf8(":/images/wizbus.png")));
    }
    ui->label->setText(disStr);
}



ChangeLogDialog::~ChangeLogDialog()
{
    delete ui;
}
