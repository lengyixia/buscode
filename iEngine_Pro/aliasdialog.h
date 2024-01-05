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

    void setCurDevice(QString devName);
    void setCurAlias(const QString& alias, CANCon::Connect_Type tp1, BusType tp2, int channel);


signals:
    void sigAliasAccepted(QString devName,CANCon::Connect_Type,BusType,int, QString aliasName);

private slots:
    void on_buttonBox_accepted();
    void on_buttonBox_rejected();

private:
    Ui::AliasDialog *ui;
    QString m_devName;
    BusType ptype;
    CANCon::Connect_Type ctype;
    int m_channel;
    QString oldAlias;

};

#endif // ALIASDIALOG_H
