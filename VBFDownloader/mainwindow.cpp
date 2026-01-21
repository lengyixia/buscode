#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "channelsettingdialog.h"
#include "debusvbfparser.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include "Debus_Common_CPP.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("VBFDownLoader");
    auto l=ui->ecugroupbox->layout();
    auto layout=qobject_cast<QGridLayout*>(l);
    auto c=layout->columnCount();
    auto r=layout->rowCount();
    int num=0;
    for(int i=0;i<r;i++)
    {
        for(int j=0;j<c;j++)
        {
            auto w=layout->itemAtPosition(i,j)->widget();
            auto ecu=qobject_cast<ECUDownloader*>(w);
            ecu->setEcuName(QString("ECU_%1").arg(num++));
            connect(this,&MainWindow::canChannelChanged,ecu,&ECUDownloader::updateCanChannel);
        }
    }

    auto f=[this](const char* chns){
        QStringList list=QString(chns).split(",");
        QStringList list2;
        for(auto& chn: list)
        {
            c_uint8_t protok;
            GetProtocolByChnName(chn.toLatin1().data(),&protok);
            if(BusCAN==(BUSPROTOCOL)protok)
                list2.append(std::move(chn));
        }
        emit canChannelChanged(list2);
    };

    SetChnsChangeCallBackOBj(f);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_toolButton_addfile_clicked()
{
    QString vbfPath = QFileDialog::getOpenFileName(this, tr("Select VBF File"), "", "VBF文件 (*.vbf)");
    // vbf文件解析
    VBF vbfInfo;
    DebusVbfParser parser;
    int ret = parser.parseVbfFile(vbfPath.toStdString(), &vbfInfo);
    if (!ret)
    {
        m_vbfInfoMap.insert(vbfPath, vbfInfo);
    }
    else
    {
        QMessageBox::information(this, tr("Warning"), tr("Parse VBF File Error!"));
    }
    ui->listWidget_filelist->addItem(vbfPath);
}

void MainWindow::on_toolButton_deletefile_clicked()
{
    auto selectItems = ui->listWidget_filelist->selectedItems();
    for (auto& item: selectItems)
    {
        int row = ui->listWidget_filelist->row(item);
        QListWidgetItem* removedItem = ui->listWidget_filelist->takeItem(row);
        if (removedItem)
        {
            delete removedItem;
            removedItem = nullptr;
        }
    }
}

void MainWindow::on_toolButton_upperfile_clicked()
{
    auto selectItems = ui->listWidget_filelist->selectedItems();
    if (selectItems.size() < 1)
        return;
    int row = ui->listWidget_filelist->row(selectItems[0]);
    if (row != 0)
    {
        QListWidgetItem* item = ui->listWidget_filelist->takeItem(row);
        ui->listWidget_filelist->insertItem(row - 1, item);
        item->setSelected(true);
    }
}

void MainWindow::on_toolButton_channelsettings_clicked()
{
    ChannelSettingDialog chnSettingDialog;
    chnSettingDialog.getChannelSettings(m_channelParameter);
}

void MainWindow::on_checkBox_diagnoseOverFd_stateChanged(int arg1)
{
    m_diagnoseParameter.useCanFd = arg1;
}

void MainWindow::on_comboBox_canFdDlc_currentIndexChanged(const QString &arg1)
{
    m_diagnoseParameter.maxCanFdDlc = arg1.toUInt();
}

void MainWindow::on_checkBox_enableBrs_stateChanged(int arg1)
{
    m_diagnoseParameter.enableBrs = arg1;
}

void MainWindow::on_lineEdit_requestId_editingFinished()
{
    m_diagnoseParameter.requestId = ui->lineEdit_requestId->text().toUInt();
}

void MainWindow::on_lineEdit_responseId_editingFinished()
{
    m_diagnoseParameter.requestId = ui->lineEdit_responseId->text().toUInt();
}

void MainWindow::on_checkBox_useFlowControlPadding_stateChanged(int arg1)
{
    m_diagnoseParameter.useFlowControlPadding = arg1;
}

void MainWindow::on_checkBox_useTransmitFramePadding_stateChanged(int arg1)
{
    m_diagnoseParameter.useTransmitPadding = arg1;
}

void MainWindow::on_lineEdit_transmitFramePadding_editingFinished()
{
    m_diagnoseParameter.transmitFramePadding = ui->lineEdit_transmitFramePadding->text().toUInt();
}

void MainWindow::on_checkBox_useChannelSettings_stateChanged(int arg1)
{
    m_useChannelSettings = arg1;
}

void MainWindow::on_lineEdit_flowControlPadding_editingFinished()
{
    m_diagnoseParameter.flowControlPadding = ui->lineEdit_flowControlPadding->text().toUInt();
}

void MainWindow::on_listWidget_filelist_itemClicked(QListWidgetItem *item)
{
    QString vbfPath = item->text();
    if (m_vbfInfoMap.contains(vbfPath))
    {
        VBF vbfInfo = m_vbfInfoMap[vbfPath];
        ui->lineEdit_description->setText(vbfInfo.description.data());
        ui->lineEdit_swPartNumber->setText(vbfInfo.swPartNumber.data());
        ui->lineEdit_swVersion->setText(vbfInfo.swVersion.data());
        ui->lineEdit_swPartType->setText(vbfInfo.swPartType.data());
        ui->lineEdit_swCurrentPartNumber->setText(vbfInfo.swCurrentPartNumber.data());
        ui->lineEdit_swCurrentVersion->setText(vbfInfo.swCurrentVersion.data());
        ui->lineEdit_swCurrentVersion->setText(vbfInfo.swCurrentVersion.data());
        ui->lineEdit_swCurrentVersion->setText(vbfInfo.swCurrentVersion.data());
        ui->lineEdit_dataFormatIdentifier->setText(QString::number(vbfInfo.dataFormatId));
        ui->lineEdit_ecuAddress->setText("0x" + QString::number(vbfInfo.ecuAddress, 16));
        ui->lineEdit_call->setText("0x" + QString::number(vbfInfo.callAddr, 16));
        ui->lineEdit_swSignature->setText(QByteArray(vbfInfo.swSignature.data(), vbfInfo.swSignature.size()));
        ui->lineEdit_fileCheckSum->setText(QString::number(vbfInfo.fileChecksum, 16));
    }
}

void MainWindow::on_toolButton_clicked()
{
    auto &&list=ui->ecugroupbox->findChildren<ECUDownloader*>();
    QMap<QString,ECUDownloader*> downloaderMap;
    for(auto& ecu:list)
    {
        if(!ecu->isEnable())
            continue;
        if(downloaderMap.contains(ecu->getCanChnName()))
        {
            QString str=QString("Critical,%1 and %2 used the same CAN channel!").arg(downloaderMap.value(ecu->getCanChnName())->getEcuName()
                              ,ecu->getEcuName());
            QMessageBox::critical(this,"Error",str);
            return;
        }
        downloaderMap.insert(ecu->getCanChnName(),ecu);
    }

    foreach (auto ecu, downloaderMap) {
        ecu->startDownLoad();
    }
}

