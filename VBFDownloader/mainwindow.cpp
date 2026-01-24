#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "channelsettingdialog.h"
#include "debusvbfparser.h"
#include "projectloader.h"
#include "projectsaver.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include "Debus_Common_CPP.h"
#include "flashingfileconfigdialog.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QTimer>
#include <QTreeWidgetItem>

CHANNEL_PARAMETER MainWindow::m_channelParameter;
DIAGNOSE_PARAMETER MainWindow::m_diagnoseParameter;
QList<VBFFileInfoToDownLoad> MainWindow::m_vbfInfoList;

#define ITEM_ROLE Qt::UserRole + 1

enum ITEM_TYPE {
    FILE_ITEM, BLOCK_ITEM
};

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

    m_projectLoader = new ProjectLoader(*this);
    m_projectSaver = new ProjectSaver(*this);
        emit canChannelChanged(list2);
    };
    SetChnsChangeCallBackOBj(f);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initToolButton()
{
    m_openMenu = new QMenu(this);
    m_saveMenu = new QMenu(this);
    m_openRecentMenu = new QMenu(this);
    initOpenRecentMenu();
    m_openMenu->addMenu(m_openRecentMenu);
    QAction *pAct = new QAction("Open In Other Path");
    pAct->setIcon(QIcon(""));
    connect(pAct, &QAction::triggered, this, &MainWindow::openProject);

}

void MainWindow::initOpenRecentMenu()
{

}

void MainWindow::checkSaveProject()
{

}

void MainWindow::openProject()
{

}

void MainWindow::loadVBFFile(const QString &vbfPath)
{
    DebusVbfParser parser;
    VBF vbfInfo;
    int ret = parser.parseVbfFile(vbfPath.toStdString(), &vbfInfo);
    if (!ret)
    {
        m_vbfInfoList.push_back(VBFFileInfoToDownLoad());
        auto& f=m_vbfInfoList.back();
        f.fileName=vbfPath;
        f.vbfInfo=vbfInfo;

    }
}

void MainWindow::setUseChannelSettings(bool useChannelSettings)
{
    m_channelParameter.enable = useChannelSettings;
}

void MainWindow::setDiagnoseParameter(const DIAGNOSE_PARAMETER &parameter)
{
    m_diagnoseParameter = parameter;
}

void MainWindow::setChannelSettings(const CHANNEL_PARAMETER &parameter)
{
    m_channelParameter = parameter;
}

bool MainWindow::saveProject(bool isSaveAs)
{
    auto projectNameBeforeSave = m_projectLoader->getProjectPath();
    if (projectNameBeforeSave.right(4) == ".dyVbf")
    {
        projectNameBeforeSave.chop(4);
    }
    if (projectNameBeforeSave.isEmpty())
    {
        projectNameBeforeSave = QString("%1/New Project.dyVbf").arg(QCoreApplication::applicationDirPath());
    }

    QString fileName = QFileDialog::getSaveFileName(this, "Save Project", projectNameBeforeSave, "(*.dyVbf)");
    if (fileName.isEmpty())
        return false;
    return true;
}

void MainWindow::on_toolButton_addfile_clicked()
{
    QString vbfPath = QFileDialog::getOpenFileName(this, tr("Select VBF File"), "", "VBF文件 (*.vbf)");
    if (vbfPath.isEmpty()) return;
    // vbf文件解析
    VBFFileInfoToDownLoad vbfInfo;
    vbfInfo.fileName = vbfPath;
    DebusVbfParser parser;
    int ret = parser.parseVbfFile(vbfPath.toStdString(), &vbfInfo.vbfInfo);
    if (!ret)
    {
        m_vbfInfoList.push_back(vbfInfo);
    }
    else
    {
        QMessageBox::information(this, tr("Warning"), tr("Parse VBF File Error!"));
    }
    QTreeWidgetItem *fileItem = new QTreeWidgetItem(QStringList() << vbfPath);
    fileItem->setData(0, ITEM_ROLE, FILE_ITEM);
    for (const auto &datablock: vbfInfo.vbfInfo.dataBlocks)
    {
        QTreeWidgetItem *blockItem = new QTreeWidgetItem(QStringList() << QString::number(datablock.startAddress, 16));
        blockItem->setData(0, ITEM_ROLE, BLOCK_ITEM);
        fileItem->addChild(blockItem);
    }
    ui->treeWidget_fileList->addTopLevelItem(fileItem);
}

void MainWindow::on_toolButton_deletefile_clicked()
{
    auto selIndex = ui->treeWidget_fileList->currentIndex();
    if (!selIndex.isValid())
        return;
    if (selIndex.data(ITEM_ROLE).toUInt() != FILE_ITEM)
        return;
    auto row = selIndex.row();
    auto selItem = ui->treeWidget_fileList->takeTopLevelItem(row);
    if (!selItem)
        return;
    removeVBFInfoByName(selItem->text(0));
}

void MainWindow::on_toolButton_upperfile_clicked()
{
    auto selIndex = ui->treeWidget_fileList->currentIndex();
    if (!selIndex.isValid())
        return;
    if (selIndex.data(ITEM_ROLE).toUInt() != FILE_ITEM)
        return;
    auto row = selIndex.row();
    if (row < 1)
        return;
    auto selItem = ui->treeWidget_fileList->takeTopLevelItem(row);
    ui->treeWidget_fileList->insertTopLevelItem(row - 1, selItem);
    m_vbfInfoList.swapItemsAt(row - 1, row);
    ui->treeWidget_fileList->update();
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
    m_diagnoseParameter.responseId = ui->lineEdit_responseId->text().toUInt();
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
    m_channelParameter.enable = arg1;
}

void MainWindow::on_lineEdit_flowControlPadding_editingFinished()
{
    m_diagnoseParameter.flowControlPadding = ui->lineEdit_flowControlPadding->text().toUInt();
}

//void MainWindow::on_listWidget_filelist_itemClicked(QListWidgetItem *item)
//{
//    QString vbfPath = item->text();
//    VBF vbfInfo;
//    if (getVBFInfoByName(vbfPath, &vbfInfo))
//    {
//        ui->lineEdit_description->setText(vbfInfo.description.data());
//        ui->lineEdit_swPartNumber->setText(vbfInfo.swPartNumber.data());
//        ui->lineEdit_swVersion->setText(vbfInfo.swVersion.data());
//        ui->lineEdit_swPartType->setText(vbfInfo.swPartType.data());
//        ui->lineEdit_swCurrentPartNumber->setText(vbfInfo.swCurrentPartNumber.data());
//        ui->lineEdit_swCurrentVersion->setText(vbfInfo.swCurrentVersion.data());
//        ui->lineEdit_swCurrentVersion->setText(vbfInfo.swCurrentVersion.data());
//        ui->lineEdit_swCurrentVersion->setText(vbfInfo.swCurrentVersion.data());
//        ui->lineEdit_dataFormatIdentifier->setText(QString::number(vbfInfo.dataFormatId));
//        ui->lineEdit_ecuAddress->setText("0x" + QString::number(vbfInfo.ecuAddress, 16));
//        ui->lineEdit_call->setText("0x" + QString::number(vbfInfo.callAddr, 16));
//        ui->lineEdit_swSignature->setText(QByteArray(vbfInfo.swSignature.data(), vbfInfo.swSignature.size()));
//        ui->lineEdit_fileCheckSum->setText(QString::number(vbfInfo.fileChecksum, 16));
//    }
//}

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

void MainWindow::on_toolButton_openProject_clicked()
{

}

void MainWindow::on_toolButton_saveProject_clicked()
{

}

bool MainWindow::getVBFInfoByName(const QString &vbfPath, VBF *vbfInfo)
{
    for (auto &vbfPair: m_vbfInfoList)
    {
        if (vbfPair.fileName == vbfPath)
        {
            *vbfInfo = vbfPair.vbfInfo;
            return true;
        }
    }
    return false;
}

void MainWindow::removeVBFInfoByName(const QString &vbfPath)
{
    int index = 0;
    for (auto &vbfPair: m_vbfInfoList)
    {
        if (vbfPair.fileName == vbfPath)
        {
            m_vbfInfoList.removeAt(index);
            break;
            index ++;
        }
    }
}

void MainWindow::on_toolButton_flashingFileConfig_clicked()
{
    auto selIndex = ui->treeWidget_fileList->currentIndex();
    auto selRow = selIndex.row();
    if (selRow == -1 || selRow > m_vbfInfoList.size() - 1)
        return;
    if (selIndex.data(ITEM_ROLE).toUInt() == FILE_ITEM)
    {
        FlashingFileConfigDialog dialog(m_vbfInfoList[selRow]);
        dialog.exec();
    }
    else if (selIndex.data(ITEM_ROLE).toUInt() == BLOCK_ITEM)
    {
        auto fileRow = selIndex.parent().row();
        FlashingFileConfigDialog dialog(m_vbfInfoList[fileRow].vbfInfo.dataBlocks[fileRow]);
        dialog.exec();
    }
}

void MainWindow::on_treeWidget_fileList_itemClicked(QTreeWidgetItem *item, int column)
{
    if (column > 0) return;
    QString vbfPath;
    if (item->data(0, ITEM_ROLE).toUInt() == FILE_ITEM)
        vbfPath = item->text(0);
    else if (item->data(0, ITEM_ROLE).toUInt() == BLOCK_ITEM)
        vbfPath = item->parent()->text(0);
    VBF vbfInfo;
    if (getVBFInfoByName(vbfPath, &vbfInfo))
    {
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

void MainWindow::on_toolButton_start_clicked()
{
    ui->widget_3->startDownLoad();
    ui->widget_4->startDownLoad();
    ui->widget_5->startDownLoad();
    ui->widget_6->startDownLoad();
    ui->widget_7->startDownLoad();
    ui->widget_11->startDownLoad();
    ui->widget_12->startDownLoad();
    ui->widget_14->startDownLoad();
}

void MainWindow::on_toolButton_loaddllPath_clicked()
{
    QString dllPath = QFileDialog::getOpenFileName(this);
    ui->lineEdit_dllPath->setText(dllPath);
    m_diagnoseParameter.calcKeyDllPath = dllPath;
}

void MainWindow::on_lineEdit_variantkey_editingFinished()
{
    m_diagnoseParameter.calcKeyVariant = ui->lineEdit_variantkey->text();
}
