#include "methoditem.h"
#include "someipmanager.h"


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

}

MethodItem *MethodItem::child(int row) const
{

}

MethodItem *MethodItem::parentItem() const
{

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
    if (!compuMethod) return QVariant();
    auto compuCategory{compuMethod->category};
    if (compuCategory != TextTable_Type)
    {
        auto datatype{cppStruct->type};
        switch (datatype) {
        case type_bool:
        case type_uint8_t:
        case type_uint16_t:
        case type_uint32_t:
        case type_uint64_t:
            variant = uint64_t(cppStruct->currntValue);
            break;
        case type_int8_t:
        case type_int16_t:
        case type_int32_t:
        case type_int64_t:
            variant = int64_t(cppStruct->currntValue);
            break;
        case type_float:
            variant = (float)(cppStruct->currntValue);
            break;
        case type_double:
            variant = (double)(cppStruct->currntValue);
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
            variant = compuMethod->getTextableText((uint64_t)cppStruct->currntValue).data();
            break;
        case type_int8_t:
        case type_int16_t:
        case type_int32_t:
        case type_int64_t:
            variant = compuMethod->getTextableText((int64_t)cppStruct->currntValue).data();
            break;
        case type_float:
            variant = compuMethod->getTextableText((float)cppStruct->currntValue).data();
            break;
        case type_double:
            variant = compuMethod->getTextableText((double)cppStruct->currntValue).data();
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
            return "Value";
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case TYPEREFERENCE_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        if (0 == column)
            return m_cppStruct->shortName.data();
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case TYPEREFERENCE_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case STRING_ROOT:
    {
        if (0 == column)
            return "Value";
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case STRING_IN_ARRAY:
    case STRING_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case STRING_IN_STRUCTURE:
    {
        if (0 == column)
            return m_cppStruct->shortName.data();
        else if (1 == column)
            return getCppStructinternalvalue(m_cppStruct);
        break;
    }
    case ARRAY_ROOT:
    {
        if (0 == column)
            return "Values" + QString("{min=0,max=%1}").arg(m_cppStruct->arraySize);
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
        if (0 == column)
            return m_cppStruct->shortName.data()+QString("{min=0,max=%1}").arg(m_cppStruct->vectorMaxSize);
        else if (1 == column)
            return m_cppStruct->structEleTypeName.data()+QString("[%1]").arg(m_cppStruct->vectorSize);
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
            return QString("0...%1").arg(m_cppStruct->arraySize);
        break;
    }
    case METHOD_NAME:
    {
        if (0 == column)
            return "Method Name";
        else if (1 == column)
            return "";
        break;
    }
    case METHOD_ARGUMENT_IN:
    {
        if (0 == column)
            return "";
    }
    case METHOD_ARGUMENT_OUT:
    {
        return "";
    }

    default:
        break;
    }
    return QVariant();
}

void MethodItem::setData(int column, const QVariant &value)
{
    // 这里不判断列数了，在flag函数里强制约束只有列数为1才可以修改值
    auto arxmlfilePath{getArxmlFilePath()};
    auto someipManager{SomeIpManager::Instance()};
    if (1 != column)
        return;
    if (m_itemtype == VECTOR_ELE1) // VECTOR_ELE1类型节点更改数组大小
    {
        uint vectorSize{value.toString().toUInt()};
        someipManager->setServiceValueVectorSize(arxmlfilePath, m_itemPath, vectorSize);
    }
    else if (m_itemtype == STRING_ROOT || m_itemtype == STRING_IN_ARRAY
             || m_itemtype == STRING_IN_VECTOR || m_itemtype == STRING_IN_STRUCTURE)// 其他类型节点设置elementvalue
    {
        ElementValue elementValue;
        elementValue.setComplexValue(ElementValueType::E_STRING, value.toString().toStdString().data(), value.toString().size());
    }
    else
    {
        ElementValue elementValue;
        elementValue.setValue(m_datatype, value.toString().toDouble());
        someipManager->setSomeipItemValue(arxmlfilePath, m_itemPath, elementValue);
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
