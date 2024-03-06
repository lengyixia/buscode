#include "nodedisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

NodeDisplayDialog::NodeDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
}

QList<QPair<QString,QString>> NodeDisplayDialog::getNodeName()
{
    resetChnList(getLoadDbChannels());
    return getSelectResult();
}

QString NodeDisplayDialog::getNodeName(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    auto ret = getSelectResult();
    return ret.isEmpty() ? "" : ret[0].second;
}

bool NodeDisplayDialog::buildModels()
{
    bool flag = false;  //如果m_chnList中有一个加载数据库就为true

    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Comment"));
    for(const auto &chn : m_chnList)
    {
        if(dbObj.isLoadDatabase(chn)) flag = true;
        else continue;

        QStandardItem *chnNameItem = new QStandardItem(chn.name);
        if(chn.type==Channel::CanChannel) chnNameItem->appendRow(createCanNodeItem(chn.name));
        else if(chn.type==Channel::LinChannel) chnNameItem->appendRow(createLinNodeItem(chn.name));
        else if(chn.type==Channel::FxrChannel) chnNameItem->appendRow(createFxrNodeItem(chn.name));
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

QList<QPair<QString,QString>> NodeDisplayDialog::getSelectResult()
{
    QList<QPair<QString,QString>> ret;
    if(exec()!=QDialog::Accepted) return ret;

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    for(const auto &index : indexes)
    {
        if(index.column() != 0) continue;
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if (!sourceIndex.isValid()) continue;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) continue;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        QVariant var = item->data(Qt::UserRole+1);
        if (!var.isValid()) continue;

        QString vChnName;
        QString nodeName;
        QStandardItem *p = item->parent();
        while(p!=nullptr)
        {
            vChnName = p->text();
            p = p->parent();
        }
        nodeName = sourceIndexC0.data().toString();
        ret.append(qMakePair(vChnName,nodeName));
    }
    return ret;
}
