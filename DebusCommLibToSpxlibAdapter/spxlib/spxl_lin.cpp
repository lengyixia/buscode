#include "spxl_lin.h"

int spxl_enable_lin(const xl_device_t *device, xl_uint8_t channel)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(PROTOCOL_T::BusLIN, channel);
    return pAdaptor->setLinChannelEnable(portName, true);
}

int spxl_set_lin_version(const xl_device_t *device, xl_uint8_t channel, int version)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(PROTOCOL_T::BusLIN, channel);
    return pAdaptor->setLinVersion(portName, version);
}

int spxl_lin_master_send_head(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(PROTOCOL_T::BusLIN, channel);
    return pAdaptor->linMasterSendHead(portName, id);
}

int spxl_lin_master_send_data(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id, xl_uint8_t *data, xl_uint8_t length)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(PROTOCOL_T::BusLIN, channel);
    return pAdaptor->linMasterSendData(portName, id, data, length);
}

int spxl_set_lin_slave_data(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id, xl_uint8_t *data, xl_uint8_t length)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(PROTOCOL_T::BusLIN, channel);
    return pAdaptor->setLinSlaveData(portName, id, data, length);
}

int spxl_remove_lin_slave_data(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(PROTOCOL_T::BusLIN, channel);
    return pAdaptor->removeLinSlaveData(portName, id);
}

int spxl_removeAll_lin_slave_data(const xl_device_t *device, xl_uint8_t channel)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(PROTOCOL_T::BusLIN, channel);
    return pAdaptor->removeLinSlaveData(portName, 0xff);
}
