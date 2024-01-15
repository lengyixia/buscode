#ifndef WIZBUS_BASIC_CP_H
#define WIZBUS_BASIC_CP_H


/*Notes:functions in this page are designed for C++.
 * You can use std::bind to make a funciton object with a class member fucntion and set this
 * object to DLL when you want to register a class member function to the DLL.
 */

#include "wizbus_message.h"
#include <functional>
#include <memory>
using namespace  wizbus ;

/*!
 *  使用RxDataMessage结构体接收消息回调函数原型
 * \param RxDataMessage 指针
 * \return 无
 * */
typedef std::shared_ptr<RxDataMessage> PRxMsg;
typedef std::vector<PRxMsg> PRxMsgVec;

typedef std::function<void(PRxMsg&&)> RECV_FUNCITON_OBJECT;

typedef std::function<void(wb_uint8_t ,        /*flag：bit7：canfd指示，
                                                        bit6: 是否为可变波特率
                                                        bit5：远程帧指示，
                                                        bit0：tx/rx指示
                                                        */

                           wb_uint32_t ,       /*id*/
                           wb_uint8_t ,        /*数据长度*/
                           wb_uint8_t* ,       /*数据指针*/
                           wb_uint64_t,        /*消息时间*/
                           wb_uint16_t,         /*错误码*/
                           wb_int8_t*         //端口名称
                           )> CAN_RECV_FUNCITON_OBJECT;

typedef std::function<void(wb_uint8_t /*是否为发送的消息标志*/,
                           wb_uint8_t /*id*/,
                           wb_uint8_t /*数据长度*/,
                           wb_uint8_t* /*数据指针*/,
                           wb_uint8_t /*校验和*/,
                           wb_uint64_t,/*消息时间*/
                           wb_uint16_t,/*错误码*/
                           wb_int8_t*  /*端口名*/
                           )> LIN_RECV_FUNCITON_OBJECT;

//接收CAN总线负载率回调函数原型
typedef std::function<void(float rate,TIMESTAMP time,wb_int8_t* portName)> BUSLOAD_FUNCTION_OBJ;
//接收CAN错误帧回调函数原型
typedef std::function<void(wb_uint8_t rxnum,wb_uint8_t txnum,wb_uint32_t lostNum,TIMESTAMP time,wb_int8_t* portName)> BUS_ERROR_FUNCTION_OBJ;
//接收DoCan数据回调函数C++形式
typedef std::function<void(wb_uint8_t*/*数据*/,wb_uint16_t/*数据长度*/)> DOCANDATA_FUNCTION_OBJ;
//接受DoLin数据回调函数C++形式
typedef std::function<void(wb_uint8_t/*id*/,wb_uint8_t/*nad*/,wb_uint8_t*/*数据*/,wb_uint16_t/*数据长度*/)> DOLINDATA_FUNCTION_OBJ;
//接收总线端口变化回调函数C++形式
typedef std::function<void(const wb_int8_t* /*端口名列表字符串*/)> PortInfoCallbackObj;
typedef PortInfoCallbackObj DevInfoCallBackObj;

//接收连接状态变化回调函数C++形式
typedef std::function<void(bool /*连接状态*/)> CommStateCallBackObj;

//下位机RawData回调函数
typedef DOCANDATA_FUNCTION_OBJ DevRawDataRecvCallBackObj;
#ifdef __cplusplus
extern "C" {
#endif
//通用消息读取,效果等同于 wbSetRecvCallBack  wbSetHandleRecvCallBack
WB_SHARED_EXPORT int wbSetRecvCallBackObj(const wb_int8_t *portName, RECV_FUNCITON_OBJECT obj);
WB_SHARED_EXPORT int wbSetHandleRecvCallBackObj(WB_HANDLE handle, RECV_FUNCITON_OBJECT obj);
//通用总线负载率读取 效果等同于 wbSetRecvBusLoadCallBack  wbSetHandleRecvBusLoadCallBack
WB_SHARED_EXPORT int wbSetRecvBusLoadCallBackObj(const wb_int8_t *portName, BUSLOAD_FUNCTION_OBJ obj);
WB_SHARED_EXPORT int wbSetHandleRecvBusLoadCallBackObj(WB_HANDLE handle, BUSLOAD_FUNCTION_OBJ obj);

//CAN读取RAW Data 效果等同于 wbSetCanRecvCallBack  wbSetCanHandleRecvCallBack
WB_SHARED_EXPORT int wbSetCanRecvCallBackObj(const wb_int8_t *portName, CAN_RECV_FUNCITON_OBJECT obj);
WB_SHARED_EXPORT int wbSetCanHandleRecvCallBackObj(WB_HANDLE handle, CAN_RECV_FUNCITON_OBJECT obj);
//CAN负载率读取    效果等同于 wbSetCanRecvBusloadCallBack  wbSetCanHandleRecvBusloadCallBack
WB_SHARED_EXPORT int wbSetCanRecvBusloadCallBackObj(const wb_int8_t *portName, BUSLOAD_FUNCTION_OBJ obj);
WB_SHARED_EXPORT int wbSetCanHandleRecvBusloadCallBackObj(WB_HANDLE handle, BUSLOAD_FUNCTION_OBJ obj);
//CAN错误帧统计
WB_SHARED_EXPORT int wbSetCanErrorCallBackObj(const wb_int8_t *portName, BUS_ERROR_FUNCTION_OBJ obj);
WB_SHARED_EXPORT int wbSetCanHandleErrorCallBackObj(WB_HANDLE handle, BUS_ERROR_FUNCTION_OBJ obj);

//设备原始数据读取回调
WB_SHARED_EXPORT int wbSetDevRawDataCallBackObj(const wb_int8_t *devname,DevRawDataRecvCallBackObj cb);
//DOCan 数据读取
WB_SHARED_EXPORT int wbSetDoCanRecvDataCallBackObj(const wb_int8_t *portName, DOCANDATA_FUNCTION_OBJ obj);
//DOLin 数据读取
WB_SHARED_EXPORT int wbSetDoLinRecvDataCallBackObj(const wb_int8_t *portName,DOLINDATA_FUNCTION_OBJ obj);
//****************LIN接口***********
WB_SHARED_EXPORT int wbSetLinRecvCallBackObj(const wb_int8_t *portName, LIN_RECV_FUNCITON_OBJECT obj);
WB_SHARED_EXPORT int wbSetLinHandleRecvCallBackObj(WB_HANDLE handle, LIN_RECV_FUNCITON_OBJECT obj);
//*********************************

//端口变化
WB_SHARED_EXPORT int wbSetChnsChangeCallBackOBj(PortInfoCallbackObj obj);
//设备变化回调C++格式
WB_SHARED_EXPORT int wbSetDevChangeCallBackOBj(DevInfoCallBackObj obj);

//通信状态变化
WB_SHARED_EXPORT int wbSetCommStateChangeCallBackObj(CommStateCallBackObj obj);

//使用C++时，读取数据时可以传递指针，减少数据拷贝开销
typedef std::shared_ptr<RxDataMessage> PRxMsg;
typedef std::vector<PRxMsg> PRxMsgVec;
//不会清空数组，读取到的数据放在vec最后,如使用一个全局vector接收数据，需用户清除vector中接收到的数据
WB_SHARED_EXPORT int wbRecvHandleMsg(WB_HANDLE handle,PRxMsgVec& vec,wb_uint16_t* readNum,wb_uint16_t maxwaittime);
WB_SHARED_EXPORT int wbReadPortMsg(const wb_int8_t *portName,PRxMsgVec& vec,wb_uint16_t* readNum,wb_uint16_t maxwaittime);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // WIZBUS_BASIC_C++_H
