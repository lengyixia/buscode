#include "SystemVariable.h"
const VariableDataTypes SystemVariable::sm_dataTypeList;
const QString VariableDataTypes::m_uint64{"UInt64"};
const QString VariableDataTypes::m_int64{"Int64"};
const QString VariableDataTypes::m_double64{"Double64"};
const QString VariableDataTypes::m_string{"String"};
const QString VariableDataTypes::m_bool{"Bool"};

SystemVariable::SystemVariable()
{

}

SystemVariable::SystemVariable(const QString &variableName,
                               const QString &dataType,
                               const QString &location):
    m_variableName{variableName},
    m_dataType{dataType},
    m_location{location}
{

}

SystemVariable::~SystemVariable()
{
}

QString SystemVariable::name() const
{
    return m_variableName;
}

QString SystemVariable::location() const
{
    return m_location;
}

void SystemVariable::setLocation(const QString &location)
{
    m_location=location;
}

void SystemVariable::setName(const QString &variableName)
{
    m_variableName = variableName;
}

QString SystemVariable::dataType() const
{
    return m_dataType;
}

void SystemVariable::setDataType(const QString &dataType)
{
    m_dataType=dataType;
}

const SystemVariableData &SystemVariable::min() const
{
    return m_min;
}

SystemVariableData &SystemVariable::setMin()
{
    return m_min;
}

const SystemVariableData &SystemVariable::max() const
{
    return m_max;
}

SystemVariableData &SystemVariable::setMax()
{
    return m_max;
}

const SystemVariableData &SystemVariable::value() const
{
    return m_value;
}

SystemVariableData &SystemVariable::setValue()
{
    return m_value;
}


QStringList VariableDataTypes::getAllDataTypes()
{
    return QStringList{}<<m_uint64<<m_int64<<m_double64<<m_string<<m_bool;
}

