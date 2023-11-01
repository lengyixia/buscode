#ifndef WIZBUS_FLEXRAY_H
#define WIZBUS_FLEXRAY_H

#include "wizbus_types.h"
#include "wizbus_message.h"

using namespace wizbus;

#ifdef __cplusplus
extern "C" {
#endif
//can读取回调函数原型
typedef void (*FrReadCallBack)(wb_uint8_t,     /*slotid*/
                                    wb_uint8_t,     /*offset*/
                                    wb_uint8_t,     /*repetition*/
                                    wb_uint8_t,     /*数据长度*/
                                    wb_uint8_t*,    /*数据指针*/
                                    wb_uint8_t,    /*option: bit0:tx/rx指示*/
                                    wb_uint64_t,    /*消息时间*/
                                    wb_uint16_t     /*错误码*/
                                );
//获取总线上所有flexray接口
WB_SHARED_EXPORT int  wbGetAllFrPortOnline(wb_int8_t *portinfo, wb_uint16_t len);
//打开/关闭flexray断口
WB_SHARED_EXPORT int  wbOpenFrPort(const wb_int8_t *portname/*端口名字*/, wb_uint16_t buffersize/*端口接收缓冲区大小*/);
WB_SHARED_EXPORT int  wbCloseFrPort(const wb_int8_t *portname);

//从配置文件中读取 flexray 配置参数并导入下位机flexray控制器
WB_SHARED_EXPORT int   wbSetFrControllerOption(const wb_int8_t *portname,
                                               const wb_int8_t* configFilePath,
                                                     wb_int8_t toSlave //0：设定主机参数，1：设定从机参数
                                                               );

//获取下位机Flexray控制器配置，并保存在指定路径的文件
WB_SHARED_EXPORT int   wbGetFrControllerOption(const wb_int8_t *portname,
                                             const wb_int8_t* saveFileName,
                                             wb_int8_t fromSlave //0：设定主机参数，1：设定从机参数
                                             );


WB_SHARED_EXPORT int   wbSendFrMessage(const wb_int8_t *portname,
                                            const TxDataMessage* message
                                             );



//发送一次自定义消息
WB_SHARED_EXPORT int  wbSendFlexrayMessage(const wb_int8_t *portname,
                                             wb_uint8_t slotid,
                                             wb_uint8_t offset,
                                             wb_uint8_t repetition,
                                             wb_uint8_t* data,
                                             wb_uint8_t datalen);

WB_SHARED_EXPORT int  wbAddFlexrayCycleMessage(const wb_int8_t *portname,
                                               wb_uint8_t slotid,
                                               wb_uint8_t offset,
                                               wb_uint8_t repetition,
                                               wb_uint8_t* data,
                                               wb_uint8_t datalen);

WB_SHARED_EXPORT int wbRemoveFlexrayCycleMessage(const wb_int8_t *portname,                                                wb_uint8_t slotid,
                                                        wb_uint8_t id,
                                                        wb_uint8_t offset,
                                                        wb_uint8_t repetition
                                                  );

//读取一条CAN消息
WB_SHARED_EXPORT int wbRecvFlexrayMessage(const wb_int8_t *portname,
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
WB_SHARED_EXPORT int wbSetFlexrayReadCallBack(const wb_int8_t *portname,
                                               FrReadCallBack);
WB_SHARED_EXPORT int wbClearFlexrayReadCallBack(const wb_int8_t *portname);

#ifdef __cplusplus
}
#endif
#endif // WIZBUS_CAN_H
