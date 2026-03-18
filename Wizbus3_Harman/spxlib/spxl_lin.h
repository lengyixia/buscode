#ifndef SPXL_LIN_H
#define SPXL_LIN_H

#include "spxlib_global.h"
#include "spxltypes.h"
#include "spxldevice.h"
#include "spxlmessage.h"
#ifdef __cplusplus
extern "C" {
#endif
SPXLIB_EXPORT int spxl_enable_lin(const xl_device_t *device,xl_uint8_t channel);
// VERSION: 0x20: V2.0 LIN    0x13: V1.x lin
SPXLIB_EXPORT int spxl_set_lin_version(const xl_device_t *device,xl_uint8_t channel,int version);
SPXLIB_EXPORT int spxl_lin_master_send_head(const xl_device_t *device,xl_uint8_t channel,xl_uint8_t id);
SPXLIB_EXPORT int spxl_lin_master_send_data(const xl_device_t *device,xl_uint8_t channel,xl_uint8_t id,xl_uint8_t* data,xl_uint8_t length);
//不存在时添加，存在时修改该id对应的消息
SPXLIB_EXPORT int spxl_set_lin_slave_data(const xl_device_t *device,xl_uint8_t channel,xl_uint8_t id,xl_uint8_t* data,xl_uint8_t length);
SPXLIB_EXPORT int spxl_remove_lin_slave_data(const xl_device_t *device,xl_uint8_t channel,xl_uint8_t id);
SPXLIB_EXPORT int spxl_removeAll_lin_slave_data(const xl_device_t *device,xl_uint8_t channel);

#ifdef __cplusplus
}
#endif

#endif // SPXL_LIN_H
