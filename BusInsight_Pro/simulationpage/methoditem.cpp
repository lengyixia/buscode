#include "methoditem.h"

MethodItem::MethodItem(SomeipItemType methodItemType, const std::shared_ptr<MethodInfo> &methodPtr, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , m_MethodPtr(methodPtr)
    , p_ParentItem(pItem)
{

}

MethodItem::MethodItem(SomeipItemType methodItemType, const std::shared_ptr<Cpp> &cppPtr, const QString &argumentName, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , m_CppPtr(cppPtr)
    , p_ParentItem(pItem)
    , m_argumentName(argumentName)
{
    if(cppPtr->categry == TYPE_REFERENCE)
    {
        setDataExt(cppPtr);
    }
}

MethodItem::MethodItem(SomeipItemType methodItemType, const std::shared_ptr<Cpp> &cppPtr, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , m_CppPtr(cppPtr)
    , p_ParentItem(pItem)
{
    setDataExt(cppPtr);
}

MethodItem::MethodItem(SomeipItemType methodItemType, const std::shared_ptr<Cpp> &cppPtr, const FieldRawDataType &rawData, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , m_CppPtr(cppPtr)
    , p_ParentItem(pItem)
{
    m_MethodRawData.resize(rawData.size());
    memcpy(m_MethodRawData.data(), rawData.data(), m_MethodRawData.size());
}

MethodItem::MethodItem(SomeipItemType methodItemType, MethodItem *pItem)
    : m_methodItemType(methodItemType)
    , p_ParentItem(pItem)
{

}

MethodItem::~MethodItem()
{

}

void MethodItem::appendChild(MethodItem *child)
{
    child->m_row  = m_childItems.size();
    m_childItems.append(child);
}


void MethodItem::insertChild(MethodItem *child, int row)
{
    child->m_row  = row;
    m_childItems.insert(row,child);
}

void MethodItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void MethodItem::removeChilds(int position, int count)
{
    if(position < 0 || position + count > m_childItems.size()) return;
    for(int i =0;i<count;++i)
        delete m_childItems.takeAt(position);
}

QVariant MethodItem::data(int column)
{
    switch (m_methodItemType)
    {
    case TYPEREFERENCE_ROOT:
    {
        switch (column)
        {
        case 0:
            return "Value " + QString("(") + getTypeStr(m_CppPtr->type) + QString(")");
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
            return "Value " + QString("(") + getTypeStr(m_CppPtr->type) + QString(")");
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
            return m_CppPtr->structEleName.data() + QString(" ") + QString("(") + getTypeStr(m_CppPtr->type) + QString(")");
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
            return m_CppPtr->structEleName.data();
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
            return m_CppPtr->structEleName.data();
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
            return m_CppPtr->structEleName.data();
        case 1:
            return m_CppPtr->shortName.data() + QString("[%1]").arg(m_CppPtr->subElements->size());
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
            return m_CppPtr->structEleName.data() + QString("{min=0,max=%1}").arg(m_CppPtr->vectorMaxSize);
        case 1:
            return m_CppPtr->shortName.data() + QString("[%1]").arg(m_CppPtr->arraySize);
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
            return "Values" + QString("{min=0,max=%1}").arg(m_CppPtr->vectorMaxSize);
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
            return QString("Item[%1]").arg(m_row) + QString(" ") + QString("(") + getTypeStr(m_CppPtr->type) + QString(")");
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
            return m_CppPtr->shortName.data() + QString("[%1]").arg(m_CppPtr->subElements->size());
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
            return m_CppPtr->shortName.data() + QString("[%1]").arg(m_CppPtr->vectorMaxSize);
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
            return "Values" + QString("{min=0,max=%1}").arg(m_CppPtr->arraySize);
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
            return QString("Item[%1]").arg(m_row) + QString(" ") + QString("(") + getTypeStr(m_CppPtr->type) + QString(")");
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
            return m_CppPtr->shortName.data() + QString("[%1]").arg(m_CppPtr->subElements->size());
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
            return m_CppPtr->shortName.data() + QString("[%1]").arg(m_CppPtr->subElements->size());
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
            return m_argumentName;
        case 1:
        {
            return "IN";
        }
        default:
            return QVariant();
        }
    }
    case METHOD_ARGUMENT_OUT:
    {
        switch (column)
        {
        case 0:
            return m_argumentName;
        case 1:
        {
            return "OUT";
        }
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
    if(column != 1) return;
    switch (this->m_methodItemType)
    {
    case VECTOR_ELE1:
    {
        if(value.toInt() > m_CppPtr->vectorMaxSize)
        {
            m_CppPtr->vectorSize = m_CppPtr->vectorMaxSize;
        }
        else
        {
            m_CppPtr->vectorSize = value.toInt();
        }
        break;
    }
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        setDataExt(m_CppPtr, value);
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

void MethodItem::setDataExt(const std::shared_ptr<Cpp> &cppPtr)
{
    if(cppPtr == nullptr) return;
    auto compuMethod = cppPtr->computhed;
    if(compuMethod == nullptr) return;
    auto compuCategory = compuMethod->category;
    memset(m_MethodRawData.data(), 0, m_MethodRawData.size());
    if(compuCategory == Linear_Type || compuCategory == Identical_Type)
    {
        auto dataType = cppPtr->type;
        switch (dataType)
        {
        case bool_type:
        {
            bool tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(1);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(bool));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(1);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint8_t));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(1);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int8_t));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(2);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint16_t));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(2);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int16_t));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(4);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint32_t));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(4);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int32_t));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(8);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint64_t));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(8);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int64_t));
            break;
        }
        case float_type:
        {
            float tmpVal = cppPtr->currntValue;
            m_MethodRawData.resize(sizeof(float));
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(float));
            break;
        }
        case double_type:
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
        case bool_type:
        {
            bool tmpVal = compuVal;
            m_MethodRawData.resize(1);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(bool));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = compuVal;
            m_MethodRawData.resize(1);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint8_t));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = compuVal;
            m_MethodRawData.resize(1);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int8_t));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = compuVal;
            m_MethodRawData.resize(2);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint16_t));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = compuVal;
            m_MethodRawData.resize(2);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int16_t));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = compuVal;
            m_MethodRawData.resize(4);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint32_t));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = compuVal;
            m_MethodRawData.resize(4);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int32_t));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = compuVal;
            m_MethodRawData.resize(8);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint64_t));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = compuVal;
            m_MethodRawData.resize(8);
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int64_t));
            break;
        }
        case float_type:
        {
            float tmpVal = compuVal;
            m_MethodRawData.resize(sizeof(float));
            memcpy(m_MethodRawData.data(), &tmpVal, sizeof(float));
            break;
        }
        case double_type:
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

    m_MethodRawData = convertToBigEndian(m_MethodRawData);
}

void MethodItem::setDataExt(const std::shared_ptr<Cpp> &cppPtr, const QVariant &value)
{
    if(cppPtr == nullptr) return;
    memset(m_MethodRawData.data(), 0, m_MethodRawData.size());
    auto dataType = cppPtr->type;
    switch (dataType)
    {
    case bool_type:
    {
        bool tmpVal = value.toBool();
        m_MethodRawData.resize(1);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(bool));
        break;
    }
    case uint8_t_type:
    {
        uint8_t tmpVal = value.toUInt();
        m_MethodRawData.resize(1);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint8_t));
        break;
    }
    case int8_t_type:
    {
        int8_t tmpVal = value.toInt();
        m_MethodRawData.resize(1);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int8_t));
        break;
    }
    case uint16_t_type:
    {
        uint16_t tmpVal = value.toUInt();
        m_MethodRawData.resize(2);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint16_t));
        break;
    }
    case int16_t_type:
    {
        int16_t tmpVal = value.toInt();
        m_MethodRawData.resize(2);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int16_t));
        break;
    }
    case uint32_t_type:
    {
        uint32_t tmpVal = value.toUInt();
        m_MethodRawData.resize(4);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint32_t));
        break;
    }
    case int32_t_type:
    {
        int32_t tmpVal = value.toInt();
        m_MethodRawData.resize(4);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int32_t));
        break;
    }
    case uint64_t_type:
    {
        uint64_t tmpVal = value.toULongLong();
        m_MethodRawData.resize(8);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(uint64_t));
        break;
    }
    case int64_t_type:
    {
        int64_t tmpVal = value.toLongLong();
        m_MethodRawData.resize(8);
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(int64_t));
        break;
    }
    case float_type:
    {
        float tmpVal = value.toFloat();
        m_MethodRawData.resize(sizeof(float));
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(float));
        break;
    }
    case double_type:
    {
        double tmpVal = value.toDouble();
        m_MethodRawData.resize(sizeof(double));
        memcpy(m_MethodRawData.data(), &tmpVal, sizeof(double));
        break;
    }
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
    auto tmpFieldRawData = convertToLittleEndian(m_MethodRawData);
    auto dataType = cppPtr->type;
    switch (dataType)
    {
    case bool_type:
    {
        bool tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(bool));
        return tmpVal;
        break;
    }
    case uint8_t_type:
    {
        uint8_t tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(uint8_t));
        return tmpVal;
        break;
    }
    case int8_t_type:
    {
        int8_t tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(int8_t));
        return tmpVal;
        break;
    }
    case uint16_t_type:
    {
        uint16_t tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(uint16_t));
        return tmpVal;
        break;
    }
    case int16_t_type:
    {
        int16_t tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(int16_t));
        return tmpVal;
        break;
    }
    case uint32_t_type:
    {
        uint32_t tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(uint32_t));
        return tmpVal;
        break;
    }
    case int32_t_type:
    {
        int32_t tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(int32_t));
        return tmpVal;
        break;
    }
    case uint64_t_type:
    {
        uint64_t tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(uint64_t));
        return tmpVal;
        break;
    }
    case int64_t_type:
    {
        int64_t tmpVal = cppPtr->currntValue;
        m_MethodRawData.resize(8);
        memcpy(tmpFieldRawData.data(), &tmpVal, sizeof(int64_t));
        return tmpVal;
        break;
    }
    case float_type:
    {
        float tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(float));
        return tmpVal;
        break;
    }
    case double_type:
    {
        double tmpVal;
        memcpy(&tmpVal, tmpFieldRawData.data(), sizeof(double));
        return tmpVal;
        break;
    }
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
    auto tmpVal = getDataExt(m_CppPtr);
    auto compuMethod = m_CppPtr->computhed;
    auto compuMethodType = compuMethod->category;
    if(compuMethodType == Identical_Type)
    {
        return tmpVal;
    }
    if(compuMethod == nullptr) return QVariant();
    return compuMethod->rawToPhyString(tmpVal.toLongLong()).data();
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

QString MethodItem::getTypeStr(Type type)
{
    switch (type)
    {
    case bool_type:
        return "bool";
    case uint8_t_type:
        return "uint8";
    case int8_t_type:
        return "int8";
    case uint16_t_type:
        return "uint16";
    case int16_t_type:
        return "int16";
    case uint32_t_type:
        return "uint32";
    case int32_t_type:
        return "int32";
    case uint64_t_type:
        return "uint64";
    case int64_t_type:
        return "int64";
    case float_type:
        return "float";
    case string_type:
        return "string";
    case double_type:
        return "double";
    default:
        return "unknow";
    }
}




