#pragma once

#include <QList>
#include "AssignNAD.h"
#include "AssignIDRange.h"
#include "ConditionalChangeNAD.h"
#include "DataDump.h"
#include "SaveConfig.h"
#include "AssignID.h"
#include "FreeFormat.h"
#include <QDebug>

namespace  Vector{
namespace LDF {


class ConfigSched
{
public:
    //ConfigSched();
public:
    QList<AssignNAD *> assignNADList;
    QList<AssignIDRange *> assignIDRangeList;
    QList<ConditionalChangeNAD *> conditionalChangeNADList;
    QList<DataDump *> dataDumpList;
    QList<SaveConfig *> saveConfigList;
    QList<AssignID *> assignIDList;
    FreeFormat *freeFormat = nullptr;
public:
void clear(){
    assignIDList.clear();
    assignIDRangeList.clear();
    conditionalChangeNADList.clear();
    dataDumpList.clear();
    saveConfigList.clear();
    assignNADList.clear();
    freeFormat = nullptr;

}
};


}
}
