#include "fielditem.h"
#include <QDebug>
#include "someipmanager.h"
#include "someiphelp.h"

FieldItem::FieldItem(EthernetEcuSimulationItemType type, const std::shared_ptr<Cpp> cppStruct, FieldItem *pItem)
    : m_nodetype(type), m_cppStruct(cppStruct), p_ParentItem(pItem)
{

}

FieldItem::~FieldItem()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void FieldItem::appendChild(FieldItem *child)
{
    child->m_row = m_childItems.size();
    m_childItems.append(child);
}

void FieldItem::insertChild(FieldItem *child, int row)
{
    child->m_row = row;
    m_childItems.insert(row, child);
}

void FieldItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void FieldItem::removeChilds(int position, int count)
{
    if(position < 0|| (position + count) > m_childItems.size())
        return;
    for(int i = 0; i < count; ++i)
        delete m_childItems.takeAt(position);
}

void FieldItem::popChildItem()
{
    delete m_childItems.takeAt(m_childItems.size() - 1);
}

FieldItem *FieldItem::child(int row) const
{
    return m_childItems.at(row);
}

FieldItem *FieldItem::parentItem() const
{
    return p_ParentItem;
}

int FieldItem::childCount() const
{
    return m_childItems.size();
}

QVariant FieldItem::data(int column) const
{
    auto cppStruct{getinternalCppStruct()};
    if (!cppStruct)
        return QVariant();
    switch (m_nodetype)
    {
    case STRUCTURE_ROOT:
    {
        if (0 == column)
            return "Value";
        else if (1 == column)
            return cppStruct->shortName.data();
        break;
    }
    case VECTOR_ROOT:
    {
        if (0 == column)
        {
            int vectorMaxSize{(int)cppStruct->vectorMaxSize};
            return "Values" + QString("{min=0, max=%1}").arg(vectorMaxSize);
        }
        else if (1 == column)
            return cppStruct->shortName.data();
        break;
    }
    case STRING_ROOT:
    {
        if (0 == column)
            return "Value(string)";
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case ARRAY_ROOT:
    {
        if (0 == column)
        {
            int arraySize{(int)cppStruct->subElements->size()};
            return "Values" + QString("{min=0,max=%1}").arg(arraySize);
        }
        else if (1 == column)
            return cppStruct->shortName.data();
        break;
    }
    case TYPEREFERENCE_ROOT:
    {
        if (0 == column)
            return QString("Value") + getTypeString(m_cppStruct);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        if (0 == column)
            return cppStruct->shortName.data() + getTypeString(m_cppStruct);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);;
        break;
    }
    case STRING_IN_STRUCTURE:
    case STRUCTURE_IN_STRUCTURE:
    {
        if (0 == column)
            return cppStruct->shortName.data();
        break;
    }
    case ARRAY_IN_STRUCTURE:
    {
        if (0 == column)
            return cppStruct->shortName.data();
        else if (1 == column)
        {
            int arraySize{(int)cppStruct->subElements->size()};
            return cppStruct->structEleTypeName.data() + QString("[%1]").arg(arraySize);
        }
        break;
    }
    case VECTOR_IN_STRUCTURE:
    {
        int vectorMaxSize{cppStruct->vectorMaxSize};
        if (0 == column)
            return cppStruct->shortName.data() + QString("{min=0,max=%1}").arg(vectorMaxSize);
        else if (1 == column)
            return cppStruct->structEleTypeName.data() + QString("[%1]").arg(vectorMaxSize);
        break;
    }
    case VECTOR_ELE1:
    {
        int vectorSize{(int)cppStruct->subElements->size()};
        if (0 == column)
            return "Items";
        else if (1 == column)
            return QString("0...%1").arg(vectorSize);
        break;
    }
    case TYPEREFERENCE_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row) + getTypeString(m_cppStruct);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);;
        break;
    }
    case STRING_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);;
        break;
    }
    case STRUCTURE_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return cppStruct->shortName.data();
        break;
    }
    case ARRAY_IN_VECTOR:
    {
        int arraySize{(int)cppStruct->subElements->size()};
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return cppStruct->shortName.data() + QString("[%1]").arg(arraySize);
        break;
    }
    case VECTOR_IN_VECTOR:
    {
        int vectorMaxSize{cppStruct->vectorMaxSize};
        if (0 == column)
            return QString("Item[%1]{min=0,max=%1}").arg(m_row).arg(vectorMaxSize);
        else if (1 == column)
            return cppStruct->shortName.data() + QString("[%1]").arg(vectorMaxSize);
        break;
    }
    case ARRAY_ELE1:
    {
        int arraySize{(int)cppStruct->subElements->size()};
        if (0 == column)
            return "Items";
        else if (1 == column)
            return QString("0...%1").arg(arraySize);
        break;
    }
    case TYPEREFERENCE_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row) + getTypeString(m_cppStruct);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);;
        break;
    }
    case STRING_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);;
        break;
    }
    case STRUCTURE_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return cppStruct->shortName.data();
        break;
    }
    case ARRAY_IN_ARRAY:
    {
        int arraySize{(int)cppStruct->subElements->size()};
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return cppStruct->shortName.data() + QString("[%1]").arg(arraySize);
        break;
    }
    case VECTOR_IN_ARRAY:
    {
        int vectorMaxSize{cppStruct->vectorMaxSize};
        if (0 == column)
            return QString("Item[%1]{min=0,max=%1}").arg(m_row).arg(vectorMaxSize);
        else if (1 == column)
            return cppStruct->shortName.data() + QString("[%1]").arg(vectorMaxSize);
        break;
    }
    case INSTANCE_ROOT:
    {
        if (0 == column)
            return cppStruct->shortName.data();
        break;
    }
    case FIELD_ROOT:
    {
        if (0 == column)
            return cppStruct->shortName.data();
        break;
    }
    default:
        break;
    }
    return QVariant();
}

void FieldItem::setData(int column, const QVariant &value)
{
    if (1 != column)
        return;
    if (!m_cppStruct) return;
    auto cppCtegory{m_cppStruct->categry};
    switch (cppCtegory) {
    case TYPE_REFERENCE:
    case STRING:
    {
        setCppStructData(value);
        break;
    }
    default:
        break;
    }
}

int FieldItem::row()
{
    return m_row;
}

EthernetEcuSimulationItemType FieldItem::getItemType()
{
    return m_nodetype;
}

std::shared_ptr<Cpp> FieldItem::getinternalCppStruct() const
{
    return m_cppStruct;
}

QVariant FieldItem::getCppStructinternalvalue(std::shared_ptr<Cpp> cppStruct) const
{
    QVariant variant;
    auto compuMethod{cppStruct->computhed};
    if (!compuMethod || compuMethod->category != TextTable_Type)
    {
        auto datatype{cppStruct->type};
        switch (datatype) {
        case type_bool:
        case type_uint8_t:
        case type_uint16_t:
        case type_uint32_t:
        case type_uint64_t:
            variant = uint64_t(cppStruct->getPhyValue().getValueNum());
            break;
        case type_int8_t:
        case type_int16_t:
        case type_int32_t:
        case type_int64_t:
            variant = int64_t(cppStruct->getPhyValue().getValueNum());
            break;
        case type_float:
            variant = (float)(cppStruct->getPhyValue().getValueNum());
            break;
        case type_double:
            variant = (double)(cppStruct->getPhyValue().getValueNum());
            break;
        default:
            break;
        }
    }
    else
    {
        auto datatype{cppStruct->type};
        switch (datatype) {
        case type_bool:
        case type_uint8_t:
        case type_uint16_t:
        case type_uint32_t:
        case type_uint64_t:
            variant = compuMethod->getTextableText((uint64_t)cppStruct->getPhyValue().getValueNum()).data();
            break;
        case type_int8_t:
        case type_int16_t:
        case type_int32_t:
        case type_int64_t:
            variant = compuMethod->getTextableText((int64_t)cppStruct->getPhyValue().getValueNum()).data();
            break;
        case type_float:
            variant = compuMethod->getTextableText((float)cppStruct->getPhyValue().getValueNum()).data();
            break;
        case type_double:
            variant = compuMethod->getTextableText((double)cppStruct->getPhyValue().getValueNum()).data();
            break;
        default:
            break;
        }
    }
    return variant;
}

void FieldItem::setCppStructData(const QVariant &data)
{
    if (!m_cppStruct)
        return;
    auto category{m_cppStruct->categry};
    if (category == STRING)
    {
        SomeIPElement element;
        element.setValue(data.toString().toStdString());
        m_cppStruct->setPhyValue(element);
    }
    else
    {
        auto datatype{m_cppStruct->type};
        switch (datatype) {
        case type_bool:
        case type_uint8_t:
        case type_uint16_t:
        case type_uint32_t:
        case type_uint64_t:
            m_cppStruct->setPhyValueNum(data.toULongLong());
            break;
        case type_int8_t:
        case type_int16_t:
        case type_int32_t:
        case type_int64_t:
            m_cppStruct->setPhyValueNum(data.toLongLong());
            break;
        case type_float:
            m_cppStruct->setPhyValueNum(data.toFloat());
            break;
        case type_double:
            m_cppStruct->setPhyValueNum(data.toDouble());
            break;
        default:
            break;
        }
    }

}


