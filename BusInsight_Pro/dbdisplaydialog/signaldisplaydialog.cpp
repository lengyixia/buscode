#include "signaldisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"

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
            fillCanMessageItem(chnNameItem);
            fillCanSignalItem(chnNameItem);
        }
        else if(chn.type==Channel::LinChannel)
        {
            fillLinMessageItem(chnNameItem);
            fillLinSignalItem(chnNameItem);
        }
        else if(chn.type==Channel::FxrChannel)
        {
            fillFxrMessageItem(chnNameItem);
            fillFxrSignalItem(chnNameItem);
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
