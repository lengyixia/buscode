#ifndef SOMEIPINTERFACESETTINGDIALOG_H
#define SOMEIPINTERFACESETTINGDIALOG_H

#include <QDialog>

namespace Ui {
class SomeIpInterfaceSettingDialog;
}

class SomeIpInterfaceSettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SomeIpInterfaceSettingDialog(QWidget *parent = nullptr);
    ~SomeIpInterfaceSettingDialog();

private slots:


    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::SomeIpInterfaceSettingDialog *ui;
};

#endif // SOMEIPINTERFACESETTINGDIALOG_H
