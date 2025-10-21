#ifndef WIZBUS_BASIC_CP_H
#define WIZBUS_BASIC_CP_H


/*Notes:functions in this page are designed for C++.
 * You can use std::bind to make a funciton object with a class member fucntion and set this
 * object to DLL when you want to register a class member function to the DLL.
 */

#include "wizbus_message.h"
#include <functional>
#include <memory>
#include "wizbus_eth_data.h"
using namespace  wizbus ;

/*!
 *  Prototype of using RxDataMessage structure to receive message callback function object
 * \param A pionter of RxDataMessage
 * \return none
 * */
typedef std::shared_ptr<RxDataMessage> PRxMsg;
typedef std::function<void(PRxMsg&&)> RECV_FUNCITON_OBJECT;


/*!
 *  Prototype of using CAN paramitor to receive CAN message callback function object
 * \param   see the paramitor notes
 * \return none
 * */
typedef std::function<void(wb_uint8_t ,        /*flag：bit7：canfd indicator，
                                                        bit6: brs indicator
                                                        bit5：remote frame indicator ，
                                                        bit0：tx/rx indicator
                                                        */

                           wb_uint32_t ,       /*id*/
                           wb_uint8_t ,        /*data len*/
                           wb_uint8_t* ,       /*data ptr*/
                           wb_uint64_t,        /*time stamp*/
                           wb_uint16_t,         /*error code */
                           wb_int8_t* ,       /*msg name*/
                           wb_int8_t*         /*channel name */
                           )> CAN_RECV_FUNCITON_OBJECT;
/*!
 *  Prototype of using LIN paramitor to receive LIN message callback function object
 * \param    see the paramitor notes
 * \return none
 * */
typedef std::function<void(wb_uint8_t, /*bit0：tx/rx indicator*/
                           wb_uint8_t, /*id*/
                           wb_uint8_t, /*data len*/
                           wb_uint8_t*, /*data ptr */
                           wb_uint8_t, /*check sum*/
                           wb_uint64_t,/*time stamp*/
                           wb_uint16_t,/*errorcode */
                           wb_int8_t* ,    /*msg name*/
                           wb_int8_t*  /*channel name*/
                           )> LIN_RECV_FUNCITON_OBJECT;
/*!
 *  Prototype of using Flexray paramitor to receive Fr message callback function object
 * \param    see the paramitor notes
 * \return none
 * */
typedef std::function<void(
                        wb_uint8_t,    /*option: bit0:tx/rx指示*/
                        wb_uint16_t,     /*slotid*/
                        wb_uint8_t,     /*offset*/
                        wb_uint8_t,     /*repetition*/
                        wb_uint8_t,     /*cyclecount*/
                        wb_uint8_t,     /*dataLen*/
                        wb_uint8_t*,    /*data*/
                        wb_uint64_t,    /*timeStamp*/
                        wb_uint16_t,     /*error code*/
                        wb_int8_t* ,    /*msg name*/
                        wb_int8_t*     /*chn name*/
                           )> FR_RECV_FUNCITON_OBJECT;

/*!
 *  Prototype of callback function object for receiving CAN busload
 * \param
 * \return none
 * */
typedef std::function<void(float rate,/*busload*/TIMESTAMP time,/*time stamp*/wb_int8_t* chnName/*channel name*/)> BUSLOAD_FUNCTION_OBJ;
/*!
 *  Prototype of callback function object for receiving CAN error frames
 * \param
 * \return none
 * */
typedef std::function<void(wb_uint8_t rxnum,wb_uint8_t txnum,wb_uint32_t lostNum,TIMESTAMP time,wb_int8_t* chnName)> BUS_ERROR_FUNCTION_OBJ;
/*!
 *  Prototype of callback function object for receiving DOCAN data
 * \param
 * \return none
 * */
typedef std::function<void(const wb_uint8_t*/*data*/,wb_uint16_t/*data len*/,int error)> DOCANDATA_FUNCTION_OBJ;
/*!
 *  Prototype of callback function object for receiving DOLIN data
 * \param
 * \return none
 * */
typedef std::function<void(wb_uint8_t/*id*/,wb_uint8_t/*nad*/,wb_uint8_t*/*data*/,wb_uint16_t/*data len*/,int error)> DOLINDATA_FUNCTION_OBJ;
/*!
 *  Prototype of callback function object for receiving port changing or device changing.
 * \param
 * \return none
 * */
typedef std::function<void(const wb_int8_t* /*a array of chn names list*/)> PortInfoCallbackObj;
typedef PortInfoCallbackObj DevInfoCallBackObj;

/*!
 *  Prototype of callback function object for receiving connection state change.
 * \param
 * \return none
 * */
typedef std::function<void(bool /*connection state*/)> CommStateCallBackObj;

/*!
 *  Prototype of callback function object for receiving raw data of device.
 * \param
 * \return none
 * */
typedef std::function<void(const wb_uint8_t*/*data*/,wb_uint16_t/*data len*/)> DevRawDataRecvCallBackObj;

typedef std::function<void(int)> DIInputCallBackObj;

typedef std::function<void(wb_uint32_t canId,int rollingCounter,char* data,wb_uint32_t dataLen)> CalcCanE2eCallbackFuncObj;
#ifdef __cplusplus
extern "C" {
#endif
/*!
 *  Set a universal message read callback function that is equivalent to wbSetRecvCallBack wbSetHandleRecvCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetRecvCallBackObj(const wb_int8_t *chnName, RECV_FUNCITON_OBJECT obj);
WB_SHARED_EXPORT int wbSetHandleRecvCallBackObj(WB_HANDLE handle, RECV_FUNCITON_OBJECT obj);


/*!
 *  Set the bus load rate read callback function obj, which has the same effect as wbSetCanRecvBusLoadCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetRecvBusLoadCallBackObj(const wb_int8_t *chnName, BUSLOAD_FUNCTION_OBJ obj);
WB_SHARED_EXPORT int wbSetHandleRecvBusLoadCallBackObj(WB_HANDLE handle, BUSLOAD_FUNCTION_OBJ obj);

/*!
 *  Set the callback function for reading CAN data, which is equivalent to wbSetCanRecvCallBack or wbSetCanHandleRecvCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetCanRecvCallBackObj(const wb_int8_t *chnName, CAN_RECV_FUNCITON_OBJECT obj);
WB_SHARED_EXPORT int wbSetCanHandleRecvCallBackObj(WB_HANDLE handle, CAN_RECV_FUNCITON_OBJECT obj);

/*!
 *  Set CAN error frame statistics callback function
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetCanErrorCallBackObj(const wb_int8_t *chnName, BUS_ERROR_FUNCTION_OBJ obj);
WB_SHARED_EXPORT int wbSetCanHandleErrorCallBackObj(WB_HANDLE handle, BUS_ERROR_FUNCTION_OBJ obj);

/*!
 *  Set the callback function for reading device raw data
 * \param@in devname: the dest device to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetDevRawDataCallBackObj(const wb_int8_t *devname,DevRawDataRecvCallBackObj cb);
/*!
 *  Set the callback function for reading DOCAN data
 * \param@in devname: the dest device to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetDoCanRecvDataCallBackObj(const wb_int8_t *chnName, DOCANDATA_FUNCTION_OBJ obj);
/*!
 *  Set the callback function for reading DOLIN data
 * \param@in chnName: the dest device to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetDoLinRecvDataCallBackObj(const wb_int8_t *chnName,DOLINDATA_FUNCTION_OBJ obj);

/*!
 *  Set the callback function for reading LIN data , which is equivalent to wbSetLinRecvCallBack or wbSetLinHandleRecvCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetLinRecvCallBackObj(const wb_int8_t *chnName, LIN_RECV_FUNCITON_OBJECT obj);
WB_SHARED_EXPORT int wbSetLinHandleRecvCallBackObj(WB_HANDLE handle, LIN_RECV_FUNCITON_OBJECT obj);
/*!
 *  Set the callback function for reading FR data , which is equivalent to wbSetCanRecvCallBack or wbSetCanHandleRecvCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetFrRecvCallBackObj(const wb_int8_t *chnName, FR_RECV_FUNCITON_OBJECT obj);
WB_SHARED_EXPORT int wbSetFrHandleRecvCallBackObj(WB_HANDLE handle, FR_RECV_FUNCITON_OBJECT obj);

/*!
 *  Set the callback function for detection port change or device change
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetChnsChangeCallBackOBj(PortInfoCallbackObj obj);
WB_SHARED_EXPORT int wbSetDevChangeCallBackOBj(DevInfoCallBackObj obj);

/*!
 *  Set the callback function for detection connection state change
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetCommStateChangeCallBackObj(CommStateCallBackObj obj);

WB_SHARED_EXPORT int wbSetDIInputChangeCallBackObj(const wb_int8_t *devname,DIInputCallBackObj obj);

/*When using C++, intelligent pointers can be passed when reading data, reducing data copying overhead
*These functions do not clear the array, and the data read is placed at the end of the vector.
*If a global vector is used to receive data, the user needs to clear the data received in the vector after the date has been used.
**/
/// @date: 2025.05.29 change by mahg
/// @brief:为保持接口参数一致，readNum 类型由wb_uint16_t 改为 wb_uint32_t
typedef std::vector<PRxMsg> PRxMsgVec;
WB_SHARED_EXPORT int wbRecvHandleMsg(WB_HANDLE handle,PRxMsgVec& vec,wb_uint32_t* readNum,wb_uint16_t maxwaittime);
WB_SHARED_EXPORT int wbRecvHandleMsgBlocked(WB_HANDLE handle,PRxMsgVec& vec,wb_uint32_t* readNum,wb_uint16_t maxwaittime);
WB_SHARED_EXPORT int wbReadPortMsg(const wb_int8_t *chnName, PRxMsgVec& vec, wb_uint32_t *readNum, wb_uint16_t maxwaittime);
WB_SHARED_EXPORT int wbReadPortMsgBlocked(const wb_int8_t *chnName, PRxMsgVec& vec, wb_uint32_t *readNum, wb_uint16_t maxwaittime);

//读取someip SDK 发送的以太网数据接口
WB_SHARED_EXPORT int wbSetEthRawDataCallBackObj(EthRawDataCallbackObj obj);

//读取以太网网关C口统计数据回调
typedef std::shared_ptr<EthStaticsticData> PEthStaticsticData;
using EthDataStatisticCbObj=std::function<void(const PEthStaticsticData&& data)>;
WB_SHARED_EXPORT int wbSetEthCPortStatisticCallBackObj(const wb_int8_t *devname,EthDataStatisticCbObj obj);
WB_SHARED_EXPORT int wbSetEthVPortStatisticCallBackObj(const wb_int8_t *portname,EthDataStatisticCbObj obj);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // WIZBUS_BASIC_C++_H
