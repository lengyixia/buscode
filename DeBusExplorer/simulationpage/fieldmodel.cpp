#include "fieldmodel.h"
#include "fielditem.h"

#include "someipmanager.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"
#include "EthArxmlGlobalDefine.h"
#include "someiphelp.h"

#include <QDebug>

FieldModel::FieldModel(QTreeView *treeview,QObject *parent)
    : QAbstractItemModel(parent), p_belongTreeview(treeview)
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

    FieldItem *item{static_cast<FieldItem*>(index.internalPointer())};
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
    if (!index.isValid() || role != Qt::EditRole)
        return false;
    FieldItem *item{static_cast<FieldItem*>(index.internalPointer())};
    if (!item)
        return false;
    auto itemtype{item->getItemType()};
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

QModelIndex FieldModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();
    FieldItem *parentItem{nullptr};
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

void FieldModel::appendData(const QString &arxmlPath, const QString &fieldName)
{
    auto &arxmlService{AppSingleton<ArxmlServiceInfo>::instance()};
    auto fieldInfo{arxmlService.getFieldInfoByName(arxmlPath, fieldName)};
    if (!fieldInfo) return;
    // 访问fieldInfo内部CPP结构体构建树节点，该函数用于未向SOMEIP网络中发送过数据的场景
    auto cppStruct{fieldInfo->Cpp};
    if (!cppStruct) return;

    QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
        {TYPE_REFERENCE, TYPEREFERENCE_ROOT},
        {VECTOR, VECTOR_ROOT},
        {ARRAY, ARRAY_ROOT},
        {STRUCTURE, STRUCTURE_ROOT},
        {STRING, STRING_ROOT}
    };
    auto cppCategory{cppStruct->categry};
    if (categoryMaptoItemtype.contains(cppCategory))
    {
        EthernetEcuSimulationItemType itemtype{categoryMaptoItemtype[cppCategory]};
        FieldItem* newItem{new FieldItem(itemtype, cppStruct, p_RootItem)};
        p_RootItem->appendChild(newItem);
        constructChildrenNodes(newItem);
    }

}

void FieldModel::removeAllData()
{
    beginResetModel();
    p_RootItem->removeChilds();
    endResetModel();
}

void FieldModel::updateUi()
{
    beginResetModel();
    endResetModel();
}

void FieldModel::constructChildrenNodes(FieldItem *parentItem)
{
    QList<FieldItem*> constructingNodes;
    auto tmpCppStruct{parentItem->getinternalCppStruct()};
    if (!tmpCppStruct) return;
    auto parentNodeType{parentItem->getItemType()};
    switch (parentNodeType) {
    case VECTOR_ROOT:
    case VECTOR_IN_ARRAY:
    case VECTOR_IN_VECTOR:
    case VECTOR_IN_STRUCTURE:
    {
        FieldItem *newItem{new FieldItem(VECTOR_ELE1, tmpCppStruct, parentItem)};
        constructingNodes.append(newItem);
        parentItem->appendChild(newItem);
        break;
    }
    case ARRAY_ROOT:
    case ARRAY_IN_ARRAY:
    case ARRAY_IN_VECTOR:
    case ARRAY_IN_STRUCTURE:
    {
        FieldItem *newItem{new FieldItem(ARRAY_ELE1, tmpCppStruct, parentItem)};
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
                FieldItem *newItem{new FieldItem(itemtype, elementCpp, parentItem)};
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
                FieldItem *newItem{new FieldItem(itemtype, elementCpp, parentItem)};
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
                FieldItem *newItem{new FieldItem(itemtype, elementCpp, parentItem)};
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
