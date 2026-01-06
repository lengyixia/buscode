#include "SysVar.h"
#include "bscore.h"
#include "appsingleton.h"
#include "PanelWidgetBase.h"
#include <QPair>

const QMap<QVariant::Type,int> SysVar::m_varTypeToIntMapping
{
    std::pair<QVariant::Type,int>(QVariant::Type::Bool,0),
            std::pair<QVariant::Type,int>(QVariant::Type::Int,1),
            std::pair<QVariant::Type,int>(QVariant::Type::UInt,2),
            std::pair<QVariant::Type,int>(QVariant::Type::LongLong,3),
            std::pair<QVariant::Type,int>(QVariant::Type::ULongLong,4),
            std::pair<QVariant::Type,int>(QVariant::Type::Double,5),
            std::pair<QVariant::Type,int>(QVariant::Type::String,6)
};

const QMap<QVariant::Type,QString> SysVar::m_varTypeToStrMapping
{
    std::pair<QVariant::Type,QString>(QVariant::Type::Bool,"Bool"),
            std::pair<QVariant::Type,QString>(QVariant::Type::Int,"Int32"),
            std::pair<QVariant::Type,QString>(QVariant::Type::UInt,"UInt32"),
            std::pair<QVariant::Type,QString>(QVariant::Type::LongLong,"Int64"),
            std::pair<QVariant::Type,QString>(QVariant::Type::ULongLong,"UInt64"),
            std::pair<QVariant::Type,QString>(QVariant::Type::Double,"Double64"),
            std::pair<QVariant::Type,QString>(QVariant::Type::String,"String")
};

SysVar::SysVar(const QString &name):m_name{name}
{
}

SysVar::SysVar(const SysVar &rHand)
{
    m_name=rHand.m_name;
    m_initialValue=rHand.m_initialValue;
    m_min=rHand.m_min;
    m_max=rHand.m_max;
    m_location=rHand.m_location;
    setValueAndType(rHand.value());
    m_discreteMapping=rHand.m_discreteMapping;
}

const QVariant &SysVar::value() const
{
    return m_value;
}

void SysVar::setValue(const QVariant &value, PanelWidgetBase *pcontrol)
{
    p_belongControl=pcontrol;
    switch ((int)m_value.type())
    {
    case QVariant::Type::Bool:
    {
        m_value.setValue(value.toBool());
        break;
    }
    case QVariant::Type::Int:
    {
        m_value.setValue(value.toInt());
        break;
    }
    case QVariant::Type::UInt:
    {
        m_value.setValue(value.toUInt());
        break;
    }
    case QVariant::Type::LongLong:
    {
        m_value.setValue(value.toLongLong());
        break;
    }
    case QVariant::Type::ULongLong:
    {
        m_value.setValue(value.toULongLong());
        break;
    }
    case QVariant::Type::Double:
    {
        m_value.setValue(value.toDouble());
        break;
    }
    case QVariant::Type::String:
    {
        m_value.setValue(value.toString());
        break;
    }
    }

    for(auto displayComponent:m_displayComponentList)
    {
        displayComponent->refreshBySysVar();
    }
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    emit bsCore.eventTrigger(BsCore::eSysVar, QVariant::fromValue(this));
}

void SysVar::setValueAndType(const QVariant &value)
{
    m_value=value;
}

void SysVar::setInitialValue(const QVariant &newValue)
{
    m_initialValue.setValue(newValue);
    m_value.setValue(newValue);
}

const QVariant &SysVar::initialValue() const
{
    return m_initialValue;
}

int SysVar::type()
{
    return m_varTypeToIntMapping.value(m_value.type());
}

QString SysVar::typeStr()
{
    if(!m_discreteMapping.isEmpty())
        return "TextTable";
    return m_varTypeToStrMapping.value(m_value.type());
}

QString SysVar::varValueStr(const QVariant &var)
{
    if(var.type()==QVariant::Bool)
    {
        return var.toBool()?"True":"False";
    }
    else if(var.type()==QVariant::Int)
    {
        return QString::number(var.toInt());
    }
    else if(var.type()==QVariant::UInt)
    {
        return QString::number(var.toUInt());
    }
    else if(var.type()==QVariant::LongLong)
    {
        return QString::number(var.toLongLong());
    }
    else if(var.type()==QVariant::ULongLong)
    {
        return QString::number(var.toULongLong());
    }
    else if(var.type()==QVariant::Double)
    {
        return QString::number(var.toDouble());
    }
    else
    {
        return var.toString();
    }
}

QVariant SysVar::strVarToVar(const QVariant &sourceVar, const int &targetType)
{
    QVariant targetVar;
    if(targetType==QVariant::Bool)
    {
        targetVar.setValue(sourceVar.toBool());
        return targetVar;
    }
    else if(targetType==QVariant::Int)
    {
        targetVar.setValue(sourceVar.toInt());
        return targetVar;
    }
    else if(targetType==QVariant::UInt)
    {
        targetVar.setValue(sourceVar.toUInt());
        return targetVar;
    }
    else if(targetType==QVariant::LongLong)
    {
        targetVar.setValue(sourceVar.toLongLong());
        return targetVar;
    }
    else if(targetType==QVariant::ULongLong)
    {
        targetVar.setValue(sourceVar.toULongLong());
        return targetVar;
    }
    else if(targetType==QVariant::Double)
    {
        targetVar.setValue(sourceVar.toDouble());
        return targetVar;
    }
    else if(targetType==QVariant::String)
    {
        targetVar.setValue(sourceVar);
        return targetVar;
    }
    else
        return sourceVar;
}

void SysVar::addComponentByName(const QStringList &componentNameList)
{
    for(auto &panelWidget:PanelWidgetBase::m_allPanelWidget)
    {
        if(componentNameList.contains(panelWidget->windowTitle()))
        {
            m_displayComponentList.append(panelWidget);
        }
    }
}

PanelWidgetBase *SysVar::getBelongControl() const
{
    return p_belongControl;
}


