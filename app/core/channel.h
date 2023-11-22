#ifndef CHANNEL_H
#define CHANNEL_H

#include <QString>
#include <QHash>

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

    static ChannelType getTypeByStr(const QString &type)
    {
        if(type=="CAN") return CanChannel;
        else Q_ASSERT(false);

        return ChannelType(0);
    }

    ChannelType type;
    QString name;
};
inline uint qHash(const Channel &c,uint s = 0)
{
    return qHash(c.name,s)^qHash(c.type,s);
}

#endif // CHANNEL_H
