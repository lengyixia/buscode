#include "checkdiagnosisnamecollision.h"
#include "ServiceInfo.h"
#include "lasaLog.h"

QMap<QString,QStringList> CheckDiagnosisNameCollision::m_tsMap;
QMap<QString,QMap<QString,int>> CheckDiagnosisNameCollision::m_tsIndexMap;


CheckDiagnosisNameCollision::CheckDiagnosisNameCollision()
{

}

bool CheckDiagnosisNameCollision::isDiagnoseTaskNameConflict(const QString &name)
{
    return m_tsMap.contains(name)?true:false;
}

void CheckDiagnosisNameCollision::addServiceGroup(const QString &taskName)
{
    if(m_tsMap.contains(taskName))
        return;
    m_tsMap[taskName]=QStringList();
    m_tsIndexMap[taskName]=QMap<QString,int>();
}

void CheckDiagnosisNameCollision::removeServiceGroup(const QString &taskName)
{
    m_tsMap.remove(taskName);
    m_tsIndexMap.remove(taskName);
}

void CheckDiagnosisNameCollision::changeServiceGroupName(const QString &oldName,const QString &newName)
{
    if(!m_tsMap.contains(oldName)||!m_tsIndexMap.contains(oldName))
    {
        sabug<<"changeServiceGroupName";
        return;
    }
    QStringList svList=m_tsMap[oldName];
    m_tsMap.remove(oldName);
    m_tsMap.insert(newName,svList);
    QMap<QString,int> serviceIndex=m_tsIndexMap[oldName];
    m_tsIndexMap.remove(oldName);
    m_tsIndexMap.insert(newName,serviceIndex);
}

void CheckDiagnosisNameCollision::getServiceNextDefaultName(const QString &groupName, const QString &serviceName,QString &nextDefalutName)
{
    if(!m_tsIndexMap.contains(groupName)||!m_tsMap.contains(groupName))
    {
        sabug<<"getServiceNextDefaultName";
        return;
    }
    QMap<QString,int> &serviceIndexMp=m_tsIndexMap[groupName];
    if(!serviceIndexMp.contains(serviceName))
    {
        serviceIndexMp[serviceName]=1;
    }
    nextDefalutName=serviceName+"_"+QString::number(serviceIndexMp[serviceName]);
    serviceIndexMp[serviceName]++;
}

bool CheckDiagnosisNameCollision::isServiceNameConflict(const QString &groupName, const QString &serviceName)
{
    // 如果m_tsIndexMap或m_tsMap其中一个不包含groupName，视为有冲突调用该函数通过返回值判断不做处理
    if(!m_tsMap.contains(groupName))
    {
        sabug<<"isServiceNameConflict";
        return true;
    }
    const QStringList &serviceList=m_tsMap[groupName];
    for(auto &sm:serviceList)
    {
        if(sm==serviceName)
            return true;
    }
    return false;
}

void CheckDiagnosisNameCollision::addService(const QString &groupName, const QString &serviceName)
{
    if(!m_tsMap.contains(groupName))
    {
        sabug<<"addService";
        return;
    }
    m_tsMap[groupName].append(serviceName);
}

void CheckDiagnosisNameCollision::removeService(const QString &groupName, const QString &serviceName)
{
    if(!m_tsMap.contains(groupName))
    {
        sabug<<"removeService";
        return;
    }
    m_tsMap[groupName].removeAll(serviceName);
}

void CheckDiagnosisNameCollision::changeServiceName(const QString &groupName, const QString &oldName, const QString &newName)
{
    if(!m_tsMap.contains(groupName)||!m_tsIndexMap.contains(groupName))
    {
        sabug<<"changeServiceName";
        return;
    }
    QStringList &serviceList=m_tsMap[groupName];
    serviceList.removeAll(oldName);
    serviceList.append(newName);
}
