#ifndef SPXL_CAN_H
#define SPXL_CAN_H

#include "spxlib_global.h"
#include "spxltypes.h"
#include "spxldevice.h"
#include "spxlmessage.h"
#ifdef __cplusplus
extern "C" {
#endif

SPXLIB_EXPORT int spxl_send_can_msg(const xl_device_t *device, //设备
                                          xl_uint8_t channel,  //通道 0，1，2
                                          xl_uint32_t id, //can消息Id
                                          xl_uint8_t* data,//数据
                                          xl_uint8_t dataleng, //数据长度
                                          bool useCanFd=false  //是否使用canFd
                                          );

#ifdef __cplusplus
}
#endif

#endif // SPXL_CAN_H
