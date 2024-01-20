#ifndef WIZBUS_FLEXRAY_H
#define WIZBUS_FLEXRAY_H

#include "wizbus_types.h"
#include "wizbus_message.h"
#include "wizbus_FixbexType.h"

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
                                    wb_uint8_t,     /*cyclecount*/
                                    wb_uint8_t,     /*数据长度*/
                                    wb_uint8_t*,    /*数据指针*/
                                    wb_uint64_t,    /*消息时间*/
                                    wb_uint16_t,     /*错误码*/
                                    wb_int8_t* ,    /*消息名字*/
                                    wb_int8_t*     /*端口名字*/
                                );
//获取总线上所有flexray接口
WB_SHARED_EXPORT int  wbGetAvaliableFrChns(wb_int8_t *portinfo, wb_uint16_t len);
//打开/关闭flexray断口
WB_SHARED_EXPORT int  wbOpenFrChn(const wb_int8_t *chnName/*端口名字*/, wb_uint16_t rxQueueSize/*端口接收缓冲区大小*/);
WB_SHARED_EXPORT int  wbCloseFrChn(const wb_int8_t *chnName);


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
//设定一个周期性发送的消息，该消息会定时发送
WB_SHARED_EXPORT int    wbSetFrTimeTriggerMsg(const wb_int8_t *chnName,
                                                    wb_uint8_t  option,  //其他选项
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
WB_SHARED_EXPORT int    wbSaveFrTimeTriggerMsg(const wb_int8_t *chnName,
                                              wb_uint16_t slotid,
                                              wb_uint8_t offset,
                                              wb_uint8_t repetition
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
                                       wb_uint8_t* repetition, //flexray消息repitetion
                                       wb_uint8_t* cycleCount, //flexray消息的cycle count
                                       wb_uint8_t* dataptr,//接收数据的数组
                                       wb_uint8_t* dataLen, //本帧接收到的数据长度
                                       wb_uint64_t* timeStamp , //消息时间
                                       wb_uint16_t* errcode , //错误码
                                       wb_int8_t   msgName[120] , //用户至少分配120字节的数组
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
                                                wb_uint8_t* cycleCount, //flexray消息cyclecount
                                                wb_uint8_t* dataptr,//接收数据的数组
                                                wb_uint8_t* readDataLen, //本帧接收到的数据长度
                                                wb_uint64_t* timeinfo , //消息时间
                                                wb_uint16_t* errcode , //错误码                                               
                                                wb_int8_t msgName[120],   // 此消息的端口名
                                                wb_int8_t chnName[20],   // 此消息的端口名
                                                wb_uint32_t maxWaitTime //最长读取时间 ms
                                              );


//以下为flexray fibex相关接口
WB_SHARED_EXPORT int   wbLoadFibexFile(const char* chnName,const char* fibexPath);

WB_SHARED_EXPORT int   wbUnloadFibexFile(const char* chnName);

/*!
 * 获取fibex数据库中ecu节点的信息
 * \param ecuname 分配的存储名字的空间，返回一个C风格字符串，名字间以 ',' 分隔，如 "CEM,VGM,ASDM"
 * \param length 分配的接收数组的长度
 * \return 命令执行结果：-1：未载入数据库，-2：xml数据库错误，-3：ecu节点名错误（未找到）；0：无错误
 * */
WB_SHARED_EXPORT int   wbGetFibexEcuList(const char* chnName,
                                       char* ecuName,
                                       wb_uint16_t length);

/*!
 * 把数据库中节点配置信息导出到文件
 * \param ecuname 节点名
 * \param filePath 导出的文件路径
 * \return 命令执行结果：-1：未载入数据库，-2：xml数据库错误，-3：ecu节点名错误（未找到）；0：无错误
 * */
WB_SHARED_EXPORT int   wbExportEcuParaToFile(const char* chnName,
                                           const char* ecuName,
                                           const char* filePath);
WB_SHARED_EXPORT int   wbImportEcuParaFromFile(const char* chnName,
                                             const char* filePath);

/*!
 * 配置wizbus flexray 通讯参数
 * \param portname 要配置的Fr端口
 * \param ecuname 数据库中节点的名字
 * \param toSlave 是否配置到从机，对于 5282，内部有2个felxray，从机只作为冷启动节点使用，无法对外通信；
 * 对于5252，内部只有1个 flexray，该参数设为false
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int   wbSetFrProtocolPara( const char *chnName,
                                            const char* ecuName,
                                            wb_uint8_t toSlave //0：设定主机参数，1：设定从机参数
                                         );

/*!
 * 修改一个信号的raw 值，如果之前信号已经配置到下位机，会更新下位机中信号的值
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \param signal_name 数据库该帧中信号的的名字
 * \return 命令执行结果：
 * */

WB_SHARED_EXPORT int   wbChangeFrSignalRawValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              wb_int64_t rawValue);

/*!
 * 修改一个信号的phy 值，如果之前信号已经配置到下位机，会更新下位机中信号的值
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \param signal_name 数据库该帧中信号的的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int   wbChangeFrSignalPhyValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              double phyNalue);

/*!
 * 发送一帧数据一次
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbSendFrFrameOnce(const char* chnName,
                                        const char *frameName);

/*!
 * 把一帧数据配置到下位机，下位机将开始发送此帧数据
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbStartSendFrFrame(const char* chnName,
                                        const char *frameName);
/*!
 * 从下位机中删除此帧，下位机将停止发送此帧数据
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbStopSendFrFrame(const char* chnName,
                                       const char *frameName);

/*!
 * 保存一帧数据到下位机，下位机会在上电时自动发送
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbSaveFrFrameToDevice(const char* chnName,
                                           const char *frameName);
/*!
 * 从下位机中删除已经保存的一帧数据
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbDelFrFrameFromDevice(const char* chnName,
                                            const char *frameName);

/*!
 * 读取一个信号的raw值
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbGetFrSignalRawValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           wb_uint64_t* rawValue);
/*!
 * 读取一个信号的phy值
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbGetFrSignalPhyValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           double* phyValue);

/*!
 * 读取数据库中定义的所有消息列表
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetAllFrFrameNames(const char* chnName,
                                          char msgsName[][120],
                                          int *number);
/*!
 * 读取数据库中定义的所有消息列表
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetAllFrSignalNames(const char* chnName,
                                           char signalNames[][120],
                                           int *number);

/*!
 *  获取一帧消息中的所有信号
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetFrSignalsInFrame(const char* chnName,
                                           const char* frameName,
                                           char signalNames[][120],
                                           int *length);

/*!
 *  获取一帧消息的详细信息
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetFrFrameInfo(const char* chnName,
                                      const char* frameName,
                                      FibexFrameInfo *msgInfo);
/*!
 *  获取一个信号的详细信息
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetFrSignalInfo(const char* chnName,
                                       const char* signalName,
                                       FibexSignalInfo *signalInfo);

#ifdef __cplusplus
}
#endif
#endif // WIZBUS_CAN_H
