#include "udschannelparametersettingdialog.h"
#include "ui_udschannelparametersettingdialog.h"

#include <QFileDialog>
#include "channelsettingdialog.h"
#include <QDebug>

UdsChannelParameterSettingDialog::UdsChannelParameterSettingDialog(CHANNEL_PARAMETER &channelParameter,  DIAGNOSE_PARAMETER &udsParameter, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UdsChannelParameterSettingDialog),
    m_channelParameter(channelParameter),
    m_udsParameter(udsParameter)
{
    ui->setupUi(this);
    initParameter();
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
    ChannelSettingDialog dialog(m_channelParameter);
    dialog.getChannelSettings();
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

void UdsChannelParameterSettingDialog::initParameter()
{
    ui->lineEdit_requestId->setText(QString::number(m_udsParameter.requestId, 16));
    ui->lineEdit_responseId->setText(QString::number(m_udsParameter.responseId, 16));
    ui->checkBox_useTransmitFramePadding->setCheckState(m_udsParameter.useTransmitPadding? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
    ui->lineEdit_transmitFramePadding->setText(QString::number(m_udsParameter.transmitFramePadding, 16));
    ui->checkBox_useFlowControlPadding->setCheckState(m_udsParameter.useFlowControlPadding? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
    ui->lineEdit_flowControlPadding->setText(QString::number(m_udsParameter.flowControlPadding, 16));
    ui->checkBox_diagnoseOverFd->setCheckState(m_udsParameter.useCanFd? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
    ui->comboBox_canFdDlc->setCurrentText(QString::number(m_udsParameter.maxCanFdDlc));
    ui->checkBox_enableBrs->setCheckState(m_udsParameter.enableBrs? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
    ui->checkBox_useChannelSettings->setCheckState(m_channelParameter.enable? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
    ui->lineEdit_dllPath->setText(m_udsParameter.calcKeyDllPath);
    ui->lineEdit_variantkey->setText(m_udsParameter.calcKeyVariant);
    ui->lineEdit_loggingPath->setText(m_udsParameter.loggingPath);
    ui->checkBox_enableLogging->setCheckState(m_udsParameter.enableLogging? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
}


void UdsChannelParameterSettingDialog::on_checkBox_enableLogging_stateChanged(int arg1)
{
    m_udsParameter.enableLogging = arg1;
}

void UdsChannelParameterSettingDialog::on_toolButton_configLoggingPath_clicked()
{
    QString loggingPath = QFileDialog::getExistingDirectory(this);
    m_udsParameter.loggingPath = loggingPath;
    ui->lineEdit_loggingPath->setText(m_udsParameter.loggingPath);
}
