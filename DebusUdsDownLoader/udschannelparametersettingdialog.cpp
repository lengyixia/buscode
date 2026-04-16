#include "udschannelparametersettingdialog.h"
#include "ui_udschannelparametersettingdialog.h"
#include "Debus_CAN.h"
#include <QFileDialog>
#include <QDebug>
#include <QMessageBox>

#include "debusudsdownloaderlib.h"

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

int UdsChannelParameterSettingDialog::currentProtocol=0;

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


int UdsChannelParameterSettingDialog::getCurrentProtocol()
{
    return currentProtocol;
}

void UdsChannelParameterSettingDialog::setCurrentProtocol(int p)
{
    currentProtocol=p;
}


void UdsChannelParameterSettingDialog::on_toolButton_loaddllPath_clicked()
{
    QString dllPath = QFileDialog::getOpenFileName(this);
    ui->lineEdit_dllPath->setText(dllPath);
}



void UdsChannelParameterSettingDialog::initParameter()
{
    DyUdsDownloadLib::DiagParamit para;
    getTransParameter(&para);
    ui->comboBox_2->setCurrentIndex(currentProtocol);
    ui->stackedWidget->setCurrentIndex(currentProtocol);
    ui->lineEdit_requestId->setText(QString::number(para.transPara.docanPara.requestId, 16));
    ui->lineEdit_responseId->setText(QString::number(para.transPara.docanPara.responseId, 16));
    ui->checkBox_useTransmitFramePadding->setCheckState(para.transPara.docanPara.enableFPadding? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
    ui->lineEdit_transmitFramePadding->setText(QString::number(para.transPara.docanPara.framePadding, 16));
    ui->checkBox_useFlowControlPadding->setCheckState(para.transPara.docanPara.enableFcPadding? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
    ui->lineEdit_flowControlPadding->setText(QString::number(para.transPara.docanPara.fcPadding, 16));
    ui->checkBox_diagnoseOverFd->setCheckState(para.transPara.docanPara.diagnoseOnCanfd? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
    ui->comboBox_canFdDlc->setCurrentText(QString::number(para.transPara.docanPara.dlc));
    ui->checkBox_enableBrs->setCheckState(para.transPara.docanPara.enableBrs? Qt::CheckState::Checked: Qt::CheckState::Unchecked);
    ui->groupBox_4->setChecked(para.transPara.docanPara.useUserTransParamit? true: false);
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
    ui->lineEdit_IpOption->setEnabled(para.unlockParameter.calKeyFromDll);
    ui->radioButton_2->setChecked(!para.unlockParameter.calKeyFromDll);
    ui->lineEdit->setEnabled(!para.unlockParameter.calKeyFromDll);
    ui->lineEdit_dllPath->setText(para.unlockParameter.calcKeyDllPath);
    ui->lineEdit_variantkey->setText(para.unlockParameter.calcKeyVariant);
    ui->lineEdit_IpOption->setText(para.unlockParameter.calcKeyIOption);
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

    //DOIP
    auto& dopippara=para.transPara.dopIpPara;
    ui->lineEdit_7->setText(QString((char*)dopippara.interfaceIp));
    ui->lineEdit_8->setText(QString::number(dopippara.sourceAddr,16));
    ui->lineEdit_9->setText(QString::number(dopippara.targetAddr,16));
    ui->spinBox->setValue(dopippara.routineActiveType);
    ui->checkBox->setChecked(dopippara.disableroutineActive);
    ui->spinBox_2->setValue(dopippara.ecuDoipPort);

}


void UdsChannelParameterSettingDialog::on_pushButton_2_clicked()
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
    DyUdsDownloadLib::DiagParamit diagParamit;
    getTransParameter(&diagParamit);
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
    currentProtocol = DyUdsDownloadLib::TransProtocol(ui->comboBox_2->currentIndex());

    if (currentProtocol == DyUdsDownloadLib::TransProtocol::TransByDoCan)
    {
        //docan 部分参数
        auto& docanPara=diagParamit.transPara.docanPara;
        docanPara.responseId = ui->lineEdit_responseId->text().toUInt(nullptr, 16);
        docanPara.requestId = ui->lineEdit_requestId->text().toUInt(nullptr, 16);
        docanPara.enableFPadding = ui->checkBox_useTransmitFramePadding->isChecked();
        docanPara.framePadding = ui->lineEdit_transmitFramePadding->text().toUInt();
        docanPara.enableFcPadding = ui->checkBox_useFlowControlPadding->isChecked();
        docanPara.fcPadding = ui->lineEdit_flowControlPadding->text().toUInt();
        docanPara.diagnoseOnCanfd = ui->checkBox_diagnoseOverFd->isChecked();
        docanPara.dlc = ui->comboBox_canFdDlc->currentText().toUInt();
        docanPara.enableBrs = ui->checkBox_enableBrs->isChecked();
        docanPara.userTransParamit.abitBaudrate = keybaudrateMap.value(ui->comboBox_aBaudrate->currentText());
        docanPara.userTransParamit.dbitBaudrate = keybaudrateMap.value(ui->comboBox_bBaudrate->currentText());
        docanPara.userTransParamit.abitSamplePoint = ui->comboBox_aSamplingpoint->currentText().toFloat();
        docanPara.userTransParamit.dbitSamplePoint = ui->comboBox_bSamplingpoint->currentText().toFloat();
        docanPara.useUserTransParamit = ui->groupBox_4->isChecked();

    }
    else
    {
        //doip 部分参数
        auto& doippara=diagParamit.transPara.dopIpPara;
        doippara.ecuDoipPort=ui->spinBox_2->value();
        doippara.disableroutineActive=ui->checkBox->isChecked();
        doippara.routineActiveType=ui->spinBox->value();
        strncpy((char*)doippara.interfaceIp,ui->lineEdit_7->text().toLatin1().data(),128);
        doippara.sourceAddr=ui->lineEdit_8->text().toUInt(nullptr,16);
        doippara.targetAddr=ui->lineEdit_9->text().toUInt(nullptr,16);
    }



    auto&& strdllpath=ui->lineEdit_dllPath->text().toStdString();
    strcpy(diagParamit.unlockParameter.calcKeyDllPath,strdllpath.data());
    auto&& strvarkey=ui->lineEdit_variantkey->text().toStdString();
    strcpy(diagParamit.unlockParameter.calcKeyVariant,strvarkey.data());
    diagParamit.enableTesterPresent = ui->checkBox_testerPresent->isChecked();
    diagParamit.unlockParameter.unlockLevel = ui->comboBox->currentText().toInt();
    diagParamit.unlockParameter.calKeyFromDll = ui->radioButton->isChecked();
    QByteArray bytesArray = QByteArray::fromHex(ui->lineEdit->text().toUtf8()).data();
    memcpy(diagParamit.unlockParameter.userKey ,bytesArray.data(),bytesArray.size());
    diagParamit.unlockParameter.userKeyLength = bytesArray.size();
    auto&& calcKeyIOption=ui->lineEdit_IpOption->text().toStdString();
    strcpy(diagParamit.unlockParameter.calcKeyIOption,calcKeyIOption.data());
    setTransParamiter(&diagParamit);

    accept();
}

