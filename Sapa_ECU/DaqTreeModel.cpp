#include "DaqTreeModel.h"
#include "lasaLog.h"
#include <QColor>
#include <QBrush>

DaqTreeModel::DaqTreeModel(QList<ECU::DaqEvent> &daqEventList,QObject *parent):
    QAbstractItemModel(parent),
    m_daqEventList{daqEventList}
{
    m_header<<tr("Name")<<tr("Value(Cycle)")<<tr("Measurement Name");
    m_rootItem=new ECU::DaqTreeItem{ECU::DaqTreeItem::DataType::DaqTreeItemType};
    for(auto &daqEvent:m_daqEventList)
    {
        auto eventItem{new ECU::DaqTreeItem{ECU::DaqTreeItem::DataType::DaqEventType,m_rootItem}};
        eventItem->setData(&daqEvent);
        m_rootItem->appentChild(eventItem);
        for(auto daqList:daqEvent.m_daqLists)
        {
            auto daqListItem{new ECU::DaqTreeItem{ECU::DaqTreeItem::DataType::DaqListType,eventItem}};
            daqListItem->setData(daqList);
            eventItem->appentChild(daqListItem);
            for(auto &daqOdt:daqList->m_odtList)
            {
                auto daqOdtItem{new ECU::DaqTreeItem{ECU::DaqTreeItem::DataType::DaqOdtType,daqListItem}};
                daqOdtItem->setData(&daqOdt);
                daqListItem->appentChild(daqOdtItem);
                for(auto &odtEntry:daqOdt.m_odtEntryList)
                {
                    auto odtEntryItem{new ECU::DaqTreeItem{ECU::DaqTreeItem::DataType::OdtEntryType,daqOdtItem}};
                    odtEntryItem->setData(&odtEntry);
                    daqOdtItem->appentChild(odtEntryItem);
                }
            }
        }
    }
}

DaqTreeModel::~DaqTreeModel()
{
    if(nullptr!=m_rootItem)
    {
        delete m_rootItem;
        m_rootItem=nullptr;
    }
}

QVariant DaqTreeModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    if(role==2)
        sabug<<"role:"<<role;
    /* if(role == Qt::DecorationRole)
    {
        return QColor(Qt::white);
    }
    else if(role == Qt::TextAlignmentRole)
    {
        return Qt::AlignLeft;
    }
    else if(role == Qt::BackgroundColorRole)
    {
        return QBrush{Qt::white};
    }
    else if(role == Qt::ForegroundRole)
    {
        return QBrush{Qt::black};
    }
    else if(role == Qt::CheckStateRole)
    {
        return Qt::Unchecked;
    }

    else if(role == Qt::SizeHintRole)
    {
        return QSize{50,30};
    }
    else if(role == Qt::FontRole)
    {
        auto item{static_cast<ECU::DaqTreeItem*>(index.internalPointer())};
        return item->data(index.column());
    }
    else */if (role == Qt::DisplayRole||role == Qt::EditRole)
    {
        auto item{static_cast<ECU::DaqTreeItem*>(index.internalPointer())};
        return item->data(index.column());
    }

    else
    {
        return QVariant{};
    }
}

bool DaqTreeModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    sabug<<"role:"<<role;
    if (!index.isValid())
        return false;
    if (role != Qt::EditRole)
        return false;

    auto item{static_cast<ECU::DaqTreeItem*>(index.internalPointer())};
    if(item==m_rootItem||index.column()!=1)
        return false;
    auto ret{item->setValue(value)};
    emit dataChanged(index,index);
    return ret;
}

Qt::ItemFlags DaqTreeModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;
    auto tmpflags{QAbstractItemModel::flags(index)};

    if(1==index.column())
        return tmpflags|=Qt::ItemIsEditable;
    return tmpflags;
}

QVariant DaqTreeModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
        return m_header.at(section);
    return QVariant();
}

QModelIndex DaqTreeModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
    {
        return QModelIndex();
    }
    auto parentItem{m_rootItem};
    if(parent.isValid())
        parentItem=static_cast<ECU::DaqTreeItem *>(parent.internalPointer());
    auto childItem{parentItem->child(row)};
    if(nullptr!=childItem)
        return createIndex(row,column,childItem);
    return QModelIndex();
}

QModelIndex DaqTreeModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    auto childItem{static_cast<ECU::DaqTreeItem*>(index.internalPointer())};
    if(nullptr==childItem)
        return QModelIndex();
    auto parentItem{childItem->parent()};
    if (parentItem == m_rootItem)
        return QModelIndex();

    return createIndex(parentItem->index(), 0, parentItem);
}

int DaqTreeModel::rowCount(const QModelIndex &parent) const
{
    if (parent.column() > 0)
        return 0;
    auto parentItem{m_rootItem};
    if (parent.isValid())
        parentItem = static_cast<ECU::DaqTreeItem*>(parent.internalPointer());
    return parentItem->childCount();
}

int DaqTreeModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return static_cast<ECU::DaqTreeItem*>(parent.internalPointer())->columnCount();
    return m_rootItem->columnCount();;
}

void DaqTreeModel::updateData()
{
    beginResetModel();
    endResetModel();
}

void DaqTreeModel::startResetData()
{
    beginResetModel();
}

void DaqTreeModel::endResetData()
{
    endResetModel();
}
