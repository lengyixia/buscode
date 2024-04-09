#pragma once

#include <QList>
#include <QString>

namespace Vector {
namespace LDF {

class OtherSched
{
public:
   // OtherSched();
public:
    QString TableName;
    QList<QString >ScheduleSequence;
    QList<QString > RelativeTimeSlot;
};
}
}
