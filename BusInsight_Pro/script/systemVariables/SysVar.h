#pragma once
#include<QString>
#include<QDebug>
#include<QMetaType>

class PanelWidgetBase;
class SysVar
{
public:
    explicit SysVar(){};
    explicit SysVar(const QString &name);
    explicit SysVar(const SysVar &rHand);
    QVariant value() const;
    void setValue(const QVariant &value);

    QString m_name{"Variable"};
    QString m_type{"Double64"};
    double m_initialValue{0};
    double m_min{0};
    double m_max{99};
    QString m_location{"Configuration"};
    QList<PanelWidgetBase*> m_displayComponentList;

private:
    QVariant m_value{55};
};
Q_DECLARE_METATYPE(SysVar)
Q_DECLARE_METATYPE(SysVar*)
