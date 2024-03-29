#include "fxrmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"

#include <QVariant>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>

FxrMsgDisplayDialog::FxrMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
}

std::tuple<bool,QString,QString,FibexFrameKey> FxrMsgDisplayDialog::getMessage()
{
    resetChnList(getLoadDbChannels(ChannelFlag::kFxrFlag));
    return getSelectResult();
}

std::tuple<bool,QString,QString,FibexFrameKey> FxrMsgDisplayDialog::getMessage(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getSelectResult();
}

bool FxrMsgDisplayDialog::buildModels()
{
    bool flag = false;
    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("BaseCycle")<<tr("Repetition")<<tr("Comment"));
    for(const auto &chn : m_chnList)
    {
        if(dbObj.isLoadDatabase(chn)) flag = true;
        else continue;

        QStandardItem *chnNameItem = new QStandardItem(chn.name);
        m_model->appendRow(chnNameItem);
        if(chn.type==Channel::FxrChannel)
        {
            createFxrMessagesItem(chnNameItem);
            createFxrNodesItem(chnNameItem);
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

void FxrMsgDisplayDialog::createFxrMessagesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
    auto channel = network->m_channels.values().at(0);
    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(auto &msg : channel->m_frames)
    {
        QStandardItem *msgItem = new QStandardItem(msg->name());
        msgItem->setData(QVariant::fromValue(FibexFrameKey(msg->m_slotId,msg->m_baseCycle,msg->m_cycleRepetition)),Qt::UserRole);
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(msg->m_slotId)));
        messagesItem->setChild(msgItem->index().row(),3,new QStandardItem(Utils::Base::formatHexNum(msg->m_baseCycle)));
        messagesItem->setChild(msgItem->index().row(),4,new QStandardItem(Utils::Base::formatHexNum(msg->m_cycleRepetition)));
    }
}

void FxrMsgDisplayDialog::createFxrNodesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
    auto channel = network->m_channels.values().at(0);
    QStandardItem *nodesItem = new QStandardItem("Nodes");
    chnNameItem->appendRow(nodesItem);
    for(auto &node : channel->m_ecus)
    {
        QStandardItem *nodeItem = new QStandardItem(node->name());
        nodesItem->appendRow(nodeItem);
        QStandardItem *txMsgItem = new QStandardItem("Tx Messages");
        nodeItem->appendRow(txMsgItem);
        QStandardItem *rxMsgItem = new QStandardItem("Rx Messages");
        nodeItem->appendRow(rxMsgItem);

        //tx
        for(auto &txMsg : node->m_outputFrames)
        {
            QStandardItem *msgItem = new QStandardItem(txMsg->name());
            msgItem->setData(QVariant::fromValue(FibexFrameKey(txMsg->m_slotId, txMsg->m_baseCycle, txMsg->m_cycleRepetition)),Qt::UserRole);
            txMsgItem->appendRow(msgItem);
            txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->m_slotId)));
            txMsgItem->setChild(msgItem->index().row(),3,new QStandardItem(Utils::Base::formatHexNum(txMsg->m_baseCycle)));
            txMsgItem->setChild(msgItem->index().row(),4,new QStandardItem(Utils::Base::formatHexNum(txMsg->m_cycleRepetition)));
        }

        //rx
        for(auto &rxMsg : node->m_inputFrames)
        {
            QStandardItem *msgItem = new QStandardItem(rxMsg->name());
            msgItem->setData(QVariant::fromValue(FibexFrameKey(rxMsg->m_slotId, rxMsg->m_baseCycle, rxMsg->m_cycleRepetition)),Qt::UserRole);
            rxMsgItem->appendRow(msgItem);
            rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxMsg->m_slotId)));
            rxMsgItem->setChild(msgItem->index().row(),3,new QStandardItem(Utils::Base::formatHexNum(rxMsg->m_baseCycle)));
            rxMsgItem->setChild(msgItem->index().row(),4,new QStandardItem(Utils::Base::formatHexNum(rxMsg->m_cycleRepetition)));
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
    FibexFrameKey key = var.value<FibexFrameKey>();
    return  std::make_tuple(true,chnName,msgName,key);
}
