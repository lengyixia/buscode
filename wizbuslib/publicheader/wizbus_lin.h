#ifndef WIZBUS_LIN_H
#define WIZBUS_LIN_H
#include "wizbus_types.h"
#include "wizbus_message.h"

#ifdef __cplusplus
extern "C" {
#endif
using namespace wizbus;

/*!
 *  接收lin消息详细信息回调函数原型，用于不适合使用RxDataMessage 结构体接收的场合
 * \param  见参数注释
 * \return 无
 * */
typedef void (*LinRecvCallBack)(
                            wb_uint8_t /*是否为发送的消息标志*/,
                            wb_uint8_t /*id*/,
                            wb_uint8_t /*数据长度*/,
                            wb_uint8_t* /*数据指针*/,
                            wb_uint8_t /*校验和*/,
                            wb_uint64_t,/*消息时间*/
                            wb_uint16_t,/*错误码*/
                            wb_int8_t*  /*端口名*/
                            );//lin读取回调函数原型
//获取总线上所有LIN端口
/*!
 *  获取总线上所有LIN端口，返回的端口名字列表是一个以逗号分隔的字符串，如 "LIN1,LIN2,LIN3，应用层解析出每个端口名字。只会返回LIN端口
 * \param chns：存放端口名的字节数组
 * \param len ：字节数组的长度
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbGetAvaliableLinChns(wb_int8_t *chns,
                                           wb_uint16_t len);
//打开lin端口
/*!
 *  打开lin端口，只接受lin协议端口名，其他类型端口无法打开
 * \param chnName：端口名
 * \param bufferSize：该端口接收缓冲区大小,最大为20000,最小为1
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbOpenLinChn(const wb_int8_t *chnName, wb_uint16_t rxQueueSize);

/*!
 *  设定是否可以通过端口名接收数据
 * \param chnName：已经打开的端口名
 * \param enable：0：不接收，1：接收
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbEnableRecvByLinChn(const wb_int8_t *chnName,
                                                 wb_int8_t enable);

/*!
 *  关闭端口
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbCloseLinChn(const wb_int8_t *chnName);

/*!
 *  设定/读取该lin通道的波特率，lin波特率范围: [1K,20K]
 * \param chnName：已经打开的lin端口名
 * \param baudrate：波特率，lin波特率范围: [1K,20K]
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbSetLinBaudrate(const wb_int8_t *chnName,wb_uint16_t rate);
WB_SHARED_EXPORT int  wbGetLinBaudrate(const wb_int8_t *chnName,wb_uint16_t *rate);

/*!
 *  设定/获取 下位机lin版本
 * \param chnName：已经打开的lin端口名
 * \param version：0：lin1.3 1:lin2.0
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbSetLinVersion(const wb_int8_t *chnName,wb_uint8_t version);
WB_SHARED_EXPORT int  wbGetLinVersion(const wb_int8_t *chnName,wb_uint8_t *version);

/*!
 *  发送lin head数据，Master模式使用
 * \param chnName：已经打开的lin端口名
 * \param id：lin id ,id范围为0x00-0x3f
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbLinMasterSendHead(const wb_int8_t *chnName,wb_uint8_t id);

/*!
 *  发送lin head数据和data数据，Master模式使用
 * \param chnName：已经打开的lin端口名
 * \param id：lin id,id范围为0x00-0x3f
 * \param data：data字段数据
 * \param dataLen：data字段数据长度，范围 1-8
 * \param autoCheckSum：是否需要下位机补全checksum，1：需要，0：不需要
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbLinMasterSendHeadWithData(const wb_int8_t *chnName,
                                               wb_uint8_t id,
                                               wb_uint8_t* data,
                                               wb_uint8_t dataLen,
                                               wb_uint8_t autoCheckSum /*是否需要下位机计算校验,0:不需要，1：需要*/);

//添加/修改一条Lin Slave消息,添加消息默认为不使能
/*!
 *  添加/修改一条Lin Slave消息到下位机，添加消息默认为不使能
 * \param chnName：已经打开的lin端口名
 * \param id：lin id，id范围为0x00-0x3f
 * \param data：lin data
 * \param dataLen：data部分长度
 * \param autoCheckSum：是否需要下位机补全checksum，1：需要，0：不需要
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbSetLinSlaveData(const wb_int8_t *chnName,
                                             wb_uint8_t id /*ID范围为 0x00-0x3f*/,
                                             wb_uint8_t* data,
                                             wb_uint8_t dataLen,
                                             wb_uint8_t autoCheckSum,
                                             wb_uint8_t saveFlag=0   /*标识消息是否可保存在下位机flash，为1时可通过保存配置函数保存消息*/
                                             );

/*!
 *  使能/禁用Slave消息
 * \param chnName：已经打开的lin端口名
 * \param id：lin id ,当id==0xff时，操作所有已配置消息，id在[0x00,0x3f]之间时，操作单个id
 * \param enable：1：使能，0：禁用
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbEnableLinSlaveData(const wb_int8_t *chnName,
                                       wb_uint8_t id,
                                       wb_uint8_t enable,
                                       wb_uint8_t saveFlag=0   /*标识消息是否操作可保存的消息*/
                                          );

/*!
 *  移除lin的某一个id的slave消息配置
 * \param chnName：已经打开的lin端口名
 * \param id：lin id ,当id为0xff时，移除所有消息，id在[0x00,0x3f]之间时，移除单个id
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbClearLinSlaveData(const wb_int8_t *chnName,
                                          wb_uint8_t id, /*当id为0xff时，移除所有消息，id在[0x00,0x3f]之间时，移除单个id*/
                                          wb_uint8_t saveFlag=0  //标识是否为清空下位机flash中保存的的消息
                                          );

/*!
 *  获取已配置的slave消息的ID
 * \param chnName：已经打开的lin端口名
 * \param ids：用来存放id的数组
 * \param idNum：用来存放id的数组的长度
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbGetSlaveIds(const wb_int8_t *chnName,
                                   wb_uint8_t* ids,
                                   wb_uint8_t* idNum,
                                   wb_uint8_t saveFlag=0
                                   );


/*!
 *  根据ID获取已配置slave消息的具体参数
 * \param chnName：已经打开的lin端口名
 * \param id：lin id，id在[0x00,0x3f]之间
 * \param enable：该消息是否使能
 * \param autoCheckSum：该消息是否自动计算checksum
 * \param data：data数组
 * \param dataLen：传入data数组长度，执行结束时，传出实际长度
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbGetSlaveDataById(const wb_int8_t *chnName,
                                            wb_uint8_t id,
                                        wb_uint8_t* enable,
                                        wb_uint8_t* autoCheckSum,
                                        wb_uint8_t* data,
                                        wb_uint8_t* dataLen,
                                        wb_uint8_t saveFlag=0);

/*!
 *  设定该LIN端口接收消息时的滤波参数，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param chnName：已经打开的端口名
 * \param filter：滤波参数结构体指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbSetLinRecvFilter(const wb_int8_t *chnName,const wbMessageFilter *filter);

/*!
 *  设定该lin端口接收消息时的滤波参数的另一种函数原型，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param chnName：已经打开的端口名
 * \param 为wbMessageFilter 结构体的展开，详细作用见wbMessageFilter说明
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbSetLinRecvFilterParamit(const wb_int8_t *chnName,
                                                     wb_uint8_t direction,
                                                     wb_uint8_t filterType,
                                                     wb_uint8_t filterMode,
                                                     MessageID* idList,
                                                     wb_uint32_t idLen,
                                                     wb_uint8_t protocol
                                                     );

/*!
 *  清除一个端口的filter功能
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbClearLinRecvFilter(const wb_int8_t *chnName);


/*!
 *  把一个LIN端口的接收缓冲区数据清空
 * \param chnName：已经打开的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbClearLinRecvQueue(const wb_int8_t *chnName);

/*!
 *  读取一条lin消息，读取的消息存放在简单数据类型中（非结构体）
 * \param chnName：已经打开的端口名
 * \param flag：//bit0:是否为接收指示,bit1 为是有有校验和标志
 * \param id：该消息id
 * \param data：存储接收数据的数组
 * \param dataLen：调用时传入data数组的长度，返回时传出实际读取到的数据长度
 * \param checkSum：lin checksum
 * \param timeStamp：该消息的发送/接收时间
 * \param errCode：错误码
 * \param maxWaitTime：最长读取时间 ms
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbRecvLinMsg(const wb_int8_t *chnName,
                                         wb_uint8_t* flag, //bit0:是否为接收指示,bit1 为是有有校验和标志
                                         wb_uint8_t* id,
                                         wb_uint8_t* data,
                                         wb_uint8_t* dataLen,
                                         wb_uint8_t* checkSum,
                                         wb_uint64_t* timestamp,
                                         wb_uint16_t* errorcode,
                                         wb_uint32_t maxWaitTime //最长读取时间
                                         );


/*!
 *  注册/清除回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wbRecvMsg函数将读取不到消息，用户根据需要使用
 * \param chnName：已经打开的端口名
 * \param callback：接收消息的回调函数指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbSetLinRecvCallBack(const wb_int8_t *chnName,LinRecvCallBack callback);
WB_SHARED_EXPORT int  wbClearLinRecvCallBack(const wb_int8_t *chnName);



//以下函数为通过HANDLE接收消息方法，通过一个HANDLE,可以按时间顺序接收多个通道消息
/*!
 *  创建/删除接收的Handel，通过Handel，一个Handle可以接收多个端口消息，handle默认为接收开启的
 * \param recvHandle：handle指针
 * \param maxBuffer：最大消息缓存数量
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbCreatLinRecvHandle(WB_HANDLE* phandle,wb_uint16_t bufferSize);
WB_SHARED_EXPORT int  wbDestroyLinRecvHandle(WB_HANDLE handle);

/*!
 *  添加/删除接听端口到handle中
 * \param handle：handle对象
 * \param chnName：端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbBindChnToLinHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
WB_SHARED_EXPORT int  wbUnbindChnFromLinHandle(const WB_HANDLE handle,const wb_int8_t *chnName);


/*!
 *  设定一个handle接收消息时的滤波参数，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param handle：已创建的handle
 * \param filter：滤波参数结构体指针
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbBindFilterToLinHandle(const WB_HANDLE handle,
                                                const wbMessageFilter *filter
                                                );

/*!
 *  设定一个handle接收消息时的滤波参数的另一种函数原型，一个端口同时只能设定一个filter，后设定的覆盖先设定的
 * \param handle：已创建的handle
 * \param 为wbMessageFilter 结构体的展开，详细作用见wbMessageFilter说明
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbSeFilterParamitOfLinHandle(const WB_HANDLE handle,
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
WB_SHARED_EXPORT int  wbUnbindFilterFromLinHandle(const WB_HANDLE handle);

/*!
 *  清除Handle缓冲区当前数据
 * \param handle：已经打开的handle
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbClearRecvQueueByLinHandle(const WB_HANDLE handle);

/*!
 *  给handle注册/清除接收回调函数
 * \param handle：已经打开的handle
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbSetRecvCallBackToLinHandle(const WB_HANDLE handle,
                                                  LinRecvCallBack callback);
WB_SHARED_EXPORT int  wbClearRecvCallBackFromLinHandle(const WB_HANDLE handle);


/*!
 *  通过handle接收消息，消息内容存放在简单类（非结构体）型中
 * \param flag：//bit0:是否为接收指示,bit1 为是有有校验和标志
 * \param id：该消息id
 * \param data：存储接收数据的数组
 * \param dataLen：调用时传入data数组的长度，返回时传出实际读取到的数据长度
 * \param checkSum：lin checksum
 * \param timeStamp：该消息的发送/接收时间
 * \param errCode：错误码
 * \param maxWaitTime：最长读取时间 ms
 * \param portName：接收到该条消息的端口名
 * \return 函数执行结果，见wizbus_error.h中定义
 * */
WB_SHARED_EXPORT int  wbRecvMsgByLinHandle(const WB_HANDLE handle,
                                              wb_uint8_t* flag, //bit0:1 tx
                                              wb_uint8_t* id, //LIN消息Id
                                              wb_uint8_t* data,//接收数据的数组
                                              wb_uint8_t* dataLen, //本帧接收到的数据长度
                                              wb_uint8_t* checkSum,
                                              wb_uint64_t* timeStamp, //消息时间
                                              wb_uint16_t* errCode , //错误码
                                              wb_uint32_t maxWaitTime , //最长读取时间 ms
                                              wb_int8_t chnName[MAX_PORTNAME_LEN]   // 此消息的端口名
                                              );
#ifdef __cplusplus
}
#endif
#endif // WIZBUS_LIN_H
