#pragma once
#include<QString>
#include<QDebug>

class SysVar
{
public:
    explicit SysVar(QString name);
    double value() const
    {
        return m_value;
    }

    void setValue(double value);


    QString m_name{"Variable"};
    QString m_type{"Double64"};
    double m_initialValue{0};
    double m_min{0};
    double m_max{99};
    QString m_location{"Configuration"};

private:
    double m_value{55};
};

