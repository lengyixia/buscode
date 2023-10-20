#include "prot_tplayer.h"
#include <QDebug>
/// @date: 2023.08.30 change by name
/// @brief:
UDSTPLayerBase::UDSTPLayerBase(IProject *p, int bus, QObject *parent)
    : QObject(parent)
    , m_pro(p)
    , m_bus(bus)
{
    //connect(m_pro, &IProject::halIsotpResponse, this, &UDSTPLayerBase::handleResponse);
}

void UDSTPLayerBase::setBus(int bus)
{
    m_bus = bus;
}
