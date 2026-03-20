#include "spxl_can.h"
#include "Debus_CAN.h"
#include "spxlnetwork.h"
int spxl_send_can_msg(const xl_device_t *device, xl_uint8_t channel, xl_uint32_t id, xl_uint8_t *data, xl_uint8_t dataleng, bool useCanFd)
{
    Spxadaptor * pAdaptor = static_cast<Spxadaptor*>(device->device);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CAN, channel);
    c_uint8_t option = 0;
    if (useCanFd)
    {
        option |= (0x1 << 7);
        option |= (0x1 << 6);
    }
    int ret = SendCanDataMsg(portName.toUtf8().data(), id, data, dataleng, useCanFd);
    if (ret)
        return -1;
    return 0;
}
