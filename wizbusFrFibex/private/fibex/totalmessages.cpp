#include "totalmessages.h"
#include <utility>

/*

QMap<const sapa::Device *, QMap<QString, xl_msg_fr_t*>> totalMessages::totalMessageMap;

totalMessages::totalMessages()
{

}

bool totalMessages::isContain(const xl_device_t *device, QString frameName)
{

    if (device == nullptr)
        return false;
    if (!totalMessageMap.contains(device->device)) {
        SPDLOG_DEBUG("****not find device*****");
        return false;
    }
    if (totalMessageMap[device->device].contains(frameName)) {
        SPDLOG_DEBUG("****find in totalMessge*****");
        return true;
    }
    SPDLOG_DEBUG("****not find frame in device*****");
    return false;
}

void totalMessages::addFrameToTotalMessage(const xl_device_t *device, QString frameName, xl_msg_fr_t *frame)
{
    if (!totalMessageMap.contains(device->device)) {
        QMap<QString, xl_msg_fr_t*> map;
        totalMessageMap.insert(device->device, map);
    }
    totalMessageMap[device->device].insert(frameName, frame);
}

xl_msg_fr_t *totalMessages::getFrame(const xl_device_t *device, QString frameName)
{
    if (!isContain(device, frameName)) {
        return nullptr;
    }
    return totalMessageMap[device->device][frameName];
}

*/
