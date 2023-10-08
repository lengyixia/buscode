#ifndef SPXLIBC_H
#define SPXLIBC_H

#include "wizbus_types.h"
#include "wizbus_message.h"
#include <windows.h>


struct FibexFrameInfo;
struct FibexSignalInfo;

using namespace wizbus;
#ifdef __cplusplus
extern "C" {
#endif

WB_SHARED_EXPORT int    wbLibInit(); //初始化库
WB_SHARED_EXPORT int    wbLibExit(); //程序退出时调用此函数，清除连接等缓存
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
WB_SHARED_EXPORT int    wbGetAvaliableChns(wb_uint8_t *Chns, wb_uint16_t len);
//设置总线端口变化时主动通知的回调函数
WB_SHARED_EXPORT int    wbSetChnsChangeCallBack(PortInfoCallBack callback);
WB_SHARED_EXPORT int    wbClearChnsChangeCallBack();
//7.12新增：获取一个端口的物理层协议,协议在PROTOCOL_TYPE中定义
WB_SHARED_EXPORT int    wbGetProtocolByChn(wb_uint8_t *chnName, wb_uint8_t* protocol);
//打开端口
WB_SHARED_EXPORT int    wbOpenChannel(const wb_uint8_t *chnName/*端口名字*/,
                                         wb_uint16_t queueSize/*该端口接收缓冲区大小,最大为1000*/
                                    );
WB_SHARED_EXPORT int    wbCloseChannel(const wb_uint8_t *chnName); //关闭端口

//设置/获取端口的消息过滤方法，一个端口同时只能设定一个filter，后设定的覆盖先设定的
WB_SHARED_EXPORT int    wbSetRecvFilter(const wb_uint8_t *chnName, const wbMessageFilter *filter);
WB_SHARED_EXPORT int    wbGetRecvFilter(const wb_uint8_t *chnName,wbMessageFilter* filter);
//清除过滤规则
WB_SHARED_EXPORT int    wbClearRecvFilter(const wb_uint8_t *chnName); //清除过滤
//清空接收缓冲区的所有数据
WB_SHARED_EXPORT int    wbClearRecvBuffer(const wb_uint8_t *chnName);
//端口发送和接收消息
WB_SHARED_EXPORT int    wbSendMessage(const wb_uint8_t *chnName, TxDataMessage* message);
WB_SHARED_EXPORT int    wbRecvMessage(const wb_uint8_t *chnName, /*端口名*/
                                       RxDataMessage* message, /*接收消息的数组*/
                                       wb_uint16_t *bufferLen, /*接收数组长度*/
                                       wb_uint32_t maxWaitTime /*最长等待时间，为0时读取10ms*/
                                    );
//通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
WB_SHARED_EXPORT int    wbSetRecvCallBack(const wb_uint8_t *chnName,
                                       FUNCTIONCALLBACK callback);
WB_SHARED_EXPORT int    wbClearRecvCallBack(const wb_uint8_t *chnName);

//设定计算负载率的频率，值为100的整数倍，非整数时向下取整，为0时关闭计算负载率
WB_SHARED_EXPORT int    wbSetBusLoadCalPeriod(const wb_uint8_t *chnName,
                                           wb_uint16_t period);
WB_SHARED_EXPORT int    wbGetBusLoadCalPeriod(const wb_uint8_t *chnName,
                                           wb_uint16_t* period);
//注册/删除监控总线负载率的回调函数
WB_SHARED_EXPORT int    wbSetBusLoadCalCallBack(const wb_uint8_t *chnName,BusLoadCallBack);
WB_SHARED_EXPORT int    wbClearBusLoadCalCallBack(const wb_uint8_t *chnName);

//创建/删除接收的Handel，通过Handel，一个Handle可以接收多个端口消息
WB_SHARED_EXPORT int    wbCreatRecvHandle(WB_HANDLE* recvHandle,wb_uint16_t maxBuffer);
WB_SHARED_EXPORT int    wbDestroyRecvHandle(const WB_HANDLE handle);
//给Handle增加/删除需要收听的端口
WB_SHARED_EXPORT int    wbAddChnToHandle(const WB_HANDLE handle,const wb_uint8_t *chnName);
WB_SHARED_EXPORT int    wbRemoveChnFromHandle(const WB_HANDLE handle,const wb_uint8_t *chnName);
//设置/删除Handle的滤波
WB_SHARED_EXPORT int    wbSetRecvFilterToHandle(const WB_HANDLE handle,
                                              const wbMessageFilter *filter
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
                                   wb_uint32_t maxWaitTime /*最长等待时间，为0时读取10ms*/
                                   );


/*下位机全局配置相关，下位机的全局配置根据下位机名字操作*/
//获取所有下位机名字，名字中间以逗号分隔
WB_SHARED_EXPORT int    wbGetDevNames(wb_uint8_t *nameList, wb_uint16_t len);
//设置获取下位机变化时的回调函数
WB_SHARED_EXPORT int    wbSetDevChangeCallBack(DevInfoCallBack cb);
WB_SHARED_EXPORT int    wbClearDevChangeCallBack();
//向下位机发送配置的命令 ,cmd形式为16进制字节数组，如 0xaf,0x80,0xc5
WB_SHARED_EXPORT int    wbSendCommandTodev(const wb_uint8_t *devName,
                                       wb_uint8_t* cmd, /*命令数据指针*/
                                       wb_uint16_t len  /*命令长度*/
                                        );
//向下位机发送配置命令，cmd形式为字符串，如 "af80c5"
WB_SHARED_EXPORT int    wbSendCommandStrToDev(const wb_uint8_t *devName,
                                   wb_uint8_t* cmd
                                   );

//向下位机发送配置的命令，并等待回复 ,cmd形式为16进制字节数组，如 0xaf,0x80,0xc5
WB_SHARED_EXPORT int    wbSendCommandWaitResponse(const wb_uint8_t *devName,
                                                 wb_uint8_t* cmd,   //命令数据指针
                                                 wb_uint16_t cmdLen, //命令长度
                                                 wb_uint8_t* resp, //接收response的缓冲区
                                                 wb_uint16_t* respLen, // 接收response缓冲区的长度，并返回实际接收的长度
                                                 wb_uint32_t maxWaitTime //最长等待时间 ms
                                                );

//向下位机发送配置的命令，并等待回复 ,cmd形式为字符串，如 "af80c5"
WB_SHARED_EXPORT int    wbSendCommandStrWaitResponse(const wb_uint8_t *devName,
                                               wb_uint8_t* cmd,   //命令数据指针
                                               wb_uint8_t* resp, //接收response的缓冲区
                                               wb_uint16_t* respLen, // 接收response缓冲区的长度，并返回实际接收的长度
                                               wb_uint32_t maxWaitTime //最长等待时间 ms
                                               );
//CAN可保存在下位机的周期性消息
//使能周期性消息，当index<0时，使能/禁用全部，当0<=index<16时，使能/禁用这个index的配置，其他值无效
//每种协议最多存16个周期性消息，index 0-15
WB_SHARED_EXPORT int    wbEnableCycleMessage(const wb_uint8_t *devName,
                                                    Protocol_T protocol,
                                                    wb_uint8_t enable,
                                                    wb_int16_t  index
                                             );
//设定/修改周期性消息
WB_SHARED_EXPORT int    wbUpdateCycleMessage(const wb_uint8_t *devName,
                                       TxDataMessage* message,//消息内容
                                       Protocol_T protocol, //协议
                                       wb_uint8_t   channel,//消息发送通道
                                       wb_int16_t  index,  //index
                                       wb_uint16_t cycle,//消息周期，ms，flexray消息此参数无用
                                       wb_uint16_t delay//消息延迟，ms，flexray消息此参数无用
                                       );
//当index<0时，全部删除
WB_SHARED_EXPORT int    wbRemoveCycleMessage(const wb_uint8_t *devName,
                                                wb_int16_t  index);
WB_SHARED_EXPORT int    wbGetCycleMessage(const wb_uint8_t *devName,
                                                wb_int16_t  index,
                                                Protocol_T* protocol,
                                                wb_uint8_t* channel,
                                                RxDataMessage* msg,
                                                wb_uint8_t* enable,
                                                wb_uint16_t *cycle,
                                                wb_uint16_t *delay
                                       );

/* 以下为系统配置相关函数，使用端口名操作，配置后可能会影响同一个设备的其他端口*/

WB_SHARED_EXPORT int  wbEnableEmbeddedEmulation(const wb_uint8_t *devName,wb_uint8_t enable);
WB_SHARED_EXPORT int  wbGetEmbeddedEmulationState(const wb_uint8_t *devName,wb_uint8_t* enable);
WB_SHARED_EXPORT int  wbGetSdCardCrc(const wb_uint8_t *devName,wb_uint8_t* crc,wb_uint8_t* leng);
WB_SHARED_EXPORT int  wbResetDevice(const wb_uint8_t *devName);

//下位机 使能/关闭某个端口，默认为全部使能
WB_SHARED_EXPORT int  wbGetDevChnState(const wb_uint8_t *devName,wb_uint8_t* state,wb_uint8_t* len);
//控制DO输出/关闭 ,为1时有输出
WB_SHARED_EXPORT int  wbTriggerOut(const wb_uint8_t *devName,wb_uint8_t high);
//读取mac地址
WB_SHARED_EXPORT int  wbGetMacAddr(const wb_uint8_t *devName,wb_uint8_t* addr,wb_uint8_t* len);
//读取modlename
WB_SHARED_EXPORT int  wbGetModelName(const wb_uint8_t *devName, wb_uint8_t* modelName, wb_uint8_t* len);
WB_SHARED_EXPORT int  wbGetCustomName(const wb_uint8_t *devName, wb_uint8_t* customName, wb_uint8_t* len);
//存储配置到下位机的rom
WB_SHARED_EXPORT int  wbSaveUserConfig(const wb_uint8_t *devName);
//恢复出厂设置
WB_SHARED_EXPORT int  wbRestoreToDefault(const wb_uint8_t *devName);

//获取/设置下位机以太网地址和端口
WB_SHARED_EXPORT int  wbGetIpSettings(const wb_uint8_t *devName,
                                               wb_uint32_t* ip,
                                               wb_uint32_t* mask,
                                               wb_uint32_t* gateway
                                        );
WB_SHARED_EXPORT int  wbSetIpAddress(const wb_uint8_t *devName,
                                    wb_uint32_t ip,
                                    wb_uint32_t mask,
                                    wb_uint32_t gateway
                                    );
//获取/设定下位机UDP通信的端口
WB_SHARED_EXPORT int  wbGetUdpPort(const wb_uint8_t *devName,
                                        wb_uint16_t* port
                                        );

WB_SHARED_EXPORT int  wbSetUdpPort(const wb_uint8_t *devName,
                                     wb_uint16_t port
                                     );
//获取/设置下位机时间
//获取时间： 返回 yyyy.MM.dd hh:mm:ss 格式的字符串,精确到秒
WB_SHARED_EXPORT int  wbGetDeviceTime(const wb_uint8_t *devName,
                                 wb_uint8_t* time,
                                 wb_uint8_t  leng
                                 );
//设置当前系统时间到设备
WB_SHARED_EXPORT int  wbSetLocalTimeToDevice(const wb_uint8_t *devName
                                            );
//设置用户指定的时间到设备 ，时间格式必须为 yyyy.MM.dd hh:mm:ss 格式
WB_SHARED_EXPORT int  wbSetUserTimeToDevice(const wb_uint8_t *devName,
                                            wb_uint8_t* time
                                              );

#ifdef __cplusplus
} // extern "C"
#endif

#endif // _SPXLAPI_H_
