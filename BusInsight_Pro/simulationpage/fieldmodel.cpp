#include "fieldmodel.h"
#include "fielditem.h"

#include <QDebug>

FieldModel::FieldModel(QTreeView *view, QObject *parent)
    : QAbstractItemModel(parent)
    , m_view(view)
{
    m_headerList << "Name" << "Value";
    p_RootItem = new FieldItem(TREE_ROOT, nullptr);
}

QVariant FieldModel::headerData(int section, Qt::Orientation orientation, int role) const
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

QVariant FieldModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    FieldItem *item = static_cast<FieldItem*>(index.internalPointer());
    if (role == Qt::DisplayRole || role == Qt::EditRole)
    {
        const int col = index.column();
        return item->data(col);
    }
    else if (role == Qt::SizeHintRole)
    {
        return QSize(100, 15); // 设置条目高度为 30 像素
    }
    return QVariant();
}

bool FieldModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || role != Qt::EditRole) return false;
    FieldItem *item = static_cast<FieldItem*>(index.internalPointer());
    if (!item)
        return false;
    if(item->getItemType() == VECTOR_ELE1 && index.column() == 1)
    {
        item->setData (index.column (), value);
        emit dataChanged (index, index);
        return true;
    }
    if (index.column () != 1 || item->childCount () != 0)
        return false;
    item->setData (index.column (), value);
    qDebug() << "item->setData" << value;
    emit dataChanged (index, index);
    return true;
}

QModelIndex FieldModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();
    FieldItem *parentItem;
    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<FieldItem*>(parent.internalPointer());
    FieldItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex FieldModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    FieldItem *childItem = static_cast<FieldItem*>(index.internalPointer());
    FieldItem *parentItem = childItem->parentItem();

    if (parentItem == p_RootItem || parentItem == nullptr)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int FieldModel::rowCount(const QModelIndex &parent) const
{
    FieldItem *parentItem;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<FieldItem*>(parent.internalPointer());

    return parentItem->childCount();
}

int FieldModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_headerList.size();
}

bool FieldModel::hasChildren(const QModelIndex &parent) const
{
    if(!parent.isValid()) return true;

    FieldItem *item = static_cast<FieldItem*>(parent.internalPointer());
    return item->childCount() > 0;
}

Qt::ItemFlags FieldModel::flags(const QModelIndex &index) const
{
    Qt::ItemFlags defaultFlags = QAbstractItemModel::flags(index);
    int column = index.column();
    if((column == 1 && !hasChildren(index)) || (static_cast<FieldItem*>(index.internalPointer())->getItemType() == VECTOR_ELE1 && column == 1)) return defaultFlags | Qt::ItemIsEditable;
    return defaultFlags & ~Qt::ItemIsEditable;
}

void FieldModel::setViewColumnWidth()
{
    for(int i = 0; i < m_headerList.size(); ++i)
    {
        p_TreeView->setColumnWidth(i,80);
    }
}

void FieldModel::appendData(const std::shared_ptr<FieldInfo> &fieldInfo)
{
    auto cppStructure = fieldInfo->Cpp;
    auto categry = cppStructure->categry;
    switch (categry)
    {
    case TYPE_REFERENCE:
    {
        p_RootItem->appendChild(new FieldItem(TYPEREFERENCE_ROOT, cppStructure, fieldInfo, p_RootItem));
        break;
    }
    case VECTOR:
    {
        p_RootItem->appendChild(new FieldItem(VECTOR_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
        break;
    }
    case STRUCTURE:
    {
        p_RootItem->appendChild(new FieldItem(STRUCTURE_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
        break;
    }
    case ARRAY:
    {
        p_RootItem->appendChild(new FieldItem(ARRAY_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
    }
    default:
        break;
    }
}

void FieldModel::removeAllData()
{
    beginResetModel();
    p_RootItem->removeChilds();
    endResetModel();
}

void FieldModel::expanded(const QModelIndex &index)
{
    FieldItem *curItem = static_cast<FieldItem*>(index.internalPointer());
    if(curItem->childCount() != 0) return;
    SomeipItemType itemType = curItem->getItemType();
    switch (itemType)
    {
    case STRUCTURE_ROOT:
    {
        expandStructure(curItem);
        break;
    }
    case VECTOR_ROOT:
    {
        expandVector(curItem);
        break;
    }
    case ARRAY_ROOT:
    {
        expandArray(curItem);
        break;
    }
    default:
        break;
    }
}

void FieldModel::expandAllItems()
{
    int rowCount = this->rowCount();
    QModelIndex index = this->index(0, 0);
    for(int row = 0; row < rowCount; ++row)
    {
        QModelIndex Index = index.sibling(row,0);
        if (Index.isValid()) // 如果父项无效，即没有父项
        {
            expanded(Index); // 展开该行
            rowCount = this->rowCount(); // 重新获取 rowCount
        }
    }
}

void FieldModel::expandStructure(FieldItem *structItem)
{
    if(structItem->getCategory() != STRUCTURE) return;
    auto itemType = structItem->getItemType();
    std::shared_ptr<Cpp> cppStructure = nullptr;
    if(itemType != STRUCTURE_ROOT)
    {
        cppStructure = structItem->getSubElement()->subCpp;
    }
    else
    {
        cppStructure = structItem->getCppStructure();
    }
    if(cppStructure == nullptr) return;
    auto elements = cppStructure->subElement;
    for(auto ele : *elements)
    {
        auto cppSt = ele->subCpp;
        auto childCag = ele->subCpp->categry;
        switch (childCag)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *item = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_STRUCTURE, ele, structItem);
            structItem->appendChild(item);
            break;
        }
        case VECTOR:
        {
            FieldItem *item = new FieldItem(SomeipItemType::VECTOR_IN_STRUCTURE, ele, VECTOR, structItem);
            structItem->appendChild(item);
            expandVector(item);
            break;
        }
        case ARRAY:
        {
            FieldItem *item = new FieldItem(SomeipItemType::ARRAY_IN_STRUCTURE, ele, ARRAY, structItem);
            structItem->appendChild(item);
            expandArray(item);
            break;
        }
        case STRUCTURE:
        {
            FieldItem *item = new FieldItem(SomeipItemType::STRUCTURE_IN_STRUCTURE, ele, STRUCTURE, structItem);
            structItem->appendChild(item);
            expandStructure(item);
            break;
        }
        default:
            break;
        }
    }
}

void FieldModel::expandVector(FieldItem *vectorItem)
{
    if(vectorItem->getCategory() != VECTOR) return;
    auto itemType = vectorItem->getItemType();
    std::shared_ptr<Cpp> cppStructure = nullptr;
    if(itemType != VECTOR_ROOT)
    {
        cppStructure = vectorItem->getSubElement()->subCpp;
    }
    else
    {
        cppStructure = vectorItem->getCppStructure();
    }
    if(cppStructure == nullptr) return;
    auto vectorItems = cppStructure->temArgument;
    auto vectorSize = cppStructure->vectorSize;
    FieldItem *itemEle1dx = new FieldItem(SomeipItemType::VECTOR_ELE1, cppStructure, VECTOR, vectorItem);
    connect(itemEle1dx, &FieldItem::updateVectorItem, [=](){
        qDebug() << "updateVectorItem";
        emit updateVectorData();
    });
    vectorItem->appendChild(itemEle1dx);
    for(int i = 0; i < vectorSize; i++)
    {
        auto vecItem = vectorItems->at(0);
        auto cagry = vecItem->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *itemTpRf = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_VECTOR, vecItem, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::VECTOR_IN_VECTOR, vecItem, VECTOR, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandVector(itemVec);
            break;
        }
        case STRUCTURE:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::STRUCTURE_IN_VECTOR, vecItem, STRUCTURE, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandStructure(itemVec);
            break;
        }
        case ARRAY:
        {
            FieldItem *itemArray = new FieldItem(SomeipItemType::ARRAY_IN_VECTOR, vecItem, ARRAY, itemEle1dx);
            expandArray(itemArray);
            itemEle1dx->appendChild(itemArray);
            break;
        }
        default:
            break;
        }
    }
}

void FieldModel::expandArray(FieldItem *arrayItem)
{
    if(arrayItem->getCategory() != ARRAY) return;
    auto itemType = arrayItem->getItemType();
    std::shared_ptr<Cpp> cppStructure = nullptr;
    if(itemType != ARRAY_ROOT)
    {
        cppStructure = arrayItem->getSubElement()->subCpp;
    }
    else
    {
        cppStructure = arrayItem->getCppStructure();
    }
    if(cppStructure == nullptr) return;
    auto arrayItems = cppStructure->temArgument;
    auto arraySize = cppStructure->arraySize;
    FieldItem *itemEle1dx = new FieldItem(SomeipItemType::ARRAY_ELE1, cppStructure, ARRAY, arrayItem);
    arrayItem->appendChild(itemEle1dx);
    for(int i = 0; i < arraySize; i++)
    {
        auto vecItem = arrayItems->at(0);
        auto cagry = vecItem->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *itemTpRf = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_ARRAY, vecItem, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::VECTOR_IN_ARRAY, vecItem, VECTOR, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandVector(itemVec);
            break;
        }
        case STRUCTURE:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::STRUCTURE_IN_ARRAY, vecItem, STRUCTURE, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandStructure(itemVec);
            break;
        }
        case ARRAY:
        {
            FieldItem *itemArray = new FieldItem(SomeipItemType::ARRAY_IN_ARRAY, vecItem, ARRAY, itemEle1dx);
            expandArray(itemArray);
            itemEle1dx->appendChild(itemArray);
            break;
        }
        default:
            break;
        }
    }
}









