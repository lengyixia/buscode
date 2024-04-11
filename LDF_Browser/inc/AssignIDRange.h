#pragma once

#include <QString>
#include <QList>

namespace Vector{
namespace LDF {


class AssignIDRange
{
public:
   // AssignIDRange();
public:
    QString NodeName;
    QList<quint8> FrmSerialNum;
    quint32 TimeSlot;

};
}
}

