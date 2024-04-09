#pragma once

#include "ConfigSched.h"
#include "OtherSched.h"
#include <QList>

namespace Vector {
namespace LDF {

class ScheduleTables
{
public:
  //  ScheduleTables();
public:
    ConfigSched *configSched = nullptr;
    QList<OtherSched *> otherScheds;
};
}
}
