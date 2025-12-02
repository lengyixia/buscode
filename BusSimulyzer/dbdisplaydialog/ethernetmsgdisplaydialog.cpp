#include "ethernetmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "etharxmlparser.h"
#include "utils.h"
#include "DBCHelper.h"

#include <QSortFilterProxyModel>
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"
#include <QStandardItemModel>

#define Restore_ItemType Qt::UserRole + 1 // 在getSelectResult函数中，由于只能选取instance节点，因此我们用该宏存储节点类型(filename、instance、interface)
#define Restore_fileName Qt::UserRole + 2 // 在返回选取结果时，我们要以{instancename, filename}形式返回，因此要在instance类型节点存储文件名称

enum ITEM_TYPE
{
    FILE_ITEM, INTERFACE_ITEM, INSTANCE_ITEM
};

EthernetMsgDisplayDialog::EthernetMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setModel(m_sortModel);

    // 设置标题，treeview选择模式，标题尺寸
    ui->treeView->setSelectionMode(QAbstractItemView::ContiguousSelection);
    ui->treeView->header()->setSectionResizeMode(QHeaderView::Interactive);
    m_model->setHorizontalHeaderLabels(QStringList() << "Name" << "Id");
    setWindowTitle(tr("Select Instance"));

    // 加载新的arxml文件时，该槽函数响应，对ui进行更新
    connect(&AppSingleton<ArxmlServiceInfo>::instance(), &ArxmlServiceInfo::arxmlFileUpdate, this, &EthernetMsgDisplayDialog::onArxmlFileUpdate);
    m_needUpdate = true;
}

StateMap EthernetMsgDisplayDialog::buildModels()
{
    QList<UserRolePair> userRoles;
    QStandardItem *item = createNodeItemAndSetParamit("Eth", userRoles);
    m_model->appendRow(item);
    // 获取ArxmlServiceInfo单例对象，所有与Arxml文件内容相关获取操作均与该类交互完成
    auto &arxmlService = AppSingleton<ArxmlServiceInfo>::instance();
    auto loadedFiles = arxmlService.getFileListLoaded();
    for (const auto &loadedFile : loadedFiles)
    {
        userRoles.clear();
        userRoles.append({Restore_ItemType, FILE_ITEM});
        QStandardItem *fileItem = createNodeItemAndSetParamit(loadedFile, userRoles);
        item->appendRow(fileItem);
        auto containedInterfaces = arxmlService.getInterfaceInformationStrsByFName(loadedFile);
        for(const auto &containedInterface : containedInterfaces)
        {
            userRoles.clear();
            userRoles.append({Restore_ItemType, INTERFACE_ITEM});
            QStandardItem *interfaceItem = createNodeItemAndSetParamit(containedInterface, userRoles);
            fileItem->appendRow(interfaceItem);
            auto providedInstances = arxmlService.getPsvcStrByIName(loadedFile, containedInterface);
            userRoles.clear();
            userRoles.append({Restore_ItemType, INSTANCE_ITEM});
            userRoles.append({Restore_fileName, loadedFile});
            if(!providedInstances.isEmpty())
            {
                auto proviedeTitleItem = createNodeItemAndSetParamit("Provided Instances");
                interfaceItem->appendRow(proviedeTitleItem);
                for(const auto &providedInstance : providedInstances)
                {
                    auto psvItem = createNodeItemAndSetParamit(providedInstance, userRoles);
                    proviedeTitleItem->appendRow(psvItem);
                }
            }
            auto requiredInstances = arxmlService.getRsvcStrByIName(loadedFile, containedInterface);
            if(!requiredInstances.isEmpty())
            {
                auto requiredTitleItem = createNodeItemAndSetParamit("Required Instances");
                interfaceItem->appendRow(requiredTitleItem);
                for(const auto &requiredInstance : requiredInstances)
                {
                    auto rsvItem = createNodeItemAndSetParamit(requiredInstance, userRoles);
                    requiredTitleItem->appendRow(rsvItem);
                }
            }
        }
    }
    return StateMap();
}

void EthernetMsgDisplayDialog::onArxmlFileUpdate()
{
    // 清空model中数据，根据文件信息重新构建节点
    m_model->removeRows(0, m_model->rowCount());
    ui->lineEdit->clear();
    buildModels();
    ui->treeView->expandAll();
}

QList<QPair<QString, QString>> EthernetMsgDisplayDialog::getSelectResult()
{
    // 返回值以列表返回，元素类型为{instancename, filename}
    QList<QPair<QString, QString>> selectList;
    if(exec() != QDialog::Accepted)
        return selectList;
    // 查看是否有选项被选中
    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    if(indexes.size() == 0)
        return selectList;
    // 将过滤的Model映射到源Model
    for(auto index : indexes)
    {
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if(!sourceIndex.isValid())
            continue;
        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid())
            continue;
        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        if(!item)
            continue;
        auto nodetype = item->data(Restore_ItemType).toUInt();
        switch (nodetype) {
        case INSTANCE_ITEM:
            selectList.append({item->text(),item->data(Restore_fileName).toString()});
            break;
        default:
            break;
        }
    }
    ui->treeView->clearSelection();
    return selectList;
}



