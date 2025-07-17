#ifndef CHECKDIAGNOSISNAMECOLLISION_H
#define CHECKDIAGNOSISNAMECOLLISION_H

#include <QMap>
#include <QList>
#include "servicebase.h"
#include "servicegroupmodel.h"


class CheckDiagnosisNameCollision
{
private:
    CheckDiagnosisNameCollision();
    CheckDiagnosisNameCollision(const CheckDiagnosisNameCollision&);
    CheckDiagnosisNameCollision& operator=(const CheckDiagnosisNameCollision&);

public:
    static bool isDiagnoseTaskNameConflict(const QString &name);
    static void addServiceGroup(const QString &taskName);
    static void removeServiceGroup(const QString &taskName);
    static void changeServiceGroupName(const QString &oldName,const QString &newName);
    static void getServiceNextDefaultName(const QString &groupName,const QString &serviceName,QString &nextDefalutName);
    static bool isServiceNameConflict(const QString &groupName,const QString &serviceName);
    static void addService(const QString &groupName,const QString &serviceName);
    static void removeService(const QString &groupName,const QString &serviceName);
    static void changeServiceName(const QString &groupName,const QString &oldName,const QString &newName);
private:
    static QMap<QString,QStringList> m_tsMap;
    static QMap<QString,QMap<QString,int>> m_tsIndexMap;

};

#endif // CHECKDIAGNOSISNAMECOLLISION_H
