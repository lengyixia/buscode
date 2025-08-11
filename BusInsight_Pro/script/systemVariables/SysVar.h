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
    const QVariant &value() const;
    void setValue(const QVariant &value, PanelWidgetBase *pcontrol=nullptr);
    void setValueAndType(const QVariant &value);
    void setInitialValue(const QVariant &newValue);
    const QVariant &initialValue()const;
    int type();
    QString typeStr();
    static QString varValueStr(const QVariant &var);
    static QVariant strVarToVar(const QVariant &sourceVar,const int &targetType);
    void addComponentByName(const QStringList &componentNameList);
    PanelWidgetBase *getBelongControl() const;

    QString m_name{"Variable"};
    QVariant m_min{0};
    QVariant m_max{100};
    QString m_location{"Configuration"};
    QList<PanelWidgetBase*> m_displayComponentList;
    QList<QPair<QString,double>> m_discreteMapping;

private:
    QVariant m_value{0.0};
    QVariant m_initialValue{0};
    static const QMap<QVariant::Type,int>  m_varTypeToIntMapping;
    static const QMap<QVariant::Type,QString>  m_varTypeToStrMapping;
    PanelWidgetBase *p_belongControl=nullptr;
};
Q_DECLARE_METATYPE(SysVar)
Q_DECLARE_METATYPE(SysVar*)
