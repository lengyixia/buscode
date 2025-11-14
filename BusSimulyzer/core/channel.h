#ifndef CHANNEL_H
#define CHANNEL_H

#include <QString>
#include <QHash>
#include <QDebug>

struct Channel
{
public:
    enum ChannelType {CanChannel,LinChannel,FxrChannel,EthChannel};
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
        if(str.startsWith("CAN")) return CanChannel;
        else if(str.startsWith("LIN")) return LinChannel;
        else if(str.startsWith("FlexRay")) return FxrChannel;
        else if(str.startsWith("Ethernet")) return EthChannel;
        else Q_ASSERT(false);


        return ChannelType(0);
    }

    static QString getStrByType(ChannelType type)
    {
        if(type==CanChannel) return "CAN";
        else if(type==LinChannel) return "LIN";
        else if(type==FxrChannel) return "FlexRay";
        else if(type==EthChannel) return "Ethernet";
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
