#pragma once
#include <QString>
#include <QMap>
#include <QStringList>


namespace Vector {
namespace LDF {


class nodeAttribute
{
public:
   // nodeAttribute();
public:
    QString NodeName;
    QString LINProtocol;
    QString configNAD;
    QString InitNAD;
    QString ManufacturerID;
    QString FunctionID;
    QString ResponseError;
    QStringList FaultStateSignals;
    quint16 P2MIN;
    quint16 STMIN;
    quint32 NASTimeout;
    quint32 NCRTimeout;
    QMap<QString,QString> configFrms;

};
}
}
