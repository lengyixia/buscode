#ifndef SPXLIBC_H
#define SPXLIBC_H

#include "wizbus_types.h"
#include "wizbus_message.h"
#include <windows.h>

#define ENABLE_GLOABAL_CAL_BUSLOAD 0

using namespace wizbus;
#ifdef __cplusplus
extern "C" {
#endif
WB_SHARED_EXPORT int    wbLibInit(); //初始化库,在开始使用库函数前必须调用此函数,否则程序将报错
WB_SHARED_EXPORT int    wbLibExit(); //程序运行结束前调用此函数，清除连接、结束后台线程

//查询SDK通信端口和与iengine的连接状态
WB_SHARED_EXPORT int    wbGetPortCommWithIengine(wb_uint16_t *port, wb_uint8_t* state
                                   );
WB_SHARED_EXPORT int    setCommWithIengineStateCallBack(CommStateCallBack);
WB_SHARED_EXPORT int    clearCommWithIengineStateCallBack();
//设定日志存储级别
WB_SHARED_EXPORT int    wbSetLogLevel(wb_uint8_t level);
//获取SDK当前版本，返回字符串
WB_SHARED_EXPORT int    wbGetLibVersion(wb_uint8_t *version, wb_uint16_t len);//获取Lib版本
//获取下位机执行命令时最后一个错误，当Command返回 DEVICE_EXEC_COMMAND_ERROR 错误时，
//可以通过此函数查看具体错误信息
WB_SHARED_EXPORT int    wbGetLastDeviceErrorCode(wb_uint8_t *errorH, wb_uint8_t* errorL);

//获取当前所有总线的所有接口
//返回的端口名字列表是一个以逗号分隔的字符串，如 "can1,can2,can3,lin1,lin2"，应用层解析出每个端口名字
WB_SHARED_EXPORT int    wbGetAvaliableChns(wb_int8_t *Chns, wb_uint16_t len);
//设置总线端口变化时主动通知的回调函数
WB_SHARED_EXPORT int    wbSetChnsChangeCallBack(PortInfoCallBack callback);
WB_SHARED_EXPORT int    wbClearChnsChangeCallBack();
//7.12新增：获取一个端口的物理层协议,协议在PROTOCOL_TYPE中定义
WB_SHARED_EXPORT int    wbGetProtocolByChn(wb_int8_t *chnName, wb_uint8_t* protocol);
//打开端口
WB_SHARED_EXPORT int    wbOpenChannel(const wb_int8_t *chnName/*端口名字*/,
                                         wb_uint16_t queueSize/*该端口接收缓冲区大小,最大为5000,最小为1*/
                                    );
//设定是否可以通过端口名接收数据
WB_SHARED_EXPORT int    wbChnEnableRecv(const wb_int8_t *chnName,wb_int8_t value /*0:不接收，1：接收*/);
//关闭端口
WB_SHARED_EXPORT int    wbCloseChannel(const wb_int8_t *chnName); //关闭端口

//可保存在下位机的周期性消息
//使能周期性消息，当index<0时，使能/禁用全部，当0<=index<16时，使能/禁用这个index的配置，其他值无效
//下位机最多存储16个周期性消息，index 0-15，同一个index同一时间智能存储同一个周期性消息
WB_SHARED_EXPORT int    wbEnableCycleMessage(const wb_int8_t *portname,
                                          wb_int16_t  index,
                                          wb_uint8_t enable
                                          );
//设定/修改周期性消息
WB_SHARED_EXPORT int    wbUpdateCycleMessage(const wb_int8_t *portname,
                                          TxDataMessage* message,//消息内容
                                          wb_int16_t  index,  //index
                                          wb_uint16_t cycle,//消息周期，ms，flexray消息此参数无用
                                          wb_uint16_t delay//消息延迟，ms，flexray消息此参数无用
                                          );
//当index<0 时删除所有，当 0-15为正常值，其他值返回错误
WB_SHARED_EXPORT int    wbRemoveCycleMessage(const wb_int8_t *portname,
                                          wb_int16_t  index);
WB_SHARED_EXPORT int    wbGetCycleMessage(const wb_int8_t *portname,
                                       wb_int16_t  index,
                                       RxDataMessage* msg,
                                       wb_uint8_t* enable,
                                       wb_uint16_t *cycle,
                                       wb_uint16_t *delay
                                       );

//设置/获取端口的消息过滤方法，一个端口同时只能设定一个filter，后设定的覆盖先设定的
WB_SHARED_EXPORT int    wbSetRecvFilter(const wb_int8_t *chnName, const wbMessageFilter *filter);
WB_SHARED_EXPORT int    wbSetRecvFilterEx(const wb_int8_t *chnName,
                                                wb_uint8_t direction,
                                                wb_uint8_t filterType,
                                                wb_uint8_t filterMode,
                                                MessageID* idList,
                                                wb_uint32_t idLen,
                                                wb_uint8_t protocol
                                          );
WB_SHARED_EXPORT int    wbGetRecvFilter(const wb_int8_t *chnName,wbMessageFilter* filter);
//清除过滤规则
WB_SHARED_EXPORT int    wbClearRecvFilter(const wb_int8_t *chnName); //清除过滤
//清空接收缓冲区的所有数据
WB_SHARED_EXPORT int    wbClearRecvBuffer(const wb_int8_t *chnName);
//端口接收消息
WB_SHARED_EXPORT int    wbSendMessage(const wb_int8_t *chnName, TxDataMessage* message);

//端口接收消息
WB_SHARED_EXPORT int    wbRecvMessage(const wb_int8_t *chnName, /*端口名*/
                                       RxDataMessage* message, /*接收消息的数组*/
                                       wb_uint16_t *bufferLen, /*接收数组长度*/
                                       wb_uint32_t maxWaitTime /*最长等待时间，为0时读取10ms*/
                                    );
//通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
WB_SHARED_EXPORT int    wbSetRecvCallBack(const wb_int8_t *chnName,
                                       FUNCTIONCALLBACK callback);
WB_SHARED_EXPORT int    wbClearRecvCallBack(const wb_int8_t *chnName);


//创建/删除接收的Handel，通过Handel，一个Handle可以接收多个端口消息，handle默认为接收开启的
WB_SHARED_EXPORT int    wbCreatRecvHandle(WB_HANDLE* recvHandle,wb_uint16_t maxBuffer);
WB_SHARED_EXPORT int    wbDestroyRecvHandle(const WB_HANDLE handle);
WB_SHARED_EXPORT int    wbClearRecvHandle();//清除所有Handle
//给Handle增加/删除需要收听的端口
WB_SHARED_EXPORT int    wbAddChnToHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
WB_SHARED_EXPORT int    wbRemoveChnFromHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
//设置/删除Handle的滤波
WB_SHARED_EXPORT int    wbSetRecvFilterToHandle(const WB_HANDLE handle,
                                              const wbMessageFilter *filter
                                         );
WB_SHARED_EXPORT int    wbSetRecvFilterToHandleEx(const WB_HANDLE handle,
                                       wb_uint8_t direction,
                                       wb_uint8_t filterType,
                                       wb_uint8_t filterMode,
                                       MessageID* idList,
                                       wb_uint32_t idLen,
                                       wb_uint8_t protocol
                                       );
WB_SHARED_EXPORT int    wbClearRecvFilterFromHandle(const WB_HANDLE handle);
//清除Handle缓冲区当前数据
WB_SHARED_EXPORT int    wbClearRecvBufferByHandle(const WB_HANDLE handle);
//注册/清除Handle接收回调函数
WB_SHARED_EXPORT int    wbSetRecvCallBackToHandle(const WB_HANDLE handle,
                                       FUNCTIONCALLBACK callback);
WB_SHARED_EXPORT int    wbClearRecvCallBackFromHandle(const WB_HANDLE handle);
//接收Handle消息
WB_SHARED_EXPORT int    wbRecvMessageByHandle(const WB_HANDLE handle,
                                   RxDataMessage* message, /*接收消息的数组*/
                                   wb_uint16_t* bufferLen, /*接收数组长度*/
                                   wb_uint32_t maxWaitTime /*最长等待时间*/
                                   );

#ifdef __cplusplus
} // extern "C"
#endif

#endif // _SPXLAPI_H_
