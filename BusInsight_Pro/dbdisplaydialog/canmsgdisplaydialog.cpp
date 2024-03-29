#include "canmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"
#include "DBCHelper.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

CanMsgDisplayDialog::CanMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
}

std::tuple<bool,QString,QString,quint32> CanMsgDisplayDialog::getMessage()
{
    resetChnList(getLoadDbChannels(ChannelFlag::kCanFlag));
    return getSelectResult();
}

std::tuple<bool,QString,QString,quint32> CanMsgDisplayDialog::getMessage(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getSelectResult();
}

bool CanMsgDisplayDialog::buildModels()
{
    bool flag = false;
    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("Comment"));
    for(const auto &chn : m_chnList)
    {
        if(dbObj.isLoadDatabase(chn)) flag = true;
        else continue;

        QStandardItem *chnNameItem = new QStandardItem(chn.name);
        m_model->appendRow(chnNameItem);
        if(chn.type==Channel::CanChannel)
        {
            createCanMessagesItem(chnNameItem);
            createCanNodesItem(chnNameItem);
        }
        else Q_ASSERT(false);
    }

    m_sortModel->setSourceModel(m_model);
    m_sortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_sortModel->setFilterKeyColumn(-1);
    ui->treeView->setModel(m_sortModel);
    QHeaderView *header = ui->treeView->header();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    return flag;
}

void CanMsgDisplayDialog::createCanMessagesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(auto &msg : network->messages)
    {
        QStandardItem *msgItem = new QStandardItem(msg.name);
        msgItem->setData(msg.id,Qt::UserRole);
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(msg.id)));
    }
}

void CanMsgDisplayDialog::createCanNodesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *nodesItem = new QStandardItem("Nodes");
    chnNameItem->appendRow(nodesItem);
    for(auto &node : network->nodes)
    {
        QStandardItem *nodeItem = new QStandardItem(node.name);
        nodesItem->appendRow(nodeItem);
        QStandardItem *txMsgItem = new QStandardItem("Tx Messages");
        nodeItem->appendRow(txMsgItem);
        QStandardItem *rxMsgItem = new QStandardItem("Rx Messages");
        nodeItem->appendRow(rxMsgItem);

        //tx
        for(auto &txMsg : DBCHelper::getTxMessages4Node(node.name,network))
        {
            QStandardItem *msgItem = new QStandardItem(txMsg->name);
            msgItem->setData(txMsg->id,Qt::UserRole);
            txMsgItem->appendRow(msgItem);
            txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->id)));
        }

        //rx
        for(auto &rxMsg : DBCHelper::getRxMessages4Node(node.name,network))
        {
            QStandardItem *msgItem = new QStandardItem(rxMsg->name);
            msgItem->setData(rxMsg->id,Qt::UserRole);
            rxMsgItem->appendRow(msgItem);
            rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxMsg->id)));
        }
    }
}

std::tuple<bool,QString,QString,quint32> CanMsgDisplayDialog::getSelectResult()
{
    std::tuple<bool,QString,QString,quint32> ret(false,QString(),QString(),-1);
    if(exec()!=QDialog::Accepted) return ret;

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    if(indexes.size()==0) return ret;

    QModelIndex sourceIndex = m_sortModel->mapToSource(indexes[0]);
    if(!sourceIndex.isValid()) return ret;

    QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
    if (!sourceIndexC0.isValid()) return ret;

    QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
    QVariant var = item->data(Qt::UserRole);
    if (!var.isValid()) return ret;

    QString chnName;
    QStandardItem *p = item->parent();
    while(p!=nullptr)
    {
        chnName = p->text();
        p = p->parent();
    }
    QString msgName = sourceIndexC0.data().toString();
    quint32 id = var.value<quint32>();
    return std::make_tuple(true,chnName,msgName,id);
}
