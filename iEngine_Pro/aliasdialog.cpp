#include "aliasdialog.h"
#include "ui_aliasdialog.h"
#include <QRegExp>
#include <QRegExpValidator>
#include <QDebug>
#include <QMessageBox>

AliasDialog::AliasDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AliasDialog)
{
    ui->setupUi(this);
    QRegExp rx("^[A-Za-z]\\w{0,15}$");
    ui->lineEdit->setValidator(new QRegExpValidator(rx, this));
}

AliasDialog::~AliasDialog()
{
    delete ui;
}

void AliasDialog::on_buttonBox_accepted()
{
    QString aliasName = ui->lineEdit->text().trimmed();
    if(aliasName.isEmpty())
    {
        QMessageBox::warning(this,"Error","can not set alias to a empty string!");
        return;
    }
    if(aliasName==oldAlias)
        return;

    emit sigAliasAccepted(m_devName,ctype,ptype,m_channel,aliasName);
}

void AliasDialog::on_buttonBox_rejected()
{

}

void AliasDialog::setCurDevice(QString devName) {
    m_devName = devName;
    if (!m_devName.isEmpty()) {
        ui->label->setText(m_devName+":");
    }
}

void AliasDialog::setCurAlias(const QString &alias, CANCon::Connect_Type tp1, BusType tp2, int channel)
{
    ui->lineEdit->setText(alias);
    oldAlias=alias;
    ctype= tp1;
    ptype=tp2;
    m_channel=channel;
}

