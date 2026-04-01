#include "spxl_lin.h"
#include "Debus_LIN.h"
#include "spxlnetwork.h"

int spxl_enable_lin(const xl_device_t *device, xl_uint8_t channel)
{
    int ret = OpenChn(device->serial, 4096);
    if (ret)
        return -1;
    return 0;
}

int spxl_set_lin_version(const xl_device_t *device, xl_uint8_t channel, int version)
{
    int ret = 0;
    if (version == 0x13)
    {
        ret = SetLinVersion(device->serial, 0);
    }
    else if (version == 0x20)
    {
        ret = SetLinVersion(device->serial, 1);
    }
    if (ret)
        return -1;
    return 0;
}

int spxl_lin_master_send_head(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id)
{
    int ret = LinMasterSendHead(device->serial, id);
    if (ret)
        return -1;
    return 0;
}

int spxl_lin_master_send_data(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id, xl_uint8_t *data, xl_uint8_t length)
{
    int ret = LinMasterSendHeadWithData(device->serial, id, data, length, true);
    if (ret)
        return -1;
    return 0;
}

int spxl_set_lin_slave_data(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id, xl_uint8_t *data, xl_uint8_t length)
{
    int ret = SetLinSlaveData(device->serial, id, data, length, true);
    if (ret)
        return -1;
    ret = EnableLinSlaveData(device->serial, id, true, true);
    if (ret)
        return -1;
    return 0;
}

int spxl_remove_lin_slave_data(const xl_device_t *device, xl_uint8_t channel, xl_uint8_t id)
{
    int ret = ClearLinSlaveData(device->serial, id, true);
    if (ret)
        return -1;
    return 0;
}

int spxl_removeAll_lin_slave_data(const xl_device_t *device, xl_uint8_t channel)
{
    int ret = ClearLinSlaveData(device->serial, 0xff, true);
    if (ret)
        return -1;
    return 0;
}
