#include "fieldmodel.h"
#include "fielditem.h"

FieldModel::FieldModel(QTreeView *view, QObject *parent)
    : QAbstractItemModel(parent)
    , m_view(view)
{
    m_headerList << "Name" << "Value";
    p_RootItem = new FieldItem(0,TREE_ROOT, QList<QVariant>(),nullptr);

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
    if (role == Qt::DisplayRole)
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
    if (!index.isValid())
        return QAbstractItemModel::setData(index, value, role);
    FieldItem *item = static_cast<FieldItem*>(index.internalPointer());
    item->setData(index.column(), value);
    return QAbstractItemModel::setData(index, value, role);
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
    if(column == 1 && !hasChildren(index)) return defaultFlags | Qt::ItemIsEditable;
    return defaultFlags & ~Qt::ItemIsEditable;
}

void FieldModel::setViewColumnWidth()
{
    for(int i = 0; i < m_headerList.size(); ++i)
    {
        p_TreeView->setColumnWidth(i,80);
    }
}

void FieldModel::appendData(const std::shared_ptr<Cpp> &cppStructure)
{
    auto categry = cppStructure->categry;
    switch (categry)
    {
    case TYPE_REFERENCE:
    {
        p_RootItem->appendChild(new FieldItem(0, TYPEREFERENCE_ROOT, cppStructure, categry, p_RootItem));
        break;
    }
    case VECTOR:
    {
        p_RootItem->appendChild(new FieldItem(0, VECTOR_ROOT, cppStructure, categry, p_RootItem));
        break;
    }
    case STRUCTURE:
    {
        p_RootItem->appendChild(new FieldItem(0, STRUCTURE_ROOT, cppStructure, categry, p_RootItem));
        break;
    }
    case ARRAY:
    {
        p_RootItem->appendChild(new FieldItem(0, ARRAY_ROOT, cppStructure, categry, p_RootItem));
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

void FieldModel::collapsed(const QModelIndex &index)
{
    //获取该行
    FieldItem *curItem = static_cast<FieldItem*>(index.internalPointer());
    if(curItem->getLevel() != 1) return;

    beginRemoveRows(index,0,curItem->childCount()-1);
    curItem->removeChilds();
    endRemoveRows();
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
    auto cppStructure = structItem->getCppStructure();
    auto elements = cppStructure->subElement;
    for(auto ele : *elements)
    {
        auto cppSt = ele->subCpp;
        auto childCag = ele->subCpp->categry;
        switch (childCag)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *item = new FieldItem(0, SomeipItemType::STRUCTURE_ELE, ele, TYPE_REFERENCE, structItem);
            structItem->appendChild(item);
            break;
        }
        case VECTOR:
        {
            FieldItem *item = new FieldItem(0, SomeipItemType::VECTOR_ROOT, cppSt, VECTOR, structItem);
            structItem->appendChild(item);
            expandVector(item);
            break;
        }
        case ARRAY:
        {
            FieldItem *item = new FieldItem(0, SomeipItemType::ARRAY_ROOT, cppSt, ARRAY, structItem);
            structItem->appendChild(item);
            expandArray(item);
            break;
        }
        case STRUCTURE:
        {
            auto subElements = cppSt->subElement;
            for(auto subEle : *subElements)
            {
                FieldItem *item = new FieldItem(0, SomeipItemType::STRUCTURE_ROOT, subEle, ARRAY, structItem);
                structItem->appendChild(item);
            }
        }
        default:
            break;
        }
    }
}

void FieldModel::expandVector(FieldItem *vectorItem)
{
    if(vectorItem->getCategory() != VECTOR) return;
    auto cppStructure = vectorItem->getCppStructure();
    auto arguments = cppStructure->temArgument;
    bool ftFlag = false;
    bool fsFlag = false;
    FieldItem *itemEmpty = nullptr;
    FieldItem *itemEle1dx = nullptr;
    FieldItem *itemEle2dx = nullptr;
    int index = 0;
    for(auto argu : *arguments)
    {
        if(!ftFlag)
        {
            itemEmpty = new FieldItem(0, SomeipItemType::EMPTY_ELE, cppStructure, VECTOR, vectorItem);
            ftFlag = true;
            continue;
        }
        if(!fsFlag)
        {
            itemEle1dx = new FieldItem(0, SomeipItemType::VECTOR_ELE1ST, cppStructure, VECTOR, vectorItem);
            vectorItem->appendChild(itemEle1dx);
            fsFlag = true;
        }
        itemEle2dx = new FieldItem(0, SomeipItemType::VECTOR_ELE2ST, cppStructure, VECTOR, itemEle1dx);
        itemEle1dx->appendChild(itemEle2dx);
        if(itemEle1dx == nullptr || itemEle2dx == nullptr) return;
        auto cagry = argu->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *itemTpRf = new FieldItem(0, SomeipItemType::TYPEREFERENCE_ELE, cppStructure, TYPE_REFERENCE, itemEle2dx);
            itemEle2dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            FieldItem *itemVec = new FieldItem(0, SomeipItemType::VECTOR_ROOT, argu, VECTOR, itemEle2dx);
            itemEle2dx->appendChild(itemVec);
            expandVector(itemVec);
            break;
        }
        case STRUCTURE:
        {
            expandVectorStructure(itemEle2dx, index++);
            break;
        }
        case ARRAY:
        {
            FieldItem *itemArray = new FieldItem(0, SomeipItemType::ARRAY_ROOT, argu, ARRAY, itemEle2dx);
            expandArray(itemArray);
            itemEle2dx->appendChild(itemArray);
            break;
        }
        default:
            break;
        }
    }
    vectorItem->appendChild(itemEmpty);
}

void FieldModel::expandArray(FieldItem *arrayItem)
{
    if(arrayItem->getCategory() != ARRAY) return;
    auto cppStructure = arrayItem->getCppStructure();
    auto arguments = cppStructure->temArgument;
    for(auto argu : *arguments)
    {
        FieldItem *itemEle1dx = new FieldItem(0, SomeipItemType::VECTOR_ELE1ST, cppStructure, VECTOR, arrayItem);
        FieldItem *itemEle2dx = new FieldItem(0, SomeipItemType::VECTOR_ELE2ST, cppStructure, VECTOR, arrayItem);
        arrayItem->appendChild(itemEle1dx);
        arrayItem->appendChild(itemEle2dx);
        auto cagry = argu->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *itemTpRf = new FieldItem(0, SomeipItemType::TYPEREFERENCE_ELE, cppStructure, TYPE_REFERENCE, arrayItem);
            itemEle2dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            FieldItem *itemVec = new FieldItem(0, SomeipItemType::VECTOR_ROOT, argu, VECTOR, arrayItem);
            itemEle2dx->appendChild(itemVec);
            expandVector(itemVec);
            break;
        }
        case STRUCTURE:
        {
            FieldItem *itemSt = new FieldItem(0, SomeipItemType::STRUCTURE_ROOT, argu, STRUCTURE, arrayItem);
            itemEle2dx->appendChild(itemSt);
            expandStructure(itemSt);
            break;
        }
        case ARRAY:
        {
            FieldItem *itemArray = new FieldItem(0, SomeipItemType::ARRAY_ROOT, argu, ARRAY, arrayItem);
            itemEle2dx->appendChild(itemArray);
            expandArray(itemArray);
            break;
        }
        default:
            break;
        }
    }
}

void FieldModel::expandVectorStructure(FieldItem *vsItem, int index)
{
    if(vsItem->getCategory() != VECTOR) return;
    auto cppStructure = vsItem->getCppStructure()->temArgument->at(index);
    auto elements = cppStructure->subElement;
    for(auto element : *elements)
    {
        auto cppSt = element->subCpp;
        auto childCag = element->subCpp->categry;
        switch (childCag)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *item = new FieldItem(0, SomeipItemType::STRUCTURE_ELE, element, TYPE_REFERENCE, vsItem);
            vsItem->appendChild(item);
            break;
        }
        case VECTOR:
        {
            FieldItem *item = new FieldItem(0, SomeipItemType::VECTOR_ROOT, cppSt, VECTOR, vsItem);
            vsItem->appendChild(item);
            expandVector(item);
            break;
        }
        case ARRAY:
        {
            FieldItem *item = new FieldItem(0, SomeipItemType::ARRAY_ROOT, cppSt, ARRAY, vsItem);
            vsItem->appendChild(item);
            expandArray(item);
            break;
        }
        case STRUCTURE:
        {
            auto subElements = cppSt->subElement;
            for(auto subEle : *subElements)
            {
                FieldItem *item = new FieldItem(0, SomeipItemType::STRUCTURE_ROOT, subEle, ARRAY, vsItem);
                vsItem->appendChild(item);
            }
        }
        default:
            break;
        }
    }
}









