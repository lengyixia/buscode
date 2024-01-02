#ifndef WIZBUS_FLEXRAY_H
#define WIZBUS_FLEXRAY_H

#include "wizbus_types.h"
#include "wizbus_message.h"

using namespace wizbus;

enum FR_CONTROLLER_STATE{
    HALT =0x0 ,  //停止
    RUN,
    WUP,
    ALLOW_COLDSTART,
    STARTUP
};

#ifdef __cplusplus
extern "C" {
#endif
//Flexray读取回调函数原型
typedef void (*FrRecvCallBack)(
                                    wb_uint8_t,    /*option: bit0:tx/rx指示*/
                                    wb_uint16_t,     /*slotid*/
                                    wb_uint8_t,     /*offset*/
                                    wb_uint8_t,     /*repetition*/
                                    wb_uint8_t,     /*数据长度*/
                                    wb_uint8_t*,    /*数据指针*/
                                    wb_uint64_t,    /*消息时间*/
                                    wb_uint16_t,     /*错误码*/
                                    wb_int8_t*     /*端口名字*/
                                );
//获取总线上所有flexray接口
WB_SHARED_EXPORT int  wbGetAvaliableFrChns(wb_int8_t *portinfo, wb_uint16_t len);
//打开/关闭flexray断口
WB_SHARED_EXPORT int  wbOpenFrChn(const wb_int8_t *chnName/*端口名字*/, wb_uint16_t rxQueueSize/*端口接收缓冲区大小*/);
WB_SHARED_EXPORT int  wbCloseFrChn(const wb_int8_t *chnName);

//发送设定fr端口设定数据
WB_SHARED_EXPORT int  wbSetFrProtocolParamit(const wb_int8_t *chnName,
                                           const wb_uint8_t* para,
                                           wb_uint16_t len);

//端口接收使能
WB_SHARED_EXPORT int  wbEnableRecvByFrChn(const wb_int8_t *chnName,
                                       wb_int8_t enable);

//设定Flexray控制器状态
WB_SHARED_EXPORT int  wbSetFrControllerState(const wb_int8_t *chnName,
                                            wb_int8_t state);

//发送一次自定义消息
WB_SHARED_EXPORT int  wbSendFrMsg(const wb_int8_t *chnName,
                                                 wb_uint8_t  option,  //其他选项
                                                 wb_uint16_t slotid,
                                                 wb_uint8_t offset,
                                                 wb_uint8_t repetition,
                                                 wb_uint8_t* data,
                                                 wb_uint8_t datalen
                                             );
//counter
WB_SHARED_EXPORT int   wbSetFrTimeTriggerMsg(const wb_int8_t *chnName,
                                                    wb_uint8_t  option,  //其他选项
                                                    wb_uint8_t  triggerMode,  //0：event,1:timetrigger
                                                    wb_uint16_t slotid,
                                                    wb_uint8_t offset,
                                                    wb_uint8_t repetition,
                                                    wb_uint8_t* data,
                                                    wb_uint8_t datalen
                                             );

WB_SHARED_EXPORT int    wbEnableFrTimeTriggerMsg(const wb_int8_t *chnName,
                                                wb_uint16_t slotid,
                                                wb_uint8_t offset,
                                                wb_uint8_t repetition,
                                                wb_uint8_t enable     //1：使能:1：禁用
                                                );

WB_SHARED_EXPORT int    wbDelFrTimeTriggerMsg(const wb_int8_t *chnName,
                                             wb_uint16_t slotid,
                                             wb_uint8_t offset,
                                             wb_uint8_t repetition);
WB_SHARED_EXPORT int    wbDelAllFrTimeTriggerMsg(const wb_int8_t *chnName);

//获取当前已经使用的index 和对应的消息id

//清空该端口的消息缓冲区
WB_SHARED_EXPORT int    wbClearFrRecvQueue(const wb_int8_t *chnName);

//设置Filter
WB_SHARED_EXPORT int    wbSetFrRecvFilter(const wb_int8_t *chnName,
                                        const wbMessageFilter *filter
                                        );
WB_SHARED_EXPORT int    wbSetFrRecvFilterParamit(const wb_int8_t *chnName,
                                          wb_uint8_t direction,
                                          wb_uint8_t filterType,
                                          wb_uint8_t filterMode,
                                          MessageID* filterPara1,
                                          wb_uint32_t filterPara2,
                                          wb_uint8_t protocol
                                          );
WB_SHARED_EXPORT int    wbGetFrRecvFilter(const wb_int8_t *chnName,
                                        wbMessageFilter *filter
                                        );
WB_SHARED_EXPORT int    wbClearFrRecvFilter(const wb_int8_t *chnName); //清除过滤
//读取一条Flexray消息
WB_SHARED_EXPORT int    wbRecvFrMsg(const wb_int8_t *chnName,
                                       wb_uint8_t* option,  //bit0:指示是否为接收消息
                                       wb_uint16_t* id, //flexray消息Id
                                       wb_uint8_t* offset, //flexray消息offset，当该路没加载数据库时，且为接收消息时，值为0
                                       wb_uint8_t* repetition, //flexray消息repitetion，当该路没加载数据库时，且为接收消息时，值为 cyclecount
                                       wb_uint8_t* dataptr,//接收数据的数组
                                       wb_uint8_t* readDataLen, //本帧接收到的数据长度                                       
                                       wb_uint64_t* timeinfo , //消息时间
                                       wb_uint16_t* errcode , //错误码
                                       wb_uint32_t maxWaitTime  //最长读取时间 ms
                                       );
//设置/清除读取数据的回调函数
WB_SHARED_EXPORT int wbSetFrRecvCallBack(const wb_int8_t *chnName,
                                               FrRecvCallBack);
WB_SHARED_EXPORT int wbClearFrReadCallBack(const wb_int8_t *chnName);

//创建一个handle读取fr消息，一个handle可以同时读取多路fr消息
WB_SHARED_EXPORT int  wbCreatFrRecvHandle(WB_HANDLE* phandle,wb_uint16_t bufferSize);
//销毁handle
WB_SHARED_EXPORT int  wbDestroyFrRecvHandle(WB_HANDLE handle);
//添加/删除收听的端口
WB_SHARED_EXPORT int  wbBindChnToFrHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
WB_SHARED_EXPORT int  wbUnbindChnFromFrHandle(const WB_HANDLE handle,const wb_int8_t *chnName);

//设置/清除filter
WB_SHARED_EXPORT int  wbBindFilterToFrHandle(const WB_HANDLE handle,
                                                const wbMessageFilter *filter
                                                );
WB_SHARED_EXPORT int  wbSetFilterParaOfFrHandle(const WB_HANDLE handle,
                                                     wb_uint8_t direction,
                                                     wb_uint8_t filterType,
                                                     wb_uint8_t filterMode,
                                                     MessageID* filterPara1,
                                                     wb_uint32_t filterPara2,
                                                     wb_uint8_t protocol
                                                     );
WB_SHARED_EXPORT int  wbUnbindFilterFromFrHandle(const WB_HANDLE handle);

//清除handle中当前缓冲区
WB_SHARED_EXPORT int  wbClearRecvQueueByFrHandle(const WB_HANDLE handle);

//注册handle接收消息回调函数
WB_SHARED_EXPORT int  wbSetRecvCallBackToFrHandle(const WB_HANDLE handle,
                                                  FrRecvCallBack callback);
WB_SHARED_EXPORT int  wbClearRecvCallBackFromFrHandle(const WB_HANDLE handle);

//接收Handle消息
WB_SHARED_EXPORT int  wbRecvMsgByFrHandle(const WB_HANDLE handle,
                                                wb_uint8_t* option,  //bit0:指示是否为接收消息
                                                wb_uint16_t* id, //flexray消息Id
                                                wb_uint8_t* offset, //flexray消息offset，当该路没加载数据库时，且为接收消息时，值为0
                                                wb_uint8_t* repetition, //flexray消息repitetion，当该路没加载数据库时，且为接收消息时，值为 cyclecount
                                                wb_uint8_t* dataptr,//接收数据的数组
                                                wb_uint8_t* readDataLen, //本帧接收到的数据长度
                                                wb_uint64_t* timeinfo , //消息时间
                                                wb_uint16_t* errcode , //错误码
                                                wb_uint32_t maxWaitTime, //最长读取时间 ms
                                                wb_int8_t portName[20]   // 此消息的端口名
                                              );

#ifdef __cplusplus
}
#endif
#endif // WIZBUS_CAN_H
