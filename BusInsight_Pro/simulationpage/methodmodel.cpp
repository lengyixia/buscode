#include "methodmodel.h"

MethodModel::MethodModel(QTreeView *view, QObject *parent)
    : QAbstractItemModel(parent)
    , m_view(view)
{
    m_headerList << "Name" << "Value" << "Direction";
    p_RootItem = new MethodItem(0, nullptr);
}

QVariant MethodModel::headerData(int section, Qt::Orientation orientation, int role) const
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

QVariant MethodModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    MethodItem *item = static_cast<MethodItem*>(index.internalPointer());
    if (role == Qt::DisplayRole)
    {
        const int col = index.column();
        return item->data(col);
    }
    return QVariant();
}

QModelIndex MethodModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();
    MethodItem *parentItem;
    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<MethodItem*>(parent.internalPointer());
    MethodItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex MethodModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    MethodItem *childItem = static_cast<MethodItem*>(index.internalPointer());
    MethodItem *parentItem = childItem->parentItem();

    if (parentItem == p_RootItem || parentItem == nullptr)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int MethodModel::rowCount(const QModelIndex &parent) const
{
    MethodItem *parentItem;
    if (parent.column() > 0)
        return 0;
    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<MethodItem*>(parent.internalPointer());
    return parentItem->childCount();
}

int MethodModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_headerList.size();
}

bool MethodModel::hasChildren(const QModelIndex &parent) const
{
    if(!parent.isValid()) return true;

    MethodItem *item = static_cast<MethodItem*>(parent.internalPointer());
    return item->childCount() > 0;
}

Qt::ItemFlags MethodModel::flags(const QModelIndex &index) const
{
    Qt::ItemFlags defaultFlags = QAbstractItemModel::flags(index);
    int column = index.column();
    if(column == 1 && !hasChildren(index)) return defaultFlags | Qt::ItemIsEditable;
    return defaultFlags & ~Qt::ItemIsEditable;
}

void MethodModel::setViewColumnWidth()
{
    for(int i = 0; i < m_headerList.size(); ++i)
    {
        p_TreeView->setColumnWidth(i,80);
    }
}

void MethodModel::appendData(const std::shared_ptr<MethodInfo> &methodInfo)
{
    p_RootItem->appendChild(new MethodItem(1, methodInfo, p_RootItem));
}

void MethodModel::removeAllData()
{
    beginResetModel();
    p_RootItem->removeChilds();
    endResetModel();
}

void MethodModel::collapsed(const QModelIndex &index)
{
    //获取该行
    MethodItem *curItem = static_cast<MethodItem*>(index.internalPointer());
    if(curItem->getLevel() != 1) return;

    beginRemoveRows(index,0,curItem->childCount()-1);
    curItem->removeChilds();
    endRemoveRows();
}

void MethodModel::expanded(const QModelIndex &index)
{
    MethodItem *curItem = static_cast<MethodItem*>(index.internalPointer());
    if((curItem->getLevel() != 1) && (curItem->getLevel() != 2)) return;
    if(curItem->childCount() != 0) return;
    auto methodInfoPtr = curItem->getMethodInfoPtr();
    auto argumentPtr = methodInfoPtr->ArgumentData;
    if(argumentPtr != nullptr)
    {
        beginInsertRows(index,0,0);
        for(auto argument : *argumentPtr)
        {
            MethodItem *argItem = new MethodItem(2, argument, curItem);
//            if(argument->cpp->subField->size() != 0)
//            {
//                auto cppTypes = argument->cpp->subField;
//                for(auto cpptype : *cppTypes)
//                {
//                    MethodItem *cppItem = new MethodItem(3, cpptype, argItem);
//                    argItem->appendChild(cppItem);
//                }
//            }
            curItem->appendChild(argItem);
        }
        endInsertRows();
    }
}

void MethodModel::expandAllItems()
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

void MethodModel::updateUi()
{

}
