#include "linmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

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

        QStandardItem *chnNameItem = new QStandardItem(chn.name);
        m_model->appendRow(chnNameItem);
        if(chn.type==Channel::LinChannel)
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
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::LinChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getLinArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
        {
            QStandardItem *messagesItem = new QStandardItem("Messages");
            chnNameItem->appendRow(messagesItem);
            auto arxmlHandle=arxmlLib->getArxmlHandle();
            for(const auto &frameMp:arxmlHandle->getAllLinFrames())
            {
                auto frame=frameMp.second;
                if(!frame)
                    continue;
                QStandardItem *msgItem = new QStandardItem(frame->name.data());
                msgItem->setData(frame->identifier,Qt::UserRole);
                messagesItem->appendRow(msgItem);
                messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(frame->identifier)));
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        for(auto &msg : network->frames())
        {
            QStandardItem *msgItem = new QStandardItem(msg->name());
            msgItem->setData(msg->id(),Qt::UserRole);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(msg->id())));
        }
    }
}

void LinMsgDisplayDialog::createLinNodesItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::LinChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getLinArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *nodesItem = new QStandardItem("Nodes");
        chnNameItem->appendRow(nodesItem);
        auto linEcus=arxmlHandle->getEcuLinMap();
        for(const auto &pair:linEcus)
        {
            auto ecuName=pair.first;
            auto ecu=pair.second;
            QStandardItem *nodeItem = new QStandardItem(pair.first.data());
            nodesItem->appendRow(nodeItem);
            QStandardItem *txMsgItem = new QStandardItem("Tx Messages");
            nodeItem->appendRow(txMsgItem);
            QStandardItem *rxMsgItem = new QStandardItem("Rx Messages");
            nodeItem->appendRow(rxMsgItem);

            for(const auto &txFrame:ecu->txFrames)
            {
                QStandardItem *msgItem = new QStandardItem(txFrame->name.data());
                msgItem->setData(txFrame->identifier,Qt::UserRole);
                txMsgItem->appendRow(msgItem);
                txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txFrame->identifier)));
            }

            for(const auto &rxFrame:ecu->rxFrames)
            {
                QStandardItem *msgItem = new QStandardItem(rxFrame->name.data());
                msgItem->setData(rxFrame->identifier,Qt::UserRole);
                rxMsgItem->appendRow(msgItem);
                rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxFrame->identifier)));
            }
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
            nodesItem->appendRow(nodeItem);
            QStandardItem *txMsgItem = new QStandardItem("Tx Messages");
            nodeItem->appendRow(txMsgItem);
            QStandardItem *rxMsgItem = new QStandardItem("Rx Messages");
            nodeItem->appendRow(rxMsgItem);

            //tx
            for(auto &txMsg : network->getTxFramesForNode(node->name()))
            {
                QStandardItem *msgItem = new QStandardItem(txMsg->name());
                msgItem->setData(txMsg->id(),Qt::UserRole);
                txMsgItem->appendRow(msgItem);
                txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->id())));
            }

            //rx
            for(auto &rxMsg : network->getTxFramesForNode(node->name()))
            {
                QStandardItem *msgItem = new QStandardItem(rxMsg->name());
                msgItem->setData(rxMsg->id(),Qt::UserRole);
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
    quint8 id = var.value<quint8>();
    return std::make_tuple(true,chnName,msgName,id);
}
