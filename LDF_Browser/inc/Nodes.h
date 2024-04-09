#pragma once
#include <QString>
#include <QStringList>

namespace Vector {
namespace LDF {


class Nodes
{
public:
   // Nodes();

public:
    QString masterName;
    QString masterTimeBase;
    float masterJitter;
    QStringList slavesName;

};
}
}

