#pragma once

#include <QString>

namespace Vector {
namespace LDF {


class physicalValue
{
public:
  //  physicalValue();
public:
    quint32 minValue;
    quint32 maxValue;
    double zoomMultiples;
    double jitter;
    QString description;
};
}
}
