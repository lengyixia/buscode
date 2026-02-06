#include "udschannelparametersettingdialog.h"
#include "ui_udschannelparametersettingdialog.h"
#include "Debus_CAN.h"
#include <QFileDialog>
#include <QDebug>
#include <QMessageBox>

#include "debusvbfdownloaderlib.h"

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

UdsChannelParameterSettingDialog::UdsChannelParameterSettingDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UdsChannelParameterSettingDialog)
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

void UdsChannelParameterSettingDialog::getTransmitParameter()
{
    if (exec() == QDialog::Accepted)
    {
        DyUdsDownloadLib::DiagParamit diagParamit;
        getTransParameter(&diagParamit);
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
        diagParamit.routingIdDef.eraseFlashId.id = -1;
        diagParamit.routingIdDef.checkCrcId.id = -1;
        diagParamit.routingIdDef.activeSecBootloaderId.id = -1;
        diagParamit.routingIdDef.CheckProgrammingPreconditionsId.id = -1;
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
            diagParamit.routingIdDef.eraseFlashId.id=eraseId;
        }
        str=ui->lineEdit_3->text();
        if(!str.isEmpty())
        {
            int calcCrcId=str.toUInt(&ok,16);
            if(!ok)
            {
                QMessageBox::critical(this,"Error","The calc CRC Routine ID is invalid!");
                return;
            }
            diagParamit.routingIdDef.checkCrcId.id=calcCrcId;
        }
        str=ui->lineEdit_4->text();
        if(!str.isEmpty())
        {
            int calcCrcId=str.toUInt(&ok,16);
            if(!ok)
            {
                QMessageBox::critical(this,"Error","The active bootloader Routine ID is invalid!");
                return;
            }
            diagParamit.routingIdDef.activeSecBootloaderId.id=calcCrcId;
        }
        str=ui->lineEdit_5->text();
        if(!str.isEmpty())
        {
            int calcCrcId=str.toUInt(&ok,16);
            if(!ok)
            {
                QMessageBox::critical(this,"Error","The Check Valid Application ID is invalid!");
                return;
            }
            diagParamit.routingIdDef.CheckValidApplicationId.id=calcCrcId;
        }
        str=ui->lineEdit_6->text();
        if(!str.isEmpty())
        {
            int calcCrcId=str.toUInt(&ok,16);
            if(!ok)
            {
                QMessageBox::critical(this,"Error","The Check Programming Preconditions ID is invalid!");
                return;
            }
            diagParamit.routingIdDef.CheckProgrammingPreconditionsId.id=calcCrcId;
        }
        diagParamit.enableTesterPresent = ui->checkBox_testerPresent->isChecked();
        diagParamit.protocol = DyUdsDownloadLib::TransProtocol(0);
        diagParamit.transPara.docanPara.responseId = ui->lineEdit_responseId->text().toUInt(nullptr, 16);
        diagParamit.transPara.docanPara.requestId = ui->lineEdit_requestId->text().toUInt(nullptr, 16);
        diagParamit.transPara.docanPara.enableFPadding = ui->checkBox_useTransmitFramePadding->isChecked();
        diagParamit.transPara.docanPara.framePadding = ui->lineEdit_transmitFramePadding->text().toUInt();
        diagParamit.transPara.docanPara.enableFcPadding = ui->checkBox_useFlowControlPadding->isChecked();
        diagParamit.transPara.docanPara.fcPadding = ui->lineEdit_flowControlPadding->text().toUInt();
        diagParamit.transPara.docanPara.diagnoseOnCanfd = ui->checkBox_diagnoseOverFd->isChecked();
        diagParamit.transPara.docanPara.dlc = ui->comboBox_canFdDlc->currentText().toUInt();
        diagParamit.transPara.docanPara.enableBrs = ui->checkBox_enableBrs->isChecked();
        diagParamit.unlockParameter.calcKeyDllPath = ui->lineEdit_dllPath->text().toStdString().data();
        diagParamit.unlockParameter.calcKeyVariant = ui->lineEdit_variantkey->text().toStdString().data();
        diagParamit.transPara.docanPara.userTransParamit.abitBaudrate = keybaudrateMap.value(ui->comboBox_aBaudrate->currentText());
        diagParamit.transPara.docanPara.userTransParamit.dbitBaudrate = keybaudrateMap.value(ui->comboBox_bBaudrate->currentText());
        diagParamit.transPara.docanPara.userTransParamit.abitSamplePoint = ui->comboBox_aSamplingpoint->currentText().toFloat();
        diagParamit.transPara.docanPara.userTransParamit.dbitSamplePoint = ui->comboBox_bSamplingpoint->currentText().toFloat();
        diagParamit.transPara.docanPara.useUserTransParamit = ui->groupBox_4->isChecked();
        diagParamit.enableTesterPresent = ui->checkBox_testerPresent->isChecked();
        diagParamit.unlockParameter.unlockLevel = ui->comboBox->currentText().toInt();
        diagParamit.unlockParameter.calKeyFromDll = ui->radioButton->isChecked();
        QByteArray bytesArray = QByteArray::fromHex(ui->lineEdit->text().toUtf8()).data();
        diagParamit.unlockParameter.userKey = bytesArray.data();
        diagParamit.unlockParameter.userKeyLength = bytesArray.size();
        setTransParamiter(&diagParamit);
    }

}


void UdsChannelParameterSettingDialog::on_toolButton_loaddllPath_clicked()
{
    QString dllPath = QFileDialog::getOpenFileName(this);
    ui->lineEdit_dllPath->setText(dllPath);
}



void UdsChannelParameterSettingDialog::initParameter()
{
    DyUdsDownloadLib::DiagParamit para;
    int ret = getTransParameter(&para);
    if (!ret)
    {
        ui->lineEdit_requestId->setText(QString::number(para.transPara.docanPara.requestId, 16));
        ui->lineEdit_responseId->setText(QString::number(para.transPara.docanPara.responseId, 16));
        ui->checkBox_useTransmitFramePadding->setCheckState(para.transPara.docanPara.enableFPadding? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
        ui->lineEdit_transmitFramePadding->setText(QString::number(para.transPara.docanPara.framePadding, 16));
        ui->checkBox_useFlowControlPadding->setCheckState(para.transPara.docanPara.enableFcPadding? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
        ui->lineEdit_flowControlPadding->setText(QString::number(para.transPara.docanPara.fcPadding, 16));
        ui->checkBox_diagnoseOverFd->setCheckState(para.transPara.docanPara.diagnoseOnCanfd? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
        ui->comboBox_canFdDlc->setCurrentText(QString::number(para.transPara.docanPara.dlc));
        ui->checkBox_enableBrs->setCheckState(para.transPara.docanPara.enableBrs? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
        ui->groupBox_4->setChecked(para.transPara.docanPara.useUserTransParamit? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
        if (baudrateKeyMap.contains(para.transPara.docanPara.userTransParamit.abitBaudrate))
        {
            ui->comboBox_aBaudrate->setCurrentText(baudrateKeyMap[para.transPara.docanPara.userTransParamit.abitBaudrate]);
        }
        if (baudrateKeyMap.contains(para.transPara.docanPara.userTransParamit.dbitBaudrate))
        {
            ui->comboBox_bBaudrate->setCurrentText(baudrateKeyMap[para.transPara.docanPara.userTransParamit.dbitBaudrate]);
        }
        ui->checkBox_testerPresent->setChecked(para.enableTesterPresent);
        ui->comboBox_aSamplingpoint->setCurrentText(QString::number(para.transPara.docanPara.userTransParamit.abitSamplePoint, 'f', 2));
        ui->comboBox_bSamplingpoint->setCurrentText(QString::number(para.transPara.docanPara.userTransParamit.dbitSamplePoint, 'f', 2));
        ui->comboBox->setCurrentText(QString::number(para.unlockParameter.unlockLevel));
        ui->radioButton->setChecked(para.unlockParameter.calKeyFromDll);
        ui->lineEdit_dllPath->setEnabled(para.unlockParameter.calKeyFromDll);
        ui->toolButton_loaddllPath->setEnabled(para.unlockParameter.calKeyFromDll);
        ui->lineEdit_variantkey->setEnabled(para.unlockParameter.calKeyFromDll);
        ui->radioButton_2->setChecked(!para.unlockParameter.calKeyFromDll);
        ui->lineEdit->setEnabled(!para.unlockParameter.calKeyFromDll);
        ui->lineEdit_dllPath->setText(para.unlockParameter.calcKeyDllPath);
        ui->lineEdit_variantkey->setText(para.unlockParameter.calcKeyVariant);
        ui->lineEdit->setText(QByteArray(para.unlockParameter.userKey, para.unlockParameter.userKeyLength)
                              .toHex().toUpper());

        if(para.routingIdDef.eraseFlashId.id>=0)
            ui->lineEdit_2->setText(QString("%1").arg(para.routingIdDef.eraseFlashId.id,4,16,QChar('0')));
        if(para.routingIdDef.checkCrcId.id>=0)
            ui->lineEdit_3->setText(QString("%1").arg(para.routingIdDef.checkCrcId.id,4,16,QChar('0')));
        if(para.routingIdDef.activeSecBootloaderId.id>=0)
            ui->lineEdit_4->setText(QString("%1").arg(para.routingIdDef.activeSecBootloaderId.id,4,16,QChar('0')));
        if(para.routingIdDef.CheckProgrammingPreconditionsId.id>=0)
            ui->lineEdit_6->setText(QString("%1").arg(para.routingIdDef.CheckProgrammingPreconditionsId.id,4,16,QChar('0')));
        if(para.routingIdDef.CheckValidApplicationId.id>=0)
            ui->lineEdit_5->setText(QString("%1").arg(para.routingIdDef.CheckValidApplicationId.id,4,16,QChar('0')));

    }
}


void UdsChannelParameterSettingDialog::on_buttonBox_accepted()
{
    DyUdsDownloadLib::DiagParamit diagPara;
    int ret = getTransParameter(&diagPara);
    if (ret)
    {
        QMessageBox::critical(this,"Error","Get Transmit Parameter Error!");
        return;
    }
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
       diagPara.routingIdDef.eraseFlashId.id = eraseId;
    }
    str=ui->lineEdit_3->text();
    if(!str.isEmpty())
    {
        int calcCrcId=str.toUInt(&ok,16);
        if(!ok)
        {
            QMessageBox::critical(this,"Error","The calc CRC Routine ID is invalid!");
            return;
        }
        diagPara.routingIdDef.checkCrcId.id=calcCrcId;
    }
    str=ui->lineEdit_4->text();
    if(!str.isEmpty())
    {
        int calcCrcId=str.toUInt(&ok,16);
        if(!ok)
        {
            QMessageBox::critical(this,"Error","The active bootloader Routine ID is invalid!");
            return;
        }
        diagPara.routingIdDef.activeSecBootloaderId.id=calcCrcId;
    }
    str=ui->lineEdit_5->text();
    if(!str.isEmpty())
    {
        int calcCrcId=str.toUInt(&ok,16);
        if(!ok)
        {
            QMessageBox::critical(this,"Error","The Check Valid Application ID is invalid!");
            return;
        }
        diagPara.routingIdDef.CheckValidApplicationId.id=calcCrcId;
    }
    str=ui->lineEdit_6->text();
    if(!str.isEmpty())
    {
        int calcCrcId=str.toUInt(&ok,16);
        if(!ok)
        {
            QMessageBox::critical(this,"Error","The Check Programming Preconditions ID is invalid!");
            return;
        }
        diagPara.routingIdDef.CheckProgrammingPreconditionsId.id=calcCrcId;
    }
    diagPara.enableTesterPresent = ui->checkBox_testerPresent->isChecked();
    diagPara.transPara.docanPara.responseId = ui->lineEdit_responseId->text().toUInt(nullptr, 16);
    diagPara.transPara.docanPara.requestId = ui->lineEdit_requestId->text().toUInt(nullptr, 16);
    diagPara.transPara.docanPara.enableFPadding = ui->checkBox_useTransmitFramePadding->isChecked();
    diagPara.transPara.docanPara.framePadding = ui->lineEdit_transmitFramePadding->text().toUInt();
    diagPara.transPara.docanPara.enableFcPadding = ui->checkBox_useFlowControlPadding->isChecked();
    diagPara.transPara.docanPara.fcPadding = ui->lineEdit_flowControlPadding->text().toUInt();
    diagPara.transPara.docanPara.diagnoseOnCanfd = ui->checkBox_diagnoseOverFd->isChecked();
    diagPara.transPara.docanPara.dlc = ui->comboBox_canFdDlc->currentText().toUInt();
    diagPara.transPara.docanPara.enableBrs = ui->checkBox_enableBrs->isChecked();
    diagPara.unlockParameter.calcKeyDllPath = ui->lineEdit_dllPath->text().toStdString().data();
    diagPara.unlockParameter.calcKeyVariant = ui->lineEdit_variantkey->text().toStdString().data();
    diagPara.transPara.docanPara.userTransParamit.abitBaudrate = keybaudrateMap.value(ui->comboBox_aBaudrate->currentText());
    diagPara.transPara.docanPara.userTransParamit.abitSamplePoint = ui->comboBox_aSamplingpoint->currentText().toFloat();
    diagPara.transPara.docanPara.userTransParamit.dbitBaudrate = keybaudrateMap.value(ui->comboBox_bBaudrate->currentText());
    diagPara.transPara.docanPara.userTransParamit.dbitSamplePoint = ui->comboBox_bSamplingpoint->currentText().toFloat();
    diagPara.transPara.docanPara.useUserTransParamit = ui->groupBox_4->isChecked();
    diagPara.enableTesterPresent = ui->checkBox_testerPresent->isChecked();
    diagPara.unlockParameter.unlockLevel = ui->comboBox->currentText().toInt();
    diagPara.unlockParameter.calKeyFromDll = ui->radioButton->isChecked();
    diagPara.unlockParameter.userKey = ui->lineEdit->text().toStdString().data();
    diagPara.unlockParameter.userKeyLength = ui->lineEdit->text().size();
    accept();
}



