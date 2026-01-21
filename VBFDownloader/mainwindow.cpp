#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "channelsettingdialog.h"
#include "debusvbfparser.h"

#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("VBFDownLoader");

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
        m_vbfInfoMap.insert(vbfPath, vbfInfo)
        else
    if (!parser.parseVbfFile(vbfPath.toStdString(), &vbfInfo))
    {
    ui->listWidget_filelist->addItem(vbfPath);
}

void MainWindow::on_toolButton_deletefile_clicked()
{
    auto selectItems = ui->listWidget_filelist->selectedItems();
    for (auto item: selectItems)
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

void MainWindow::on_checkBox__useReqExtId_stateChanged(int arg1)
{
    m_diagnoseParameter.useReqExtDd = arg1;
}

void MainWindow::on_lineEdit_reqExtId_editingFinished()
{
    m_diagnoseParameter.reqExtId = ui->lineEdit_reqExtId->text().toUInt();
}

void MainWindow::on_checkBox_useRespExtId_stateChanged(int arg1)
{
    m_diagnoseParameter.reqExtId = arg1;
}

void MainWindow::on_lineEdit_respExtId_editingFinished()
{
    m_diagnoseParameter.respExtId = ui->lineEdit_respExtId->text().toUInt();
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

void MainWindow::on_spinBox_stMin_valueChanged(int arg1)
{
    m_diagnoseParameter.stmin = arg1;
}

void MainWindow::on_spinBox_blockSize_valueChanged(int arg1)
{
    m_diagnoseParameter.blockSize = arg1;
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
    item->
}
