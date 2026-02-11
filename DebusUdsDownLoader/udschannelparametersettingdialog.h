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
    static int getCurrentProtocol();
    static void  setCurrentProtocol(int p);

private slots:
    void on_toolButton_loaddllPath_clicked();
    void on_pushButton_2_clicked();

private:
    Ui::UdsChannelParameterSettingDialog *ui;
    void initParameter();
    static int currentProtocol;
};

#endif // UDSCHANNELPARAMETERSETTINGDIALOG_H
