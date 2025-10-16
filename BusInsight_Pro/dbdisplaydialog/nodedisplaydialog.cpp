#include "nodedisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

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

        QStandardItem *chnNameItem = new QStandardItem(chn.name);
        m_model->appendRow(chnNameItem);
        if(chn.type==Channel::CanChannel) createCanNodeItem(chnNameItem);
        else if(chn.type==Channel::LinChannel) createLinNodeItem(chnNameItem);
        else if(chn.type==Channel::FxrChannel) createFxrNodeItem(chnNameItem);
        else Q_ASSERT(false);
    }
    return mp;
}

void NodeDisplayDialog::createCanNodeItem(QStandardItem *chnNameItem)
{
    Channel channel(Channel::ChannelType::CanChannel,chnNameItem->text());
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(channel);
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *nodesItem = new QStandardItem("Nodes");
        chnNameItem->appendRow(nodesItem);
        for(const auto &node:arxmlHandle->getEcuCanMap())
        {
            QStandardItem *nodeItem = new QStandardItem(node.first.data());
            nodeItem->setData(node.first.data(),Qt::UserRole+1);
            nodesItem->appendRow(nodeItem);
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *nodesItem = new QStandardItem("Nodes");
        chnNameItem->appendRow(nodesItem);
        for(auto &node : network->nodes)
        {
            QStandardItem *nodeItem = new QStandardItem(node.name);
            nodeItem->setData(node.name,Qt::UserRole+1);
            nodesItem->appendRow(nodeItem);
        }
    }
}

void NodeDisplayDialog::createLinNodeItem(QStandardItem *chnNameItem)
{
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::LinChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getLinArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *nodesItem = new QStandardItem("Nodes");
        chnNameItem->appendRow(nodesItem);
        for(const auto &node:arxmlHandle->getEcuLinMap())
        {
            QStandardItem *nodeItem = new QStandardItem(node.first.data());
            nodeItem->setData(node.first.data(),Qt::UserRole+1);
            nodesItem->appendRow(nodeItem);
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
        QStandardItem *nodesItem = new QStandardItem("Nodes");
        chnNameItem->appendRow(nodesItem);
        for(auto &node : network->nodes())
        {
            QStandardItem *nodeItem = new QStandardItem(node->name());
            nodeItem->setData(node->name(),Qt::UserRole+1);
            nodesItem->appendRow(nodeItem);
        }
    }
}

void NodeDisplayDialog::createFxrNodeItem(QStandardItem *chnNameItem)
{
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *nodesItem = new QStandardItem("Nodes");
        chnNameItem->appendRow(nodesItem);
        for(const auto &node:arxmlHandle->getEcuFlexrayMap())
        {
            QStandardItem *nodeItem = new QStandardItem(node.first.data());
            nodeItem->setData(node.first.data(),Qt::UserRole+1);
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
            QStandardItem *nodeItem = new QStandardItem(node->name());
            nodeItem->setData(node->name(),Qt::UserRole+1);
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
        QVariant var = item->data(Qt::UserRole+1);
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
