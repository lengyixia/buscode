#include "aliasdialog.h"
#include "ui_aliasdialog.h"

#if (QT_VERSION >= QT_VERSION_CHECK(6,0,0))
#include <QRegularExpression>
#include <QValidator>
#else
#include <QRegExp>
#include <QRegExpValidator>
#endif

#include <QDebug>
#include <QMessageBox>

AliasDialog::AliasDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AliasDialog),connectKey("",CANCon::Connect_Type::UNKNOWN)
{
    ui->setupUi(this);
#if (QT_VERSION >= QT_VERSION_CHECK(6,0,0))
    QRegularExpression rx("^[A-Za-z]\\w{0,15}$");
    ui->lineEdit->setValidator(new QRegularExpressionValidator(rx, this));
#else
    QRegExp rx("^[A-Za-z]\\w{0,15}$");
    ui->lineEdit->setValidator(new QRegExpValidator(rx, this));
#endif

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

    emit sigAliasAccepted(connectKey.getConnectKeyStr(),ptype,m_channel,aliasName);
}

void AliasDialog::on_buttonBox_rejected()
{

}

void AliasDialog::setCurDevice(const QString &devName, const ConnectKey &key) {
    m_devName = devName;
    connectKey=key;
    if (!m_devName.isEmpty()) {
        ui->label->setText(m_devName+":");
    }
}

void AliasDialog::setCurAlias(const QString &alias, BusType tp2, int channel)
{
    ui->lineEdit->setText(alias);
    oldAlias=alias;
    ptype=tp2;
    m_channel=channel;
}

