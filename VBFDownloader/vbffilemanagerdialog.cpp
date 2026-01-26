#include "vbffilemanagerdialog.h"
#include "ui_vbffilemanagerdialog.h"

#include <QFileDialog>
#include <QMessageBox>
#include "flashingfileconfigdialog.h"

#define ITEM_ROLE Qt::UserRole + 1

enum ITEM_TYPE {
    FILE_ITEM, BLOCK_ITEM
};

VbfFileManagerDialog::VbfFileManagerDialog(QList<VBFFileInfoToDownLoad> &vbfInfoList, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::VbfFileManagerDialog),
    m_vbfInfoList(vbfInfoList)
{
    ui->setupUi(this);
    initParameter();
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
        QTreeWidgetItem *blockItem = new QTreeWidgetItem(QStringList() << QString::number(datablock.startAddress, 16) << QString::number(datablock.length) << QString::number(datablock.checksum, 16));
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
            if (row > 1)
            {
                auto upperItem = ui->treeWidget_fileList->takeTopLevelItem(row - 1);
                if (upperItem)
                {
                    m_vbfInfoList.swapItemsAt(row - 1, row);
                    ui->treeWidget_fileList->insertTopLevelItem(row - 1, upperItem);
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
                if ((m_vbfInfoList.size() - 1) > row)
                {
                    FlashingFileConfigDialog dialog(m_vbfInfoList[row], this);
                    dialog.exec();
                }
            }
        }
    }
}

void VbfFileManagerDialog::initParameter()
{
    for (const auto &vbfInfoToDownload: m_vbfInfoList)
    {
        QTreeWidgetItem *fileItem = new QTreeWidgetItem(QStringList() << vbfInfoToDownload.fileName);
        fileItem->setData(0, ITEM_ROLE, FILE_ITEM);
        for (const auto &datablock: vbfInfoToDownload.vbfInfo.dataBlocks)
        {
            QTreeWidgetItem *blockItem = new QTreeWidgetItem(QStringList() << QString::number(datablock.startAddress, 16) << QString::number(datablock.length) << QString::number(datablock.checksum, 16));
            blockItem->setData(0, ITEM_ROLE, BLOCK_ITEM);
            fileItem->addChild(blockItem);
        }
        ui->treeWidget_fileList->addTopLevelItem(fileItem);
    }

}
