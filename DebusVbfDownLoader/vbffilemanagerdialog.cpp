#include "vbffilemanagerdialog.h"
#include "ui_vbffilemanagerdialog.h"

#include <QFileDialog>
#include <QMessageBox>
#include "flashingfileconfigdialog.h"
#include "debusvbfdownloaderlib.h"
#include "mainwindow.h"

#define ITEM_ROLE Qt::UserRole + 1
#define RESTORE_HANDLE Qt::UserRole + 2

enum ITEM_TYPE {
    FILE_ITEM, BLOCK_ITEM
};

// vector<char> (16进制数据) 转 十六进制字符串(QString)
static QString vectorCharHexToQString(const std::vector<char>& vec)
{
    QByteArray byteArr(vec.data(), static_cast<int>(vec.size()));
    return byteArr.toHex().toUpper();
}

VbfFileManagerDialog::VbfFileManagerDialog(QList<QPair<QString, DyUdsDownloadLib::ProgrammingFileHandle>> &vbfPairList, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::VbfFileManagerDialog),
    m_vbfPairList(vbfPairList)
{
    ui->setupUi(this);
    initParameter();
    setWindowTitle("Vbf File Manager");
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

VbfFileManagerDialog::~VbfFileManagerDialog()
{
    delete ui;
}

void VbfFileManagerDialog::on_toolButton_addfile_clicked()
{
    QString vbfPath = QFileDialog::getOpenFileName(this, tr("Select VBF File"), "", "VBF文件 (*.vbf)");
    if (vbfPath.isEmpty()) return;
    DyUdsDownloadLib::ProgrammingFileHandle handle;
    int ret = openPgmFile(vbfPath.toUtf8().data(), &handle);
    if (ret)
    {
        QMessageBox::information(this, tr("Warning"), tr("Parse VBF File Error!"));
    }
    DyUdsDownloadLib::VbfFileInfo vbfInfo;
    ret = getPgmFileInfo(handle, &vbfInfo);
    if (ret)
        return;
    m_vbfPairList.push_back({vbfPath, handle});
    QTreeWidgetItem *fileItem = new QTreeWidgetItem(QStringList() << vbfPath);
    fileItem->setData(0, ITEM_ROLE, FILE_ITEM);
    fileItem->setData(0, RESTORE_HANDLE, handle);
    for (const auto &dataBlock: vbfInfo.vbfInfo.dataBlocks)
    {
        QTreeWidgetItem *blockItem = new QTreeWidgetItem(QStringList() << QString::number(dataBlock.startAddress, 16) << QString::number(dataBlock.length) << QString(QByteArray(dataBlock.checksum.data(),dataBlock.checksum.size()).toHex()));
        blockItem->setData(0, ITEM_ROLE, BLOCK_ITEM);
        fileItem->addChild(blockItem);
    }
    ui->treeWidget_fileList->addTopLevelItem(fileItem);
}

void VbfFileManagerDialog::on_toolButton_deletefile_clicked()
{
    auto curItem = ui->treeWidget_fileList->currentItem();
    if (curItem)
    {
        auto itemRole = curItem->data(0, ITEM_ROLE).toUInt();
        if (itemRole == FILE_ITEM)
        {
            DyUdsDownloadLib::ProgrammingFileHandle handle = curItem->data(0, RESTORE_HANDLE).toULongLong();
            closePgmFile(handle);
            MainWindow::removeVbfPair(curItem->text(0));
            ui->treeWidget_fileList->takeTopLevelItem(ui->treeWidget_fileList->indexOfTopLevelItem(curItem));
            delete curItem;
        }
    }
}

void VbfFileManagerDialog::on_toolButton_upperfile_clicked()
{
    auto curIndex = ui->treeWidget_fileList->currentIndex();
    if (curIndex.isValid())
    {
        auto itemRole = curIndex.data(ITEM_ROLE).toUInt();
        if (itemRole == FILE_ITEM)
        {
            auto row = curIndex.row();
            if (row > 0)
            {
                QTreeWidgetItem* curItem = ui->treeWidget_fileList->takeTopLevelItem(row);
                QTreeWidgetItem* upperItem = ui->treeWidget_fileList->takeTopLevelItem(row - 1);
                if (curItem && upperItem)
                {
                   DyUdsDownloadLib::ProgrammingFileHandle handle = curItem->data(0, RESTORE_HANDLE).toULongLong();
                   movePgmFileUp(handle);
                   MainWindow::moveVbfPairUp(curItem->text(0));
                   ui->treeWidget_fileList->insertTopLevelItem(row - 1, curItem);
                   ui->treeWidget_fileList->insertTopLevelItem(row, upperItem);
                   ui->treeWidget_fileList->setCurrentItem(curItem);
                }
            }
        }
    }
}

void VbfFileManagerDialog::on_toolButton_flashingFileConfig_clicked()
{
    auto curIndex = ui->treeWidget_fileList->currentIndex();
    if (curIndex.isValid())
    {
        auto itemRole = curIndex.data(ITEM_ROLE).toUInt();
        if (itemRole == FILE_ITEM)
        {
            DyUdsDownloadLib::ProgrammingFileHandle handle = curIndex.data(RESTORE_HANDLE).toULongLong();
            FlashingFileConfigDialog dialog(FlushConfigWidgetType::FileFlushConfigDialog, handle);
            dialog.getFlashingConfig();
        }
    }
}

void VbfFileManagerDialog::initParameter()
{
    for (const auto &programFile: m_vbfPairList)
    {
        QString fileName = programFile.first;
        DyUdsDownloadLib::VbfFileInfo vbfInfo;
        if (getPgmFileInfo(programFile.second, &vbfInfo))
            continue;
        QTreeWidgetItem *fileItem = new QTreeWidgetItem(QStringList() << fileName);
        fileItem->setData(0, ITEM_ROLE, FILE_ITEM);
        fileItem->setData(0, RESTORE_HANDLE, programFile.second);
        for (const auto &dataBlock: vbfInfo.vbfInfo.dataBlocks)
        {
            QTreeWidgetItem *blockItem = new QTreeWidgetItem(QStringList() << QString::number(dataBlock.startAddress, 16) << QString::number(dataBlock.length) << QString(QByteArray(dataBlock.checksum.data(),dataBlock.checksum.size()).toHex()));
            blockItem->setData(0, ITEM_ROLE, BLOCK_ITEM);
            fileItem->addChild(blockItem);
        }
        ui->treeWidget_fileList->addTopLevelItem(fileItem);
    }
}

void VbfFileManagerDialog::on_treeWidget_fileList_itemClicked(QTreeWidgetItem *item, int column)
{
    auto itemRole = item->data(column, ITEM_ROLE).toUInt();
    if (itemRole == FILE_ITEM)
    {
        auto handle = item->data(column, RESTORE_HANDLE).toULongLong();
        DyUdsDownloadLib::VbfFileInfo fileInfo;
        if (!getPgmFileInfo(handle, &fileInfo))
        {
            ui->lineEdit_ecuAddress->setText(QString("0x%1").arg(QString::number(fileInfo.vbfInfo.ecuAddress, 16)));
            ui->lineEdit_call->setText(QString("0x%1").arg(QString::number(fileInfo.vbfInfo.callAddr, 16)));
            ui->lineEdit_swVersion->setText(fileInfo.vbfInfo.swVersion.data());
            ui->lineEdit_swPartType->setText(fileInfo.vbfInfo.swPartType.data());
            ui->lineEdit_description->setText(fileInfo.vbfInfo.description.data());
            ui->lineEdit_swSignature->setText(fileInfo.vbfInfo.swSignature.data());
            ui->lineEdit_fileCheckSum->setText("0x" + QString::number(fileInfo.vbfInfo.fileChecksum, 16));
            ui->lineEdit_swPartNumber->setText(fileInfo.vbfInfo.swPartNumber.data());
            ui->lineEdit_swCurrentVersion->setText(fileInfo.vbfInfo.swCurrentVersion.data());
            ui->lineEdit_swCurrentPartNumber->setText(fileInfo.vbfInfo.swCurrentPartNumber.data());
            ui->lineEdit_dataFormatIdentifier->setText(QString::number(fileInfo.vbfInfo.dataFormatId, 16));
            auto &eraseBlocks = fileInfo.vbfInfo.eraseBlocks;
            for (const auto &eraseBlock: eraseBlocks)
            {
                ui->comboBox_erase->addItem(QString("0x%1").arg(QString::number(eraseBlock.startAddress, 16)));
            }
        }
    }
}
