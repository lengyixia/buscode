#include "vbffilemanagerdialog.h"
#include "ui_vbffilemanagerdialog.h"

#include <QFileDialog>
#include <QMessageBox>
#include "flashingfileconfigdialog.h"

#define ITEM_ROLE Qt::UserRole + 1

enum ITEM_TYPE {
    FILE_ITEM, BLOCK_ITEM
};

// vector<char> (16进制数据) 转 十六进制字符串(QString)
static QString vectorCharHexToQString(const std::vector<char>& vec)
{
    QByteArray byteArr(vec.data(), static_cast<int>(vec.size()));
    return byteArr.toHex().toUpper();
}

VbfFileManagerDialog::VbfFileManagerDialog(QList<VBFFileInfoToDownLoad> &vbfInfoList, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::VbfFileManagerDialog),
    m_vbfInfoList(vbfInfoList)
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

void VbfFileManagerDialog::removeObjVbfFile(const QString &vbfPath)
{
    for (int i = 0; i < m_vbfInfoList.size(); i++)
    {
        auto &vbfIInfo = m_vbfInfoList[i];
        if (vbfIInfo.fileName == vbfPath)
        {
            m_vbfInfoList.removeAt(i);
            return;
        }
    }
}

void VbfFileManagerDialog::on_toolButton_addfile_clicked()
{
    QString vbfPath = QFileDialog::getOpenFileName(this, tr("Select VBF File"), "", "VBF文件 (*.vbf)");
    if (vbfPath.isEmpty()) return;

    VBFFileInfoToDownLoad vbfInfoToDownLoad;
    DebusVbfParser parser;
    if (!parser.parseVbfFile(vbfPath.toStdString(), &vbfInfoToDownLoad.vbfInfo))
    {
        vbfInfoToDownLoad.fileName = vbfPath;
        m_vbfInfoList.push_back(vbfInfoToDownLoad);
    }
    else
    {
        QMessageBox::information(this, tr("Warning"), tr("Parse VBF File Error!"));
    }
    QTreeWidgetItem *fileItem = new QTreeWidgetItem(QStringList() << vbfPath);
    fileItem->setData(0, ITEM_ROLE, FILE_ITEM);
    for (const auto &datablock: vbfInfoToDownLoad.vbfInfo.dataBlocks)
    {
        QTreeWidgetItem *blockItem = new QTreeWidgetItem(QStringList() << QString::number(datablock.startAddress, 16) << QString::number(datablock.length) << QString(QByteArray(datablock.checksum.data(),datablock.checksum.size()).toHex()));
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
            removeObjVbfFile(curItem->text(0));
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
                   m_vbfInfoList.swapItemsAt(row - 1, row);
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
        auto leftIndex = curIndex.siblingAtColumn(0);
        if (leftIndex.isValid())
        {
            auto itemRole = leftIndex.data(ITEM_ROLE).toUInt();
            if (itemRole == FILE_ITEM)
            {
                auto row = leftIndex.row();
                if (m_vbfInfoList.size() > row)
                {
                    FlashingFileConfigDialog dialog(m_vbfInfoList[row], this);
                    dialog.exec();
                }
            }
            else if(itemRole == BLOCK_ITEM)
            {
                auto fileIndex = leftIndex.parent();
                if (fileIndex.isValid())
                {
                    auto fileRow = fileIndex.row();
                    if (fileRow < m_vbfInfoList.size())
                    {
                        auto blockRow = leftIndex.row();
                        if (blockRow < m_vbfInfoList[fileRow].vbfInfo.dataBlocks.size())
                        {
                            FlashingFileConfigDialog dialog(m_vbfInfoList[fileRow].vbfInfo.dataBlocks[blockRow], this);
                            dialog.exec();
                        }
                    }
                }
            }
        }
    }
}

void VbfFileManagerDialog::initParameter()
{
    for (const auto &vbfInfoToDownload: std::as_const(m_vbfInfoList))
    {
        QTreeWidgetItem *fileItem = new QTreeWidgetItem(QStringList() << vbfInfoToDownload.fileName);
        fileItem->setData(0, ITEM_ROLE, FILE_ITEM);
        for (const auto &datablock: vbfInfoToDownload.vbfInfo.dataBlocks)
        {
            QTreeWidgetItem *blockItem = new QTreeWidgetItem(QStringList() << QString::number(datablock.startAddress, 16) << QString::number(datablock.length) << QString(QByteArray(datablock.checksum.data(),datablock.checksum.size()).toHex()));
            blockItem->setData(0, ITEM_ROLE, BLOCK_ITEM);
            fileItem->addChild(blockItem);
        }
        ui->treeWidget_fileList->addTopLevelItem(fileItem);
    }

}

void VbfFileManagerDialog::flushUiByVbfFile(int row)
{
    if (row < m_vbfInfoList.size())
    {
        auto vbfInfo = m_vbfInfoList[row];
        ui->lineEdit_ecuAddress->setText(QString("0x") + QString::number(vbfInfo.vbfInfo.ecuAddress, 16));
        ui->lineEdit_swPartType->setText(vbfInfo.vbfInfo.swPartType.data());
        ui->lineEdit_call->setText(QString("0x") + QString::number(vbfInfo.vbfInfo.callAddr, 16));
        ui->lineEdit_swVersion->setText(vbfInfo.vbfInfo.swVersion.data());
        ui->lineEdit_description->setText(vbfInfo.vbfInfo.description.data());
        ui->lineEdit_swSignature->setText(QString("0x") + vectorCharHexToQString(vbfInfo.vbfInfo.swSignature));
        ui->lineEdit_fileCheckSum->setText(QString("0x") + QString::number(vbfInfo.vbfInfo.fileChecksum, 16));
        ui->lineEdit_swPartNumber->setText(vbfInfo.vbfInfo.swPartNumber.data());
        ui->lineEdit_swCurrentVersion->setText(vbfInfo.vbfInfo.swCurrentVersion.data());
        ui->lineEdit_swCurrentPartNumber->setText(vbfInfo.vbfInfo.swCurrentPartNumber.data());
        ui->lineEdit_dataFormatIdentifier->setText(QString("0x") + QString::number(vbfInfo.vbfInfo.dataFormatId, 16));
        ui->comboBox_erase->clear();
        for (const auto &eraseBlock: vbfInfo.vbfInfo.eraseBlocks)
        {
            ui->comboBox_erase->addItem(QString("0x%1").arg(QString::number(eraseBlock.startAddress, 16)));
        }
    }
}

void VbfFileManagerDialog::on_treeWidget_fileList_clicked(const QModelIndex &index)
{
    auto itemRole = index.data(ITEM_ROLE).toUInt();
    if (itemRole == FILE_ITEM)
    {
        auto row = index.row();
        flushUiByVbfFile(row);
    }
    else
    {
        auto parentIndex = index.parent();
        if (!parentIndex.isValid())
            return;
        auto itemRole = parentIndex.data(ITEM_ROLE).toUInt();
        if (itemRole == FILE_ITEM)
        {
            auto row = parentIndex.row();
            flushUiByVbfFile(row);
        }
    }
}
