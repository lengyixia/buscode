#include "fieldmodel.h"
#include "fielditem.h"

#include "someipmanager.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"
#include "EthArxmlGlobalDefine.h"
#include "someiphelp.h"

#include <QDebug>

FieldModel::FieldModel(QObject *parent)
    : QAbstractItemModel(parent)
{
    m_headerList << "Name" << "Value";
    p_RootItem = new FieldItem(TREE_ROOT);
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
        item->setData(index.column(), value);
        resetItemChilds(index, value.toUInt());
        emit updateVectorData();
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
    auto cppCategory{cppStruct->categry};
    FieldItem* newItem = nullptr;
    switch (cppCategory) {
    case TYPE_REFERENCE:
    {
        newItem = new FieldItem(TYPEREFERENCE_ROOT, cppStruct->shortName.data(), QString::number(cppStruct->currntValue));
        p_RootItem->appendChild(newItem);
        break;
    }
    case VECTOR:
    {
        newItem = new FieldItem(VECTOR_ROOT, cppStruct->shortName.data(), QString::number(cppStruct->currntValue));
        p_RootItem->appendChild(newItem);
        break;
    }
    case ARRAY:
    {
        newItem = new FieldItem(ARRAY_ROOT, cppStruct->shortName.data(), QString::number(cppStruct->currntValue));
        p_RootItem->appendChild(newItem);
        break;
    }
    case STRUCTURE:
    {
        newItem = new FieldItem(STRUCTURE_ROOT, cppStruct->shortName.data(), QString::number(cppStruct->currntValue));
        p_RootItem->appendChild(newItem);
        break;
    }
    case STRING:
    {
        newItem = new FieldItem(STRING_ROOT, cppStruct->shortName.data(), QString::number(cppStruct->currntValue));
        p_RootItem->appendChild(newItem);
        break;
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

void FieldModel::updateUi()
{
    beginResetModel();
    endResetModel();
}

void FieldModel::constructChildrenNodes(QModelIndex &index)
{
    FieldItem *parentItem{(FieldItem*)index.internalPointer()};
    FieldItem *newItem{nullptr};
    FieldItem *newItem1{nullptr};
    auto tmpCppStruct{make_shared<Cpp>()};
    auto parentNodeType{parentItem->getItemType()};
    switch (parentNodeType) {
    case VECTOR_ROOT:
    {
        newItem = new FieldItem(VECTOR_ELE1);
        parentItem->appendChild(newItem);
    }
    case ARRAY_ROOT:
    {
        newItem = new FieldItem(ARRAY_ELE1);
        parentItem->appendChild(newItem);
    }
    case STRUCTURE_ROOT:
    {


    }
    }
}
