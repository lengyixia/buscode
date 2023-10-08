#ifndef WIZBUS_FLEXRAY_H
#define WIZBUS_FLEXRAY_H

#include "wizbus_types.h"
#ifdef __cplusplus
extern "C" {
#endif
//can读取回调函数原型
typedef void (*FlexrayReadCallBack)(wb_uint8_t,     /*slotid*/
                                    wb_uint8_t,     /*offset*/
                                    wb_uint8_t,     /*repetition*/
                                    wb_uint8_t,     /*数据长度*/
                                    wb_uint8_t*,    /*数据指针*/
                                    wb_uint8_t,    /*option: bit2:tx/rx指示*/
                                    wb_uint64_t,    /*消息时间*/
                                    wb_uint16_t     /*错误码*/
                                );
//获取总线上所有flexray接口
WB_SHARED_EXPORT int    wbGetAllFlexrayPortOnline(wb_uint8_t *portinfo, wb_uint16_t len);
//打开/关闭flexray断口
WB_SHARED_EXPORT int    wbOpenFlexrayPort(const wb_uint8_t *portname/*端口名字*/, wb_uint16_t buffersize/*端口接收缓冲区大小*/);
WB_SHARED_EXPORT int    wbCloseFlexayPort(const wb_uint8_t *portname);

WB_SHARED_EXPORT int    wbGetFlexrayControllerStatus(const wb_uint8_t *portname,
                                                      wb_uint8_t *code_start_noise,
                                                      wb_uint8_t *chi_halt_request,
                                                      wb_uint8_t *freeze,
                                                      wb_uint8_t *slot_mode,
                                                      wb_uint8_t *wakeup_status,
                                                      wb_uint8_t *error_mode,
                                                      wb_uint8_t *startup_status,
                                                      wb_uint8_t *state);

WB_SHARED_EXPORT int   wbSetFlexrayControllerStatus(const wb_uint8_t *port,
                                                   wb_uint8_t code_start_noise,
                                                   wb_uint8_t chi_halt_request,
                                                   wb_uint8_t freeze,
                                                   wb_uint8_t slot_mode,
                                                   wb_uint8_t wakeup_status,
                                                   wb_uint8_t error_mode,
                                                   wb_uint8_t startup_status,
                                                   wb_uint8_t state);

//发送一次自定义消息
WB_SHARED_EXPORT int   wbSendFlexrayMessage(const wb_uint8_t *portname,
                                             wb_uint8_t slotid,
                                             wb_uint8_t offset,
                                             wb_uint8_t repetition,
                                             wb_uint8_t* data,
                                             wb_uint8_t datalen);

WB_SHARED_EXPORT int  wbAddFlexrayCycleMessage(const wb_uint8_t *portname,
                                               wb_uint8_t slotid,
                                               wb_uint8_t offset,
                                               wb_uint8_t repetition,
                                               wb_uint8_t* data,
                                               wb_uint8_t datalen);

WB_SHARED_EXPORT int wbRemoveFlexrayCycleMessage(const wb_uint8_t *portname,                                                wb_uint8_t slotid,
                                                        wb_uint8_t id,
                                                        wb_uint8_t offset,
                                                        wb_uint8_t repetition
                                                  );

//读取一条CAN消息
WB_SHARED_EXPORT int wbRecvFlexrayMessage(const wb_uint8_t *portname,
                                       wb_uint8_t* id, //can消息Id
                                       wb_uint8_t* offset, //can消息Id
                                       wb_uint8_t* repetition, //can消息Id
                                       wb_uint8_t* dataptr,//接收数据的数组
                                       wb_uint8_t* readDataLen, //本帧接收到的数据长度
                                       wb_uint8_t* option,  //bit3:指示是否为接收消息
                                       wb_uint64_t*timeinfo , //消息时间
                                       wb_uint16_t* errcode , //错误码
                                       wb_uint32_t maxWaitTime  //最长读取时间 ms
                                       );
//设置/清除读取数据的回调函数
WB_SHARED_EXPORT int wbSetFlexrayReadCallBack(const wb_uint8_t *portname,
                                               FlexrayReadCallBack);
WB_SHARED_EXPORT int wbClearFlexrayReadCallBack(const wb_uint8_t *portname);

#ifdef __cplusplus
}
#endif
#endif // WIZBUS_CAN_H
