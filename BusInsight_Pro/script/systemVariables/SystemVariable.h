#pragma once
#include<QString>
#include<QStringList>

//enum class VariableDataType:int
//{
//    Int64=0,
//    UInt64,
//    Double64,
//    String,
//    Bool
//};

struct VariableDataTypes
{
    const QString m_uint64{"UInt64"};
    const QString m_int64{"Int64"};
    const QString m_double64{"Double64"};
    const QString m_string{"String"};
    const QString m_bool{"Bool"};
    QStringList getAllDataTypes()const;
};

struct SystemVariableData
{
    qint64 m_int64{0};
    quint64 m_uint64{0};
    double m_double64{0};
    QString m_string;
    bool m_bool{false};
    QString m_type{"Int64"};
};

class SystemVariable
{
public:
    explicit SystemVariable();
    explicit SystemVariable(const QString &variableName,
                            const QString &dataType,
                            const SystemVariableData &value,
                            const SystemVariableData &min,
                            const SystemVariableData &max,
                            const QString &location
                            );
    ~SystemVariable();
    QString getVariableName() const;
    void setVariableName(const QString &variableName);
    QString getDataTypeStr()const;
    void setDataType(const QString &dataType);
    SystemVariableData min()const;
    void setMin(const SystemVariableData &min);
    SystemVariableData max()const;
    void setMax(const SystemVariableData &max);
    SystemVariableData value() const;
    void setValue(const SystemVariableData &value);
    QString getLocation()const;
    void setLocation(const QString &location);

    static const VariableDataTypes sm_dataTypeList;

private:
    QString m_variableName;
    QString m_dataType{sm_dataTypeList.m_int64};
    SystemVariableData m_value;
    SystemVariableData m_min;
    SystemVariableData m_max;
    QString m_location;

};

