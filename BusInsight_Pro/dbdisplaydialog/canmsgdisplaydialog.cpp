#include "canmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "utils.h"
#include "DBCHelper.h"
#include "bscore.h"
#include "lasaLog.h"
#include "arxmllib.h"
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include "arxmlhandle.h"

CanMsgDisplayDialog::CanMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
}

std::tuple<bool,QString,QString,quint32> CanMsgDisplayDialog::getMessage()
{
    resetChnList(getProtocolChannels(ChannelFlag::kCanFlag));
    return getSelectResult();
}

std::tuple<bool,QString,QString,quint32> CanMsgDisplayDialog::getMessage(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getSelectResult();
}

StateMap CanMsgDisplayDialog::buildModels()
{
    StateMap mp;
    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("Comment"));
    for(const auto &chn : m_chnList)
    {
        DataBaseLoadState state=dbObj.getDataBaseLoadState(chn);
        mp[chn]=state;
        if(state!=Loaded)
            continue;

        QStandardItem *chnNameItem = new QStandardItem(chn.name);
        m_model->appendRow(chnNameItem);
        if(chn.type==Channel::CanChannel)
        {
            createCanMessagesItem(chnNameItem);
            createCanNodesItem(chnNameItem);
        }
        else Q_ASSERT(false);
    }

    return mp;
}

void CanMsgDisplayDialog::createCanMessagesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Messages");
    if(network&&network->messages.size())
    {
        chnNameItem->appendRow(messagesItem);
        for(auto &msg : network->messages)
        {
            QStandardItem *msgItem = new QStandardItem(msg->name);
            msgItem->setData(msg->id,Qt::UserRole);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(msg->id)));
        }
    }
    auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnNameItem->text());
    if(!arxmlLib||!arxmlLib->getArxmlHandle())
        return;
    auto arxmlHandle=arxmlLib->getArxmlHandle();
    auto frames=arxmlHandle->getAllCanFrames();
    if(frames.size()!=0)
    {
        chnNameItem->appendRow(messagesItem);
        for(auto it=frames.begin();it!=frames.end();it++)
        {
            QStandardItem *msgItem = new QStandardItem(it->operator*().name.data());
            msgItem->setData(it->operator*().identifier,Qt::UserRole);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(it->operator*().identifier)));
        }
    }
}

void CanMsgDisplayDialog::createCanNodesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *nodesItem = new QStandardItem("Nodes");
    chnNameItem->appendRow(nodesItem);
    if(network)
    {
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
    auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnNameItem->text());
    if(!arxmlLib||!arxmlLib->getArxmlHandle())
        return;
    auto arxmlHandle=arxmlLib->getArxmlHandle();
    auto ecus=arxmlHandle->getEcuCanMap();
    for(auto ecu:ecus)
    {
        auto ecuName=ecu.first;
        auto ecuInstance=ecu.second;
        QStandardItem *nodeItem = new QStandardItem(ecuName.data());
        nodesItem->appendRow(nodeItem);
        QStandardItem *txMsgItem = new QStandardItem("Tx Messages");
        nodeItem->appendRow(txMsgItem);
        QStandardItem *rxMsgItem = new QStandardItem("Rx Messages");
        nodeItem->appendRow(rxMsgItem);
        for(auto txMsg:ecuInstance->txFrames)
        {
            QStandardItem *msgItem = new QStandardItem(txMsg->name.data());
            msgItem->setData(txMsg->identifier,Qt::UserRole);
            txMsgItem->appendRow(msgItem);
            txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->identifier)));
        }

        for(auto rxMsg:ecuInstance->rxFrames)
        {
            QStandardItem *msgItem = new QStandardItem(rxMsg->name.data());
            msgItem->setData(rxMsg->identifier,Qt::UserRole);
            rxMsgItem->appendRow(msgItem);
            rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxMsg->identifier)));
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
