#ifndef SHOWDEVICEIPINFODIALOG_H
#define SHOWDEVICEIPINFODIALOG_H

#include <QDialog>
#include "deviceipaddrinfomodel.h"
namespace Ui {
class ShowDeviceIpInfoDialog;
}

class ShowDeviceIpInfoDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ShowDeviceIpInfoDialog(QWidget *parent = nullptr);
    ~ShowDeviceIpInfoDialog();

private slots:
    void updateDevIpInfo();
    void on_pushButton_2_clicked();

    void on_pushButton_clicked();

private:
    Ui::ShowDeviceIpInfoDialog *ui;
    DeviceIpAddrInfoModel* model;



};

#endif // SHOWDEVICEIPINFODIALOG_H
