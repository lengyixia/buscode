#include "fxrmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"
#include "autosararxmllib.h"
#include "autosarArxmlHandle.h"

#include <QVariant>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>

#define IDENTIFIER_ROLE Qt::UserRole + 1

FxrMsgDisplayDialog::FxrMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
}

std::tuple<bool,QString,QString,FibexFrameKey> FxrMsgDisplayDialog::getMessage()
{
    resetChnList(getProtocolChannels(ChannelFlag::kFxrFlag));
    return getSelectResult();
}

std::tuple<bool,QString,QString,FibexFrameKey> FxrMsgDisplayDialog::getMessage(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getSelectResult();
}

StateMap FxrMsgDisplayDialog::buildModels()
{
    StateMap mp;
    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("BaseCycle")<<tr("Repetition")<<tr("Comment"));
    for(const auto &chn : m_chnList)
    {
        DataBaseLoadState state=dbObj.getDataBaseLoadState(chn);
        mp[chn]=state;
        if(state!=Loaded)
            continue;

        QStandardItem *chnNameItem{createNodeItemAndSetParamit(chn.name)};
        m_model->appendRow(chnNameItem);
        if(chn.type==FLEXRAY)
        {
            createFxrMessagesItem(chnNameItem);
            createFxrNodesItem(chnNameItem);
        }
        else Q_ASSERT(false);
    }
    return mp;
}

void FxrMsgDisplayDialog::createFxrMessagesItem(QStandardItem *chnNameItem)
{
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(ChannelType::FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
        auto frames=AutosarArxmlHandle->getAllFlexrayFrames();
        if(frames.size()!=0)
        {
            chnNameItem->appendRow(messagesItem);
            for(const auto &frameMp:frames)
            {
                auto frame=frameMp.second;
                if(!frame)
                    continue;
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(frame->slotId,frame->offset,frame->repetation))});
                QStandardItem *msgItem{createNodeItemAndSetParamit(frame->name.data(), userRoles)};
                messagesItem->appendRow(msgItem);
                messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(frame->slotId)));
                messagesItem->setChild(msgItem->index().row(),3,new QStandardItem(Utils::Base::formatHexNum(frame->offset)));
                messagesItem->setChild(msgItem->index().row(),4,new QStandardItem(Utils::Base::formatHexNum(frame->repetation)));
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        auto channel = network->m_channels.values().at(0);
        QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
        chnNameItem->appendRow(messagesItem);
        for(auto &msg : channel->m_frames)
        {
            QList<UserRolePair> userRoles;
            userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(msg->m_slotId,msg->m_baseCycle,msg->m_cycleRepetition))});
            QStandardItem *msgItem{createNodeItemAndSetParamit(msg->name(), userRoles)};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(msg->m_slotId)));
            messagesItem->setChild(msgItem->index().row(),3,new QStandardItem(Utils::Base::formatHexNum(msg->m_baseCycle)));
            messagesItem->setChild(msgItem->index().row(),4,new QStandardItem(Utils::Base::formatHexNum(msg->m_cycleRepetition)));
        }
    }
}

void FxrMsgDisplayDialog::createFxrNodesItem(QStandardItem *chnNameItem)
{
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(ChannelType::FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
        chnNameItem->appendRow(nodesItem);
        auto ecus=AutosarArxmlHandle->getEcuFlexrayMap();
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
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(txMsg->slotId,txMsg->offset,txMsg->repetation))});
                QStandardItem *msgItem{createNodeItemAndSetParamit(txMsg->name.data(), userRoles)};
                txMsgItem->appendRow(msgItem);
                txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->slotId)));
                txMsgItem->setChild(msgItem->index().row(),3,new QStandardItem(Utils::Base::formatHexNum(txMsg->offset)));
                txMsgItem->setChild(msgItem->index().row(),4,new QStandardItem(Utils::Base::formatHexNum(txMsg->repetation)));
            }

            for(auto rxMsg:ecuInstance->rxFrames)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(rxMsg->slotId,rxMsg->offset,rxMsg->repetation))});
                QStandardItem *msgItem{createNodeItemAndSetParamit(rxMsg->name.data(), userRoles)};
                rxMsgItem->appendRow(msgItem);
                rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxMsg->slotId)));
                rxMsgItem->setChild(msgItem->index().row(),3,new QStandardItem(Utils::Base::formatHexNum(rxMsg->offset)));
                rxMsgItem->setChild(msgItem->index().row(),4,new QStandardItem(Utils::Base::formatHexNum(rxMsg->repetation)));
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        auto channel = network->m_channels.values().at(0);
        QStandardItem *nodesItem{createNodeItemAndSetParamit("Nodes")};
        chnNameItem->appendRow(nodesItem);
        for(auto &node : channel->m_ecus)
        {
            QStandardItem *nodeItem{createNodeItemAndSetParamit(node->name())};
            nodesItem->appendRow(nodeItem);
            QStandardItem *txMsgItem{createNodeItemAndSetParamit("Tx Messages")};
            nodeItem->appendRow(txMsgItem);
            QStandardItem *rxMsgItem{createNodeItemAndSetParamit("Rx Messages")};
            nodeItem->appendRow(rxMsgItem);

            //tx
            for(auto &txMsg : node->m_outputFrames)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(txMsg->m_slotId, txMsg->m_baseCycle, txMsg->m_cycleRepetition))});
                QStandardItem *msgItem{createNodeItemAndSetParamit(txMsg->name(), userRoles)};
                txMsgItem->appendRow(msgItem);
                txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->m_slotId)));
                txMsgItem->setChild(msgItem->index().row(),3,new QStandardItem(Utils::Base::formatHexNum(txMsg->m_baseCycle)));
                txMsgItem->setChild(msgItem->index().row(),4,new QStandardItem(Utils::Base::formatHexNum(txMsg->m_cycleRepetition)));
            }

            //rx
            for(auto &rxMsg : node->m_inputFrames)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(rxMsg->m_slotId, rxMsg->m_baseCycle, rxMsg->m_cycleRepetition))});
                QStandardItem *msgItem{createNodeItemAndSetParamit(rxMsg->name(), userRoles)};
                rxMsgItem->appendRow(msgItem);
                rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxMsg->m_slotId)));
                rxMsgItem->setChild(msgItem->index().row(),3,new QStandardItem(Utils::Base::formatHexNum(rxMsg->m_baseCycle)));
                rxMsgItem->setChild(msgItem->index().row(),4,new QStandardItem(Utils::Base::formatHexNum(rxMsg->m_cycleRepetition)));
            }
        }
    }
}

std::tuple<bool,QString,QString,FibexFrameKey> FxrMsgDisplayDialog::getSelectResult()
{
    std::tuple<bool,QString,QString,FibexFrameKey> ret(false,QString(),QString(),FibexFrameKey());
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
    FibexFrameKey key = var.value<FibexFrameKey>();
    return  std::make_tuple(true,chnName,msgName,key);
}
