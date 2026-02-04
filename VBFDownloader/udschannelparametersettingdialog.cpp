#include "udschannelparametersettingdialog.h"
#include "ui_udschannelparametersettingdialog.h"
#include "Debus_CAN.h"
#include <QFileDialog>
#include <QDebug>
#include <QMessageBox>

UdsChannelParameterSettingDialog::UdsChannelParameterSettingDialog(CHANNEL_PARAMETER &channelParameter,  DIAGNOSE_PARAMETER &udsParameter, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UdsChannelParameterSettingDialog),
    m_channelParameter(channelParameter),
    m_udsParameter(udsParameter)
{
    ui->setupUi(this);
    initParameter();
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setWindowTitle("UDS Parameter Configuration");

}

UdsChannelParameterSettingDialog::~UdsChannelParameterSettingDialog()
{
    delete ui;
}


void UdsChannelParameterSettingDialog::on_toolButton_loaddllPath_clicked()
{
    QString dllPath = QFileDialog::getOpenFileName(this);
    ui->lineEdit_dllPath->setText(dllPath);
}

QMap<QString, uint32_t> keybaudrateMap = {
    {"50k", 50000}, {"100k", 100000}, {"125k", 125000}, {"160k", 160000},
    {"200k", 200000}, {"250k", 250000}, {"400k", 400000}, {"500k", 500000},
    {"800k", 800000}, {"1M", 1000000},{"1.25M",1250000}, {"1.6M",16000000},
    {"2M",2000000}, {"2.5M",2500000}, {"4M",4000000}, {"5M",5000000}
};

QMap<unsigned long long, QString> baudrateKeyMap = {
    { 50000, "50k"}, { 100000, "100k"}, { 125000, "125k"}, { 160000, "160k"},
    { 200000, "200k"}, { 250000, "250k"}, { 400000, "400k"}, { 500000, "500k"},
    { 800000, "800k"}, { 1000000, "1M"}, { 1250000, "1.25M"}, { 16000000, "1.6M"},
    { 2000000, "2M"}, { 2500000, "2.5M"}, { 4000000, "4M"}, { 5000000, "5M"}
};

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
    ui->groupBox_4->setChecked(m_channelParameter.enable);

    if (baudrateKeyMap.contains(m_channelParameter.aBaudrate))
    {
        ui->comboBox_aBaudrate->setCurrentText(baudrateKeyMap[m_channelParameter.aBaudrate]);
    }
    if (baudrateKeyMap.contains(m_channelParameter.bBaudrate))
    {
        ui->comboBox_bBaudrate->setCurrentText(baudrateKeyMap[m_channelParameter.bBaudrate]);
    }
    ui->comboBox_aSamplingpoint->setCurrentText(QString::number(m_channelParameter.aSamplePoint, 'f', 2));
    ui->comboBox_bSamplingpoint->setCurrentText(QString::number(m_channelParameter.bSamplePoint, 'f', 2));

    ui->comboBox->setCurrentText(QString::number(m_udsParameter.unlockParamiter.unlockLevel));
    ui->radioButton->setChecked(m_udsParameter.unlockParamiter.calkKeyFromDll);
    ui->lineEdit_dllPath->setEnabled(m_udsParameter.unlockParamiter.calkKeyFromDll);
    ui->toolButton_loaddllPath->setEnabled(m_udsParameter.unlockParamiter.calkKeyFromDll);
    ui->lineEdit_variantkey->setEnabled(m_udsParameter.unlockParamiter.calkKeyFromDll);
    ui->ipOpt->setEnabled(m_udsParameter.unlockParamiter.calkKeyFromDll);
    ui->radioButton_2->setChecked(!m_udsParameter.unlockParamiter.calkKeyFromDll);
    ui->lineEdit->setEnabled(!m_udsParameter.unlockParamiter.calkKeyFromDll);
    ui->lineEdit_dllPath->setText(m_udsParameter.unlockParamiter.calcKeyDllPath);
    ui->lineEdit_variantkey->setText(m_udsParameter.unlockParamiter.calcKeyVariant);
    ui->ipOpt->setText(m_udsParameter.unlockParamiter.calcKeyOption);
    ui->lineEdit->setText(m_udsParameter.unlockParamiter.userKey);

    if(m_udsParameter.RoutineIdDef.eraseFlashId.id>=0)
        ui->lineEdit_2->setText(QString("%1").arg(m_udsParameter.RoutineIdDef.eraseFlashId.id,4,16,QChar('0')));
    if(m_udsParameter.RoutineIdDef.checkCrcId.id>=0)
        ui->lineEdit_3->setText(QString("%1").arg(m_udsParameter.RoutineIdDef.checkCrcId.id,4,16,QChar('0')));
    if(m_udsParameter.RoutineIdDef.activeSecBootloaderId.id>=0)
        ui->lineEdit_4->setText(QString("%1").arg(m_udsParameter.RoutineIdDef.activeSecBootloaderId.id,4,16,QChar('0')));
    if(m_udsParameter.RoutineIdDef.CheckProgrammingPreconditionsId.id>=0)
        ui->lineEdit_6->setText(QString("%1").arg(m_udsParameter.RoutineIdDef.CheckProgrammingPreconditionsId.id,4,16,QChar('0')));
    if(m_udsParameter.RoutineIdDef.CheckValidApplicationId.id>=0)
        ui->lineEdit_5->setText(QString("%1").arg(m_udsParameter.RoutineIdDef.CheckValidApplicationId.id,4,16,QChar('0')));
}


void UdsChannelParameterSettingDialog::on_buttonBox_accepted()
{
    if(ui->radioButton->isChecked())
    {
        if(ui->lineEdit_dllPath->text().isEmpty())
        {
            QMessageBox::critical(this,"Error","The Calc key dll path not configured!");
            return;
        }
    }

    if(ui->radioButton_2->isChecked())
    {
        if(ui->lineEdit->text().isEmpty())
        {
            QMessageBox::critical(this,"Error","The user define key not configured!");
            return;
        }
    }

    bool ok;
    auto str=ui->lineEdit_2->text();
    if(!str.isEmpty())
    {
        int eraseId=str.toUInt(&ok,16);
        if(!ok)
        {
            QMessageBox::critical(this,"Error","The erase flash ID is invalid!");
            return;
        }
        m_udsParameter.RoutineIdDef.eraseFlashId.id=eraseId;
    }
    else
        m_udsParameter.RoutineIdDef.eraseFlashId.id=-1;

    str=ui->lineEdit_3->text();
    if(!str.isEmpty())
    {
        int calcCrcId=str.toUInt(&ok,16);
        if(!ok)
        {
            QMessageBox::critical(this,"Error","The calc CRC Routine ID is invalid!");
            return;
        }
        m_udsParameter.RoutineIdDef.checkCrcId.id=calcCrcId;
    }
    else
        m_udsParameter.RoutineIdDef.checkCrcId.id=-1;

    str=ui->lineEdit_4->text();
    if(!str.isEmpty())
    {
        int calcCrcId=str.toUInt(&ok,16);
        if(!ok)
        {
            QMessageBox::critical(this,"Error","The active bootloader Routine ID is invalid!");
            return;
        }
        m_udsParameter.RoutineIdDef.activeSecBootloaderId.id=calcCrcId;
    }
    else
        m_udsParameter.RoutineIdDef.activeSecBootloaderId.id=-1;

    str=ui->lineEdit_5->text();
    if(!str.isEmpty())
    {
        int calcCrcId=str.toUInt(&ok,16);
        if(!ok)
        {
            QMessageBox::critical(this,"Error","The Check Valid Application ID is invalid!");
            return;
        }
        m_udsParameter.RoutineIdDef.CheckValidApplicationId.id=calcCrcId;
    }
    else
        m_udsParameter.RoutineIdDef.CheckValidApplicationId.id=-1;

    str=ui->lineEdit_6->text();
    if(!str.isEmpty())
    {
        int calcCrcId=str.toUInt(&ok,16);
        if(!ok)
        {
            QMessageBox::critical(this,"Error","The Check Programming Preconditions ID is invalid!");
            return;
        }
        m_udsParameter.RoutineIdDef.CheckProgrammingPreconditionsId.id=calcCrcId;
    }
    else
        m_udsParameter.RoutineIdDef.CheckProgrammingPreconditionsId.id=-1;

    m_udsParameter.responseId = ui->lineEdit_responseId->text().toUInt(nullptr, 16);
    m_udsParameter.requestId = ui->lineEdit_requestId->text().toUInt(nullptr, 16);
    m_udsParameter.useTransmitPadding = ui->checkBox_useTransmitFramePadding->isChecked();
    m_udsParameter.transmitFramePadding = ui->lineEdit_transmitFramePadding->text().toUInt();
    m_udsParameter.useFlowControlPadding = ui->checkBox_useFlowControlPadding->isChecked();
    m_udsParameter.flowControlPadding = ui->lineEdit_flowControlPadding->text().toUInt();
    m_udsParameter.useCanFd = ui->checkBox_diagnoseOverFd->isChecked();
    m_udsParameter.maxCanFdDlc = ui->comboBox_canFdDlc->currentText().toUInt();
    m_udsParameter.enableBrs = ui->checkBox_enableBrs->isChecked();
    m_udsParameter.unlockParamiter.calcKeyDllPath=ui->lineEdit_dllPath->text();
    m_udsParameter.unlockParamiter.calcKeyVariant=ui->lineEdit_variantkey->text();
    m_udsParameter.unlockParamiter.calcKeyOption=ui->ipOpt->text();
    m_channelParameter.aBaudrate = keybaudrateMap.value(ui->comboBox_aBaudrate->currentText());
    m_channelParameter.aSamplePoint = ui->comboBox_aSamplingpoint->currentText().toFloat();
    m_channelParameter.bBaudrate = keybaudrateMap.value(ui->comboBox_bBaudrate->currentText());
    m_channelParameter.bSamplePoint = ui->comboBox_bSamplingpoint->currentText().toFloat();
    m_channelParameter.enable = ui->groupBox_4->isChecked();
    m_udsParameter.enableTesterPresent = ui->checkBox_testerPresent->isChecked();
    m_udsParameter.unlockParamiter.unlockLevel=ui->comboBox->currentText().toInt();
    m_udsParameter.unlockParamiter.calkKeyFromDll=ui->radioButton->isChecked();
    m_udsParameter.unlockParamiter.userKey=ui->lineEdit->text();

    accept();
}



