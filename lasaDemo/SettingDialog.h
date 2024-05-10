#pragma once

#include <QDialog>

namespace Ui {
class SettingDialog;
}

class SettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingDialog(QWidget *parent = nullptr);
    ~SettingDialog();

private:
    Ui::SettingDialog *ui;

signals:
    //void sigBusParaChanged(QString busName,int para);

public slots:
     void onBusNameChanged(const QStringList& busNameList);

private slots:
    void on_ComboBox_canBaudRate_currentIndexChanged(int index);
    void on_spinBox_linBaudRate_valueChanged(int arg1);

    void on_comboBox_curCanChannel_currentTextChanged(const QString &arg1);
    void on_comboBox_curLinChannel_currentTextChanged(const QString &arg1);
};
