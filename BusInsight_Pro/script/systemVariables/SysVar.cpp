#include "SysVar.h"
#include"bscore.h"
#include"appsingleton.h"
#include"PanelWidgetBase.h"
#include<QPair>

const QMap<QVariant::Type,int> SysVar::m_metaTypeToIntMapping
{
    std::pair<QVariant::Type,int>(QVariant::Type::Bool,0),
    std::pair<QVariant::Type,int>(QVariant::Type::Int,1),
    std::pair<QVariant::Type,int>(QVariant::Type::UInt,2),
    std::pair<QVariant::Type,int>(QVariant::Type::LongLong,3),
    std::pair<QVariant::Type,int>(QVariant::Type::ULongLong,4),
    std::pair<QVariant::Type,int>(QVariant::Type::Double,5),
    std::pair<QVariant::Type,int>(QVariant::Type::String,6)
};

const QMap<QVariant::Type,QString> SysVar::m_metaTypeToStrMapping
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
    setValue(rHand.value());
}

QVariant SysVar::value() const
{
    return m_value;
}

void SysVar::setValue(const QVariant &value)
{
    if (m_value==value)
        return;
    m_value = value;
    for(auto displayComponent:m_displayComponentList)
    {
        displayComponent->refreshBySysVar();
    }
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    emit bsCore.eventTrigger(BsCore::eSysVar, QVariant::fromValue(this));
}

int SysVar::type()
{
    return m_metaTypeToIntMapping.value(m_value.type());
}

QString SysVar::typeStr()
{
    return m_metaTypeToStrMapping.value(m_value.type());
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


