#include "SystemVariable.h"

const VariableDataTypes SystemVariable::sm_dataTypeList;

SystemVariable::SystemVariable()
{

}

SystemVariable::SystemVariable(const QString &variableName,
                               const QString &dataType,
                               const SystemVariableData &value,
                               const SystemVariableData &min,
                               const SystemVariableData &max,
                               const QString &location
                               ):
    m_variableName{variableName},
    m_dataType{dataType},
    m_value{value},
    m_min{min},
    m_max{max},
    m_location{location}
{

}

SystemVariable::~SystemVariable()
{
}

QString SystemVariable::getVariableName() const
{
    return m_variableName;
}

QString SystemVariable::getLocation() const
{
    return m_location;
}

void SystemVariable::setLocation(const QString &location)
{
    m_location=location;
}

void SystemVariable::setVariableName(const QString &variableName)
{
    m_variableName = variableName;
}

QString SystemVariable::getDataTypeStr() const
{
    return m_dataType;
}

void SystemVariable::setDataType(const QString &dataType)
{
    m_dataType=dataType;
}

SystemVariableData SystemVariable::min() const
{
    return m_min;
}

void SystemVariable::setMin(const SystemVariableData &min)
{
    m_min=min;
}

SystemVariableData SystemVariable::max() const
{
    return m_max;
}

void SystemVariable::setMax(const SystemVariableData &max)
{
    m_max=max;
}

SystemVariableData SystemVariable::value() const
{
    return m_value;
}

void SystemVariable::setValue(const SystemVariableData &value)
{
    m_value=value;
}


QStringList VariableDataTypes::getAllDataTypes() const
{
    return QStringList{}<<m_uint64<<m_int64<<m_double64<<m_string<<m_bool;
}

