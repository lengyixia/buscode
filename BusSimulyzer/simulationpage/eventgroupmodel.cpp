#include "eventgroupmodel.h"
#include "eventgroupitem.h"
#include "ethernetarxmlfile.h"

EventGroupModel::EventGroupModel(QTreeView *view, QObject *parent)
    : QAbstractItemModel(parent)
    , m_view(view)

{
    m_headerList << "name" << "value" << "id";
}

QVariant EventGroupModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal)
    {
        if(role == Qt::DisplayRole && section >= 0 && section < m_headerList.size())
        {
            return m_headerList.at(section);
        }
    }
    return QVariant();
}

QVariant EventGroupModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    EventGroupItem *item = static_cast<EventGroupItem*>(index.internalPointer());
    if (role == Qt::DisplayRole)
    {
        const int col = index.column();
        return item->data(col);
    }
    return QVariant();
}

QModelIndex EventGroupModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();
    EventGroupItem *parentItem;
    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<EventGroupItem*>(parent.internalPointer());
    EventGroupItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex EventGroupModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    EventGroupItem *childItem = static_cast<EventGroupItem*>(index.internalPointer());
    EventGroupItem *parentItem = childItem->parentItem();

    if (parentItem == p_RootItem || parentItem == nullptr)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int EventGroupModel::rowCount(const QModelIndex &parent) const
{
    EventGroupItem *parentItem;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<EventGroupItem*>(parent.internalPointer());

    return parentItem->childCount();
}

int EventGroupModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_headerList.size();
}

bool EventGroupModel::hasChildren(const QModelIndex &parent) const
{
    if(!parent.isValid()) return true;

    EventGroupItem *item = static_cast<EventGroupItem*>(parent.internalPointer());
    return item->childCount() > 0;
}

Qt::ItemFlags EventGroupModel::flags(const QModelIndex &index) const
{
    Qt::ItemFlags defaultFlags = QAbstractItemModel::flags(index);
    int column = index.column();
    if(column == 1 && !hasChildren(index)) return defaultFlags | Qt::ItemIsEditable;
    return defaultFlags & ~Qt::ItemIsEditable;
}

void EventGroupModel::setViewColumnWidth()
{
    for(int i = 0; i < m_headerList.size(); ++i)
    {
        p_TreeView->setColumnWidth(i,80);
    }
}

void EventGroupModel::appendData(const std::shared_ptr<EventGroup> &eventStructure)
{
    p_RootItem->appendChild(new EventGroupItem(1, eventStructure, p_RootItem));
}

void EventGroupModel::removeAllData()
{
    beginResetModel();
    p_RootItem->removeChilds();
    endResetModel();
}

void EventGroupModel::collapsed(const QModelIndex &index)
{
    //获取该行
    EventGroupItem *curItem = static_cast<EventGroupItem*>(index.internalPointer());
    if(curItem->getLevel() != 1) return;

    beginRemoveRows(index,0,curItem->childCount()-1);
    curItem->removeChilds();
    endRemoveRows();
}

void EventGroupModel::expanded(const QModelIndex &index)
{
    EventGroupItem *curItem = static_cast<EventGroupItem*>(index.internalPointer());
    if(curItem->getLevel() != 1) return;
    if(curItem->childCount() != 0) return;
    auto evgrp = curItem->getEventGroupPtr();
    auto notifiers = evgrp->notifier;
    beginInsertRows(index,0,0);
    for(auto notifier : *notifiers)
    {
        EventGroupItem *nfItem = new EventGroupItem(2, notifier, curItem);
        curItem->appendChild(nfItem);
    }
    endInsertRows();
}

void EventGroupModel::expandAllItems()
{
    int rowCount = this->rowCount();
    QModelIndex index = this->index(0, 0);
    for(int row = 0; row < rowCount; ++row)
    {
        QModelIndex Index = index.sibling(row,0);
        if (Index.isValid()) // 如果父项无效，即没有父项
        {
            expanded(Index); // 展开该行
            this->updateUi();
            rowCount = this->rowCount(); // 重新获取 rowCount
        }
    }
}

void EventGroupModel::updateUi()
{

}




















