#ifndef WIZBUS_CAN_H
#define WIZBUS_CAN_H

#include "wizbus_types.h"
#include "wizbus_message.h"

using namespace wizbus;
#ifdef __cplusplus
extern "C" {
#endif
//can读取回调函数原型
typedef void (*CanRecvCallBack)(
                            wb_uint8_t ,        /*flag：bit7：canfd指示，
                                                        bit6: 是否为可变波特率
                                                        bit5：远程帧指示，
                                                        bit0：tx/rx指示
                                                        */
                            wb_uint32_t ,       /*id*/
                            wb_uint8_t ,        /*数据长度*/
                            wb_uint8_t* ,       /*数据指针*/
                            wb_uint64_t,        /*消息时间*/
                            wb_uint16_t,         /*错误码*/
                            wb_int8_t*         //端口名字
                            );
//获取总线上所有CAN端口
WB_SHARED_EXPORT int    wbGetAvaliableCanChns( wb_int8_t *chns,
                                                wb_uint16_t len);
//打开/关闭CAN端口
WB_SHARED_EXPORT int    wbOpenCanChn(const wb_int8_t *chnName,
                                             wb_uint16_t bufferSize);
//是否开启接收功能
WB_SHARED_EXPORT int    wbCanChnEnableRecv(const wb_int8_t *chnName,
                                                    wb_int8_t enable);
WB_SHARED_EXPORT int    wbCloseCanChn(const wb_int8_t *chnName);
//设置波特率，波特率只能使用
WB_SHARED_EXPORT int    wbSetCanBaudrate(const wb_int8_t *chnName,
                                                wb_uint64_t baudrate);
WB_SHARED_EXPORT int    wbGetCanBaudrate(const wb_int8_t *chnName,
                                                wb_uint64_t* baudrate);

//设定/获取计算负载率的使能
WB_SHARED_EXPORT int    wbSetCanBusloadCalOption(const wb_int8_t *chnName,
                                      wb_uint8_t enable);
WB_SHARED_EXPORT int    wbGetCanBusloadCalOption(const wb_int8_t *chnName,
                                      wb_uint8_t* enable);

//读取当前CAN总线负载率 percent值 0-10000，实际值为 percent/100.0
WB_SHARED_EXPORT int    wbReadCurrentCanBusLoad(const wb_int8_t *chnName,
                                                      wb_uint16_t* percent,
                                                      wb_uint64_t* time);

//注册接收负载率的回调函数，负载率为下位机主动上传，可通过回调函数被动接收
WB_SHARED_EXPORT int    wbSetRecvCanBusloadCalCb(const wb_int8_t *chnName,
                                           BusLoadCallBack callback);
WB_SHARED_EXPORT int    wbClearRecvCanBusloadCalCb(const wb_int8_t *chnName);


//读取当前通道故障信息
WB_SHARED_EXPORT int    wbReadCanErrors(const wb_int8_t *chnName,
                                            wb_uint8_t* rxEffNumber, //发送错误帧个数
                                            wb_uint8_t* txEffNumber, //接收错误帧个数
                                            wb_uint32_t* lostNumber, //因为缓冲区满丢弃的个数
                                            wb_uint64_t* time);
//注册/清除接收错误帧个数的回调函数
WB_SHARED_EXPORT int    wbSetCanErrorsCb(const wb_int8_t *chnName,
                                      BusErrorCallBack callback);
WB_SHARED_EXPORT int    wbClearCanErrorsCb(const wb_int8_t *chnName);


//设定是否启用CAN-FD功能，和是否使用可变波特率
WB_SHARED_EXPORT int    wbGetCanfdOption(const wb_int8_t *chnName,
                                      wb_uint8_t *enable,
                                      wb_uint8_t *brs
                                      );

WB_SHARED_EXPORT int    wbSetCanfdOption(const wb_int8_t *chnName,
                                      wb_uint8_t enable,  //是否启用
                                      wb_uint8_t brsEnable //是否可变波特率
                                      );
//使用CANFD功能时，采用 brs时，设定数据段波特率 CanBaudrate 中定义的值
WB_SHARED_EXPORT int    wbSetCanDataBaudrate(const wb_int8_t *chnName,
                                                        wb_uint64_t baudrate);
WB_SHARED_EXPORT int    wbGetCanDataBaudrate(const wb_int8_t *chnName,
                                                        wb_uint64_t* baudrate);


WB_SHARED_EXPORT int    wbSetCanWorkMode(const wb_int8_t *chnName,
                                      wb_uint8_t mode  //0：normal mode，1：listen only mode
                                      );
WB_SHARED_EXPORT int    wbGetCanWorkMode(const wb_int8_t *chnName,
                                  wb_uint8_t* mode  //0：normal mode，1：listen only mode
                                  );
//设定/获取CAN收发器工作模式，mode：0 turbo mode,1:fifo mode
WB_SHARED_EXPORT int    wbSetCanTranciverType(const wb_int8_t *chnName,wb_uint8_t mode);
WB_SHARED_EXPORT int    wbGetCanTranciverType(const wb_int8_t *chnName,wb_uint8_t *mode);

//控制是否启用120Ω终端电阻
WB_SHARED_EXPORT int    wbEnableCanResistance(const wb_int8_t *chnName,
                                  wb_uint8_t enable  //0：不启用，1：启用
                                  );
WB_SHARED_EXPORT int    wbGetCanResistanceState(const wb_int8_t *chnName,
                                  wb_uint8_t* enable  //0：不启用，1：启用
                                  );

//设置Filter
WB_SHARED_EXPORT int    wbSetCanRecvFilter(const wb_int8_t *chnName,
                                           const wbMessageFilter *filter
                                           );
WB_SHARED_EXPORT int    wbSetCanRecvFilterEx(const wb_int8_t *chnName,
                                       wb_uint8_t direction,
                                       wb_uint8_t filterType,
                                       wb_uint8_t filterMode,
                                       MessageID* filterPara1,
                                       wb_uint32_t filterPara2,
                                       wb_uint8_t protocol
                                       );
WB_SHARED_EXPORT int    wbGetCanRecvFilter(const wb_int8_t *chnName,
                                           wbMessageFilter *filter
                                        );
WB_SHARED_EXPORT int    wbClearCanRecvFilter(const wb_int8_t *chnName); //清除过滤


//采样点配置和读取
WB_SHARED_EXPORT int    wbSetCanSamplePoint(const wb_int8_t *chnName,
                                                     wb_uint64_t rate,
                                                     wb_float32_t samplePoint,
                                                     wb_uint8_t option,
                                                     wb_uint8_t pro_seg,
                                                     wb_uint8_t phase_seg1,
                                                     wb_uint8_t phase_seg2,
                                                     wb_uint8_t preDivider,
                                                     wb_uint8_t rJumpwidth
                                               );
//获取当前的采样点配置
WB_SHARED_EXPORT int    wbGetUserCanSamplePoint(const wb_int8_t *chnName,
                                           wb_uint64_t* rate,
                                           wb_float32_t* samplePoint,
                                           wb_uint8_t* option,
                                           wb_uint8_t* pro_seg,
                                           wb_uint8_t* phase_seg1,
                                           wb_uint8_t* phase_seg2,
                                           wb_uint8_t* preDivider,
                                           wb_uint8_t* rJumpwidth
                                           );
//获取特定波特率和采样点对应的值
WB_SHARED_EXPORT int    wbGetDefaultCanSamplePoint(const wb_int8_t *chnName,
                                         wb_uint64_t rate,
                                         wb_float32_t samplePoint,
                                         wb_uint8_t* option,
                                         wb_uint8_t* pro_seg,
                                         wb_uint8_t* phase_seg1,
                                         wb_uint8_t* phase_seg2,
                                         wb_uint8_t* preDivider,
                                         wb_uint8_t* rJumpwidth
                                         );
//设定和获取canfd数据段采样点
WB_SHARED_EXPORT int    wbSetCanDataSamplePoint(const wb_int8_t *chnName,
                                         wb_uint64_t rate,
                                         wb_float32_t samplePoint,
                                         wb_uint8_t option,
                                         wb_uint8_t pro_seg,
                                         wb_uint8_t phase_seg1,
                                         wb_uint8_t phase_seg2,
                                         wb_uint8_t preDivider,
                                         wb_uint8_t rJumpwidth
                                         );
WB_SHARED_EXPORT int    wbGetCanDataUserSamplePoint(const wb_int8_t *chnName,
                                                  wb_uint64_t* rate,
                                                  wb_float32_t* samplePoint,
                                                  wb_uint8_t* option,
                                                  wb_uint8_t* pro_seg,
                                                  wb_uint8_t* phase_seg1,
                                                  wb_uint8_t* phase_seg2,
                                                  wb_uint8_t* preDivider,
                                                  wb_uint8_t* rJumpwidth
                                                  );
WB_SHARED_EXPORT int    wbGetCanDataDefaultSamplePoint(const wb_int8_t *chnName,
                                                         wb_uint64_t rate,
                                                         wb_float32_t samplePoint,
                                                         wb_uint8_t* option,
                                                         wb_uint8_t* pro_seg,
                                                         wb_uint8_t* phase_seg1,
                                                         wb_uint8_t* phase_seg2,
                                                         wb_uint8_t* preDivider,
                                                         wb_uint8_t* rJumpwidth
                                                         );
//发送CAN数据帧
WB_SHARED_EXPORT int    wbSendCanDataMessage(const wb_int8_t *chnName,
                                                    wb_uint32_t id, //can消息Id
                                                    wb_uint8_t* data,//数据
                                                    wb_uint8_t dataLen, //数据长度
                                                    wb_uint8_t option  //其他选项：bit7：是否使用canfd，bit6：是否使用变化波特率
                                              );
//发送CAN远程帧
WB_SHARED_EXPORT int    wbSendCanRemoteMessage(const wb_int8_t *chnName,
                                                      wb_uint32_t id, //can消息Id
                                                      wb_uint8_t dlc, //需要获得的数据长度
                                                      wb_uint8_t useCanfd=false  //是否使用canFd
                                                );
//读取一条CAN消息
WB_SHARED_EXPORT int    wbRecvCanMessage(const wb_int8_t *chnName,
                                       wb_uint8_t* flag,//bit7:canfd指示，bit6：brs指示，bit0：tx指示
                                       wb_uint32_t* id, //can消息Id
                                       wb_uint8_t* dataptr,//存储接收数据的数组
                                       wb_uint8_t* readDataLen, //存储接收数据数组的长度，并返回实际接收的长度
                                       wb_uint64_t* timeInfo, //消息时间
                                       wb_uint16_t* errCode , //错误码
                                       wb_uint32_t maxWaitTime  //最长读取时间 ms
                                       );

//清空本端口所有接收缓冲区的数据
WB_SHARED_EXPORT int    wbClearCanRecvBuffer(wb_int8_t *chnName);
//设置读取can消息的回调函数
WB_SHARED_EXPORT int    wbSetCanRecvCallBack(wb_int8_t *chnName,
                                              CanRecvCallBack callback);
WB_SHARED_EXPORT int    wbClearCanRecvCallBack(wb_int8_t *chnName);

//创建一个handle读取can消息，一个handle可以读取多路消息
WB_SHARED_EXPORT int    wbCreatCanRecvHandle(WB_HANDLE* phandle,wb_uint16_t bufferSize);
//销毁handle
WB_SHARED_EXPORT int    wbDestroyCanRecvHandle(WB_HANDLE handle);
//添加/删除收听的端口
WB_SHARED_EXPORT int    wbAddChnToCanHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
WB_SHARED_EXPORT int    wbRemoveChnFromCanHandle(const WB_HANDLE handle,const wb_int8_t *chnName);

//设置/清除filter
WB_SHARED_EXPORT int    wbSetRecvFilterToCanHandle(const WB_HANDLE handle,
                                                 const wbMessageFilter *filter
                                                );
WB_SHARED_EXPORT int    wbSetCanRecvFilterToCanHandleEx(const WB_HANDLE handle,
                                          wb_uint8_t direction,
                                          wb_uint8_t filterType,
                                          wb_uint8_t filterMode,
                                          MessageID* filterPara1,
                                          wb_uint32_t filterPara2,
                                          wb_uint8_t protocol
                                          );
WB_SHARED_EXPORT int    wbClearRecvFilterFromCanHandle(const WB_HANDLE handle);

//清除handle中当前缓冲区
WB_SHARED_EXPORT int    wbClearRecvBufferByCanHandle(const WB_HANDLE handle);

//注册handle接收消息回调函数
WB_SHARED_EXPORT int    wbSetRecvCallBackToCanHandle(const WB_HANDLE handle,
                                             CanRecvCallBack callback);
WB_SHARED_EXPORT int    wbClearRecvCallBackFromCanHandle(const WB_HANDLE handle);

//接收Handle消息
WB_SHARED_EXPORT int    wbRecvMessageByCanHandle(const WB_HANDLE handle,
                                                wb_uint8_t* flag,//bit0:canfd,bit1:remote frame,bit2:txframe
                                                wb_uint32_t* id, //can消息Id
                                                wb_uint8_t* dataptr,//接收数据的数组
                                                wb_uint8_t* readDataLen, //本帧接收到的数据长度
                                                wb_uint64_t* timeInfo, //消息时间
                                                wb_uint16_t* errCode , //错误码
                                                wb_uint32_t maxWaitTime , //最长读取时间 ms
                                                wb_int8_t portName[20]   // 此消息的端口名
                                         );



#ifdef __cplusplus
}
#endif
#endif // WIZBUS_CAN_H
