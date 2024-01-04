#ifndef WIZBUS_CAN_H
#define WIZBUS_CAN_H

#include "wizbus_types.h"
#include "wizbus_message.h"

using namespace wizbus;
#ifdef __cplusplus
extern "C" {
#endif
/*!
 *  接收can消息详细信息回调函数原型，用于不适合使用RxDataMessage 结构体接收的场合
 * \param  见参数注释
 * \return 无
 * */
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

/*!
 *  获取总线上所有CAN端口，返回的端口名字列表是一个以逗号分隔的字符串，如 "can1,can2,can3，应用层解析出每个端口名字。只会返回CAN端口
 * \param Chns：存放端口名的字节数组
 * \param len ：字节数组的长度
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetAvaliableCanChns( wb_int8_t *chns,
                                                wb_uint16_t len);
/*!
 *  打开CAN端口，只接受CAN协议端口名，其他类型端口无法打开
 * \param chnName：端口名
 * \param bufferSize：该端口接收缓冲区大小,最大为20000,最小为1
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbOpenCanChn(const wb_int8_t *chnName,
                                           wb_uint16_t rxQueueSize);

/*!
 *  设定是否可以通过端口名接收数据
 * \param chnName：已经打开的端口名
 * \param enable：0：不接收，1：接收
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbEnableRecvByCanChn(const wb_int8_t *chnName,
                                                 wb_int8_t enable);

/*!
 *  关闭端口
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbCloseCanChn(const wb_int8_t *chnName);


/*!
 *  设定该通道CAN波特率
 * \param chnName：已经打开的CAN端口名
 * \param baudrate：波特率，见wizbus_typde.h 中CanBaudrate枚举定义
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCanBaudrate(const wb_int8_t *chnName,
                                                wb_uint64_t baudrate);

/*!
 *  获取该通道CAN的波特率
 * \param chnName：已经打开的端口名
 * \param baudrate：获取到的波特率，见wizbus_typde.h 中CanBaudrate枚举定义
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetCanBaudrate(const wb_int8_t *chnName,
                                               wb_uint64_t* baudrate);

/*!
 *  设定是否启用该CAN通道负载率统计功能
 * \param chnName：已经打开的端口名
 * \param enable：1：启用，0：停用
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbEnableCanBusloadCal(const wb_int8_t *chnName,
                                      wb_uint8_t enable);

/*!
 *  获取该通道负载率使能状态
 * \param chnName：已经打开的端口名
 * \param enable：1：启用，0：停用
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetCanBusloadCalState(const wb_int8_t *chnName,
                                      wb_uint8_t* enable);

/*!
 *  读取该CAN通道的负载率
 * \param chnName：已经打开的端口名
 * \param percent：percent值 0-10000，实际值为 percent/100.0
 * \param time：下位机负载率的计算时间，
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbReadCanBusLoad(const wb_int8_t *chnName,
                                               wb_uint16_t* percent,
                                               wb_uint64_t* time);

/*!
 *  注册接收负载率的回调函数，负载率为下位机主动上传，可通过回调函数被动接收
 * \param chnName：已经打开的端口名
 * \param callback：接收负载率的回调函数指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCanBusloadCallback(const wb_int8_t *chnName,
                                           BusLoadCallBack callback);

/*!
 *  清除接收负载率的回调函数
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbClearCanBusloadCallback(const wb_int8_t *chnName);


//读取当前通道故障信息
/*!
 *  读取该通道当前的故障状态
 * \param chnName：已经打开的端口名
 * \param rxEffNumber：接收时产生的故障计数
 * \param txEffNumber：发送时产生的故障计数
 * \param lostNumber：因为总线故障、超载等原因导致丢弃的帧数
 * \param time：故障上报的时间
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbReadCanErrorStatistics(const wb_int8_t *chnName,
                                            wb_uint8_t* rxErrNumber, //发送错误帧个数
                                            wb_uint8_t* txErrNumber, //接收错误帧个数
                                            wb_uint32_t* lostNumber, //因为缓冲区满丢弃的个数
                                            wb_uint64_t* time);
/*!
 *  注册/清除读取该通道当前的故障状态的回调函数
 * \param chnName：已经打开的端口名
 * \param callback：读取故障的回调函数指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCanErrorCallback(const wb_int8_t *chnName,
                                      BusErrorCallBack callback);
WB_SHARED_EXPORT int    wbClearCanErrorCallback(const wb_int8_t *chnName);


/*!
 *  获取/设定是否启用CAN-FD功能，和是否使用可变波特率
 * \param chnName：已经打开的端口名
 * \param enable：是否启用CANFD，1：启用，0：停用
 * \param brsEnable：是否启用brs，1：启用，0：停用
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetCanfdOption(const wb_int8_t *chnName,
                                      wb_uint8_t *enable,
                                      wb_uint8_t *brsEnable
                                      );

WB_SHARED_EXPORT int    wbSetCanfdOption(const wb_int8_t *chnName,
                                      wb_uint8_t enable,  //是否启用
                                      wb_uint8_t brsEnable //是否可变波特率
                                      );

/*!
 *  使用CANFD功能时，采用 brs时，设定/获取数据段波特率
 * \param chnName：已经打开的端口名
 * \param baudrate：数据段波特率
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCanDataBaudrate(const wb_int8_t *chnName,
                                                        wb_uint64_t baudrate);
WB_SHARED_EXPORT int    wbGetCanDataBaudrate(const wb_int8_t *chnName,
                                                        wb_uint64_t* baudrate);

/*!
 *  设定/获取该CAN端口的工作模式
 * \param chnName：已经打开的端口名
 * \param mode：0：数据收发模式，1：只听模式
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCanWorkMode(const wb_int8_t *chnName,
                                      wb_uint8_t mode  //0：normal mode，1：listen only mode
                                      );
WB_SHARED_EXPORT int    wbGetCanWorkMode(const wb_int8_t *chnName,
                                         wb_uint8_t* mode  //0：normal mode，1：listen only mode
                                  );

/*!
 *  设定/获取该CAN端口的收发器发送模式
 * \param chnName：已经打开的端口名
 * \param mode：0 turbo mode,1:fifo mode
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCanTxQueueType(const wb_int8_t *chnName,
                                                    wb_uint8_t mode);
WB_SHARED_EXPORT int    wbGetCanTxQueueType(const wb_int8_t *chnName,
                                                    wb_uint8_t *mode);

/*!
 *  设定/获取该CAN端口是否启用120Ω终端电阻
 * \param chnName：已经打开的端口名
 * \param enable：0 disable,1:enable
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
//wbEnableCanResistance->Resistor
WB_SHARED_EXPORT int    wbEnableCanResistor(const wb_int8_t *chnName,
                                  wb_uint8_t enable  //0：不启用，1：启用
                                  );
WB_SHARED_EXPORT int    wbGetCanResistorState(const wb_int8_t *chnName,
                                  wb_uint8_t* enable  //0：不启用，1：启用
                                  );

/*!
 *  设定该CAN端口接收消息时的滤波参数，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param chnName：已经打开的端口名
 * \param filter：滤波参数结构体指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCanRecvFilter(const wb_int8_t *chnName,
                                           const wbMessageFilter *filter
                                           );
/*!
 *  设定该CAN端口接收消息时的滤波参数的另一种函数原型，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param chnName：已经打开的端口名
 * \param 为wbMessageFilter 结构体的展开，详细作用见wbMessageFilter说明
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCanRecvFilterParamit(const wb_int8_t *chnName,
                                       wb_uint8_t direction,
                                       wb_uint8_t filterType,
                                       wb_uint8_t filterMode,
                                       MessageID* filterPara1,
                                       wb_uint32_t filterPara2,
                                       wb_uint8_t protocol
                                       );

/*!
 *  获取该CAN端口已经配置的filter信息
 * \param chnName：已经打开的端口名
 * \param filter ：接收filter信息的结构体
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetCanRecvFilter(const wb_int8_t *chnName,
                                           wbMessageFilter *filter
                                        );

/*!
 *  清除一个端口的filter功能
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbClearCanRecvFilter(const wb_int8_t *chnName); //清除过滤


/*!
 *  设定CAN通道的用户自定义采样点
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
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
/*!
 *  读取CAN通道的用户自定义采样点
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetCanSamplePoint(const wb_int8_t *chnName,
                                           wb_uint64_t* rate,
                                           wb_float32_t* samplePoint,
                                           wb_uint8_t* option,
                                           wb_uint8_t* pro_seg,
                                           wb_uint8_t* phase_seg1,
                                           wb_uint8_t* phase_seg2,
                                           wb_uint8_t* preDivider,
                                           wb_uint8_t* rJumpwidth
                                           );

/*!
 *  读取CAN通道特定波特率和采样点对应的值
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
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

/*!
 *  设定CANFD数据段采样点
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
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

/*!
 *  获取CANFD数据段采样点
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbGetCanDataSamplePoint(const wb_int8_t *chnName,
                                                  wb_uint64_t* rate,
                                                  wb_float32_t* samplePoint,
                                                  wb_uint8_t* option,
                                                  wb_uint8_t* pro_seg,
                                                  wb_uint8_t* phase_seg1,
                                                  wb_uint8_t* phase_seg2,
                                                  wb_uint8_t* preDivider,
                                                  wb_uint8_t* rJumpwidth
                                                  );

/*!
 *  读取CANFD 数据段特定波特率和采样点对应的值
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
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

/*!
 *  发送CAN数据帧
 * \param chnName：已经打开的端口名
 * \param id：该消息id
 * \param data：指向数据的字节数组首地址
 * \param dataLen：需要发送的数据长度
 * \param option：其他选项：bit7：是否使用canfd，bit6：是否使用变化波特率
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSendCanDataMsg(const wb_int8_t *chnName,
                                                    wb_uint32_t id, //can消息Id
                                                    wb_uint8_t* data,//数据
                                                    wb_uint8_t dataLen, //数据长度
                                                    wb_uint8_t option  //其他选项：bit7：是否使用canfd，bit6：是否使用变化波特率
                                              );

/*!
 *  发送CAN数据帧
 * \param chnName：已经打开的端口名，目前下位机不支持
 * \param id：该消息id
 * \param dlc：需要获得的数据长度
 * \param useCanfd：是否使用canFd
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSendCanRemoteMsg(const wb_int8_t *chnName,
                                                      wb_uint32_t id, //can消息Id
                                                      wb_uint8_t dlc, //需要获得的数据长度
                                                      wb_uint8_t useCanfd=false  //是否使用canFd
                                                );
/*!
 *  读取一条CAN消息，读取的消息存放在简单数据类型中（非结构体）
 * \param chnName：已经打开的端口名
 * \param flag：该消息的其他标识，bit7:canfd指示，bit6：brs指示，bit0：tx指示
 * \param id：该消息id
 * \param data：存储接收数据的数组
 * \param dataLen：调用时传入data数组的长度，返回时传出实际读取到的数据长度
 * \param timeStamp：该消息的发送/接收时间
 * \param errCode：错误码
 * \param maxWaitTime：最长读取时间 ms
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbRecvCanMsg(const wb_int8_t *chnName,
                                       wb_uint8_t* flag,//bit7:canfd指示，bit6：brs指示，bit0：tx指示
                                       wb_uint32_t* id, //can消息Id
                                       wb_uint8_t* data,//存储接收数据的数组
                                       wb_uint8_t* dataLen, //存储接收数据数组的长度，并返回实际接收的长度
                                       wb_uint64_t* timeStamp, //消息时间
                                       wb_uint16_t* errCode , //错误码
                                       wb_uint32_t maxWaitTime  //最长读取时间 ms
                                       );


/*!
 *  把一个CAN端口的接收缓冲区数据清空
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbClearCanRecvQueue(wb_int8_t *chnName);

/*!
 *  注册/清除回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wbRecvMsg函数将读取不到消息，用户根据需要使用
 * \param chnName：已经打开的端口名
 * \param callback：接收消息的回调函数指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetCanRecvCallBack(wb_int8_t *chnName,
                                              CanRecvCallBack callback);
WB_SHARED_EXPORT int    wbClearCanRecvCallBack(wb_int8_t *chnName);


/*!
 *  创建/删除接收的Handel，通过Handel，一个Handle可以接收多个端口消息，handle默认为接收开启的
 * \param recvHandle：handle指针
 * \param maxBuffer：最大消息缓存数量
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbCreatCanRecvHandle(WB_HANDLE* phandle,wb_uint16_t rxQueueSize);
//销毁handle
WB_SHARED_EXPORT int    wbDestroyCanRecvHandle(WB_HANDLE handle);

/*!
 *  添加/删除接听端口到handle中
 * \param handle：handle对象
 * \param chnName：端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbBindChnToCanHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
WB_SHARED_EXPORT int    wbUnbindChnFromCanHandle(const WB_HANDLE handle,const wb_int8_t *chnName);


/*!
 *  设定一个handle接收消息时的滤波参数，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param handle：已创建的handle
 * \param filter：滤波参数结构体指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbBindFilterToCanHandle(const WB_HANDLE handle,
                                                 const wbMessageFilter *filter
                                                );

/*!
 *  设定一个handle接收消息时的滤波参数的另一种函数原型，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param handle：已创建的handle
 * \param 为wbMessageFilter 结构体的展开，详细作用见wbMessageFilter说明
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetFilterParaOfCanHandle(const WB_HANDLE handle,
                                          wb_uint8_t direction,
                                          wb_uint8_t filterType,
                                          wb_uint8_t filterMode,
                                          MessageID* filterPara1,
                                          wb_uint32_t filterPara2,
                                          wb_uint8_t protocol
                                          );

/*!
 *  清除一个handle的filter功能
 * \param handle：已经打开的handle
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbUnbindFilterFromCanHandle(const WB_HANDLE handle);


/*!
 *  清除Handle缓冲区当前数据
 * \param handle：已经打开的handle
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbClearRecvQueueByCanHandle(const WB_HANDLE handle);

/*!
 *  给handle注册/清除接收回调函数
 * \param handle：已经打开的handle
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbSetRecvCallBackToCanHandle(const WB_HANDLE handle,
                                             CanRecvCallBack callback);
WB_SHARED_EXPORT int    wbClearRecvCallBackFromCanHandle(const WB_HANDLE handle);


/*!
 *  通过handle接收消息，消息内容存放在简单类（非结构体）型中
 * \param flag：该消息的其他标识，bit7:canfd指示，bit6：brs指示，bit0：tx指示
 * \param id：该消息id
 * \param data：存储接收数据的数组
 * \param dataLen：调用时传入data数组的长度，返回时传出实际读取到的数据长度
 * \param timeStamp：该消息的发送/接收时间
 * \param errCode：错误码
 * \param maxWaitTime：最长读取时间 ms
 * \param portName：接收到该条消息的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int    wbRecvMsgByCanHandle(const WB_HANDLE handle,
                                                wb_uint8_t* flag,//bit0:canfd,bit1:remote frame,bit2:txframe
                                                wb_uint32_t* id, //can消息Id
                                                wb_uint8_t* data,//接收数据的数组
                                                wb_uint8_t* dataLen, //本帧接收到的数据长度
                                                wb_uint64_t* timeStamp, //消息时间
                                                wb_uint16_t* errCode , //错误码
                                                wb_uint32_t maxWaitTime , //最长读取时间 ms
                                                wb_int8_t portName[20]   // 此消息的端口名
                                         );



#ifdef __cplusplus
}
#endif
#endif // WIZBUS_CAN_H
