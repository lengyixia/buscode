#pragma once
#include <QString>
#include <QList>

namespace Vector {
namespace LDF {


class eventTriggeredFrame
{
public:
  //  eventTriggeredFrame();

public:
    QString frmName;
    QString scheduleTableName;
    QString frmId;
    QList<QString> triggerFrmName;

};

}
}
