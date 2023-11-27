#ifndef WIZBUS_LIN_H
#define WIZBUS_LIN_H
#include "wizbus_types.h"
#include "wizbus_message.h"

#ifdef __cplusplus
extern "C" {
#endif
using namespace wizbus;
typedef void (*LinRecvCallBack)(
                            wb_uint8_t /*是否为发送的消息标志*/,
                            wb_uint8_t /*id*/,
                            wb_uint8_t /*数据长度*/,
                            wb_uint8_t* /*数据指针*/,
                            wb_uint8_t /*校验和*/,
                            wb_uint64_t,/*消息时间*/
                            wb_uint16_t,/*错误码*/
                            wb_int8_t*  /*端口名*/
                            );//can读取回调函数原型
//获取总线上所有LIN端口
WB_SHARED_EXPORT int  wbGetAvaliableLinChns(wb_int8_t *chns,
                                           wb_uint16_t length);
//打开lin端口
WB_SHARED_EXPORT int  wbOpenLinChn(const wb_int8_t *chnName, wb_uint16_t buffersize);
//是否开启接收功能
WB_SHARED_EXPORT int  wbLinChnEnablePolling(const wb_int8_t *chnName,
                                           wb_int8_t enable);
WB_SHARED_EXPORT int  wbCloseLinChn(const wb_int8_t *chnName);
//设置/读取lin波特率，lin波特率范围: [1K,20K]
WB_SHARED_EXPORT int  wbSetLinBaudrate(const wb_int8_t *chnName,wb_uint16_t rate);
WB_SHARED_EXPORT int  wbGetLinBaudrate(const wb_int8_t *chnName,wb_uint16_t *rate);

//设定/获取 下位机lin版本，version，0：lin1.3 1:lin2.0
WB_SHARED_EXPORT int  wbSetLinVersion(const wb_int8_t *chnName,wb_uint8_t version);
WB_SHARED_EXPORT int  wbGetLinVersion(const wb_int8_t *chnName,wb_uint8_t *version);

//Master 发送Lin头，ID不包括PID
WB_SHARED_EXPORT int  wbSendLinHead(const wb_int8_t *chnName,wb_uint8_t id);
//Master 发送Lin头和数据
WB_SHARED_EXPORT int  wbSendLinHeadWithData(const wb_int8_t *chnName,
                                               wb_uint8_t id,
                                               wb_uint8_t* data,
                                               wb_uint8_t length,
                                               wb_uint8_t autoCheckSum /*是否需要下位机计算校验,0:不需要，1：需要*/);

//添加/修改一条Lin Slave消息,添加消息默认为不使能
WB_SHARED_EXPORT int  wbSetLinSlaveData(const wb_int8_t *chnName,
                                             wb_uint8_t id /*ID范围为 0x00-0x3f*/,
                                             wb_uint8_t* data,
                                             wb_uint8_t length,
                                             wb_uint8_t autoCheckSum);
//使能/禁用Slave消息
WB_SHARED_EXPORT int  wbEnableLinSlaveData(const wb_int8_t *chnName,
                                       wb_uint8_t id, /*当id==0xff时，操作所有已配置消息，id在[0x00,0x3f]之间时，操作单个id*/
                                       wb_uint8_t enable);
//移除lin的某一个id的slave消息配置
WB_SHARED_EXPORT int  wbRemoveLinSlaveData(const wb_int8_t *chnName,
                                          wb_uint8_t id /*当id为0xff时，移除所有消息，id在[0x00,0x3f]之间时，移除单个id*/
                                          );
//获取已配置的slave消息的ID
WB_SHARED_EXPORT int  wbGetSlaveIds(const wb_int8_t *chnName,wb_uint8_t* ids,wb_uint8_t* idNum);
//根据ID获取已配置slave消息的具体参数
WB_SHARED_EXPORT int  wbGetSlaveDataInfoById(const wb_int8_t *chnName,wb_uint8_t id,
                                        wb_uint8_t* enable,
                                        wb_uint8_t* autoCheckSum,
                                        wb_uint8_t* data,
                                        wb_uint8_t* dataLen);

//设定Lin消息接收滤波
WB_SHARED_EXPORT int  wbSetLinRecvFilter(const wb_int8_t *chnName,const wbMessageFilter *filter);
WB_SHARED_EXPORT int  wbSetLinRecvFilterEx(const wb_int8_t *chnName,
                                                     wb_uint8_t direction,
                                                     wb_uint8_t filterType,
                                                     wb_uint8_t filterMode,
                                                     MessageID* idList,
                                                     wb_uint32_t idLen,
                                                     wb_uint8_t protocol
                                                     );
WB_SHARED_EXPORT int  wbClearLinRecvFilter(const wb_int8_t *chnName);

//清空Lin接收消息缓冲区
WB_SHARED_EXPORT int  wbClearLinRecvBuffer(const wb_int8_t *chnName);
//读取lin消息
WB_SHARED_EXPORT int  wbRecvLinMessage(const wb_int8_t *chnName,
                                         wb_uint8_t* flag, //bit0:是否为接收指示,bit1 为是有有校验和标志
                                         wb_uint8_t* id,
                                         wb_uint8_t* data,
                                         wb_uint8_t* dataLen,
                                         wb_uint8_t* checkSum,
                                         wb_uint64_t* timestamp,
                                         wb_uint16_t* errorcode,
                                         wb_uint32_t maxWaitTime //最长读取时间
                                         );
//注册接收Lin消息的回调函数
WB_SHARED_EXPORT int  wbSetLinRecvCallBack(const wb_int8_t *chnName,LinRecvCallBack);
WB_SHARED_EXPORT int  wbClearLinRecvCallBack(const wb_int8_t *chnName);



//以下函数为通过HANDLE接收消息方法，通过一个HANDLE,可以按时间顺序接收多个通道消息
//创建一个handle读取can消息，一个handle可以读取多路消息
WB_SHARED_EXPORT int  wbCreatLinRecvHandle(WB_HANDLE* phandle,wb_uint16_t bufferSize);
//销毁handle
WB_SHARED_EXPORT int  wbDestroyLinRecvHandle(WB_HANDLE handle);
//添加/删除收听的端口
WB_SHARED_EXPORT int  wbAddChnToLinHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
WB_SHARED_EXPORT int  wbRemoveChnFromLinHandle(const WB_HANDLE handle,const wb_int8_t *chnName);

//设置/清除filter
WB_SHARED_EXPORT int  wbSetRecvFilterToLinHandle(const WB_HANDLE handle,
                                                const wbMessageFilter *filter
                                                );
WB_SHARED_EXPORT int  wbSeRecvFilterToLinHandleEx(const WB_HANDLE handle,
                                          wb_uint8_t direction,
                                          wb_uint8_t filterType,
                                          wb_uint8_t filterMode,
                                          MessageID* idList,
                                          wb_uint32_t idLen,
                                          wb_uint8_t protocol
                                          );
WB_SHARED_EXPORT int  wbClearRecvFilterFromLinHandle(const WB_HANDLE handle);

//清除handle中当前缓冲区
WB_SHARED_EXPORT int  wbClearRecvBufferByLinHandle(const WB_HANDLE handle);

//注册handle接收消息回调函数
WB_SHARED_EXPORT int  wbSetRecvCallBackToLinHandle(const WB_HANDLE handle,
                                                  LinRecvCallBack callback);
WB_SHARED_EXPORT int  wbClearRecvCallBackFromLinHandle(const WB_HANDLE handle);

//接收Handle消息
WB_SHARED_EXPORT int  wbRecvMessageByLinHandle(const WB_HANDLE handle,
                                              wb_uint8_t* flag, //bit0:1 tx
                                              wb_uint8_t* id, //LIN消息Id
                                              wb_uint8_t* dataptr,//接收数据的数组
                                              wb_uint8_t* readDataLen, //本帧接收到的数据长度
                                              wb_uint8_t* checkSum,
                                              wb_uint64_t* timeInfo, //消息时间
                                              wb_uint16_t* errCode , //错误码
                                              wb_uint32_t maxWaitTime , //最长读取时间 ms
                                              wb_int8_t portName[MAX_PORTNAME_LEN]   // 此消息的端口名
                                              );
#ifdef __cplusplus
}
#endif
#endif // WIZBUS_LIN_H
