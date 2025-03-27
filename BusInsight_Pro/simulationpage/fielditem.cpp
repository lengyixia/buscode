#include "fielditem.h"

FieldItem::FieldItem(int level, SomeipItemType type, const std::shared_ptr<Cpp> &cppPtr, FieldCategory categry, FieldItem *pItem)
    : m_Level(level)
    , m_CppPtr(cppPtr)
    , p_ParentItem(pItem)
    , m_ItemType(type)
    , m_Categry(categry)
{

}

FieldItem::FieldItem(int level, SomeipItemType type, const std::shared_ptr<SubElement> &subElePtr, FieldCategory categry, FieldItem *pItem)
    : m_Level(level)
    , m_SubElePtr(subElePtr)
    , p_ParentItem(pItem)
    , m_ItemType(type)
    , m_Categry(categry)
{

}

FieldItem::FieldItem(int level, SomeipItemType type, const QList<QVariant> &data, FieldItem *pItem)
    : m_Level(level)
    , m_Data(data)
    , p_ParentItem(pItem)
    , m_ItemType(type)
{

}

FieldItem::~FieldItem()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void FieldItem::appendChild(FieldItem *child)
{
    child->m_row  = m_childItems.size();
    m_childItems.append(child);
}

void FieldItem::insertChild(FieldItem *child, int row)
{
    child->m_row  = row;
    m_childItems.insert(row,child);
}

void FieldItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void FieldItem::removeChilds(int position, int count)
{
    if(position < 0 || position + count > m_childItems.size()) return;
    for(int i =0;i<count;++i)
        delete m_childItems.takeAt(position);
}

QVariant FieldItem::data(int column)
{
    if(column >= 2) return QVariant();
    switch (m_ItemType)
    {
    case STRUCTURE_ROOT:
    {
        switch (column)
        {
        case 0:
            return "Value";
        case 1:
            return m_CppPtr->shortName;
        default:
            return QVariant();
        }
        break;
    }
    case TYPEREFERENCE_ROOT:
    {
        switch (column)
        {
        case 0:
            return "Value";
        case 1:
            return m_CppPtr->currntValue;
        default:
            return QVariant();
        }
        break;
    }
    case VECTOR_ROOT:
    {
        switch (column)
        {
        case 0:
            return QString("Value(min=0;max=%1)").arg(m_CppPtr->vectorMaxSize);
        case 1:
            return m_CppPtr->temArgument->at(0)->shortName + QString("[%1]").arg(m_CppPtr->vectorSize);
        default:
            return QVariant();
        }
        break;
    }
    case ARRAY_ROOT:
    {
        switch (column)
        {
        case 0:
            return QString("Value(min=0;max=%1)").arg(m_CppPtr->arraySize);
        case 1:
            return m_CppPtr->temArgument->at(0)->shortName + QString("[%1]").arg(m_CppPtr->arraySize);
        default:
            return QVariant();
        }
        break;
    }
    case STRING_ROOT:
    {
        switch (column)
        {
        case 0:
            return QString("Value");
        case 1:
            return m_CppPtr->string;
        default:
            return QVariant();
        }
        break;
    }
    case STRUCTURE_ELE:
    {
        switch (column)
        {
        case 0:
            return m_SubElePtr->shortName.data();
        case 1:
            return m_SubElePtr->subCpp->currntValue;
        default:
            return QVariant();
        }
        break;
    }
    case VECTOR_ELE1ST:
    {
        switch (column)
        {
        case 0:
            return "Items";
        case 1:
            return QString("0..%1").arg(m_CppPtr->vectorSize);
        default:
            return QVariant();
        }
        break;
    }
    case ARRAY_ELE1ST:
    {
        switch (column)
        {
        case 0:
            return "Items";
        case 1:
            return QString("0..%1").arg(m_CppPtr->arraySize);
        default:
            return QVariant();
        }
        break;
    }
    case VECTOR_ELE2ST:
    case ARRAY_ELE2ST:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row);
        case 1:
            return m_CppPtr->shortName;
        default:
            return QVariant();
        }
        break;
    }
    case TYPEREFERENCE_ELE:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row);
        case 1:
            return m_CppPtr->shortName;
        default:
            return QVariant();
        }
        break;
    }
    default:
        break;
    }
    return QVariant();
}

void FieldItem::setData(int column, const QVariant &value)
{
    if(column >= 2) return;
}


