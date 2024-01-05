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

/*!
 *  初始化库,在开始使用库函数前必须调用此函数,否则程序将报错
 * \param 无
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbLibInit();

/*!
 *  程序运行结束前调用此函数，清除连接、结束后台线程
 * \param 无
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbLibExit();

/*!
 *  查询SDK通信端口和与iengine的连接状态
 * \param port  与iengine连接的端口
 * \param state  与iengine连接的状态，0：未连接，1：连接
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetPortCommWithIengine(wb_uint16_t *port,
                                                 wb_uint8_t* state);

/*!
 *  设定当和iengine连接状态变化时调用的回调函数，用户按需要设定
 * \param cb  回调函数指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    setCommWithIengineStateCallBack(CommStateCallBack cb);

/*!
 *  清除iengine连接状态变化时调用的回调函数
 * \param 无
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    clearCommWithIengineStateCallBack();

/*!
 *  设定SDK的日志级别
 * \param level 范围0-7
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetLogLevel(wb_uint8_t level);

/*!
 *  获取SDK当前版本，返回字符串
 * \param version：存储版本的接收区
 * \param len ：接收区长度
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetLibVersion(wb_uint8_t *version, wb_uint16_t len);//获取Lib版本

/*!
 *  获取下位机执行命令时最后一个错误，当Command返回 DEVICE_EXEC_COMMAND_ERROR 错误时，可以通过此函数查看具体错误信息
 * \param errorH：错误码高字节
 * \param errorL 错误码低字节
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetLastDeviceErrorCode(wb_uint8_t *errorH, wb_uint8_t* errorL);

/*!
 *  获取当前所有总线的所有接口，返回的端口名字列表是一个以逗号分隔的字符串，如 "can1,can2,can3,lin1,lin2"，应用层解析出每个端口名字
 * \param Chns：存放端口名的字节数组
 * \param len ：字节数组的长度
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetAvaliableChns(wb_int8_t *Chns, wb_uint16_t len);

/*!
 *  设置总线端口变化时主动通知的回调函数，用户根据需求设定
 * \param callback：回调函数指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetChnsChangeCallBack(PortInfoCallBack callback);

/*!
 *  清除总线端口变化时主动通知的回调函数
 * \param 无
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbClearChnsChangeCallBack();


/*!
 *  获取一个端口的物理层协议,协议在PROTOCOL_TYPE中定义
 * \param chnName：端口名
 * \param protocol：协议输出
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetProtocolByChnName(const wb_int8_t *chnName, wb_uint8_t* protocol);


/*!
 *  打开一个端口
 * \param chnName：端口名
 * \param rxQueueSize：该端口接收缓冲区大小,最大为20000帧,最小为1帧
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
//缩写
WB_SHARED_EXPORT int    wbOpenChn(const wb_int8_t *chnName,
                                         wb_uint16_t rxQueueSize
                                    );
/*!
 *  设定是否可以通过端口名接收数据
 * \param chnName：已经打开的端口名
 * \param enable：0：不接收，1：接收
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbEnableRecvByChn(const wb_int8_t *chnName,
                                              wb_int8_t enable /*0:不接收，1：接收*/);

/*!
 *  关闭一个已经打开的端口
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbCloseChn(const wb_int8_t *chnName); //关闭端口


//可保存在下位机的周期性消息
/*!
 *  设定/修改周期性消息，周期性消息设定完毕后需调用 wbSaveUserConfig 函数，下位机才会存储当前设定
 * \param chnName：已经打开的端口名
 * \param index：周期消息序号，范围0-15
 * \param cycle：周期消息的重复间隔，单位 ms
 * \param delay：第一帧周期性消息的延迟时间，单位 ms
 * \param message：周期性消息详细信息
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCycleMsgInHw(const wb_int8_t *chnName,
                                          wb_int16_t  index,  //index
                                          wb_uint16_t cycle,//消息周期，ms，flexray消息此参数无用
                                          wb_uint16_t delay,//消息延迟，ms，flexray消息此参数无用
                                          TxDataMessage* message//消息内容
                                          );

//使能周期性消息，当index<0时，使能/禁用全部，当0<=index<16时，使能/禁用这个index的配置，其他值无效
/*!
 *  使能周期性消息
 * \param chnName：已经打开的端口名
 * \param index：周期消息序号，当index<0时，使能/禁用全部，当0<=index<16时，使能/禁用这个index的配置，其他值无效
 * \param enable：1：使能，0：禁用
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbEnableCycleMsgInHw(const wb_int8_t *chnName,
                                          wb_int16_t  index,
                                          wb_uint8_t enable
                                          );


/*!
 *  删除周期性消息
 * \param chnName：已经打开的端口名
 * \param index：周期消息序号，当index<0 时删除该通道所有周期性消息，当 0-15时，删除对应index的消息，其他值返回错误
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbDelCycleMsgInHw(const wb_int8_t *chnName,
                                          wb_int16_t  index);
/*!
 *  读取一个周期性消息的配置信息
 * \param chnName：已经打开的端口名
 * \param index：周期消息序号，当 index为 0-15 时，读取对应index的消息，其他值返回错误
 * \param enable：周期性消息是否使能，1：使能，0：禁用
 * \param cycle：周期消息的重复间隔 单位 ms
 * \param delay：第一帧周期性消息的延迟时间 ，单位 ms
 * \param message：周期性消息详细信息
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetCycleMsgInHw(const wb_int8_t *portname,
                                       wb_int16_t  index,                                  
                                       wb_uint8_t* enable,
                                       wb_uint16_t *cycle,
                                       wb_uint16_t *delay,
                                       RxDataMessage* msg
                                       );


/*!
 *  设定一个端口接收消息时的滤波参数，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param chnName：已经打开的端口名
 * \param filter：过滤参数结构体指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetRecvFilter(const wb_int8_t *chnName,
                                     const wbMessageFilter *filter);

/*!
 *  设定一个端口接收消息时的滤波参数的另一种函数原型，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param chnName：已经打开的端口名
 * \param 为wbMessageFilter 结构体的展开，详细作用见wbMessageFilter说明
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetRecvFilterParamit(const wb_int8_t *chnName,
                                                wb_uint8_t direction,
                                                wb_uint8_t filterType,
                                                wb_uint8_t filterMode,
                                                MessageID* idList,
                                                wb_uint32_t idLen,
                                                wb_uint8_t protocol
                                          );

/*!
 *  获取一个端口已经配置的filter信息
 * \param chnName：已经打开的端口名
 * \param filter ：接收filter信息的结构体
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetRecvFilter(const wb_int8_t *chnName,wbMessageFilter* filter);

/*!
 *  清除一个端口的filter功能
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbClearRecvFilter(const wb_int8_t *chnName); //清除过滤

/*!
 *  把一个端口的接收缓冲区数据清空
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbClearRecvQueue(const wb_int8_t *chnName);
//端口接收消息

/*!
 *  发送消息
 * \param chnName：已经打开的端口名
 * \param msg：待发送的消息
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSendMsg(const wb_int8_t *chnName, TxDataMessage* msg);

/*!
 *  读取接收消息，返回条件：
 * \param chnName：已经打开的端口名
 * \param IN msg：存放消息的数组
 * \param msgNum：调用时传入数组元素个数，返回时传出实际读取的消息个数
 * \param maxWaitTime：最长等待时间（单位：ms），为0时为无限长
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbRecvMsg(const wb_int8_t *chnName,
                                       RxDataMessage* msg,
                                       wb_uint16_t *msgNum,
                                       wb_uint32_t maxWaitTime
                                    );

/*!
 *  通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wbRecvMsg函数将读取不到消息，用户根据需要使用
 * \param chnName：已经打开的端口名
 * \param callback：接收消息的回调函数指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetMsgRecvCallBack(const wb_int8_t *chnName,
                                            FUNCTIONCALLBACK callback);

/*!
 *  清除一个端口的接收回调函数
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbClearMsgRecvCallBack(const wb_int8_t *chnName);


/*!
 *  创建/删除接收的Handel，通过Handel，一个Handle可以接收多个端口消息，handle默认为接收开启的
 * \param recvHandle：handle指针
 * \param maxBuffer：最大消息缓存数量
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbCreateRecvHandle(WB_HANDLE* recvHandle,
                                          wb_uint16_t rxQueueSize);

/*!
 *  销毁一个已创建的handle
 * \param handle：handle对象
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbDestroyRecvHandle(const WB_HANDLE handle);

/*!
 *  销毁所有已创建的handle
 * \param 无
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbDestroyAllRecvHandle();//清除所有Handle

/*!
 *  添加/删除接听端口到handle中
 * \param handle：handle对象
 * \param chnName：端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbBindChnToHandle(const WB_HANDLE handle,
                                        const wb_int8_t *chnName);
WB_SHARED_EXPORT int    wbUnbindChnFromHandle(const WB_HANDLE handle,
                                              const wb_int8_t *chnName);


/*!
 *  设定一个handle接收消息时的滤波参数，一个handle同时只能设定一个filter，
 *  后设定的覆盖先设定的
 * \param handle：已创建的handle
 * \param filter：滤波参数结构体指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
// wbSetRecvFilterToHandle->BindFilterToRecvHandle
WB_SHARED_EXPORT int    wbBindFilterToHandle(const WB_HANDLE handle,
                                              const wbMessageFilter *filter
                                         );

/*!
 *  设定一个handle接收消息时的滤波参数的另一种函数原型，
 *  一个handle同时只能设定一个filter，后设定的覆盖先设定的
 * \param handle：已创建的handle
 * \param 为wbMessageFilter 结构体的展开，详细作用见wbMessageFilter说明
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetFilterParaOfHandle(const WB_HANDLE handle,
                                       wb_uint8_t direction,
                                       wb_uint8_t filterType,
                                       wb_uint8_t filterMode,
                                       MessageID* idList,
                                       wb_uint32_t idLen,
                                       wb_uint8_t protocol
                                       );

/*!
 *  清除一个handle的filter功能
 * \param handle：已经打开的handle
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbUnbindFilterFromHandle(const WB_HANDLE handle);

/*!
 *  清除Handle缓冲区当前数据
 * \param handle：已经打开的handle
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
// Queue
WB_SHARED_EXPORT int    wbClearRecvQueueByHandle(const WB_HANDLE handle);

/*!
 *  给handle注册/清除接收回调函数
 * \param handle：已经打开的handle
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetRecvCallBackToHandle(const WB_HANDLE handle,
                                       FUNCTIONCALLBACK callback);
WB_SHARED_EXPORT int    wbClearRecvCallBackFromHandle(const WB_HANDLE handle);


/*!
 *  通过handle接收消息
 * \param handle：已经打开的handle
 * \param msg：存储接收消息的结构体数组
 * \param msgNum：数组长度
 * \param maxWaitTime：最长读取时间，0时为无限长
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbRecvMsgByHandle(const WB_HANDLE handle,
                                   RxDataMessage* msg, /*接收消息的数组*/
                                   wb_uint16_t* msgNum, /*接收数组长度*/
                                   wb_uint32_t maxWaitTime /*最长等待时间*/
                                   );

#ifdef __cplusplus
} // extern "C"
#endif

#endif // _SPXLAPI_H_
