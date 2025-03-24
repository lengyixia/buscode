#pragma once
#include<QString>
#include<QDebug>
#include<QMetaType>
#include<QMap>

class PanelWidgetBase;
class SysVar
{
public:
    explicit SysVar(){};
    explicit SysVar(const QString &name);
    explicit SysVar(const SysVar &rHand);
    QVariant value() const;
    void setValue(const QVariant &value);
    int type();
    QString typeStr();
    static QString varValueStr(const QVariant &var);

    QString m_name{"Variable"};
    QVariant m_initialValue{0};
    QVariant m_min{0};
    QVariant m_max{99};
    QString m_location{"Configuration"};
    QList<PanelWidgetBase*> m_displayComponentList;

private:
    QVariant m_value{5.5};
    static const QMap<QVariant::Type,int>  m_metaTypeToIntMapping;
    static const QMap<QVariant::Type,QString>  m_metaTypeToStrMapping;
};
Q_DECLARE_METATYPE(SysVar)
Q_DECLARE_METATYPE(SysVar*)
