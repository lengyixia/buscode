#include "methodmodel.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"

MethodModel::MethodModel(QTreeView *treeview, QObject *parent): QAbstractItemModel(parent), p_belongTreeview(treeview)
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

bool MethodModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || role != Qt::EditRole) return false;
    MethodItem *item = static_cast<MethodItem*>(index.internalPointer());
    if (!item)
        return false;
    auto itemtype{item->getItemtype()};
    if (itemtype == VECTOR_ELE1 && index.column() == 1)
    {
        auto cppStruct{item->getinternalCppStruct()};
        auto vectorSize{value.toUInt()};
        if (vectorSize > cppStruct->vectorMaxSize)
            return false;
        while (cppStruct->subElements->size() < vectorSize)
        {
            auto newCppStruct{std::make_shared<Cpp>(*cppStruct->elementTemplate)};
            cppStruct->subElements->push_back(newCppStruct);
        }
        while (cppStruct->subElements->size() > vectorSize)
        {
            cppStruct->subElements->pop_back();
        }
        item->removeChilds();
        constructChildrenNodes(item);
        updateUi();
        if (p_belongTreeview) p_belongTreeview->expandAll();
        return true;
    }
    if (index.column () != 1 || item->childCount () != 0)
        return false;
    item->setData (index.column (), value);
    emit dataChanged (index, index);
    return true;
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
    if(m_editEnable == false)
    {
        return defaultFlags & ~Qt::ItemIsEditable;
    }
    int column = index.column();
    if((column == 1 && !hasChildren(index)) || (static_cast<MethodItem*>(index.internalPointer())->getItemtype() == VECTOR_ELE1 && column == 1)) return defaultFlags | Qt::ItemIsEditable;
    return defaultFlags & ~Qt::ItemIsEditable;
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
    QList<MethodItem*> argumentItemList;
    for (const auto &argument: arguments)
    {
        MethodItem *directionItem{nullptr};
        auto direction{argument->direction};
        if (direction == "IN")
        {
            directionItem = new MethodItem(METHOD_ARGUMENT_IN, argument, methodItem);
            m_inArgumentList.push_back(directionItem);
        }
        else
        {
            directionItem = new MethodItem(METHOD_ARGUMENT_OUT, argument, methodItem);
            m_outArgumentList.push_back(directionItem);
        }
        methodItem->appendChild(directionItem);
    }
    for (auto inArgument: m_inArgumentList)
    {
        constructArgumentItem(inArgument);
    }
    for (auto outArgument: m_outArgumentList)
    {
        constructArgumentItem(outArgument);
    }
}

void MethodModel::removeAllData()
{
    beginResetModel();
    p_RootItem->removeChilds();
    m_inArgumentList.clear();
    m_outArgumentList.clear();
    endResetModel();
}

void MethodModel::constructArgumentItem(MethodItem *argumentItem)
{
    QList<MethodItem*> constructingNodes;
    auto argumentdata{argumentItem->getinternalArgumentDataPtr()};
    if (!argumentdata) return;
    auto tmpCppStruct{argumentdata->cpp};
    if (!tmpCppStruct) return;
    auto category{tmpCppStruct->categry};
    switch (category) {
    case VECTOR:
    {
        MethodItem *newItem{new MethodItem(VECTOR_ROOT, tmpCppStruct, argumentItem)};
        constructingNodes.append(newItem);
        argumentItem->appendChild(newItem);
        break;
    }
    case ARRAY:
    {
        MethodItem *newItem{new MethodItem(ARRAY_ROOT, tmpCppStruct, argumentItem)};
        constructingNodes.append(newItem);
        argumentItem->appendChild(newItem);
        break;
    }
    case STRUCTURE:
    {

        MethodItem *newItem{new MethodItem(STRUCTURE_ROOT, tmpCppStruct, argumentItem)};
        constructingNodes.append(newItem);
        argumentItem->appendChild(newItem);
        break;
    }
    case TYPE_REFERENCE:
    {
        MethodItem *newItem{new MethodItem(TYPEREFERENCE_ROOT, tmpCppStruct, argumentItem)};
        constructingNodes.append(newItem);
        argumentItem->appendChild(newItem);
        break;
    }
    case STRING:
    {
        MethodItem *newItem{new MethodItem(STRING_ROOT, tmpCppStruct, argumentItem)};
        constructingNodes.append(newItem);
        argumentItem->appendChild(newItem);
    }
    default:
        break;
    }
    for (const auto &constructingNode : constructingNodes)
    {
        constructChildrenNodes(constructingNode);
    }
}

void MethodModel::setEditEnable(bool flag)
{
    m_editEnable = flag;
}

void MethodModel::updateUi()
{
    beginResetModel();
    endResetModel();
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
        MethodItem *newItem{new MethodItem(VECTOR_ELE1, tmpCppStruct, parentItem)};
        constructingNodes.append(newItem);
        parentItem->appendChild(newItem);
        break;
    }
    case ARRAY_ROOT:
    case ARRAY_IN_ARRAY:
    case ARRAY_IN_VECTOR:
    case ARRAY_IN_STRUCTURE:
    {
        MethodItem *newItem{new MethodItem(ARRAY_ELE1, tmpCppStruct, parentItem)};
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
                MethodItem *newItem{new MethodItem(itemtype, elementCpp, parentItem)};
                parentItem->appendChild(newItem);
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
                MethodItem *newItem{new MethodItem(itemtype, elementCpp, parentItem)};
                parentItem->appendChild(newItem);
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
                MethodItem *newItem{new MethodItem(itemtype, elementCpp, parentItem)};
                parentItem->appendChild(newItem);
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
