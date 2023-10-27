#include "monitormodel.h"
#include "monitoritem.h"
#include <QDebug>
#include <QTreeView>
#include <QTimer>

MonitorModel::MonitorModel(QTreeView *view, QObject *parent, bool hasLimit)
    : QAbstractItemModel(parent)
    , m_hasLimit(hasLimit)
    , m_view(view)
{
    m_headerList << "Time" << "Name" << "Chn" << "ID" << "Frame Type"
                 << "Brs" << "Dir"  << "Data Len" << "Info" << "Data";
    m_rootItem = new MonitorItem(0,QList<QVariant>(),nullptr);
}

MonitorModel::~MonitorModel()
{
    delete m_rootItem;
}

QVariant MonitorModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal)
    {
        if(role == Qt::DisplayRole)
        {
            return m_headerList.at(section);
        }
    }
    return QVariant();
}

QVariant MonitorModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    MonitorItem *item = static_cast<MonitorItem*>(index.internalPointer());
    if (role == Qt::DisplayRole)
    {
        return item->data(index.column());
    }
    return QVariant();
}

QModelIndex MonitorModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    MonitorItem *parentItem;

    if (!parent.isValid())
        parentItem = m_rootItem;
    else
        parentItem = static_cast<MonitorItem*>(parent.internalPointer());

    MonitorItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex MonitorModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    MonitorItem *childItem = static_cast<MonitorItem*>(index.internalPointer());
    MonitorItem *parentItem = childItem->parentItem();

    if (parentItem == m_rootItem)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int MonitorModel::rowCount(const QModelIndex &parent) const
{
    MonitorItem *parentItem;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid())
        parentItem = m_rootItem;
    else
        parentItem = static_cast<MonitorItem*>(parent.internalPointer());

    return parentItem->childCount();
}

int MonitorModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_headerList.size();
}

//bool MonitorModel::hasChildren(const QModelIndex &parent) const
//{
//    return true;
//    if(!parent.isValid()) return false;

//    MonitorItem *item = static_cast<MonitorItem*>(parent.internalPointer());
//    if(item->getLevel()==1) return true;

//    return item->childCount() > 0;
//}

//设置模型后使用
void MonitorModel::setViewColumnWidth()
{
    //设置列宽
    m_view->setColumnWidth(0,150);
    m_view->setColumnWidth(1,70);
    m_view->setColumnWidth(2,80);
    m_view->setColumnWidth(3,65);
    m_view->setColumnWidth(4,110);
    m_view->setColumnWidth(5,50);
    m_view->setColumnWidth(6,40);
    m_view->setColumnWidth(7,75);
    m_view->setColumnWidth(8,80);
}

void MonitorModel::appendData(const QList<QVariant> &data)
{
    //MonitorItem *item = new MonitorItem(1,data,m_rootItem);
    //m_rootItem->appendChild(item);
    //item->appendChild(new MonitorItem(2,nullptr,item));
    //m_rootItem->appendChild(new MonitorItem(1,data,m_rootItem));
    m_testcache.push_back(new MonitorItem(1,data,m_rootItem));
}

void MonitorModel::removeAllData()
{
    m_rootItem->removeChilds();
}

void MonitorModel::updateUi()
{
    const int maxRow = 3000;
    qDebug() << "cache size : " << m_testcache.size();
    if(m_hasLimit && m_testcache.size() > maxRow)
    {
        m_rootItem->removeChilds(0,m_rootItem->childCount()-maxRow);
    }

    beginResetModel();
    for(int i =0;i<m_testcache.size();++i)
    {
        m_rootItem->appendChild(m_testcache[i]);
    }
    endResetModel();
    m_view->scrollToBottom();
    m_testcache.clear();
}
