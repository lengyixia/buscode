#ifndef ALIASDIALOG_H
#define ALIASDIALOG_H

#include <QDialog>
#include <GlobalDefine.h>

namespace Ui {
class AliasDialog;
}

class AliasDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AliasDialog(QWidget *parent = 0);
    ~AliasDialog();

    void setCurDevice(const QString& devName,const ConnectKey& key);
    void setCurAlias(const QString& alias, BusType tp2, int channel);


signals:
    void sigAliasAccepted(QString keyNameStr,BusType,int, QString aliasName);

private slots:
    void on_buttonBox_accepted();
    void on_buttonBox_rejected();

private:
    Ui::AliasDialog *ui;
    QString m_devName;
    BusType ptype;
    ConnectKey connectKey;
    int m_channel;
    QString oldAlias;


};

#endif // ALIASDIALOG_H
