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

QList<std::tuple<QString, QString, quint32> > SignalDisplayDialog::getSignalInfo()
{
    resetChnList(getLoadDbChannels());
    return getSelectResult();
}

QList<std::tuple<QString, QString, quint32> > SignalDisplayDialog::getSignalInfo(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getSelectResult();
}

bool SignalDisplayDialog::buildModels()
{
    bool flag = false;  //如果m_chnList中有一个加载数据库就为true

    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<"Name"<<"Tx Node"<<"Id"<<"Comment");
    for(const auto &chn : m_chnList)
    {
        if(dbObj.isLoadDatabase(chn)) flag = true;
        else continue;

        QStandardItem *chnNameItem = new QStandardItem(chn.name);
        if(chn.type==Channel::CanChannel)
        {
            chnNameItem->appendRow(createCanMessageItem(chn.name));
            chnNameItem->appendRow(createCanSignalItem(chn.name));
        }
        else if(chn.type==Channel::LinChannel)
        {
            chnNameItem->appendRow(createLinMessageItem(chn.name));
            chnNameItem->appendRow(createLinSignalItem(chn.name));
        }
        else if(chn.type==Channel::FxrChannel)
        {
            chnNameItem->appendRow(createFxrMessageItem(chn.name));
            chnNameItem->appendRow(createFxrSignalItem(chn.name));
        }
        else Q_ASSERT(false);
        m_model->appendRow(chnNameItem);
    }

    m_sortModel->setSourceModel(m_model);
    m_sortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_sortModel->setFilterKeyColumn(-1);
    ui->treeView->setModel(m_sortModel);
    QHeaderView *header = ui->treeView->header();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    return flag;
}

QList<std::tuple<QString, QString, quint32>> SignalDisplayDialog::getSelectResult()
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
