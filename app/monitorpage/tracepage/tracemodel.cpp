#include "tracemodel.h"
#include "traceitem.h"
#include <QDebug>
#include <QTreeView>
#include <QTimer>

TraceModel::TraceModel(QTreeView *view, QObject *parent, bool hasLimit)
    : QAbstractItemModel(parent)
    , m_hasLimit(hasLimit)
    , m_view(view)
{
    m_headerList << "Time" << "Name" << "Chn" << "ID" << "Frame Type"
                 << "Brs" << "Dir"  << "Data Len" << "Info" << "Data";
    m_rootItem = new TraceItem(0,QList<QVariant>(),nullptr);
}

TraceModel::~TraceModel()
{
    delete m_rootItem;
}

QVariant TraceModel::headerData(int section, Qt::Orientation orientation, int role) const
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

QVariant TraceModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    TraceItem *item = static_cast<TraceItem*>(index.internalPointer());
    if (role == Qt::DisplayRole)
    {
        return item->data(index.column());
    }
    return QVariant();
}

QModelIndex TraceModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    TraceItem *parentItem;

    if (!parent.isValid())
        parentItem = m_rootItem;
    else
        parentItem = static_cast<TraceItem*>(parent.internalPointer());

    TraceItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex TraceModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    TraceItem *childItem = static_cast<TraceItem*>(index.internalPointer());
    TraceItem *parentItem = childItem->parentItem();

    if (parentItem == m_rootItem)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int TraceModel::rowCount(const QModelIndex &parent) const
{
    TraceItem *parentItem;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid())
        parentItem = m_rootItem;
    else
        parentItem = static_cast<TraceItem*>(parent.internalPointer());

    return parentItem->childCount();
}

int TraceModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_headerList.size();
}

bool TraceModel::hasChildren(const QModelIndex &parent) const
{
    return true;
    if(!parent.isValid()) return false;

    TraceItem *item = static_cast<TraceItem*>(parent.internalPointer());
    if(item->getLevel()==1) return true;

    return item->childCount() > 0;
}

//设置模型后使用
void TraceModel::setViewColumnWidth()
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

void TraceModel::appendData(const QList<QVariant> &data)
{
    //MonitorItem *item = new MonitorItem(1,data,m_rootItem);
    //m_rootItem->appendChild(item);
    //item->appendChild(new MonitorItem(2,nullptr,item));
    //m_rootItem->appendChild(new MonitorItem(1,data,m_rootItem));

    TraceItem *pItem = new TraceItem(1,data,m_rootItem);
//    MonitorItem *cItem = new MonitorItem(2,QList<QVariant>(),pItem);
//    pItem->appendChild(cItem);
    m_testcache.push_back(pItem);
}

void TraceModel::removeAllData()
{
    m_rootItem->removeChilds();
}

void TraceModel::updateUi()
{
    const int maxRow = 3000;
    if(m_hasLimit && m_rootItem->childCount() > maxRow)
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
