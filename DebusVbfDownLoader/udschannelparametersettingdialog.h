#ifndef UDSCHANNELPARAMETERSETTINGDIALOG_H
#define UDSCHANNELPARAMETERSETTINGDIALOG_H

#include <QDialog>
#include "globaldefine.h"

namespace Ui {
class UdsChannelParameterSettingDialog;
}

class UdsChannelParameterSettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit UdsChannelParameterSettingDialog(QWidget *parent = nullptr);
    ~UdsChannelParameterSettingDialog();
    void getTransmitParameter();
    int getProtocolIndex()const;

private slots:
    void on_toolButton_loaddllPath_clicked();
    void on_buttonBox_accepted();

private:
    Ui::UdsChannelParameterSettingDialog *ui;
    void initParameter();
};

#endif // UDSCHANNELPARAMETERSETTINGDIALOG_H
