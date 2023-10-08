#ifndef WIZBUS_LIN_H
#define WIZBUS_LIN_H
#include "wizbus_types.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef void (*LinReadCallBack)(wb_uint32_t /*id*/,
                            wb_uint8_t /*数据长度*/,
                            wb_uint8_t* /*数据指针*/,
                            wb_uint8_t /*是否为发送的消息标志*/,
                            wb_uint64_t /*消息时间*/
                            );//can读取回调函数原型
//获取总线上所有LIN端口
WB_SHARED_EXPORT int wbGetAvaliableLinChns(wb_uint8_t *chns,
                                           wb_uint16_t length);
//打开lin端口
WB_SHARED_EXPORT int wbOpenLinChn(wb_uint8_t *chnName, wb_uint16_t buffersize);
WB_SHARED_EXPORT int wbCloseLinChn(wb_uint8_t *chnName);
//设置lin波特率
WB_SHARED_EXPORT int wbSetLinBaudrate(wb_uint8_t *chnName,wb_uint32_t rate);

WB_SHARED_EXPORT int wbSetLinVersion(const wb_uint8_t *chnName,wb_uint8_t version);
WB_SHARED_EXPORT int wbSendLinHead(const wb_uint8_t *chnName,wb_uint8_t id);
WB_SHARED_EXPORT int wbSendLinHeadWithData(const wb_uint8_t *chnName,
                                               wb_uint8_t id,
                                               wb_uint8_t* data,
                                               wb_uint8_t length);
//添加/修改一条Lin Slave消息
WB_SHARED_EXPORT int wbAddLinSlaveData(const wb_uint8_t *chnName,wb_uint8_t id,wb_uint8_t* data,wb_uint8_t length);
WB_SHARED_EXPORT int wbUpdateLinSlaveData(const wb_uint8_t *chnName,wb_uint8_t id,wb_uint8_t* data,wb_uint8_t length);
//移除lin的某一个id的slave消息配置
WB_SHARED_EXPORT int wbRemoveLinSlaveData(const wb_uint8_t *chnName,wb_uint8_t id);
//清除该端口所有slave消息配置
WB_SHARED_EXPORT int wbClearLinSlaveData(const wb_uint8_t *chnName);

//读取lin消息
WB_SHARED_EXPORT int wbRecvLinData(const wb_uint8_t *chnName,wb_uint8_t* id,wb_uint8_t* buffer,
                                         wb_uint8_t* recleng,
                                         wb_uint8_t* flag, //bit2:是否为接收指示
                                         wb_uint64_t* timestamp);
WB_SHARED_EXPORT int wbSetLinRecvCallBack(const wb_uint8_t *chnName,LinReadCallBack);
WB_SHARED_EXPORT int wbClearLinRecvCallBack(const wb_uint8_t *chnName);
#ifdef __cplusplus
}
#endif
#endif // WIZBUS_LIN_H
