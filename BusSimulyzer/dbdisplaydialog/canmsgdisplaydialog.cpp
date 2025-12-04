#include "canmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "utils.h"
#include "DBCHelper.h"
#include "bscore.h"
#include "lasaLog.h"
#include "autosararxmllib.h"
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include "autosarArxmlHandle.h"

#define IDENTIFIER_ROLE Qt::UserRole + 1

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

        QStandardItem *chnNameItem{createNodeItemAndSetParamit(chn.name)};
        m_model->appendRow(chnNameItem);
        if(chn.type==CAN)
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
    QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
    if(network&&network->messages.size())
    {
        chnNameItem->appendRow(messagesItem);
        for(auto &msg : network->messages)
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, msg->id});
            QStandardItem *msgItem{createNodeItemAndSetParamit(msg->name, userRoles)};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(msg->id)));
        }
    }
    auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
    if(!AutosarArxmlHandle)
        return;
    auto frames=AutosarArxmlHandle->getAllCanFrames();
    if(frames.size()!=0)
    {
        chnNameItem->appendRow(messagesItem);
        for(auto it=frames.begin();it!=frames.end();it++)
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, it->second->identifier});
            QStandardItem *msgItem{createNodeItemAndSetParamit(it->second->name.data(), userRoles)};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(it->second->identifier)));
        }
    }
}

void CanMsgDisplayDialog::createCanNodesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
    chnNameItem->appendRow(nodesItem);
    if(network)
    {
        for(auto &node : network->nodes)
        {
            QStandardItem *nodeItem{createNodeItemAndSetParamit(node.name)};
            nodesItem->appendRow(nodeItem);
            QStandardItem *txMsgItem{createNodeItemAndSetParamit("Tx Messages")};
            nodeItem->appendRow(txMsgItem);
            QStandardItem *rxMsgItem{createNodeItemAndSetParamit("Rx Messages")};
            nodeItem->appendRow(rxMsgItem);

            //tx
            for(auto &txMsg : DBCHelper::getTxMessages4Node(node.name,network))
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, txMsg->id});
                QStandardItem *msgItem{createNodeItemAndSetParamit(txMsg->name, userRoles)};
                txMsgItem->appendRow(msgItem);
                txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->id)));
            }

            //rx
            for(auto &rxMsg : DBCHelper::getRxMessages4Node(node.name,network))
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, rxMsg->id});
                QStandardItem *msgItem{createNodeItemAndSetParamit(rxMsg->name, userRoles)};
                rxMsgItem->appendRow(msgItem);
                rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxMsg->id)));
            }
        }
    }
    auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
    if(!AutosarArxmlHandle)
        return;
    auto ecus=AutosarArxmlHandle->getEcuCanMap();
    for(auto ecu:ecus)
    {
        auto ecuName=ecu.first;
        auto ecuInstance=ecu.second;
        QStandardItem *nodeItem{createNodeItemAndSetParamit(ecuName.data())};
        nodesItem->appendRow(nodeItem);
        QStandardItem *txMsgItem{createNodeItemAndSetParamit("Tx Messages")};
        nodeItem->appendRow(txMsgItem);
        QStandardItem *rxMsgItem{createNodeItemAndSetParamit("Rx Messages")};
        nodeItem->appendRow(rxMsgItem);
        for(auto txMsg:ecuInstance->txFrames)
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, txMsg->identifier});
            QStandardItem *msgItem{createNodeItemAndSetParamit(txMsg->name.data(), userRoles)};
            txMsgItem->appendRow(msgItem);
            txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->identifier)));
        }

        for(auto rxMsg:ecuInstance->rxFrames)
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, rxMsg->identifier});
            QStandardItem *msgItem{createNodeItemAndSetParamit(rxMsg->name.data(), userRoles)};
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
    QVariant var = item->data(IDENTIFIER_ROLE);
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
