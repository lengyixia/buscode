#include "signaldisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

SignalDisplayDialog::SignalDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
}

QList<std::pair<QString, QString> > SignalDisplayDialog::getBaseSignalInfo(DbDisplayDialog::ChannelFlag flag)
{
    resetChnList(getLoadDbChannels(flag));
    return getBaseResult();
}

QList<std::pair<QString, QString> > SignalDisplayDialog::getBaseSignalInfo(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getBaseResult();
}

QList<std::tuple<QString, QString, quint32> > SignalDisplayDialog::getAllSignalInfo(DbDisplayDialog::ChannelFlag flag)
{
    resetChnList(getLoadDbChannels(flag));
    return getAllResult();
}

QList<std::tuple<QString, QString, quint32> > SignalDisplayDialog::getAllSignalInfo(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getAllResult();
}

bool SignalDisplayDialog::buildModels()
{
    bool flag = false;  //如果m_chnList中有一个加载数据库就为true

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
            createCanMessageItem(chnNameItem);
            createCanSignalItem(chnNameItem);
        }
        else if(chn.type==Channel::LinChannel)
        {
            createLinMessageItem(chnNameItem);
            createLinSignalItem(chnNameItem);
        }
        else if(chn.type==Channel::FxrChannel)
        {
            createFxrMessageItem(chnNameItem);
            createFxrSignalItem(chnNameItem);
        }
        else Q_ASSERT(false);
    }
    return flag;
}

void SignalDisplayDialog::createCanMessageItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(const auto &message : network->messages)
    {
        QStandardItem *msgItem = new QStandardItem(message.name);
        if(message.signalGroups.size()!=0)
        {
            qDebug() << __FILE__ << __FUNCTION__ << __LINE__ <<"test";
        }
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        for(const auto &sig : message.m_signals)
        {
            QStandardItem *signalItem = new QStandardItem(sig.name);
            signalItem->setData(message.id, Qt::UserRole+1);
            msgItem->appendRow(signalItem);
        }
    }
}

void SignalDisplayDialog::createCanSignalItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *signalsItem = new QStandardItem("Signals");
    chnNameItem->appendRow(signalsItem);
    for(const auto &message : network->messages)
    {
        for(const auto &sig : message.m_signals)
        {
            QStandardItem *sigItem = new QStandardItem(sig.name);
            sigItem->setData(message.id, Qt::UserRole+1);
            signalsItem->appendRow(sigItem);
            signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        }
    }
}

void SignalDisplayDialog::createLinMessageItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for (const auto &message : network->frames())
    {
        QStandardItem *msgItem = new QStandardItem(message->name());
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id())));
        for(const auto &sig : message->mySignals())
        {
            QStandardItem *signalItem = new QStandardItem(sig.signal->name());
            signalItem->setData(message->id(), Qt::UserRole+1);
            msgItem->appendRow(signalItem);
        }
    }
}

void SignalDisplayDialog::createLinSignalItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
    QStandardItem *signalsItem = new QStandardItem("Signals");
    chnNameItem->appendRow(signalsItem);
    for(const auto &message : network->frames())
    {
        for(const auto &sig : message->mySignals())
        {
            QStandardItem *sigItem = new QStandardItem(sig.signal->name());
            sigItem->setData(message->id(), Qt::UserRole+1);
            signalsItem->appendRow(sigItem);
            signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id())));
        }
    }
}

void SignalDisplayDialog::createFxrMessageItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(const auto &message : network->m_frames)
    {
        QStandardItem *msgItem = new QStandardItem(message->name());
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
        for(const auto &sig : message->m_signals)
        {
            QStandardItem *signalItem = new QStandardItem(sig->name());
            signalItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
            msgItem->appendRow(signalItem);
        }
    }
}

void SignalDisplayDialog::createFxrSignalItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
    QStandardItem *signalsItem = new QStandardItem("Signals");
    chnNameItem->appendRow(signalsItem);
    for(const auto &message : network->m_frames)
    {
        for(const auto &sig : message->m_signals)
        {
            QStandardItem *sigItem = new QStandardItem(sig->name());
            sigItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
            signalsItem->appendRow(sigItem);
            signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
        }
    }
}

QList<std::pair<QString, QString> > SignalDisplayDialog::getBaseResult()
{
    QList<std::pair<QString, QString>> ret;
    if(exec()!=QDialog::Accepted) return ret;

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    for(const auto &index : indexes)
    {
        if (index.column() != 0) continue;
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if (!sourceIndex.isValid()) continue;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) continue;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        QVariant var = item->data(Qt::UserRole+1);
        if (!var.isValid()) continue;

        QString vname;
        QString signame;
        QStandardItem *p = item->parent();
        while(p!=nullptr)
        {
            vname = p->text();
            p = p->parent();
        }
        signame = sourceIndexC0.data().toString();
        ret.append(std::make_pair(vname,signame));
    }
    return ret;
}

QList<std::tuple<QString, QString, quint32>> SignalDisplayDialog::getAllResult()
{
    QList<std::tuple<QString, QString, quint32>> ret;
    if(exec()!=QDialog::Accepted) return ret;

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    for(const auto &index : indexes)
    {
        if (index.column() != 0) continue;
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if (!sourceIndex.isValid()) continue;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) continue;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        QVariant var = item->data(Qt::UserRole+1);
        if (!var.isValid()) continue;

        QString vname;
        QString signame;
        quint32 id;
        QStandardItem *p = item->parent();
        while(p!=nullptr)
        {
            vname = p->text();
            p = p->parent();
        }
        signame = sourceIndexC0.data().toString();
        id = var.value<quint32>();
        ret.append(std::make_tuple(vname,signame,id));
    }
    return ret;
}
