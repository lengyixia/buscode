#include "SysVar.h"
#include"bscore.h"
#include"appsingleton.h"

SysVar::SysVar(QString name):m_name{name}
{

}

void SysVar::setValue(double value)
{
    qWarning("Floating point comparison needs context sanity check");
    if (qFuzzyCompare(m_value, value))
        return;
    m_value = value;
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    qDebug()<<"m_value:"<<m_value;
    emit bsCore.eventTrigger(BsCore::eSysVar, m_name);
}
