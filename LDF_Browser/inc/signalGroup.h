#pragma once

#include<QString>
#include<QMap>

namespace Vector {
namespace LDF {


class signalGroup
{
public:
 //  signalGroup();
public:
    QString signalGroupName;
    QString signalGroupLength;
    QMap<QString,quint16> signalsPair;
};

}
}
