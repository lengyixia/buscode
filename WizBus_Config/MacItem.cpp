#include "MacItem.h"
#include "ui_MacItem.h"
#include<QRegExpValidator>

MacItem::MacItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MacItem)
{
    ui->setupUi(this);
    QRegExp rx("([0-9A-Fa-f\\.]+)");
    ui->lineEdit_mac->setValidator(new QRegExpValidator(rx, this));
}

MacItem::~MacItem()
{
    delete ui;
}

void MacItem::setChName(const QString &name)
{
    ui->label_chName->setText(name);
}

QString MacItem::getChName()
{
    return ui->label_chName->text();
}

void MacItem::setMac(const QString &mac)
{
    ui->lineEdit_mac->setText(mac);
}

QString MacItem::getMac()
{
    return ui->lineEdit_mac->text();
}
