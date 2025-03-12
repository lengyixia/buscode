#include "SysVar.h"
#include"bscore.h"
#include"appsingleton.h"
#include"PanelWidgetBase.h"

SysVar::SysVar(const QString &name):m_name{name}
{
}

SysVar::SysVar(const SysVar &rHand)
{
    m_name=rHand.m_name;
    m_type=rHand.m_type;
    m_initialValue=rHand.m_initialValue;
    m_min=rHand.m_min;
    m_max=rHand.m_max;
    m_location=rHand.m_location;
    setValue(rHand.value());
}

double SysVar::value() const
{
    return m_value;
}

void SysVar::setValue(double value)
{
    if (qFuzzyCompare(m_value, value))
        return;
    m_value = value;
    for(auto displayComponent:m_displayComponentList)
    {
        displayComponent->refreshBySysVar();
    }
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    emit bsCore.eventTrigger(BsCore::eSysVar, QVariant::fromValue(this));
}

