#include "linmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"
#include "autosararxmllib.h"
#include "autosarArxmlHandle.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

#define IDENTIFIER_ROLE Qt::UserRole + 1

LinMsgDisplayDialog::LinMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
}

std::tuple<bool,QString,QString,quint8> LinMsgDisplayDialog::getMessage()
{
    resetChnList(getProtocolChannels(ChannelFlag::kLinFlag));
    return getSelectResult();
}

std::tuple<bool,QString,QString,quint8> LinMsgDisplayDialog::getMessage(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getSelectResult();
}

StateMap LinMsgDisplayDialog::buildModels()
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
        if(chn.type==LIN)
        {
            createLinMessagesItem(chnNameItem);
            createLinNodesItem(chnNameItem);
        }
        else Q_ASSERT(false);
    }
    return mp;
}

void LinMsgDisplayDialog::createLinMessagesItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
        chnNameItem->appendRow(messagesItem);
        for(const auto &frameMp:AutosarArxmlHandle->getAllLinFrames())
        {
            auto frame=frameMp.second;
            if(!frame)
                continue;
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, frame->identifier});
            QStandardItem *msgItem{createNodeItemAndSetParamit(frame->name.data(), userRoles)};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(frame->identifier)));
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        for(auto &msg : network->frames())
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, msg->id()});
            QStandardItem *msgItem{createNodeItemAndSetParamit(msg->name(), userRoles)};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(msg->id())));
        }
    }
}

void LinMsgDisplayDialog::createLinNodesItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
        chnNameItem->appendRow(nodesItem);
        auto linEcus=AutosarArxmlHandle->getEcuLinMap();
        for(const auto &pair:linEcus)
        {
            auto ecuName=pair.first;
            auto ecu=pair.second;
            QStandardItem *nodeItem{createNodeItemAndSetParamit(pair.first.data())};
            nodesItem->appendRow(nodeItem);
            QStandardItem *txMsgItem{createNodeItemAndSetParamit("Tx Messages")};
            nodeItem->appendRow(txMsgItem);
            QStandardItem *rxMsgItem{createNodeItemAndSetParamit("Rx Messages")};
            nodeItem->appendRow(rxMsgItem);

            for(const auto &txFrame:ecu->txFrames)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, txFrame->identifier});
                QStandardItem *msgItem{createNodeItemAndSetParamit(txFrame->name.data(), userRoles)};
                txMsgItem->appendRow(msgItem);
                txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txFrame->identifier)));
            }

            for(const auto &rxFrame:ecu->rxFrames)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, rxFrame->identifier});
                QStandardItem *msgItem{createNodeItemAndSetParamit(rxFrame->name.data(), userRoles)};
                rxMsgItem->appendRow(msgItem);
                rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxFrame->identifier)));
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
        QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
        chnNameItem->appendRow(nodesItem);
        for(auto &node : network->nodes())
        {
            QStandardItem *nodeItem{createNodeItemAndSetParamit(node->name())};
            nodesItem->appendRow(nodeItem);
            QStandardItem *txMsgItem{createNodeItemAndSetParamit("Tx Messages")};
            nodeItem->appendRow(txMsgItem);
            QStandardItem *rxMsgItem{createNodeItemAndSetParamit("Rx Messages")};
            nodeItem->appendRow(rxMsgItem);

            //tx
            for(auto &txMsg : network->getTxFramesForNode(node->name()))
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, txMsg->id()});
                QStandardItem *msgItem{createNodeItemAndSetParamit(txMsg->name(), userRoles)};
                txMsgItem->appendRow(msgItem);
                txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->id())));
            }

            //rx
            for(auto &rxMsg : network->getTxFramesForNode(node->name()))
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, rxMsg->id()});
                QStandardItem *msgItem{createNodeItemAndSetParamit(rxMsg->name(), userRoles)};
                rxMsgItem->appendRow(msgItem);
                rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxMsg->id())));
            }
        }
    }
}

std::tuple<bool,QString,QString,quint8> LinMsgDisplayDialog::getSelectResult()
{
    std::tuple<bool,QString,QString,quint8> ret(false,QString(),QString(),-1);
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
    quint8 id = var.value<quint8>();
    return std::make_tuple(true,chnName,msgName,id);
}
