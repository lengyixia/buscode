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
    explicit UdsChannelParameterSettingDialog(CHANNEL_PARAMETER &channelParameter,  DIAGNOSE_PARAMETER &udsParameter, QWidget *parent = nullptr);
    ~UdsChannelParameterSettingDialog();

private slots:
    void on_lineEdit_responseId_editingFinished();

    void on_lineEdit_requestId_editingFinished();

    void on_checkBox_useTransmitFramePadding_stateChanged(int arg1);

    void on_lineEdit_transmitFramePadding_editingFinished();

    void on_checkBox_useFlowControlPadding_stateChanged(int arg1);

    void on_lineEdit_flowControlPadding_editingFinished();

    void on_checkBox_diagnoseOverFd_stateChanged(int arg1);

    void on_comboBox_canFdDlc_currentIndexChanged(const QString &arg1);

    void on_checkBox_enableBrs_stateChanged(int arg1);


    void on_toolButton_loaddllPath_clicked();

    void on_lineEdit_variantkey_editingFinished();

    void on_comboBox_aBaudrate_currentIndexChanged(const QString &arg1);

    void on_comboBox_aSamplingpoint_currentIndexChanged(const QString &arg1);

    void on_comboBox_bBaudrate_currentIndexChanged(const QString &arg1);

    void on_comboBox_bSamplingpoint_currentIndexChanged(const QString &arg1);

    void on_groupBox_4_toggled(bool arg1);

    void on_checkBox_testerPresent_stateChanged(int arg1);

    void on_buttonBox_accepted();

    void on_comboBox_currentTextChanged(const QString &arg1);

    void on_radioButton_clicked();

    void on_radioButton_2_clicked();

    void on_lineEdit_editingFinished();

private:
    Ui::UdsChannelParameterSettingDialog *ui;
    CHANNEL_PARAMETER& m_channelParameter;
    DIAGNOSE_PARAMETER& m_udsParameter;
    void initParameter();
};

#endif // UDSCHANNELPARAMETERSETTINGDIALOG_H
