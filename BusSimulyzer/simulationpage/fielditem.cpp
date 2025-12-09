#include "fielditem.h"
#include <QDebug>
#include "someipmanager.h"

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
    auto someipManager{SomeIpManager::Instance()};
    QString arxmlFilePath{getArxmlFilePath()};
    switch (m_nodetype)
    {
    case STRUCTURE_ROOT:
    {
        if (0 == column)
            return "Value";
        else if (1 == column)
            return m_content;
        break;
    }
    case VECTOR_ROOT:
    {
        if (0 == column)
        {
            int vectorSize{someipManager->getServiceValueVectorMaxSize(arxmlFilePath, m_itemPath)};
            return "Values" + QString("{min=0, max=%1}").arg(vectorSize);
        }
        else if (1 == column)
            return m_content;
        break;
    }
    case STRING_ROOT:
    {
        if (0 == column)
            return "Value(string)";
        else if (1 == column)
            return m_content;
        break;
    }
    case ARRAY_ROOT:
    {
        if (0 == column)
        {
            int arraySize{someipManager->getServiceValueArraySize(arxmlFilePath, m_itemPath)};
            return "Values" + QString("{min=0,max=%1}").arg(arraySize);
        }
        else if (1 == column)
            return m_content;
        break;
    }
    case TYPEREFERENCE_ROOT:
    {
        if (0 == column)
            return "Value" + QString("(%1)").arg("as");
        else if (1 == column)
            return m_addtionalContent;
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        if (0 == column)
            return m_content + QString("(%1)").arg("type");
        else if (1 == column)
            return m_addtionalContent;
        break;
    }
    case STRING_IN_STRUCTURE:
    case STRUCTURE_IN_STRUCTURE:
    {
        if (0 == column)
            return m_content;
        else if (1 == column)
            return m_addtionalContent;
        break;
    }
    case ARRAY_IN_STRUCTURE:
    {
        if (0 == column)
            return m_content;
        else if (1 == column)
        {
            int arraySize{someipManager->getServiceValueArraySize(arxmlFilePath, m_itemPath)};
            return m_addtionalContent + QString("[%1]").arg(arraySize);
        }
        break;
    }
    case VECTOR_IN_STRUCTURE:
    {
        int vectorMaxSize{someipManager->getServiceValueVectorMaxSize(arxmlFilePath, m_itemPath)};
        if (0 == column)
            return m_content + QString("{min=0,max=%1}").arg(vectorMaxSize);
        else if (1 == column)
            return m_addtionalContent + QString("[%1]").arg(vectorMaxSize);
        break;
    }
    case VECTOR_ELE1:
    {
        int vectorSize{someipManager->getServiceValueVectorSize(arxmlFilePath, m_itemPath)};
        if (0 == column)
            return "Items";
        else if (1 == column)
            return QString("0...%1").arg(vectorSize);
        break;
    }
    case TYPEREFERENCE_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_addtionalContent;
        break;
    }
    case STRING_IN_VECTOR:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_addtionalContent;
        break;
    }
    case STRUCTURE_IN_VECTOR:
    {
        if (0 == column)
            return QString("[%1]").arg(m_row);
        else if (1 == column)
            return m_content;
        break;
    }
    case ARRAY_IN_VECTOR:
    {
        int arraySize{someipManager->getServiceValueArraySize(arxmlFilePath, m_itemPath)};
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_content + QString("[%1]").arg(arraySize);
        break;
    }
    case VECTOR_IN_VECTOR:
    {
        int vectorMaxSize{someipManager->getServiceValueVectorMaxSize(arxmlFilePath, m_itemPath)};
        if (0 == column)
            return QString("Item[%1]{min=0,max=%1}").arg(m_row).arg(vectorMaxSize);
        else if (1 == column)
            return m_content + QString("[%1]").arg(vectorMaxSize);
        break;
    }
    case ARRAY_ELE1:
    {
        int arraySize{someipManager->getServiceValueArraySize(arxmlFilePath, m_itemPath)};
        if (0 == column)
            return "Items";
        else if (1 == column)
            return QString("0...%1").arg(arraySize);
        break;
    }
    case TYPEREFERENCE_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_addtionalContent;
        break;
    }
    case STRING_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_addtionalContent;
        break;
    }
    case STRUCTURE_IN_ARRAY:
    {
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_content;
        break;
    }
    case ARRAY_IN_ARRAY:
    {
        int arraySize{someipManager->getServiceValueArraySize(arxmlFilePath, m_itemPath)};
        if (0 == column)
            return QString("Item[%1]").arg(m_row);
        else if (1 == column)
            return m_content + QString("[%1]").arg(arraySize);
        break;
    }
    case VECTOR_IN_ARRAY:
    {
        int vectorMaxSize{someipManager->getServiceValueVectorMaxSize(arxmlFilePath, m_itemPath)};
        if (0 == column)
            return QString("Item[%1]{min=0,max=%1}").arg(m_row).arg(vectorMaxSize);
        else if (1 == column)
            return m_content + QString("[%1]").arg(vectorMaxSize);
        break;
    }
    case INSTANCE_ROOT:
    {
        if (0 == column)
            return m_content;
        break;
    }
    case FIELD_ROOT:
    {
        if (0 == column)
            return m_content;
        break;
    }
    default:
        break;
    }
    return QVariant();
}

void FieldItem::setData(int column, const QVariant &value)
{
    auto arxmlfilePath{getArxmlFilePath()};
    auto someipManager{SomeIpManager::Instance()};
    if (1 != column)
        return;
    m_addtionalContent = value.toString();
    if (m_nodetype == VECTOR_ELE1) // VECTOR_ELE1类型节点更改数组大小
    {
        uint vectorSize{value.toString().toUInt()};
        someipManager->setServiceValueVectorSize(arxmlfilePath, m_itemPath, vectorSize);
    }
    else if (m_nodetype == STRING_ROOT || m_nodetype == STRING_IN_ARRAY
             || m_nodetype == STRING_IN_VECTOR || m_nodetype == STRING_IN_STRUCTURE)// 其他类型节点设置elementvalue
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

int FieldItem::row()
{
    return m_row;
}

QString FieldItem::getArxmlFilePath() const
{
    const FieldItem *resultItem{this};
    while (resultItem->parentItem())
    {
        resultItem = resultItem->parentItem();
    }
    if (resultItem)
        return resultItem->m_filePath;
    return "";
}

EthernetEcuSimulationItemType FieldItem::getItemType()
{
    return m_nodetype;
}

std::shared_ptr<Cpp> FieldItem::getinternalCppStruct()
{
    return m_cppStruct;
}


