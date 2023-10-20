#ifndef WIZBUS_DEVSETTING_H
#define WIZBUS_DEVSETTING_H
#include "wizbus_types.h"
#include "wizbus_message.h"

using namespace wizbus;
#ifdef __cplusplus
extern "C" {
#endif
/*下位机全局配置相关，下位机的全局配置根据下位机名字操作*/
//获取所有下位机名字，名字中间以逗号分隔
WB_SHARED_EXPORT int    wbGetDevNames(wb_int8_t *nameList, wb_uint16_t len);
//设置获取下位机变化时的回调函数
WB_SHARED_EXPORT int    wbSetDevChangeCallBack(DevInfoCallBack cb);
WB_SHARED_EXPORT int    wbClearDevChangeCallBack();
//向下位机发送原始数据 ,cmd形式为16进制字节数组，如 0xaf,0x80,0xc5
WB_SHARED_EXPORT int    wbSendRawDataToDev(const wb_int8_t *devName,
                                        wb_uint8_t* rawdata, /*数据指针*/
                                        wb_uint16_t len  /*长度*/
                                        );
//向下位机发送字符串形式的原始数据，cmd形式为字符串，如 "af80c5"
WB_SHARED_EXPORT int    wbSendRawDataStrToDev(const wb_int8_t *devName,
                                           wb_uint8_t* rawdata
                                           );
//注册//清除接收下位机原始数据消息的回调函数,所有该下位机上传的数据都可以通过此回调函数读取到
WB_SHARED_EXPORT int    wbSetRecvDevRawDataCallBack(const wb_int8_t *devName,
                                                 DevRawDataCallBack cb
                                                 );
WB_SHARED_EXPORT int    wbClearRecvDevRawDataCallBack(const wb_int8_t *devName
                                                   );


//向下位机发送配置的命令，并等待回复 ,cmd形式为16进制字节数组，如 0xaf,0x80,0xc5
WB_SHARED_EXPORT int    wbSendCommandWaitResponse(const wb_int8_t *devName,
                                               const wb_uint8_t* cmd,   //命令数据指针
                                               wb_uint16_t cmdLen, //命令长度
                                               wb_uint8_t* resp, //接收response的缓冲区
                                               wb_uint16_t* respLen, // 接收response缓冲区的长度，并返回实际接收的长度
                                               wb_uint32_t maxWaitTime //最长等待时间 ms
                                               );

//向下位机发送配置的命令，并等待回复 ,cmd形式为字符串，如 "af80c5"
WB_SHARED_EXPORT int    wbSendCommandStrWaitResponse(const wb_int8_t *devName,
                                                  const wb_int8_t* cmd,   //命令数据指针
                                                  wb_uint8_t* resp, //接收response的缓冲区
                                                  wb_uint16_t* respLen, // 接收response缓冲区的长度，并返回实际接收的长度
                                                  wb_uint32_t maxWaitTime //最长等待时间 ms
                                                  );
//可保存在下位机的周期性消息
//使能周期性消息，当index<0时，使能/禁用全部，当0<=index<16时，使能/禁用这个index的配置，其他值无效
//下位机最多存储16个周期性消息，index 0-15
WB_SHARED_EXPORT int    wbEnableCycleMessage(const wb_int8_t *devName,
                                          Protocol_T protocol,
                                          wb_uint8_t enable,
                                          wb_int16_t  index
                                          );
//设定/修改周期性消息
WB_SHARED_EXPORT int    wbUpdateCycleMessage(const wb_int8_t *devName,
                                          TxDataMessage* message,//消息内容
                                          Protocol_T protocol, //协议
                                          wb_uint8_t   channel,//消息发送通道
                                          wb_int16_t  index,  //index
                                          wb_uint16_t cycle,//消息周期，ms，flexray消息此参数无用
                                          wb_uint16_t delay//消息延迟，ms，flexray消息此参数无用
                                          );
//当index<0时，全部删除
WB_SHARED_EXPORT int    wbRemoveCycleMessage(const wb_int8_t *devName,
                                          wb_int16_t  index);
WB_SHARED_EXPORT int    wbGetCycleMessage(const wb_int8_t *devName,
                                       wb_int16_t  index,
                                       Protocol_T* protocol,
                                       wb_uint8_t* channel,
                                       RxDataMessage* msg,
                                       wb_uint8_t* enable,
                                       wb_uint16_t *cycle,
                                       wb_uint16_t *delay
                                       );

/* 以下为系统配置相关函数，使用端口名操作，配置后可能会影响同一个设备的其他端口*/

WB_SHARED_EXPORT int  wbEnableEmbeddedEmulation(const wb_int8_t *devName,wb_uint8_t enable);
WB_SHARED_EXPORT int  wbGetEmbeddedEmulationState(const wb_int8_t *devName,wb_uint8_t* enable);
WB_SHARED_EXPORT int  wbGetSdCardCrc(const wb_int8_t *devName,wb_uint8_t* crc,wb_uint8_t* leng);
WB_SHARED_EXPORT int  wbResetDevice(const wb_int8_t *devName);

//下位机 使能/关闭某个端口，默认为全部使能
WB_SHARED_EXPORT int  wbGetDevChnState(const wb_int8_t *devName,wb_uint8_t* state,wb_uint8_t* len);
//控制DO输出/关闭 ,为1时有输出
WB_SHARED_EXPORT int  wbTriggerOut(const wb_int8_t *devName,wb_uint8_t high);
//读取mac地址
WB_SHARED_EXPORT int  wbGetMacAddr(const wb_int8_t *devName,wb_uint8_t* addr,wb_uint8_t* len);
//读取modlename
WB_SHARED_EXPORT int  wbGetModelName(const wb_int8_t *devName, wb_uint8_t* modelName, wb_uint8_t* len);
WB_SHARED_EXPORT int  wbGetCustomName(const wb_int8_t *devName, wb_uint8_t* customName, wb_uint8_t* len);
//存储配置到下位机的rom
WB_SHARED_EXPORT int  wbSaveUserConfig(const wb_int8_t *devName);
//恢复出厂设置
WB_SHARED_EXPORT int  wbRestoreToDefault(const wb_int8_t *devName);

//获取/设置下位机以太网地址和端口
WB_SHARED_EXPORT int  wbGetIpSettings(const wb_int8_t *devName,
                                     wb_uint32_t* ip,
                                     wb_uint32_t* mask,
                                     wb_uint32_t* gateway
                                     );
WB_SHARED_EXPORT int  wbSetIpAddress(const wb_int8_t *devName,
                                    wb_uint32_t ip,
                                    wb_uint32_t mask,
                                    wb_uint32_t gateway
                                    );
//获取/设定下位机UDP通信的端口
WB_SHARED_EXPORT int  wbGetUdpPort(const wb_int8_t *devName,
                                  wb_uint16_t* port
                                  );

WB_SHARED_EXPORT int  wbSetUdpPort(const wb_int8_t *devName,
                                  wb_uint16_t port
                                  );
//获取/设置下位机时间
//获取时间： 返回 yyyy.MM.dd hh:mm:ss 格式的字符串,精确到秒
WB_SHARED_EXPORT int  wbGetDeviceTime(const wb_int8_t *devName,
                                     wb_uint8_t* time,
                                     wb_uint8_t  leng
                                     );
//设置当前系统时间到设备
WB_SHARED_EXPORT int  wbSetLocalTimeToDevice(const wb_int8_t *devName
                                            );
//设置用户指定的时间到设备 ，时间格式必须为 yyyy.MM.dd hh:mm:ss 格式
WB_SHARED_EXPORT int  wbSetUserTimeToDevice(const wb_int8_t *devName,
                                           wb_uint8_t* time
                                           );

#ifdef __cplusplus
} // extern "C"
#endif
#endif // WIZBUS_DEVSETTING_H
