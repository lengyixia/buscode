#include "arxmlfiledialog.h"
#include "ui_arxmlfiledialog.h"
#include "ethernetarxmlparse.h"
#include <QStandardItemModel>
#include <QDebug>
#include <QMenu>
#include <QFileDialog>
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"
#include "servicepropertiesdialog.h"
#include "appmessagebox.h"

#define Normal_ItemType -1 // 该宏定义表示当前节点不存储任何data
#define Restore_ItemType Qt::UserRole + 1 // 该userrole可能存储为file，interface
#define Restore_fileName Qt::UserRole + 2 // 该userrole存储文件名称

enum ITEM_TYPE
{
    FILE_ITEM, INTERFACE_ITEM, INSTANCE_ITEM
};

ArxmlFileDialog::ArxmlFileDialog(QWidget *parent) :
    QDialog(parent), ui(new Ui::ArxmlFileDialog), m_model(nullptr), m_sortModel(nullptr)
{
    ui->setupUi(this);
    setWindowTitle(tr("Arxml File Load Page"));
    setWindowFlag(Qt::WindowContextHelpButtonHint, false);

    m_model = new QStandardItemModel(ui->treeView);
    ui->treeView->setModel(m_model);
    m_menu = new QMenu(this);

    ui->treeView->setHeaderHidden(true);
    ui->treeView->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->treeView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 新加载Arxml文件时对页面进行更新
    auto &arxmlInfo=AppSingleton<ArxmlServiceInfo>::instance();
    connect(&arxmlInfo, &ArxmlServiceInfo::arxmlFileUpdate, this, &ArxmlFileDialog::updateDialog);
}

ArxmlFileDialog::~ArxmlFileDialog()
{
    delete ui;
}

int ArxmlFileDialog::exec()
{
    ui->filter_lineEdit->clear();
    updateDialog();
    return QDialog::exec();
}

void ArxmlFileDialog::updateDialog()
{
    m_model->removeRows(0, m_model->rowCount());
    // 获取信息顺序，获取加载的所有Arxml文件，获取Arxml文件中所有interface，获取interface中所有instance
    auto &arxmlService = AppSingleton<ArxmlServiceInfo>::instance();
    auto loadedFiles = arxmlService.getFileListLoaded();
    for(const auto &loadedfile : loadedFiles)
    {
        QList<UserRolePair> userRolePairs;
        userRolePairs.append({Restore_ItemType, FILE_ITEM});
        QStandardItem *fileItem = createNodeItemAndSetParamit(loadedfile, userRolePairs);
        m_model->appendRow(fileItem);
        auto interfaces = arxmlService.getInterfaceInformationStrsByFName(loadedfile);
        for(const auto &interface : interfaces)
        {
            userRolePairs.clear();
            userRolePairs.append({Restore_ItemType, INTERFACE_ITEM});
            userRolePairs.append({Restore_fileName, loadedfile});
            QStandardItem *interfaceItem = createNodeItemAndSetParamit(interface, userRolePairs);
            fileItem->appendRow(interfaceItem);
            auto providedInstances = arxmlService.getPsvcStrByIName(loadedfile, interface);
            userRolePairs.clear();
            userRolePairs.append({Restore_ItemType, INSTANCE_ITEM});
            if(!providedInstances.isEmpty())
            {
                QStandardItem *providedTitleItem = createNodeItemAndSetParamit("Provided Instances");
                interfaceItem->appendRow(providedTitleItem);
                for(const auto &providedInstance : providedInstances)
                {
                    QStandardItem *psvItem = createNodeItemAndSetParamit(providedInstance, userRolePairs);
                    providedTitleItem->appendRow(psvItem);
                }
            }
            auto requiredInstances = arxmlService.getRsvcStrByIName(loadedfile, interface);
            if(!requiredInstances.isEmpty())
            {
                QStandardItem *requiredTitleItem = createNodeItemAndSetParamit("Required Instances");
                interfaceItem->appendRow(requiredTitleItem);
                for(const auto &requiredInstance : requiredInstances)
                {
                    QStandardItem *rsvItem = createNodeItemAndSetParamit(requiredInstance, userRolePairs);
                    requiredTitleItem->appendRow(rsvItem);
                }
            }
        }
    }
    ui->treeView->setModel(nullptr);
    ui->treeView->setModel(m_model);
    ui->treeView->expandAll();
}

QStandardItem *ArxmlFileDialog::createNodeItemAndSetParamit(const QString &text, QList<UserRolePair> userRoles)
{
    QStandardItem *displayItem = new QStandardItem(text);
    if(!userRoles.isEmpty())
    {
        for(const auto &userrole : userRoles)
        {
            displayItem->setData(userrole.second, userrole.first);
        }
    }
    return displayItem;
}

void ArxmlFileDialog::loadArxmlResult(int ret)
{
    ui->load_Btn->setEnabled(true);
    if(!ret) AppMessageBox::critical(this, tr("Arxml Load Error"), QString("An error occurred while loading Arxml File"));
}

void ArxmlFileDialog::on_treeView_customContextMenuRequested(const QPoint &pos)
{
    QModelIndex index = ui->treeView->indexAt(pos);
    if(!index.isValid())  return;
    QStandardItem *item = m_model->itemFromIndex(index);
    if(!item) return;
    m_menu->clear();
    const auto nodetype = item->data(Restore_ItemType).toUInt();
    switch (nodetype) {
        case FILE_ITEM:
        m_menu->addAction(QIcon(), tr("Remove Arxml File"), [=](){
            QString fileName = item->text();
            m_model->removeRow(index.row());
            AppSingleton<ArxmlServiceInfo>::instance().unloadArxmlFile(fileName);
        });
        break;
    case INTERFACE_ITEM:
        m_menu->addAction(QIcon(), tr("Properties"), [=](){
            QString serviceName = item->text();
            QString fileName = item->data(Restore_fileName).toString();
            ServicePropertiesDialog *dialog = new ServicePropertiesDialog(fileName, serviceName, this);
            connect(dialog, &ServicePropertiesDialog::finished, dialog, &ServicePropertiesDialog::deleteLater);
            dialog->show();
        });
        break;
    }
    m_menu->exec(ui->treeView->mapToGlobal(pos));
}

void ArxmlFileDialog::on_load_Btn_clicked()
{
    auto &arxmlService = AppSingleton<ArxmlServiceInfo>::instance();
    QStringList fileNames = QFileDialog::getOpenFileNames(this, tr("Load Arxml File"), QDir::currentPath(), "ARXML Files (*.arxml)");
    if(!fileNames.isEmpty())
    {
        for(const auto &filename : fileNames)
        {
            auto notify = std::bind(&ArxmlFileDialog::loadArxmlResult, this, std::placeholders::_1);
            arxmlService.loadArxmlFile(filename, notify, true);
        }
    }
}

void ArxmlFileDialog::on_filter_lineEdit_textChanged(const QString &arg1)
{
    for(int row = 0; row < m_model->rowCount(); ++row)
    {
        QModelIndex index = m_model->index(row, 0);
        ui->treeView->setRowHidden(row, QModelIndex(), true);
        if(filterChildren(index, arg1, false))
        {
            ui->treeView->setRowHidden(row, QModelIndex(), false);
        }
    }
}

bool ArxmlFileDialog::filterChildren(const QModelIndex &parentIndex, const QString &text, bool isHeaderMatched) {
    bool hasMatchingChild = false;
    QString itemText = m_model->data(parentIndex).toString();
    bool selfMatch = itemText.contains(text, Qt::CaseInsensitive);

    if (selfMatch && parentIndex.parent() == QModelIndex()) {
        isHeaderMatched = true;
    }

    for (int i = 0; i < m_model->rowCount(parentIndex); ++i) {
        QModelIndex childIndex = m_model->index(i, 0, parentIndex);
        bool childHasMatch = filterChildren(childIndex, text, isHeaderMatched);
        if (childHasMatch || isHeaderMatched) {
            hasMatchingChild = true;
            ui->treeView->setRowHidden(i, parentIndex, false);
            // 展开父节点
            ui->treeView->expand(parentIndex);
        } else {
            ui->treeView->setRowHidden(i, parentIndex, true);
        }
    }

    if (selfMatch || hasMatchingChild) {
        return true;
    }

    return false;
}
