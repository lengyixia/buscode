#pragma once
#include <QList>
#include <Qstring>
#include "physicalValue.h"

namespace Vector {
namespace LDF {

class signalEncodingType
{
public:
   // signalEncodingType();
public:
    QString encodingName;
    QList<physicalValue *> physicalValueList;
    QMap<quint16,QString> logicalValue;
};

}
}
