#include "ChangeLogDialog.h"
#include "ui_ChangeLogDialog.h"
#include <QPixmap>

ChangeLogDialog::ChangeLogDialog(bool isBusInsight, QString changeLog, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ChangeLogDialog)
{
    ui->setupUi(this);
    if (isBusInsight) {
        ui->lbLogo->setPixmap(QPixmap(QString::fromUtf8(":/images/carToy_64x64.png")));
    } else {
        ui->lbLogo->setPixmap(QPixmap(QString::fromUtf8(":/images/wizbus.png")));
    }
}



ChangeLogDialog::~ChangeLogDialog()
{
    delete ui;
}
