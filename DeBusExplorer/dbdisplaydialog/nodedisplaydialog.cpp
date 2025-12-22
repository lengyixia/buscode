#include "nodedisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "autosararxmllib.h"
#include "autosarArxmlHandle.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

#define IDENTIFIER_ROLE Qt::UserRole + 1
NodeDisplayDialog::NodeDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
}

QList<QPair<QString,QString>> NodeDisplayDialog::getNodeName(DbDisplayDialog::ChannelFlag flag)
{
    resetChnList(getProtocolChannels(flag));
    return getSelectResult();
}

QString NodeDisplayDialog::getNodeName(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    auto ret = getSelectResult();
    return ret.isEmpty() ? "" : ret[0].second;
}

StateMap NodeDisplayDialog::buildModels()
{
    StateMap mp;

    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Comment"));
    for(const auto &chn : m_chnList)
    {
        DataBaseLoadState state=dbObj.getDataBaseLoadState(chn);
        mp[chn]=state;
        if(state!=Loaded)
            continue;

        QStandardItem *chnNameItem{createNodeItemAndSetParamit(chn.name)};
        m_model->appendRow(chnNameItem);
        if(chn.type==CAN) createCanNodeItem(chnNameItem);
        else if(chn.type==LIN) createLinNodeItem(chnNameItem);
        else if(chn.type==FLEXRAY) createFxrNodeItem(chnNameItem);
        else Q_ASSERT(false);
    }
    return mp;
}

void NodeDisplayDialog::createCanNodeItem(QStandardItem *chnNameItem)
{
    Channel channel(CAN,chnNameItem->text());
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(channel);
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
        chnNameItem->appendRow(nodesItem);
        for(const auto &node:AutosarArxmlHandle->getEcuCanMap())
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, node.first.data()});
            QStandardItem *nodeItem{createNodeItemAndSetParamit(node.first.data(), userRoles)};
            nodesItem->appendRow(nodeItem);
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
        chnNameItem->appendRow(nodesItem);
        for(auto &node : network->nodes)
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, node.name});
            QStandardItem *nodeItem{createNodeItemAndSetParamit(node.name, userRoles)};
            nodesItem->appendRow(nodeItem);
        }
    }
}

void NodeDisplayDialog::createLinNodeItem(QStandardItem *chnNameItem)
{
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
        chnNameItem->appendRow(nodesItem);
        for(const auto &node:AutosarArxmlHandle->getEcuLinMap())
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, node.first.data()});
            QStandardItem *nodeItem{createNodeItemAndSetParamit(node.first.data(), userRoles)};
            nodesItem->appendRow(nodeItem);
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
        QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
        chnNameItem->appendRow(nodesItem);
        for(auto &node : network->nodes())
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, node->name()});
            QStandardItem *nodeItem{createNodeItemAndSetParamit(node->name(), userRoles)};
            nodesItem->appendRow(nodeItem);
        }
    }
}

void NodeDisplayDialog::createFxrNodeItem(QStandardItem *chnNameItem)
{
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnNameItem->text());
        QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
        chnNameItem->appendRow(nodesItem);
        for(const auto &node:AutosarArxmlHandle->getEcuFlexrayMap())
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, node.first.data()});
            QStandardItem *nodeItem{createNodeItemAndSetParamit(node.first.data(), userRoles)};
            nodesItem->appendRow(nodeItem);
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *nodesItem = new QStandardItem("Nodes");
        chnNameItem->appendRow(nodesItem);
        for(auto &node : network->m_channels.values().at(0)->m_ecus)
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, node->name()});
            QStandardItem *nodeItem{createNodeItemAndSetParamit(node->name(), userRoles)};
            nodesItem->appendRow(nodeItem);
        }
    }

}

QList<QPair<QString,QString>> NodeDisplayDialog::getSelectResult()
{
    QList<QPair<QString,QString>> ret;
    if(exec()!=QDialog::Accepted) return ret;

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    for(const auto &index : indexes)
    {
        if(index.column() != 0) continue;
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if (!sourceIndex.isValid()) continue;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) continue;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        QVariant var = item->data(IDENTIFIER_ROLE);
        if (!var.isValid()) continue;

        QString vChnName;
        QString nodeName;
        QStandardItem *p = item->parent();
        while(p!=nullptr)
        {
            vChnName = p->text();
            p = p->parent();
        }
        nodeName = sourceIndexC0.data().toString();
        ret.append(qMakePair(vChnName,nodeName));
    }
    return ret;
}
