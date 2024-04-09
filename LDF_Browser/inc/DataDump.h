#pragma once

#include <QString>
#include <QList>

namespace Vector {
namespace LDF {


class DataDump
{
public:
    //DataDump();
public:
    QString NodeName;
    QList<quint8> FrmSerialNum;
    quint32 TimeSlot;
};
}
}
