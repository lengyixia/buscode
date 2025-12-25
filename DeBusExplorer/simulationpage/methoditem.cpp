#include "methoditem.h"
#include "someipmanager.h"
#include "someiphelp.h"


MethodItem::MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<Cpp> cppPtr, MethodItem *pItem)
    : m_itemtype(methodItemType), m_cppStruct(cppPtr), p_parentItem(pItem)
{

}

MethodItem::MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<MethodInfo> methodPtr, MethodItem *pItem)
    : m_itemtype(methodItemType), m_methodInfo(methodPtr), p_parentItem(pItem)
{

}

MethodItem::MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<ArgumentData> argumentPtr, MethodItem *pItem)
    : m_itemtype(methodItemType), m_argumentData(argumentPtr), p_parentItem(pItem)
{

}

MethodItem::MethodItem(EthernetEcuSimulationItemType methodItemType, MethodItem *pItem)
    : m_itemtype(methodItemType), p_parentItem(pItem)
{

}

void MethodItem::appendChild(MethodItem *child)
{
    child->setRow(m_childItems.size());
    m_childItems.append(child);
}

void MethodItem::insertChild(MethodItem *child, int row)
{
    child->setRow(row);
    m_childItems.insert(row, child);
}

void MethodItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void MethodItem::removeChilds(int position, int count)
{
    if (position < 0 || (position + count) > m_childItems.size())
        return;
    for (int i{0}; i <count; i++)
    {
        delete m_childItems.takeAt(position);
    }
}

void MethodItem::popChildItem()
{
    delete m_childItems.takeAt(m_childItems.size() - 1);
}

MethodItem *MethodItem::child(int row) const
{
    return m_childItems.value(row);
}

MethodItem *MethodItem::parentItem() const
{
    return p_parentItem;
}

int MethodItem::childCount() const
{
    return m_childItems.size();
}

std::shared_ptr<Cpp> MethodItem::getinternalCppStruct()
{
    return m_cppStruct;
}

std::shared_ptr<MethodInfo> MethodItem::getinternalMethodInfoPtr()
{
    return m_methodInfo;
}

std::shared_ptr<ArgumentData> MethodItem::getinternalArgumentDataPtr()
{
    return m_argumentData;
}

QVariant MethodItem::getCppStructinternalvalue(std::shared_ptr<Cpp> cppStruct)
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
        case type_string:
            variant = cppStruct->getPhyValue().getValueString().data();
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

QVariant MethodItem::data(int column)
{
    switch (m_itemtype) {
    case TYPEREFERENCE_ROOT:
    {
        if (0 == column)
            return QString("Value")  + getTypeString(m_cppStruct);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case TYPEREFERENCE_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row) + getTypeString(m_cppStruct);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        if (0 == column)
            return m_cppStruct->shortName.data() + getTypeString(m_cppStruct);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case TYPEREFERENCE_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row) + getTypeString(m_cppStruct);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case STRING_ROOT:
    {
        if (0 == column)
            return "Value";
        else if (1 == column)
            return m_cppStruct->rawValue.data();
        break;
    }
    case STRING_IN_ARRAY:
    case STRING_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_cppStruct->getPhyValue().getValueString().data();
        break;
    }
    case STRING_IN_STRUCTURE:
    {
        if (0 == column)
            return m_cppStruct->shortName.data();
        else if (1 == column)
            return m_cppStruct->getPhyValue().getValueString().data();
        break;
    }
    case ARRAY_ROOT:
    {
        int arraySize{(int)m_cppStruct->subElements->size()};
        if (0 == column)
            return "Values" + QString("{min=0,max=%1}").arg(arraySize);
        else if (1 == column)
            return m_cppStruct->shortName.data();
        break;
    }
    case ARRAY_IN_ARRAY:
    case ARRAY_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_cppStruct->shortName.data() + QString("[%1]").arg(m_cppStruct->subElements->size());
        break;
    }
    case VECTOR_ROOT:
    {
        if (0 == column)
            return "Values" + QString("{min=0,max=%1}").arg(m_cppStruct->vectorMaxSize);
        else if (1 == column)
            return m_cppStruct->shortName.data();
        break;
    }
    case VECTOR_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]{min=0,max=%1}").arg(m_row).arg(m_cppStruct->vectorMaxSize);
        else if (1 == column)
            return m_cppStruct->shortName.data() + QString("[%1]").arg(m_cppStruct->subElements->size());
        break;
    }
    case VECTOR_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]{min=0,max=%1}").arg(m_row).arg(m_cppStruct->vectorMaxSize);
        else if (1 == column)
            return m_cppStruct->shortName.data() + QString("[%1]").arg(m_cppStruct->vectorMaxSize);
        break;
    }
    case VECTOR_IN_STRUCTURE:
    {
        int vectorSize{(int)m_cppStruct->subElements->size()};
        if (0 == column)
            return m_cppStruct->shortName.data()+QString("{min=0,max=%1}").arg(m_cppStruct->vectorMaxSize);
        else if (1 == column)
            return m_cppStruct->structEleTypeName.data()+QString("[%1]").arg(vectorSize);
        break;
    }
    case STRUCTURE_ROOT:
    {
        if (0 == column)
            return "Values";
        else if (1 == column)
            return m_cppStruct->shortName.data();
        break;
    }
    case STRUCTURE_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_cppStruct->shortName.data();
        break;
    }
    case STRUCTURE_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_cppStruct->shortName.data();
        break;
    }
    case STRUCTURE_IN_STRUCTURE:
    {
        if (0 == column)
            return m_cppStruct->shortName.data();
        else if (1 == column)
            return m_cppStruct->structEleTypeName.data();
    }
    case VECTOR_ELE1:
    {
        if (0 == column)
            return "Items";
        else if (1 == column)
            return QString("0...%1").arg(m_cppStruct->subElements->size());
        break;
    }
    case ARRAY_ELE1:
    {
        if (0 == column)
            return "Items";
        else if (1 == column)
            return QString("0...%1").arg(m_cppStruct->subElements->size());
        break;
    }
    case METHOD_NAME:
    {
        if (0 == column)
            return "Method Name";
        else if (1 == column)
            return m_methodInfo->shortName.data();
        break;
    }
    case METHOD_ARGUMENT_IN:
    {
        if (0 == column)
            return QString(m_argumentData->shortName.data()) + " (IN)";
        break;
    }
    case METHOD_ARGUMENT_OUT:
    {
        if (0 == column)
            return QString(m_argumentData->shortName.data()) + " (OUT)";
        break;
    }

    default:
        break;
    }
    return QVariant();
}

void MethodItem::setData(int column, const QVariant &value)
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

QString MethodItem::getArxmlFilePath() const
{
    const MethodItem *resultItem{this};
    while (resultItem->parentItem())
    {
        resultItem = resultItem->parentItem();
    }
    if (resultItem)
        return resultItem->m_arxmlfilePath;
    return "";
}

void MethodItem::setRow(int row)
{
    m_row = row;
}

EthernetEcuSimulationItemType MethodItem::getItemtype()
{
    return m_itemtype;
}

int MethodItem::row()
{
    return m_row;
}

void MethodItem::setCppStructData(const QVariant &data)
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
        case type_string:
        {
            SomeIPElement element;
            element.setValue(data.toString().toStdString());
            m_cppStruct->setPhyValue(element);
            break;
        }
        default:
            break;
        }
    }

}
