#include "methoditem.h"

#include "EthArxmlGlobalDefine.h"
#include "someiphelp.h"

MethodItem::MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<MethodInfo> &methodPtr, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , m_MethodPtr(methodPtr)
    , p_ParentItem(pItem)
{}

MethodItem::MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<Cpp> &cppPtr, const QString &argumentName, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , m_CppPtr(cppPtr)
    , p_ParentItem(pItem)
    , m_argumentName(argumentName)
{
    if(cppPtr->categry==TYPE_REFERENCE)
    {
        setDataExt(cppPtr);
    }
}

MethodItem::MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<Cpp> &cppPtr, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , m_CppPtr(cppPtr)
    , p_ParentItem(pItem)
{
    setDataExt(cppPtr);
}

MethodItem::MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<Cpp> &cppPtr, const FieldRawDataType &rawData, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , m_CppPtr(cppPtr)
    , p_ParentItem(pItem)
{
    m_MethodRawData.resize(rawData.size());
    memcpy(m_MethodRawData.data(),rawData.data(),m_MethodRawData.size());
}

MethodItem::MethodItem(EthernetEcuSimulationItemType methodItemType, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , p_ParentItem(pItem)
{}

MethodItem::~MethodItem()
{}

void MethodItem::appendChild(MethodItem *child)
{
    child->m_row=m_childItems.size();
    m_childItems.append(child);
}


void MethodItem::insertChild(MethodItem *child, int row)
{
    child->m_row=row;
    m_childItems.insert(row,child);
}

void MethodItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void MethodItem::removeChilds(int position, int count)
{
    if(position<0||(position+count)>m_childItems.size())
        return;
    for(int i=0;i<count;++i)
        delete m_childItems.takeAt(position);
}

QVariant MethodItem::data(int column)
{
    switch(m_methodItemType)
    {
    case TYPEREFERENCE_ROOT:
    {
        switch (column)
        {
        case 0:
            return "Value "+QString("(")+getTypeStr(m_CppPtr->type)+QString(")");
        case 1:
            return valueConvert();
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
            return "Value "+QString("(")+getTypeStr(m_CppPtr->type)+QString(")");
        case 1:
            return valueConvertString();
        default:
            return QVariant();
        }
        break;
    }
    case STRUCTURE_ROOT:
    {
        switch (column)
        {
        case 0:
            return "Value";
        case 1:
            return m_CppPtr->shortName.data();
        default:
            return QVariant();
        }
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        switch (column)
        {
        case 0:
            return m_CppPtr->structEleTypeName.data()+QString(" ")+QString("(")+getTypeStr(m_CppPtr->type)+QString(")");
        case 1:
            return valueConvert();
        default:
            return QVariant();
        }
        break;
    }
    case STRING_IN_STRUCTURE:
    {
        switch (column)
        {
        case 0:
            return m_CppPtr->structEleTypeName.data();
        case 1:
            return valueConvertString();
        default:
            return QVariant();
        }
        break;
    }
    case STRUCTURE_IN_STRUCTURE:
    {
        switch (column)
        {
        case 0:
            return m_CppPtr->structEleTypeName.data();
        case 1:
            return m_CppPtr->shortName.data();
        default:
            return QVariant();
        }
        break;
    }
    case ARRAY_IN_STRUCTURE:
    {
        switch (column)
        {
        case 0:
            return m_CppPtr->structEleTypeName.data();
        case 1:
            return m_CppPtr->shortName.data()+QString("[%1]").arg(m_CppPtr->subElements->size());
        default:
            return QVariant();
        }
        break;
    }
    case VECTOR_IN_STRUCTURE:
    {
        switch (column)
        {
        case 0:
            return m_CppPtr->structEleTypeName.data()+QString("{min=0,max=%1}").arg(m_CppPtr->vectorMaxSize);
        case 1:
            return m_CppPtr->shortName.data()+QString("[%1]").arg(m_CppPtr->arraySize);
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
            return "Values"+QString("{min=0,max=%1}").arg(m_CppPtr->vectorMaxSize);
        case 1:
            return m_CppPtr->shortName.data();
        default:
            return QVariant();
        }
        break;
    }
    case VECTOR_ELE1:
    {
        switch (column)
        {
        case 0:
            return "Items";
        case 1:
            return QString("0...%1").arg(m_CppPtr->subElements->size());
        default:
            return QVariant();
        }
        break;
    }
    case TYPEREFERENCE_IN_VECTOR:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row)+QString(" ")+QString("(")+getTypeStr(m_CppPtr->type)+QString(")");
        case 1:
            return valueConvert();
        default:
            return QVariant();
        }
        break;
    }
    case STRING_IN_VECTOR:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row);
        case 1:
            return valueConvertString();
        default:
            return QVariant();
        }
        break;
    }
    case STRUCTURE_IN_VECTOR:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row);
        case 1:
            return m_CppPtr->shortName.data();
        default:
            return QVariant();
        }
        break;
    }
    case ARRAY_IN_VECTOR:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row);
        case 1:
            return m_CppPtr->shortName.data()+QString("[%1]").arg(m_CppPtr->subElements->size());
        default:
            return QVariant();
        }
        break;
    }
    case VECTOR_IN_VECTOR:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]{min=0,max=%1}").arg(m_row).arg(m_CppPtr->vectorMaxSize);
        case 1:
            return m_CppPtr->shortName.data()+QString("[%1]").arg(m_CppPtr->vectorMaxSize);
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
            return "Values"+QString("{min=0,max=%1}").arg(m_CppPtr->arraySize);
        case 1:
            return m_CppPtr->shortName.data();
        default:
            return QVariant();
        }
        break;
    }
    case ARRAY_ELE1:
    {
        switch (column)
        {
        case 0:
            return "Items";
        case 1:
            return QString("0...%1").arg(m_CppPtr->arraySize);
        default:
            return QVariant();
        }
        break;
    }
    case TYPEREFERENCE_IN_ARRAY:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row)+QString(" ")+QString("(")+getTypeStr(m_CppPtr->type)+QString(")");
        case 1:
            return valueConvert();
        default:
            return QVariant();
        }
        break;
    }
    case STRING_IN_ARRAY:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row);
        case 1:
            return valueConvertString();
        default:
            return QVariant();
        }
        break;
    }
    case STRUCTURE_IN_ARRAY:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row);
        case 1:
            return m_CppPtr->shortName.data();
        default:
            return QVariant();
        }
        break;
    }
    case ARRAY_IN_ARRAY:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]").arg(m_row);
        case 1:
            return m_CppPtr->shortName.data()+QString("[%1]").arg(m_CppPtr->subElements->size());
        default:
            return QVariant();
        }
        break;
    }
    case VECTOR_IN_ARRAY:
    {
        switch (column)
        {
        case 0:
            return QString("Item[%1]{min=0,max=%1}").arg(m_row).arg(m_CppPtr->vectorMaxSize);
        case 1:
            return m_CppPtr->shortName.data()+QString("[%1]").arg(m_CppPtr->subElements->size());
        default:
            return QVariant();
        }
        break;
    }
    case INSTANCE_ROOT:
    {
        switch (column)
        {
        case 0:
            return QVariant();
        default:
            return QVariant();
        }
        break;
    }
    case FIELD_ROOT:
    {
        switch (column)
        {
        case 0:
            return QVariant();
        default:
            return QVariant();
        }
    }
    case METHOD_NAME:
    {
        switch (column)
        {
        case 0:
            return "Method Name";
        case 1:
            return m_MethodPtr->shortName.data();
        default:
            return QVariant();
        }
    }
    case METHOD_ARGUMENT_IN:
    {
        switch (column)
        {
        case 0:
            return m_argumentName+("(IN)");
        default:
            return QVariant();
        }
    }
    case METHOD_ARGUMENT_OUT:
    {
        switch (column)
        {
        case 0:
            return m_argumentName+("(OUT)");
        default:
            return QVariant();
        }
    }
    default:
    {
        break;
    }
    }
    return QVariant();
}

void MethodItem::setData(int column, const QVariant &value)
{
    if(column!=1)
        return;
    switch(this->m_methodItemType)
    {
    case VECTOR_ELE1:
    {
        if(value.toInt()>m_CppPtr->vectorMaxSize)
        {
            m_CppPtr->vectorSize=m_CppPtr->vectorMaxSize;
        }
        else
        {
            m_CppPtr->vectorSize=value.toInt();
        }
        break;
    }
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        setDataExt(m_CppPtr,value);
        break;
    }
    case STRING_ROOT:
    {
        setDataExt(value);
        break;
    }
    default:
    {
        break;
    }
    }
}

FieldRawDataType MethodItem::getFieldRawData() const
{
    FieldRawDataType tmprawdata=convertToBigEndian(m_MethodRawData);
    tmprawdata.resize(this->m_MethodRawData.size());
    if(!m_CppPtr)
        return FieldRawDataType();
    auto compumethod=m_CppPtr->computhed;
    if(compumethod)
    {
        switch (m_CppPtr->type)
        {
        case type_bool:
        {
            bool phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_bool,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            bool rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_uint8_t:
        {
            uint8_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_uint8_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            uint8_t rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_int8_t:
        {
            int8_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_int8_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            int8_t rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_uint16_t:
        {
            uint16_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_uint16_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            uint16_t rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_int16_t:
        {
            int16_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_int16_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            int16_t rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_uint32_t:
        {
            uint32_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_uint32_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            uint32_t rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_int32_t:
        {
            int32_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_int32_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            int32_t rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_uint64_t:
        {
            uint64_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_uint64_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            uint64_t rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_int64_t:
        {
            int64_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_int64_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            int64_t rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_float:
        {
            float phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_float,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            float rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_double:
        {
            double phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_double,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            double rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        default:
            break;
        }
    }
    else
    {
        switch (m_CppPtr->type)
        {
        case type_bool:
        {
            bool phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_uint8_t:
        {
            uint8_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_int8_t:
        {
            int8_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_uint16_t:
        {
            uint16_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_int16_t:
        {
            int16_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            SomeIPElement element(type_int16_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            int16_t rawvalue=getVariantValue(element.getValue());
            memcpy(tmprawdata.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_uint32_t:
        {
            uint32_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_int32_t:
        {
            int32_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_uint64_t:
        {
            uint64_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_int64_t:
        {
            int64_t phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_float:
        {
            float phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_double:
        {
            double phyvalue;
            memcpy(&phyvalue,tmprawdata.data(),sizeof(phyvalue));
            memcpy(tmprawdata.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        default:
            break;
        }
    }
    return m_MethodRawData;
}

void MethodItem::setDataExt(const std::shared_ptr<Cpp> &cppPtr)
{
    if(cppPtr == nullptr) return;
    auto compuMethod = cppPtr->computhed;
    if(compuMethod)
    {
        auto compuCategory = compuMethod->category;
        memset(m_MethodRawData.data(), 0, m_MethodRawData.size());
        if(compuCategory == Linear_Type || compuCategory == Identical_Type)
        {
            auto dataType = cppPtr->type;
            switch (dataType)
            {
            case type_bool:
            {
                bool tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(1);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(bool));
                break;
            }
            case type_uint8_t:
            {
                uint8_t tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(1);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint8_t));
                break;
            }
            case type_int8_t:
            {
                int8_t tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(1);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int8_t));
                break;
            }
            case type_uint16_t:
            {
                uint16_t tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(2);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint16_t));
                break;
            }
            case type_int16_t:
            {
                int16_t tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(2);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int16_t));
                break;
            }
            case type_uint32_t:
            {
                uint32_t tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(4);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint32_t));
                break;
            }
            case type_int32_t:
            {
                int32_t tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(4);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int32_t));
                break;
            }
            case type_uint64_t:
            {
                uint64_t tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(8);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint64_t));
                break;
            }
            case type_int64_t:
            {
                int64_t tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(8);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int64_t));
                break;
            }
            case type_float:
            {
                float tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(sizeof(float));
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(float));
                break;
            }
            case type_double:
            {
                double tmpVal = cppPtr->currntValue;
                m_MethodRawData.resize(sizeof(double));
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(double));
                break;
            }
            default:
            {
                break;
            }
            }
        }
        else
        {
            auto dataType = cppPtr->type;
            auto compuVal = compuMethod->table->compuScales[0].LowerLimit.value;
            switch (dataType)
            {
            case type_bool:
            {
                bool tmpVal = compuVal;
                m_MethodRawData.resize(1);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(bool));
                break;
            }
            case type_uint8_t:
            {
                uint8_t tmpVal = compuVal;
                m_MethodRawData.resize(1);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint8_t));
                break;
            }
            case type_int8_t:
            {
                int8_t tmpVal = compuVal;
                m_MethodRawData.resize(1);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int8_t));
                break;
            }
            case type_uint16_t:
            {
                uint16_t tmpVal = compuVal;
                m_MethodRawData.resize(2);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint16_t));
                break;
            }
            case type_int16_t:
            {
                int16_t tmpVal = compuVal;
                m_MethodRawData.resize(2);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int16_t));
                break;
            }
            case type_uint32_t:
            {
                uint32_t tmpVal = compuVal;
                m_MethodRawData.resize(4);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint32_t));
                break;
            }
            case type_int32_t:
            {
                int32_t tmpVal = compuVal;
                m_MethodRawData.resize(4);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int32_t));
                break;
            }
            case type_uint64_t:
            {
                uint64_t tmpVal = compuVal;
                m_MethodRawData.resize(8);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint64_t));
                break;
            }
            case type_int64_t:
            {
                int64_t tmpVal = compuVal;
                m_MethodRawData.resize(8);
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int64_t));
                break;
            }
            case type_float:
            {
                float tmpVal = compuVal;
                m_MethodRawData.resize(sizeof(float));
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(float));
                break;
            }
            case type_double:
            {
                double tmpVal = compuVal;
                m_MethodRawData.resize(sizeof(double));
                memcpy(m_MethodRawData.data(), &tmpVal, sizeof(double));
                break;
            }
            default:
            {
                break;
            }
            }
        }
    }
    else
    {
        auto dataType = cppPtr->type;
        switch (dataType)
        {
        case type_bool:
        {
            bool tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(1);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(bool));
            break;
        }
        case type_uint8_t:
        {
            uint8_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(1);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint8_t));
            break;
        }
        case type_int8_t:
        {
            int8_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(1);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int8_t));
            break;
        }
        case type_uint16_t:
        {
            uint16_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(2);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint16_t));
            break;
        }
        case type_int16_t:
        {
            int16_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(2);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int16_t));
            break;
        }
        case type_uint32_t:
        {
            uint32_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(4);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint32_t));
            break;
        }
        case type_int32_t:
        {
            int32_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(4);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int32_t));
            break;
        }
        case type_uint64_t:
        {
            uint64_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(8);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint64_t));
            break;
        }
        case type_int64_t:
        {
            int64_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(8);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int64_t));
            break;
        }
        case type_float:
        {
            float tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(sizeof(float));
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(float));
            break;
        }
        case type_double:
        {
            double tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(sizeof(double));
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(double));
            break;
        }
        default:
        {
            break;
        }
        }
    }
    m_MethodRawData = convertToBigEndian(m_MethodRawData);
}

void MethodItem::setDataExt(const std::shared_ptr<Cpp> &cppPtr, const QVariant &value)
{
    if(cppPtr == nullptr) return;
    memset(m_MethodRawData.data(), 0, m_MethodRawData.size());
    auto dataType = cppPtr->type;
    switch (dataType)
    {
    case type_bool:
    {
        bool tmpVal = value.toBool();
        m_MethodRawData.resize(1);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(bool));
        break;
    }
    case type_uint8_t:
    {
        uint8_t tmpVal = value.toUInt();
        m_MethodRawData.resize(1);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint8_t));
        break;
    }
    case type_int8_t:
    {
        int8_t tmpVal = value.toInt();
        m_MethodRawData.resize(1);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int8_t));
        break;
    }
    case type_uint16_t:
    {
        uint16_t tmpVal = value.toUInt();
        m_MethodRawData.resize(2);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint16_t));
        break;
    }
    case type_int16_t:
    {
        int16_t tmpVal = value.toInt();
        m_MethodRawData.resize(2);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int16_t));
        break;
    }
    case type_uint32_t:
    {
        uint32_t tmpVal = value.toUInt();
        m_MethodRawData.resize(4);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint32_t));
        break;
    }
    case type_int32_t:
    {
        int32_t tmpVal = value.toInt();
        m_MethodRawData.resize(4);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int32_t));
        break;
    }
    case type_uint64_t:
    {
        uint64_t tmpVal = value.toULongLong();
        m_MethodRawData.resize(8);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint64_t));
        break;
    }
    case type_int64_t:
    {
        int64_t tmpVal = value.toLongLong();
        m_MethodRawData.resize(8);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int64_t));
        break;
    }
    case type_float:
    {
        float tmpVal = value.toFloat();
        m_MethodRawData.resize(sizeof(float));
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(float));
        break;
    }
    case type_double:
    {
        double tmpVal = value.toDouble();
        m_MethodRawData.resize(sizeof(double));
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(double));
        break;
    }
    // case string_type:
    // {
    //     QString tmpval=value.toString();
    //     QByteArray tmpByteArray=tmpval.toUtf8();
    //     m_MethodRawData.clear();
    //     m_MethodRawData.resize(tmpByteArray.size());
    //     for(auto &byte:tmpByteArray)
    //     {
    //         m_MethodRawData.push_back(byte);
    //     }
    // }
    default:
    {
        break;
    }
    }
    m_MethodRawData = convertToBigEndian(m_MethodRawData);
}

void MethodItem::setDataExt(const QVariant &value)
{
    if(m_CppPtr == nullptr) return;
    if(m_CppPtr->categry != STRING) return;
    QString valueStr = value.toString();
    QByteArray byteArray = valueStr.toUtf8();
    FieldRawDataType result(byteArray.begin(), byteArray.end());
    m_MethodRawData.clear();
    m_MethodRawData.insert(m_MethodRawData.begin(), result.begin(), result.end());
}

QVariant MethodItem::getDataExt(const std::shared_ptr<Cpp> &cppPtr)
{
    // 获取phyvalue
    auto tmpFieldRawData=convertToLittleEndian(m_MethodRawData);
    auto dataType=cppPtr->type;

    switch (dataType)
    {
    case type_bool:
    {
        bool phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_uint8_t:
    {
        uint8_t phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_int8_t:
    {
        int8_t phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_uint16_t:
    {
        uint16_t phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_int16_t:
    {
        int16_t phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_uint32_t:
    {
        uint32_t phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_int32_t:
    {
        int32_t phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_uint64_t:
    {
        uint64_t phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_int64_t:
    {
        int64_t phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_float:
    {
        float phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    case type_double:
    {
        double phyvalue;
        memcpy(&phyvalue,tmpFieldRawData.data(),sizeof(phyvalue));
        return phyvalue;
        break;
    }
    // case string_type:
    // {
    //     return valueConvertString();
    // }
    default:
    {
        break;
    }
    }
    return QVariant();
}

void MethodItem::popChildItem()
{
    delete m_childItems.takeAt(m_childItems.size() - 1);
}

QVariant MethodItem::valueConvert()
{
    auto compumethod=m_CppPtr->computhed;
    if(compumethod)
    {
        auto comuType=compumethod->category;
        switch (m_CppPtr->type)
        {
        case type_bool:
        {
            bool tmpVal=getDataExt(m_CppPtr).toBool();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_uint8_t:
        {
            uint8_t tmpVal=getDataExt(m_CppPtr).toUInt();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_int8_t:
        {
            int8_t tmpVal=getDataExt(m_CppPtr).toInt();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_uint16_t:
        {
            uint16_t tmpVal=getDataExt(m_CppPtr).toUInt();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_int16_t:
        {
            int16_t tmpVal=getDataExt(m_CppPtr).toInt();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_uint32_t:
        {
            uint32_t tmpVal=getDataExt(m_CppPtr).toUInt();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_int32_t:
        {
            int32_t tmpVal=getDataExt(m_CppPtr).toInt();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_uint64_t:
        {
            uint64_t tmpVal=getDataExt(m_CppPtr).toULongLong();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_int64_t:
        {
            int64_t tmpVal=getDataExt(m_CppPtr).toLongLong();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_float:
        {
            float tmpVal=getDataExt(m_CppPtr).toFloat();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        case type_double:
        {
            double tmpVal=getDataExt(m_CppPtr).toDouble();
            if(comuType==TextTable_Type)
                return compumethod->getTextableText(tmpVal).data();
            return tmpVal;
        }
        // case string_type:
        // {
        //     QString tmpVal=getDataExt(m_CppPtr).toString();
        //     return tmpVal;
        //     break;
        // }
        default:
        {
            break;
        }
        }
    }
    else
    {
        switch (m_CppPtr->type)
        {
        case type_bool:
        {
            bool tmpVal=getDataExt(m_CppPtr).toBool();
            return tmpVal;
        }
        case type_uint8_t:
        {
            uint8_t tmpVal=getDataExt(m_CppPtr).toUInt();
            return tmpVal;
        }
        case type_int8_t:
        {
            int8_t tmpVal=getDataExt(m_CppPtr).toInt();
            return tmpVal;
        }
        case type_uint16_t:
        {
            uint16_t tmpVal=getDataExt(m_CppPtr).toUInt();
            return tmpVal;
        }
        case type_int16_t:
        {
            int16_t tmpVal=getDataExt(m_CppPtr).toInt();
            return tmpVal;
        }
        case type_uint32_t:
        {
            uint32_t tmpVal=getDataExt(m_CppPtr).toUInt();
            return tmpVal;
        }
        case type_int32_t:
        {
            int32_t tmpVal=getDataExt(m_CppPtr).toInt();
            return tmpVal;
        }
        case type_uint64_t:
        {
            uint64_t tmpVal=getDataExt(m_CppPtr).toULongLong();
            return tmpVal;
        }
        case type_int64_t:
        {
            int64_t tmpVal=getDataExt(m_CppPtr).toLongLong();
            return tmpVal;
        }
        case type_float:
        {
            float tmpVal=getDataExt(m_CppPtr).toFloat();
            return tmpVal;
        }
        case type_double:
        {
            double tmpVal=getDataExt(m_CppPtr).toDouble();
            return tmpVal;
        }
        // case string_type:
        // {
        //     QString tmpVal=getDataExt(m_CppPtr).toString();
        //     return tmpVal;
        //     break;
        // }
        default:
        {
            break;
        }
        }
    }
    return QVariant();
}

QString MethodItem::valueConvertString()
{
    QString retStr;
    for(auto &data : m_MethodRawData)
    {
        retStr.append(QChar(data));
    }
    return retStr;
}

QString MethodItem::getTypeStr(DataType type)
{
    switch (type)
    {
    case type_bool:
        return "bool";
    case type_uint8_t:
        return "uint8";
    case type_int8_t:
        return "int8";
    case type_uint16_t:
        return "uint16";
    case type_int16_t:
        return "int16";
    case type_uint32_t:
        return "uint32";
    case type_int32_t:
        return "int32";
    case type_uint64_t:
        return "uint64";
    case type_int64_t:
        return "int64";
    case type_float:
        return "float";
    // case string_type:
    //     return "string";
    case type_double:
        return "double";
    default:
        return "unknow";
    }
}

void MethodItem::getRawData(FieldRawDataType &rawData)
{
    if(m_methodItemType==STRUCTURE_ROOT)
    {
        int itemSize=0;
        for(auto childItem:m_childItems)
        {
            FieldRawDataType tmpData;
            auto fieldItemType=childItem->getItemType();
            switch (fieldItemType)
            {
            case STRUCTURE_IN_STRUCTURE:
            case STRUCTURE_IN_ARRAY:
            case STRUCTURE_IN_VECTOR:
            {
                itemSize+=getRawDataInStructure(childItem, tmpData);
                itemSize+=4;
                break;
            }
            case VECTOR_IN_STRUCTURE:
            case VECTOR_IN_ARRAY:
            case VECTOR_IN_VECTOR:
            case VECTOR_ELE1:
            {
                itemSize+=getRawDataInVector(childItem, tmpData);
                itemSize+=4;
                break;
            }
            case ARRAY_IN_STRUCTURE:
            case ARRAY_IN_ARRAY:
            case ARRAY_IN_VECTOR:
            {
                itemSize+=getRawDataInArray(childItem, tmpData);
                itemSize+=4;
                break;
            }
            case TYPEREFERENCE_IN_STRUCTURE:
            case TYPEREFERENCE_IN_ARRAY:
            case TYPEREFERENCE_IN_VECTOR:
            {
                itemSize+=getRawDataInTypeReference(childItem, tmpData);
                break;
            }
            case STRING_IN_STRUCTURE:
            case STRING_IN_ARRAY:
            case STRING_IN_VECTOR:
            {
                itemSize+=getRawDataInString(childItem, tmpData);
                itemSize+=4;
                break;
            }
            default:
            {
                break;
            }
            }
            rawData.insert(rawData.end(),tmpData.begin(),tmpData.end());
        }
        FieldRawDataType lengthRawData;
        lengthRawData.resize(4);
        memcpy(lengthRawData.data(),&itemSize,sizeof(int));
        lengthRawData=convertToBigEndian(lengthRawData);
        rawData.insert(rawData.begin(),lengthRawData.begin(),lengthRawData.end());
    }
    if(m_methodItemType==STRING_ROOT)
    {
        FieldRawDataType fieldRawData=this->getFieldRawData();
        rawData.insert(rawData.end(),fieldRawData.begin(),fieldRawData.end());
        FieldRawDataType lengthRawData;
        int strLen=fieldRawData.size();
        lengthRawData.resize(4);
        memcpy(lengthRawData.data(),&strLen,sizeof(int));
        lengthRawData=convertToBigEndian(lengthRawData);
        rawData.insert(rawData.begin(),lengthRawData.begin(), lengthRawData.end());
        return;
    }
    if(m_methodItemType==VECTOR_ROOT||m_methodItemType==ARRAY_ROOT)
    {
        auto childItems=m_childItems.at(0)->getChildItems();
        int itemSize=0;
        for(auto &childItem:childItems)
        {
            FieldRawDataType tmpData;
            auto fieldItemType=childItem->getItemType();
            switch (fieldItemType)
            {
            case STRUCTURE_IN_STRUCTURE:
            case STRUCTURE_IN_ARRAY:
            case STRUCTURE_IN_VECTOR:
            {
                itemSize+=getRawDataInStructure(childItem, tmpData);
                itemSize+=4;
                break;
            }
            case VECTOR_IN_STRUCTURE:
            case VECTOR_IN_ARRAY:
            case VECTOR_IN_VECTOR:
            {
                itemSize+=getRawDataInVector(childItem, tmpData);
                itemSize+=4;
                break;
            }
            case ARRAY_IN_STRUCTURE:
            case ARRAY_IN_ARRAY:
            case ARRAY_IN_VECTOR:
            {
                itemSize+=getRawDataInArray(childItem, tmpData);
                itemSize+=4;
                break;
            }
            case TYPEREFERENCE_IN_STRUCTURE:
            case TYPEREFERENCE_IN_ARRAY:
            case TYPEREFERENCE_IN_VECTOR:
            {
                itemSize+=getRawDataInTypeReference(childItem, tmpData);
                break;
            }
            default:
            {
                break;
            }
            }
            rawData.insert(rawData.end(),tmpData.begin(),tmpData.end());
        }
        FieldRawDataType lengthRawData;
        lengthRawData.resize(4);
        memcpy(lengthRawData.data(),&itemSize,sizeof(int));
        lengthRawData=convertToBigEndian(lengthRawData);
        rawData.insert(rawData.begin(),lengthRawData.begin(),lengthRawData.end());
    }
    if(m_methodItemType==TYPEREFERENCE_ROOT)
    {
        getRawDataInTypeReference(this, rawData);
    }
}

int MethodItem::getRawDataInStructure(MethodItem *item, FieldRawDataType &rawData)
{
    int itemSize = 0;
    FieldRawDataType tmpData;
    auto childs = item->getChildItems();
    for(auto childItem : childs)
    {
        auto fieldItemType = childItem->getItemType();
        switch (fieldItemType)
        {
        case STRUCTURE_IN_STRUCTURE:
        {
            itemSize += getRawDataInStructure(childItem, tmpData);
            itemSize += 4;
            break;
        }
        case TYPEREFERENCE_IN_STRUCTURE:
        {
            itemSize += getRawDataInTypeReference(childItem, tmpData);
            break;
        }
        case VECTOR_IN_STRUCTURE:
        {
            itemSize += getRawDataInVector(childItem, tmpData);
            itemSize += 4;
            break;
        }
        case ARRAY_IN_STRUCTURE:
        {
            itemSize += getRawDataInArray(childItem, tmpData);
            itemSize += 4;
            break;
        }
        case STRING_IN_STRUCTURE:
        {
            itemSize += getRawDataInString(childItem, tmpData);
            itemSize += 4;
            break;
        }
        default:
            break;
        }
    }
    FieldRawDataType sizeRawData;
    sizeRawData.resize(4);
    memcpy(sizeRawData.data(), &itemSize, sizeof(itemSize));
    sizeRawData = convertToBigEndian(sizeRawData);
    tmpData.insert(tmpData.begin(), sizeRawData.begin(), sizeRawData.end());
    rawData.insert(rawData.begin(), tmpData.begin(), tmpData.end());
    return itemSize;
}

int MethodItem::getRawDataInTypeReference(MethodItem *item, FieldRawDataType &rawData)
{
    FieldRawDataType fieldRawData = item->getFieldRawData();
    rawData.insert(rawData.end(), fieldRawData.begin(), fieldRawData.end());
    return fieldRawData.size();
}

int MethodItem::getRawDataInVector(MethodItem *item, FieldRawDataType &rawData)
{
    int itemSize = 0;
    auto childs = item->getChildItems();
    for(auto child : childs)
    {
        auto vecChilds = child->getChildItems();
        for(auto vecChildItem : vecChilds)
        {
            FieldRawDataType tmpRawData;
            auto fieldItemType = vecChildItem->getItemType();
            switch (fieldItemType)
            {
            case STRUCTURE_IN_VECTOR:
            {
                itemSize += getRawDataInStructure(vecChildItem, tmpRawData);
                itemSize += 4;
                break;
            }
            case ARRAY_IN_VECTOR:
            {
                itemSize += getRawDataInArray(vecChildItem, tmpRawData);
                itemSize += 4;
                break;
            }
            case TYPEREFERENCE_IN_VECTOR:
            {
                itemSize += getRawDataInTypeReference(vecChildItem, tmpRawData);
                break;
            }
            case VECTOR_IN_VECTOR:
            {
                itemSize += getRawDataInVector(vecChildItem, tmpRawData);
                itemSize += 4;
                break;
            }
            case STRING_IN_VECTOR:
            {
                itemSize += getRawDataInString(vecChildItem, tmpRawData);
                itemSize += 4;
                break;
            }
            default:
                break;
            }
            rawData.insert(rawData.end(), tmpRawData.begin(), tmpRawData.end());
        }
    }
    FieldRawDataType sizeRawData;
    sizeRawData.resize(4);
    memcpy(sizeRawData.data(), &itemSize, sizeof(itemSize));
    sizeRawData = convertToBigEndian(sizeRawData);
    rawData.insert(rawData.begin(), sizeRawData.begin(), sizeRawData.end());
    return itemSize;
}

int MethodItem::getRawDataInArray(MethodItem *item, FieldRawDataType &rawData)
{
    auto childs = item->getChildItems();
    FieldRawDataType tmpData;
    int itemSize = 0;
    for(auto child : childs)
    {
        auto vecChilds = child->getChildItems();
        for(auto vecChildItem : vecChilds)
        {
            auto fieldItemType = vecChildItem->getItemType();
            switch (fieldItemType)
            {
            case STRUCTURE_IN_ARRAY:
            {
                itemSize += getRawDataInStructure(vecChildItem, tmpData);
                itemSize += 4;
                break;
            }
            case ARRAY_IN_ARRAY:
            {
                itemSize += getRawDataInArray(vecChildItem, tmpData);
                itemSize += 4;
                break;
            }
            case TYPEREFERENCE_IN_ARRAY:
            {
                itemSize += getRawDataInTypeReference(vecChildItem, tmpData);
                break;
            }
            case VECTOR_IN_ARRAY:
            {
                itemSize += getRawDataInVector(vecChildItem, tmpData);
                itemSize += 4;
                break;
            }
            case STRING_IN_ARRAY:
            {
                itemSize += getRawDataInString(vecChildItem, tmpData);
                itemSize += 4;
                break;
            }
            default:
                break;
            }
        }
    }
    FieldRawDataType sizeRawData;
    sizeRawData.resize(4);
    memcpy(sizeRawData.data(), &itemSize, sizeof(itemSize));
    sizeRawData = convertToBigEndian(sizeRawData);
    tmpData.insert(tmpData.begin(), sizeRawData.begin(), sizeRawData.end());
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    return itemSize;
}

int MethodItem::getRawDataInString(MethodItem *item, FieldRawDataType &rawData)
{
    FieldRawDataType fieldRawData = item->getFieldRawData();
    int strSize = fieldRawData.size();
    FieldRawDataType sizeData;
    sizeData.resize(4);
    memcpy(sizeData.data(),&strSize,sizeof(int));
    sizeData = convertToBigEndian(sizeData);
    fieldRawData.insert(fieldRawData.begin(), sizeData.begin(), sizeData.end());
    rawData.insert(rawData.end(), fieldRawData.begin(), fieldRawData.end());
    return strSize;
}


