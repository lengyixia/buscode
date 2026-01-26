#include "udschannelparametersettingdialog.h"
#include "ui_udschannelparametersettingdialog.h"

#include <QFileDialog>
#include "channelsettingdialog.h"

UdsChannelParameterSettingDialog::UdsChannelParameterSettingDialog(CHANNEL_PARAMETER &channelParameter,  DIAGNOSE_PARAMETER &udsParameter, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UdsChannelParameterSettingDialog),
    m_channelParameter(channelParameter),
    m_udsParameter(udsParameter)
{
    ui->setupUi(this);
}

UdsChannelParameterSettingDialog::~UdsChannelParameterSettingDialog()
{
    delete ui;
}

void UdsChannelParameterSettingDialog::on_lineEdit_responseId_editingFinished()
{
    m_udsParameter.responseId = ui->lineEdit_responseId->text().toUInt();
}

void UdsChannelParameterSettingDialog::on_lineEdit_requestId_editingFinished()
{
    m_udsParameter.requestId = ui->lineEdit_requestId->text().toUInt();
}

void UdsChannelParameterSettingDialog::on_checkBox_useTransmitFramePadding_stateChanged(int arg1)
{
    m_udsParameter.useTransmitPadding = arg1;
}

void UdsChannelParameterSettingDialog::on_lineEdit_transmitFramePadding_editingFinished()
{
    m_udsParameter.transmitFramePadding = ui->lineEdit_transmitFramePadding->text().toUInt();
}

void UdsChannelParameterSettingDialog::on_checkBox_useFlowControlPadding_stateChanged(int arg1)
{
    m_udsParameter.useFlowControlPadding = arg1;
}

void UdsChannelParameterSettingDialog::on_lineEdit_flowControlPadding_editingFinished()
{
    m_udsParameter.flowControlPadding = ui->lineEdit_flowControlPadding->text().toUInt();
}

void UdsChannelParameterSettingDialog::on_checkBox_diagnoseOverFd_stateChanged(int arg1)
{
    m_udsParameter.useCanFd = arg1;
}

void UdsChannelParameterSettingDialog::on_comboBox_canFdDlc_currentIndexChanged(const QString &arg1)
{
    m_udsParameter.maxCanFdDlc = arg1.toUInt();
}

void UdsChannelParameterSettingDialog::on_checkBox_enableBrs_stateChanged(int arg1)
{
    m_udsParameter.enableBrs = arg1;
}

void UdsChannelParameterSettingDialog::on_checkBox_useChannelSettings_stateChanged(int arg1)
{
    m_channelParameter.enable = arg1;
}

void UdsChannelParameterSettingDialog::on_toolButton_channelsettings_clicked()
{
    ChannelSettingDialog dialog;
    dialog.getChannelSettings(m_channelParameter);
}

void UdsChannelParameterSettingDialog::on_toolButton_loaddllPath_clicked()
{
    QString dllPath = QFileDialog::getOpenFileName(this);
    ui->lineEdit_dllPath->setText(dllPath);
    m_udsParameter.calcKeyDllPath = dllPath;
}

void UdsChannelParameterSettingDialog::on_lineEdit_variantkey_editingFinished()
{
    m_udsParameter.calcKeyVariant = ui->lineEdit_variantkey->text();
}
