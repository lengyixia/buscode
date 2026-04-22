#ifndef SDEVCOMMON_CPP_H
#define SDEVCOMMON_CPP_H


/*Notes:functions in this page are designed for C++.
 * You can use std::bind to make a funciton object with a class member fucntion and set this
 * object to DLL when you want to register a class member function to the DLL.
 */

#include "Debus_Types.h"
#include <functional>
#include <memory>
using namespace  DeBusDevice ;

/*!
 *  Prototype of using RxDataMessage structure to receive message callback function object
 * \param A pionter of RxDataMessage
 * \return none
 * */
typedef std::shared_ptr<RxDataMessage> PRxMsg;
typedef std::function<void(PRxMsg&&)> RECV_FUNCITON_OBJECT;
typedef std::vector<PRxMsg> PRxMsgVec;

/*!
 *  Prototype of using CAN paramitor to receive CAN message callback function object
 * \param   see the paramitor notes
 * \return none
 * */
typedef std::function<void(c_uint8_t ,        /*flag：bit7：canfd indicator，
                                                        bit6: brs indicator
                                                        bit5：remote frame indicator ，
                                                        bit0：tx/rx indicator
                                                        */

                           c_uint32_t ,       /*id*/
                           c_uint8_t ,        /*data len*/
                           c_uint8_t* ,       /*data ptr*/
                           c_uint64_t,        /*time stamp*/
                           c_uint16_t,         /*error code */
                           c_int8_t* ,       /*msg name*/
                           c_int8_t*         /*channel name */
                           )> CAN_RECV_FUNCITON_OBJECT;
/*!
 *  Prototype of using LIN paramitor to receive LIN message callback function object
 * \param    see the paramitor notes
 * \return none
 * */
typedef std::function<void(c_uint8_t, /*bit0：tx/rx indicator*/
                           c_uint8_t, /*id*/
                           c_uint8_t, /*data len*/
                           c_uint8_t*, /*data ptr */
                           c_uint8_t, /*check sum*/
                           c_uint64_t,/*time stamp*/
                           c_uint16_t,/*errorcode */
                           c_int8_t* ,    /*msg name*/
                           c_int8_t*  /*channel name*/
                           )> LIN_RECV_FUNCITON_OBJECT;
/*!
 *  Prototype of using Flexray paramitor to receive Fr message callback function object
 * \param    see the paramitor notes
 * \return none
 * */
typedef std::function<void(
                        c_uint8_t,    /*option: bit0:tx/rx指示*/
                        c_uint16_t,     /*slotid*/
                        c_uint8_t,     /*offset*/
                        c_uint8_t,     /*repetition*/
                        c_uint8_t,     /*cyclecount*/
                        c_uint8_t,     /*dataLen*/
                        c_uint8_t*,    /*data*/
                        c_uint64_t,    /*timeStamp*/
                        c_uint16_t,     /*error code*/
                        c_int8_t* ,    /*msg name*/
                        c_int8_t*     /*chn name*/
                           )> FR_RECV_FUNCITON_OBJECT;

/*!
 *  Prototype of callback function object for receiving CAN busload
 * \param
 * \return none
 * */
typedef std::function<void(float rate,/*busload*/TIMESTAMP time,/*time stamp*/c_int8_t* chnName/*channel name*/)> BUSLOAD_FUNCTION_OBJ;
/*!
 *  Prototype of callback function object for receiving CAN error frames
 * \param
 * \return none
 * */
typedef std::function<void(c_uint8_t rxnum,c_uint8_t txnum,c_uint32_t lostNum,TIMESTAMP time,c_int8_t* chnName)> BUS_ERROR_FUNCTION_OBJ;
/*!
 *  Prototype of callback function object for receiving DOCAN data
 * \param
 * \return none
 * */
typedef std::function<void(const c_uint8_t*/*data*/,c_uint16_t/*data len*/,int error)> DIAGDATA_FUNCTION_OBJ;
/*!
 *  Prototype of callback function object for receiving port changing or device changing.
 * \param
 * \return none
 * */
typedef std::function<void(const c_int8_t* /*a array of chn names list*/)> PortInfoCallbackObj;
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
typedef std::function<void(const c_uint8_t*/*data*/,c_uint16_t/*data len*/)> DevRawDataRecvCallBackObj;

typedef std::function<void(int)> DIInputCallBackObj;

typedef std::function<void(c_uint32_t canId,int rollingCounter,char* data,c_uint32_t dataLen)> CalcCanE2eCallbackFuncObj;
#ifdef __cplusplus
extern "C" {
#endif
/*!
 *  Set a universal message read callback function that is equivalent to wbSetRecvCallBack wbSetHandleRecvCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetRecvCallBackObj(const c_int8_t *chnName, RECV_FUNCITON_OBJECT obj);
DEBUS_EXPORT int  SetHandleRecvCallBackObj(C_HANDLE handle, RECV_FUNCITON_OBJECT obj);


/*!
 *  Set the bus load rate read callback function obj, which has the same effect as wbSetCanRecvBusLoadCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetRecvBusLoadCallBackObj(const c_int8_t *chnName, BUSLOAD_FUNCTION_OBJ obj);
DEBUS_EXPORT int  SetHandleRecvBusLoadCallBackObj(C_HANDLE handle, BUSLOAD_FUNCTION_OBJ obj);

/*!
 *  Set the callback function for reading CAN data, which is equivalent to wbSetCanRecvCallBack or wbSetCanHandleRecvCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetCanRecvCallBackObj(const c_int8_t *chnName, CAN_RECV_FUNCITON_OBJECT obj);

/*!
 *  Set CAN error frame statistics callback function
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetCanErrorCallBackObj(const c_int8_t *chnName, BUS_ERROR_FUNCTION_OBJ obj);

/*!
 *  Set the callback function for reading device raw data
 * \param@in devname: the dest device to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetDevRawDataCallBackObj(const c_int8_t *devname,DevRawDataRecvCallBackObj cb);
/*!
 *  Set the callback function for reading DOCAN data
 * \param@in devname: the dest device to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetDoCanRecvDataCallBackObj(const c_int8_t *chnName, DIAGDATA_FUNCTION_OBJ obj);
/*!
 *  Set the callback function for reading DOLIN data
 * \param@in chnName: the dest device to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetDoLinRecvDataCallBackObj(const c_int8_t *chnName,DIAGDATA_FUNCTION_OBJ obj);

/*!
 *  Set the callback function for reading LIN data , which is equivalent to wbSetLinRecvCallBack or wbSetLinHandleRecvCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetLinRecvCallBackObj(const c_int8_t *chnName, LIN_RECV_FUNCITON_OBJECT obj);
/*!
 *  Set the callback function for reading FR data , which is equivalent to wbSetCanRecvCallBack or wbSetCanHandleRecvCallBack
 * \param@in chnName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetFrRecvCallBackObj(const c_int8_t *chnName, FR_RECV_FUNCITON_OBJECT obj);

/*!
 *  Set the callback function for detection port change or device change
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetChnsChangeCallBackOBj(PortInfoCallbackObj obj);
DEBUS_EXPORT int  SetDevChangeCallBackOBj(DevInfoCallBackObj obj);

/*!
 *  Set the callback function for detection connection state change
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined in  Types.h.
 * */
DEBUS_EXPORT int  SetCommStateChangeCallBackObj(CommStateCallBackObj obj);

DEBUS_EXPORT int  SetDIInputChangeCallBackObj(const c_int8_t *devname,DIInputCallBackObj obj);

/*When using C++, intelligent pointers can be passed when reading data, reducing data copying overhead
*These functions do not clear the array, and the data read is placed at the end of the vector.
*If a global vector is used to receive data, the user needs to clear the data received in the vector after the date has been used.
**/
/// @date: 2025.05.29 change by mahg
/// @brief:为保持接口参数一致，readNum 类型由c_uint16_t 改为 c_uint32_t

DEBUS_EXPORT int  RecvHandleMsg(C_HANDLE handle,PRxMsgVec& vec,c_uint32_t* readNum,c_uint16_t maxwaittime);
DEBUS_EXPORT int  RecvHandleMsgBlocked(C_HANDLE handle,PRxMsgVec& vec,c_uint32_t* readNum,c_uint16_t maxwaittime);
DEBUS_EXPORT int  ReadPortMsg(const c_int8_t *chnName, PRxMsgVec& vec, c_uint32_t *readNum, c_uint16_t maxwaittime);
DEBUS_EXPORT int  ReadPortMsgBlocked(const c_int8_t *chnName, PRxMsgVec& vec, c_uint32_t *readNum, c_uint16_t maxwaittime);

//读取someip SDK 发送的以太网数据接口
DEBUS_EXPORT int  SetEthRawDataCallBackObj(EthRawDataFromSomeipCallbackObj obj);

//读取以太网网关C口统计数据回调
typedef std::shared_ptr<EthStaticsticData> PEthStaticsticData;
using EthDataStatisticCbObj=std::function<void(const PEthStaticsticData&& data)>;
DEBUS_EXPORT int  SetEthCPortStatisticCallBackObj(const c_int8_t *devname,EthDataStatisticCbObj obj);
DEBUS_EXPORT int  SetEthVPortStatisticCallBackObj(const c_int8_t *portname,EthDataStatisticCbObj obj);

//读取IO状态的回调函数C++形式
typedef std::function<void(const char* ioname,const IOValue* value,int number)> IOValueCallbakerObj;
DEBUS_EXPORT int setIOValueCallbackObj(const c_int8_t *portname,IOValueCallbakerObj obj);

DEBUS_EXPORT int    GetFrDbHandleExt(const DatabaseFileHandle h,PDatabase& handle,int& type);
#ifdef __cplusplus
} // extern "C"
#endif

#endif
