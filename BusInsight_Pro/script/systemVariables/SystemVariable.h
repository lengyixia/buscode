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
    static const QString m_uint64;
    static const QString m_int64;
    static const QString m_double64;
    static const QString m_string;
    static const QString m_bool;
    static QStringList getAllDataTypes();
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
                            const QString &location
                            );
    ~SystemVariable();

    QString name() const;
    void setName(const QString &variableName);
    QString dataType()const;
    void setDataType(const QString &dataType);
    const SystemVariableData &min() const;
    SystemVariableData &setMin();//从返回的引用值设置
    const SystemVariableData &max() const;
    SystemVariableData &setMax();
    const SystemVariableData &value() const;
    SystemVariableData& setValue();
    QString location()const;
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

