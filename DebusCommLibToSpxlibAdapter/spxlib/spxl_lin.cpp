#include "spxl_lin.h"
#include "Debus_LIN.h"
#include "spxlnetwork.h"

int spxl_enable_lin(const xl_device_t *device, xl_uint8_t channel)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(PROTOCOL_T::BusLIN, channel);
    int ret = OpenChn(portName.toUtf8().data(), 4096);
    if (ret)
        return -1;
    return 0;
}

int spxl_set_lin_version(const xl_device_t *device, xl_uint8_t channel, int version)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_LIN, channel);
    int ret = 0;
    if (version == 0x13)
    {
        ret = SetLinVersion(portName.toUtf8().data(), 0);
    }
    else if (version == 0x20)
    {
        ret = SetLinVersion(portName.toUtf8().data(), 1);
    }
    if (ret)
        return -1;
    return 0;
}

int spxl_lin_master_send_head(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_LIN, channel);
    int ret = LinMasterSendHead(portName.toUtf8().data(), id);
    if (ret)
        return -1;
    return 0;
}

int spxl_lin_master_send_data(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id, xl_uint8_t *data, xl_uint8_t length)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_LIN, channel);
    int ret = LinMasterSendHeadWithData(portName.toUtf8().data(), id, data, length, true);
    if (ret)
        return -1;
    return 0;
}

int spxl_set_lin_slave_data(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id, xl_uint8_t *data, xl_uint8_t length)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_LIN, channel);
    int ret = SetLinSlaveData(portName.toUtf8().data(), id, data, length, true);
    if (ret)
        return -1;
    ret = EnableLinSlaveData(portName.toUtf8().data(), id, true, true);
    if (ret)
        return -1;
    return 0;
}

int spxl_remove_lin_slave_data(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_LIN, channel);
    int ret = ClearLinSlaveData(portName.toUtf8().data(), id, true);
    if (ret)
        return -1;
    return 0;
}

int spxl_removeAll_lin_slave_data(const xl_device_t *device, xl_uint8_t channel)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_LIN, channel);
    int ret = ClearLinSlaveData(portName.toUtf8().data(), 0xff, true);
    if (ret)
        return -1;
    return 0;
}
