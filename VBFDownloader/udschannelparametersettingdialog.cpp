#include "udschannelparametersettingdialog.h"
#include "ui_udschannelparametersettingdialog.h"

#include <QFileDialog>
#include <QDebug>

UdsChannelParameterSettingDialog::UdsChannelParameterSettingDialog(CHANNEL_PARAMETER &channelParameter,  DIAGNOSE_PARAMETER &udsParameter, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UdsChannelParameterSettingDialog),
    m_channelParameter(channelParameter),
    m_udsParameter(udsParameter)
{
    ui->setupUi(this);
    initParameter();
    ui->lineEdit_responseId_2->hide();
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setWindowTitle("UDS Parameter Configuration");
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
    ui->lineEdit_dllPath->setText(m_udsParameter.calcKeyDllPath);
    ui->lineEdit_variantkey->setText(m_udsParameter.calcKeyVariant);
    ui->lineEdit_loggingPath->setText(m_udsParameter.loggingPath);
    ui->groupBox_4->setChecked(m_channelParameter.enable);
    QMap<unsigned long long, QString> baudrateMap = {
        { 50000, "50k"}, { 100000, "100k"}, { 125000, "125k"}, { 160000, "160k"},
        { 200000, "200k"}, { 250000, "250k"}, { 400000, "400k"}, { 500000, "500k"},
        { 800000, "800k"}, { 1000000, "1000M"}, { 1250000, "125M"}, { 16000000, "160M"},
        { 2000000, "2000M"}, { 2500000, "2500M"}, { 4000000, "4000M"}, { 5000000, "5000M"}
    };
    if (baudrateMap.contains(m_channelParameter.aBaudrate))
    {
        ui->comboBox_aBaudrate->setCurrentText(baudrateMap[m_channelParameter.aBaudrate]);
    }
    if (baudrateMap.contains(m_channelParameter.bBaudrate))
    {
        ui->comboBox_bBaudrate->setCurrentText(baudrateMap[m_channelParameter.bBaudrate]);
    }
    ui->comboBox_aSamplingpoint->setCurrentText(QString::number(m_channelParameter.aSamplePoint, 'f', 2));
    ui->comboBox_bSamplingpoint->setCurrentText(QString::number(m_channelParameter.bSamplePoint, 'f', 2));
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

void UdsChannelParameterSettingDialog::on_comboBox_aBaudrate_currentIndexChanged(const QString &arg1)
{
    QMap<QString, uint32_t> baudrateMap = {
        {"50k", 50000}, {"100k", 100000}, {"125k", 125000}, {"160k", 160000},
        {"200k", 200000}, {"250k", 250000}, {"400k", 400000}, {"500k", 500000},
        {"800k", 800000}, {"1M", 1000000}
    };
    if (baudrateMap.contains(arg1))
    {
        m_channelParameter.aBaudrate = baudrateMap[arg1];
    }
}

void UdsChannelParameterSettingDialog::on_comboBox_aSamplingpoint_currentIndexChanged(const QString &arg1)
{
    m_channelParameter.aSamplePoint = arg1.toFloat();
}

void UdsChannelParameterSettingDialog::on_comboBox_bBaudrate_currentIndexChanged(const QString &arg1)
{
    QMap<QString, uint32_t> baudrateMap = {
        {"50k", 50000}, {"100k", 100000}, {"125k", 125000}, {"160k", 160000},
        {"200k", 200000}, {"250k", 250000}, {"400k", 400000}, {"500k", 500000},
        {"800k", 800000}, {"1M", 1000000}
    };
    if (baudrateMap.contains(arg1))
    {
        m_channelParameter.bBaudrate = baudrateMap[arg1];
    }
}

void UdsChannelParameterSettingDialog::on_comboBox_bSamplingpoint_currentIndexChanged(const QString &arg1)
{
    m_channelParameter.bSamplePoint = arg1.toFloat();
}

void UdsChannelParameterSettingDialog::on_groupBox_4_toggled(bool arg1)
{
    m_channelParameter.enable = arg1;
    qDebug() << "arg1" << arg1;
}
