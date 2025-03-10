#pragma once
#include<QString>

class SysVar
{
public:
    explicit SysVar(QString name);
    double value() const
    {
        return m_value;
    }

    void setValue(double value)
    {
        qWarning("Floating point comparison needs context sanity check");
        if (qFuzzyCompare(m_value, value))
            return;
        m_value = value;
    }

    QString m_name{"Variable"};
    QString m_type{"Double64"};
    double m_initialValue{0};
    double m_min{0};
    double m_max{99};
    QString m_location{"Configuration"};

private:
    double m_value{55};
};

