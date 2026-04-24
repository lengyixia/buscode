#ifndef CHANNEL_H
#define CHANNEL_H

#include <QString>
#include <QHash>
#include <QDebug>
#include "globalconstants.h"

struct MappingPara
{
    QString newChn;
    QString oldChn;
};

struct Channel
{
public:
    Channel() = default;
    Channel(ChannelType t,const QString &n)
        : type(t),name(n)
    {
    }

    bool operator==(const Channel &c) const
    {
        return name == c.name && type == c.type;
    }
    bool operator!=(const Channel &c) const
    {
        return name != c.name || type != c.type;
    }
    bool operator<(const Channel &c) const
    {
        if(name == c.name) return type < c.type;
            return name < c.name;
    }

    static ChannelType getTypeByStr(const QString &str)
    {
        if(str.startsWith("CAN")) return CAN;
        else if(str.startsWith("LIN")) return LIN;
        else if(str.startsWith("FlexRay")) return FLEXRAY;
        else if(str.startsWith("Ethernet")) return ETHERNET;
        else if(str.startsWith("A2B")) return A2B;
        else if(str.startsWith("IO")) return IO_CONTROL;
        else Q_ASSERT(false);


        return ChannelType(0);
    }

    static QString getStrByType(ChannelType type)
    {
        if(type==CAN) return "CAN";
        else if(type==LIN) return "LIN";
        else if(type==FLEXRAY) return "FlexRay";
        else if(type==ETHERNET) return "Ethernet";
        else if(type==A2B) return "A2B";
        else if(type==IO_CONTROL) return "IO";
        else Q_ASSERT(false);

        return QString();
    }

    ChannelType type;
    QString name;
};
inline uint qHash(const Channel &c,uint s = 0)
{
    return qHash(c.name,s)^qHash(c.type,s);
}

#endif // CHANNEL_H
