#include "network.h"

#include <QString>

XNL_BEGIN_NAMESPACE

struct NetPort_s {
    quint8 pid;
    quint8 mask;
    int bus;
    QString description;
};

static const struct NetPort_s s_netPorts[] = {
    {PROTOCOL_ID_CAN1,      PROTOCOL_ID_MASK&(~PROTOCOL_ID_BIT_FD),     BUS_CAN1,       "CAN 1"},
    {PROTOCOL_ID_CAN2,      PROTOCOL_ID_MASK&(~PROTOCOL_ID_BIT_FD),     BUS_CAN2,       "CAN 2"},
    {PROTOCOL_ID_LIN1,      PROTOCOL_ID_MASK,                           BUS_LIN1,       "LIN 1"},
    {PROTOCOL_ID_FLEXRAY,   PROTOCOL_ID_MASK,                           BUS_FLEXRAY1,   "FlexRay 1"}
};

int Network::getBusByProtocolId(quint8 pid)
{
    for (quint8 i = 0; i < ARRAY_SIZE(s_netPorts); i++) {
        if (s_netPorts[i].pid == (pid & s_netPorts[i].mask))
            return s_netPorts[i].bus;
    }

    return -1;
}

quint8 Network::getProtocolIdByBus(int bus)
{
    for (quint8 i = 0; i < ARRAY_SIZE(s_netPorts); i++) {
        if (s_netPorts[i].bus == bus)
            return s_netPorts[i].pid;
    }

    return 0;
}

QString Network::getDescriptionByProtocolId(quint8 pid)
{
    for (quint8 i = 0; i < ARRAY_SIZE(s_netPorts); i++) {
        if (s_netPorts[i].pid == (pid & s_netPorts[i].mask))
            return s_netPorts[i].description;
    }

    return QString();
}

QString Network::getDescriptionByBus(int bus)
{
    for (quint8 i = 0; i < ARRAY_SIZE(s_netPorts); i++) {
        if (s_netPorts[i].bus == bus)
            return s_netPorts[i].description;
    }

    return QString();
}

XNL_END_NAMESPACE

