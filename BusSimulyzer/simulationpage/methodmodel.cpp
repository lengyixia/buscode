#include "methodmodel.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"

MethodModel::MethodModel(QObject *parent)
{
    m_headerList << "Name" << "Direction";
    p_RootItem = new MethodItem(EthernetEcuSimulationItemType::TREE_ROOT);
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
    MethodItem *item = static_cast<MethodItem*>(index.internalPointer());
    if(m_editEnable == false)
    {
        return defaultFlags & ~Qt::ItemIsEditable;
    }
    int column = index.column();
    if(column == 1 && (!hasChildren(index)||item->getItemtype()==VECTOR_ELE1)) return defaultFlags | Qt::ItemIsEditable;
    bool editFlag = true;
    if(!editFlag) return defaultFlags & ~Qt::ItemIsEditable;
    return defaultFlags;
}

void MethodModel::appendData(const QString &arxmlPath, const QString &methodName)
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto methodPtr{arxmlServiceInfo.getMethodInfoByName(arxmlPath, methodName)};
    if (!methodPtr)
        return;
    auto methodItem{new MethodItem(METHOD_NAME, methodPtr, p_RootItem)};
    p_RootItem->appendChild(methodItem);
    auto &arguments{methodPtr->ArgumentData};
    for (const auto &argument: arguments)
    {
        MethodItem *directionItem{nullptr};
        auto direction{argument->direction};
        if (direction == "IN")
        {
            directionItem = new MethodItem(METHOD_ARGUMENT_IN, argument, methodItem);
        }
        else
        {
            directionItem = new MethodItem(METHOD_ARGUMENT_OUT, argument, methodItem);
        }
        methodItem->appendChild(directionItem);
    }
}

void MethodModel::removeAllData()
{

}

void MethodModel::constructArgumentItem(MethodItem *argumentItem)
{
    QList<MethodItem*> constructingNodes;
    auto argumentdata{argumentItem->getinternalArgumentDataPtr()};
    if (!argumentdata) return;
    auto tmpCppStruct{argumentdata->cpp};
    if (!tmpCppStruct) return;
    auto parentNodeType{argumentItem->getItemtype()};
    switch (parentNodeType) {
    case VECTOR_ROOT:
    case VECTOR_IN_ARRAY:
    case VECTOR_IN_VECTOR:
    case VECTOR_IN_STRUCTURE:
    {
        MethodItem *newItem{new MethodItem(VECTOR_ELE1, tmpCppStruct)};
        constructingNodes.append(newItem);
        argumentItem->appendChild(newItem);
        break;
    }
    case ARRAY_ROOT:
    case ARRAY_IN_ARRAY:
    case ARRAY_IN_VECTOR:
    case ARRAY_IN_STRUCTURE:
    {
        MethodItem *newItem{new MethodItem(ARRAY_ELE1, tmpCppStruct)};
        constructingNodes.append(newItem);
        argumentItem->appendChild(newItem);
        break;
    }
    case STRUCTURE_ROOT:
    case STRUCTURE_IN_ARRAY:
    case STRUCTURE_IN_VECTOR:
    case STRUCTURE_IN_STRUCTURE:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_STRUCTURE},
            {ARRAY, ARRAY_IN_STRUCTURE},
            {STRUCTURE, STRUCTURE_IN_STRUCTURE},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_STRUCTURE},
            {STRING, STRING_IN_STRUCTURE}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_VECTOR},
            {ARRAY, ARRAY_IN_VECTOR},
            {STRUCTURE, STRUCTURE_IN_VECTOR},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_VECTOR},
            {STRING, STRING_IN_VECTOR}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    case ARRAY_ELE1:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_ARRAY},
            {ARRAY, ARRAY_IN_ARRAY},
            {STRUCTURE, STRUCTURE_IN_ARRAY},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_ARRAY},
            {STRING, STRING_IN_ARRAY}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    default:
        break;
    }
    for (const auto &constructingNode : constructingNodes)
    {
        constructChildrenNodes(constructingNode);
    }
}

void MethodModel::constructChildrenNodes(MethodItem *parentItem)
{
    QList<MethodItem*> constructingNodes;
    auto tmpCppStruct{parentItem->getinternalCppStruct()};
    if (!tmpCppStruct) return;
    auto parentNodeType{parentItem->getItemtype()};
    switch (parentNodeType) {
    case VECTOR_ROOT:
    case VECTOR_IN_ARRAY:
    case VECTOR_IN_VECTOR:
    case VECTOR_IN_STRUCTURE:
    {
        MethodItem *newItem{new MethodItem(VECTOR_ELE1, tmpCppStruct)};
        constructingNodes.append(newItem);
        parentItem->appendChild(newItem);
        break;
    }
    case ARRAY_ROOT:
    case ARRAY_IN_ARRAY:
    case ARRAY_IN_VECTOR:
    case ARRAY_IN_STRUCTURE:
    {
        MethodItem *newItem{new MethodItem(ARRAY_ELE1, tmpCppStruct)};
        constructingNodes.append(newItem);
        parentItem->appendChild(newItem);
        break;
    }
    case STRUCTURE_ROOT:
    case STRUCTURE_IN_ARRAY:
    case STRUCTURE_IN_VECTOR:
    case STRUCTURE_IN_STRUCTURE:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_STRUCTURE},
            {ARRAY, ARRAY_IN_STRUCTURE},
            {STRUCTURE, STRUCTURE_IN_STRUCTURE},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_STRUCTURE},
            {STRING, STRING_IN_STRUCTURE}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_VECTOR},
            {ARRAY, ARRAY_IN_VECTOR},
            {STRUCTURE, STRUCTURE_IN_VECTOR},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_VECTOR},
            {STRING, STRING_IN_VECTOR}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    case ARRAY_ELE1:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_ARRAY},
            {ARRAY, ARRAY_IN_ARRAY},
            {STRUCTURE, STRUCTURE_IN_ARRAY},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_ARRAY},
            {STRING, STRING_IN_ARRAY}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    default:
        break;
    }
    for (const auto &constructingNode : constructingNodes)
    {
        constructChildrenNodes(constructingNode);
    }
}
