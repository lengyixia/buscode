#include "prot_tplayer.h"
#include <QDebug>
/// @date: 2023.08.30 change by name
/// @brief:
UDSTPLayerBase::UDSTPLayerBase(int bus, QObject *parent)
    : QObject(parent)
    , m_bus(bus)
{

}

void UDSTPLayerBase::setBus(int bus)
{
    m_bus = bus;
}
