#ifndef SPXLIBC_H
#define SPXLIBC_H

#include "wizbus_types.h"
#include "wizbus_message.h"

/* @author:
 * This file includes a universal interface for data transmission and reception.
 * The interface in this file allows for simultaneous operation of interfaces such as CAN \ LIN \ FLEXRAY, which reduces security.
 * Users ensure protocol and port consistency during data transmission and reception.
 * For example, the data received by the wbRecvMsg function is stored in an RxDataMsg structure.
 * If it is  from a CAN port, you should use the CAN protocol to parse this data, otherwise you may receive incorrect data.
*/

using namespace wizbus;
#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \brief 解析函数返回值含义，函数不可重入，后一次调用会修改前一次调用的结果
 * \param ret 函数的返回值
 * \return const char*：指向字符串，用户只使用，不得修改，不得delete，
 */
typedef char CodeString[128];
WB_SHARED_EXPORT void parseReturnCodeToString(int ret,CodeString str);
WB_SHARED_EXPORT void parseErrorCodeToString(emErrorCode code,CodeString str);

/*!
 * \brief getDllPath get dll file path
 * \param path buffer
 * \param len buffer length
 * \return
 */

WB_SHARED_EXPORT int    getDllPath(char* path,wb_uint16_t len);
/*!
 *  Initialize the library, which must be called before starting to use the library function, otherwise the program will report an error.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbLibInit();
/*!
 *  Initialize the library and start the iengine programme, which must be called before starting to use the library function, otherwise the program will report an error.
 * \param ienginePath the iEngine_Pro programe path,the SDK will open iEngine_pro if the ienginePath is valid. The path must be utf-8 codec.
 * \param asWindService if true,start iengine as a windows service and did not show iengine window.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbLibInitAndStartIengine(const char* ienginePath,bool asWinService);

/*!
 *  Call this function before the end of the program running to clear the connection and end the background thread.
 * \param none.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbLibExit();



/*!
 *  Query SDK communication port and connection status with IEngine
 * \param@in/out port: user input a pointer of a wb_uint16_t and function will put the result \port here.
 * \param@in/out state:  user input a pointer of a wb_uint8_t and function will put the result \state here.1:connect,0:unconnect
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetPortCommWithIengine(wb_uint16_t *port,
                                                 wb_uint8_t* state);

/*!
 *  Set the callback function to be called when the connection status with the engine changes, and the user can set it as needed.
 * \param@in cb:  a pointer of a callback
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    setCommWithIengineStateCallBack(CommStateCallBack cb);

/*!
 *  Clear the callback function called when the connection state of the engine changes.
 * \param none.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    clearCommWithIengineStateCallBack();

/*!
 *  Set the logging level of the SDK.
 * \param@in level: log level,range:0-7.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetLogLevel(wb_uint8_t level,const char* logDir="");

/*!
 *  Get the current version of the SDK and return a string.
 * \param@in/out version:  user input a pointer of a wb_int8_t array and function will put the result \version here.
 * \param@in len: the size of the array.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetLibVersion(wb_int8_t *version, wb_uint16_t len);

/*!
 *  Obtain the last error when executing a command on the lower computer, when the command returns DEVICE_ EXEC_ COMMAND
 *  When there is an Error, this function can be used to view specific error information.
 * \param@in/out errorH: user input a pointer of a wb_int8_t and function will put the result \errorH here. the high byte of error code.
 * \param@in/out errorL: user input a pointer of a wb_int8_t and function will put the result \errorH here. the low byte of error code.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetLastDeviceErrorCode(wb_uint8_t *errorH, wb_uint8_t* errorL);

/*!
 *  Retrieve all interfaces of the current bus,
 *  and the list of port names returned is a comma separated string, such as "can1, can2, can3, lin1, lin2".
 *  The application layer parses each port name
 * \param@in/out Chns: user input a pointer of a wb_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetAvaliableChns(wb_int8_t *Chns, wb_uint16_t len);

/*!
 * \brief wbGetDeviceNameByChn Get the device name to which a certain channel belongs
 * \param ChnName the channel name
 * \param DevName divice name buffer
 * \param devNameLen buffer length
 * \return
 */
WB_SHARED_EXPORT int    wbGetDeviceNameByChn(const wb_int8_t *ChnName, wb_int8_t* DevName,wb_uint8_t devNameLen);

/*!
 *  Set the callback function that actively notifies when the bus port changes, and users can set it according to their needs.
 * \param@in callback: @in a pointer of a callback
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetChnsChangeCallBack(PortInfoCallBack callback);

/*!
 *  clear the callback that had been set.
 * \param none.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearChnsChangeCallBack();


/*!
 *  Obtain the physical layer protocol of a port, which is located in PROTOCOL_TYPE Defined
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out protocol：user input a pointer of a wb_int8_t and function will put the result \protocol here.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetProtocolByChnName(const wb_int8_t *chnName, wb_uint8_t* protocol);


/*!
 *  Open a chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rxQueueSize：The port receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see wizbus_error.h defined.
 * */

WB_SHARED_EXPORT int    wbOpenChn(const wb_int8_t *chnName,
                                  wb_uint16_t rxQueueSize
                                  );
/*!
 *  Get if a channel is open
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return true: is open,false: no open.
 * */

WB_SHARED_EXPORT bool    wbGetChnOpenState(const wb_int8_t *chnName
                                           );
/*!
 *  Set whether data can be received through chn's name
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：value to be set,0: Do not receive, 1: Receive
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbEnableRecvByChn(const wb_int8_t *chnName,
                                          wb_int8_t enable );

/*!
 *  Close an already opened chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbCloseChn(const wb_int8_t *chnName);


/*!
 *  send a channel setting cmd and wait response
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in cmdLen：cmd len to be send
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendChnSetCmd(const wb_int8_t *chnName,
                                        const wb_uint8_t* cmd,
                                        wb_uint32_t cmdLen
                                        );
/*!
 *  send a channel setting cmd and wait response
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in cmdLen：cmd len to be send
 * \param@in resp len to be send
 * \param@in respLen len to be send
 * \param@in maxWaitTime len to be send
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendChnSetCmdWaitResponse(const wb_int8_t *chnName,
                                                    const wb_uint8_t* cmd,
                                                    wb_uint32_t cmdLen,
                                                    wb_uint8_t* resp,
                                                    wb_uint32_t *respLen,
                                                    wb_uint32_t maxWaitTime
                                                    );
/*!
 *  Set/modify periodic messages that can be stored in hardware.
 *  After setting the periodic messages, the wbSaveUserConfiguration function needs to be called
 *  for the lower computer to store the current settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in index：index of message , range 0-15
 * \param@in cycle：The repetition interval of periodic messages, in milliseconds
 * \param@in delay：The delay time of the first periodic message frame, in milliseconds
 * \param@in message：A pointer of a TxDataMessage that contains the periodic message details
 * \return Function execution result，see wizbus_error.h defined.
 * */

WB_SHARED_EXPORT int    wbSetCycleMsgInHw(const wb_int8_t *chnName,
                                          wb_int16_t  index,
                                          wb_uint16_t cycle,
                                          wb_uint16_t delay,
                                          TxDataMessage* message
                                          );

/*!
 *  Set/modify periodic messages that can be stored in hardware by message id.
 *  After setting the periodic messages, the wbSaveUserConfiguration function needs to be called
 *  for the lower computer to store the current settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in index：index of message , range 0-15
 * \param@in cycle：The repetition interval of periodic messages, in milliseconds
 * \param@in delay：The delay time of the first periodic message frame, in milliseconds
 * \param id message id
 * \param dataLen data byte count
 * \param dataPtr data content
 * \param option message type(CAN LIN or FlexRay)
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetCycleMsgInHw_2(const wb_int8_t *chnName,
                                            wb_int16_t  index,
                                            wb_uint16_t cycle,
                                            wb_uint16_t delay,
                                            MessageID  id,
                                            wb_uint16_t  dataLen,
                                            wb_uint8_t* dataPtr,
                                            OPTION option
                                            );

/**
 * @brief wbSetCycleMsgE2EInHw ,this function only used for CAN message
 * @param chnName:chnName：the chn's name to operate,which is a string end with '\0'
 * @param index :index of cycle message
 * @param enable : 0: disable,1:enable
 * @param crcValue  :the pointer of crc, which is a 512 byte array. the value can be nullptr when enable = 0
 * @return
 */
WB_SHARED_EXPORT int    wbSetCycleMsgE2EOptionInHw(const wb_int8_t *chnName,
                                                   wb_int16_t  index,
                                                   wb_uint8_t  enable,
                                                   wb_uint8_t* crcValue
                                                   );

/**
 * @brief wbSetCycleMsgE2EInHw ,this function only used for CAN message
 * @param chnName:chnName：the chn's name to operate,which is a string end with '\0'
 * @param index :index of cycle message
 * @param enable : e2e option buffer(0: disable,1:enable)
 * @return
 */
WB_SHARED_EXPORT int    wbGetCycleMsgE2EOptionInHw(const wb_int8_t *chnName,
                                                   wb_int16_t  index,
                                                   wb_uint8_t*  enable
                                                   );

/*!
 *  Enable periodic messages
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in index：Cycle message number, when index<0, enable/disable all, when 0<=index<16, enable/disable the configuration of this index,
 * other values are invalid
 * \param@in enable：value to be set,0: diable, 1: enable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbEnableCycleMsgInHw(const wb_int8_t *chnName,
                                             wb_int16_t  index,
                                             wb_uint8_t enable
                                             );


/*!
 *  Delete periodic messages
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in index：Cycle message number. When index<0, delete all periodic messages of the channel.
 * When 0-15, delete the corresponding index message. Other values return errors
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbDelCycleMsgInHw(const wb_int8_t *chnName,
                                          wb_int16_t  index);
/*!
 *  Read configuration information for a periodic message
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in index：Cycle message number. When the index is 0-15, read the corresponding index message, and other values return errors
 * \param@in/out enable：user input a pointer of a wb_int8_t and function will put the result \enable here.
 *  the value indicator if the msg is enabled:1: enabled, 0: disabled
 * \param@in/out cycle：user input a pointer of a wb_uint16_t and function will put the result \cycle here.
 * the value means the msg's cycle in milliseconds
 * \param@in/out delay：user input a pointer of a wb_uint16_t and function will put the result \delay here.
 * the value means the msg's delay in milliseconds
 * \param@in/out message：user input a pointer of a RxDataMessage and function will put msg's detail to it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCycleMsgInHw(const wb_int8_t *portname,
                                          wb_int16_t  index,
                                          wb_uint8_t* enable,
                                          wb_uint16_t *cycle,
                                          wb_uint16_t *delay,
                                          RxDataMessage* msg
                                          );

/*!
 *  Get periodic messages that has been stored in hardware by index.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in index：index of message , range 0-15
 * \param@in cycle：The repetition interval of periodic messages, in milliseconds
 * \param@in delay：The delay time of the first periodic message frame, in milliseconds
 * \param id message id
 * \param dataLen data byte count
 * \param dataPtr data content
 * \param option message type(CAN LIN or FlexRay)
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCycleMsgInHw_2(const wb_int8_t *portname,
                                            wb_int16_t  index,
                                            wb_uint8_t* enable,
                                            wb_uint16_t *cycle,
                                            wb_uint16_t *delay,
                                            MessageID* id,
                                            wb_uint8_t* data,
                                            wb_uint16_t* dataLen,
                                            OPTION* option
                                            );

/*!
 *  Set the filtering parameters for a port to receive messages. Only one filter can be set for each port at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in filter：A pointer of a TxDataMessage that contains the filter's details
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetRecvFilter(const wb_int8_t *chnName,
                                        const wbMessageFilter *filter);

/*!
 *  Set the filtering parameters in wizbus for a port to receive messages. Only one filter can be set for each port at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in filter：A pointer of a TxDataMessage that contains the filter's details
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetRecvFilterInHw(const wb_int8_t *chnName,
                                            const wbMessageFilter *filter);

/*!
 *  Set the filtering parameters for a port to receive messages. Only one filter can be set for each port at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in Expand the structure of wbMessage Filter, please refer to the description of wbMessage Filter for detailed functions
 * \return Function execution result，see wizbus_error.h defined.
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
 *  Obtain filter information for a port that has already been configured
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out filter ：A pointer of a TxDataMessage whitch funciton will put the filter's details in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetRecvFilter(const wb_int8_t *chnName,wbMessageFilter* filter);


/*!
 *  Obtain filter information for a port that has already been configured in hardware
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out filter ：A pointer of a TxDataMessage whitch funciton will put the filter's details in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetRecvFilterInHw(const wb_int8_t *chnName,wbMessageFilter* filter);

/*!
 *  Clear the filter function of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearRecvFilter(const wb_int8_t *chnName); //清除过滤

/*!
 *  Clear the filter function of a port that has been installed in hardware
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearRecvFilterInHw(const wb_int8_t *chnName); //清除过滤

/*!
 *  Clear the receive buffer data of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetMsgNumInRecvQueue(const wb_int8_t *chnName,wb_uint32_t* number);

/*!
 *  Clear the receive buffer data of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearRecvQueue(const wb_int8_t *chnName);


/*!
 *  send a message
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in msg：A pointer of a TxDataMessage whitch contains the msg's details paramitor.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendMsg(const wb_int8_t *chnName, TxDataMessage* msg);

/*!
 *  Read received messages
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out msg：user input a pointer of a RxDataMessage array and function will put the readed msgs in it.
 * \param@in/out msgNum：When calling, the number of array elements is passed in,
 *  and when returning, the actual number of messages read is passed out
 * \param@in maxWaitTime：Maximum waiting time (in ms), infinite when 0
 * \return Function execution result，see wizbus_error.h defined.
 * */
/// @date: 2025.05.29 change by mahg
/// @brief:为保持接口参数一致，msgNum 类型由wb_uint16_t 改为 wb_uint32_t
WB_SHARED_EXPORT int    wbRecvMsg(const wb_int8_t *chnName,
                                  RxDataMessage* msg,
                                  wb_uint32_t *msgNum,
                                  wb_uint32_t maxWaitTime
                                  );
/// @date: 2025.06.09 change by mahg
/// @brief:block to recv max *msgNum msg or overtime.
WB_SHARED_EXPORT int    wbRecvMsgBlocked(const wb_int8_t *chnName,
                                         RxDataMessage* msg,
                                         wb_uint32_t *msgNum,
                                         wb_uint32_t maxWaitTime
                                         );

/*!
 *  By registering callback functions to receive messages, the same port can only register one callback function at a time.
 *  After registering the function, using the wbRecvMsg function will not be able to read messages. Users can use it as needed
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in callback：A pointer of a callback.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetMsgRecvCallBack(const wb_int8_t *chnName,
                                             FUNCTIONCALLBACK callback);

/*!
 *  Clear the receive callback function of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearMsgRecvCallBack(const wb_int8_t *chnName);


/*!
 *  Create/delete received handles, through which a handle can receive messages from multiple ports,
 *  and the handle defaults to receiving enabled messages
 * \param@in recvHandle：A pointer of a WB_HANDLE whitch funciton will put the created handle in it.
 * \param@in rxQueueSize:The handle receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbCreateRecvHandle(WB_HANDLE* recvHandle,
                                           wb_uint16_t rxQueueSize);

/*!
 *  Destroy a created handle
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbDestroyRecvHandle(const WB_HANDLE handle);

/*!
 *  Destroy all created handles
 * \param none
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbDestroyAllRecvHandle();

/*!
 *  Add/Remove Listening Ports to Handle
 * \param@in handle：a handle object
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbBindChnToHandle(const WB_HANDLE handle,
                                          const wb_int8_t *chnName);
WB_SHARED_EXPORT int    wbUnbindChnFromHandle(const WB_HANDLE handle,
                                              const wb_int8_t *chnName);


/*!
 *Set the filtering parameters for a handle to receive messages. Only one filter can be set for each handle at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in handle：a handle object
 * \param@in filter：A pointer of a TxDataMessage that contains the filter's details
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbBindFilterToHandle(const WB_HANDLE handle,
                                             PROTOCOL p,
                                             const wbMessageFilter *filter
                                             );

/*!
 *Set the filtering parameters for a handle to receive messages. Only one filter can be set for each handle at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in handle：a handle object
 * \param@in Expand the structure of wbMessage Filter, please refer to the description of wbMessage Filter for detailed functions
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetFilterParaOfHandle(const WB_HANDLE handle,
                                                PROTOCOL p,
                                                wb_uint8_t direction,
                                                wb_uint8_t filterType,
                                                wb_uint8_t filterMode,
                                                MessageID* idList,
                                                wb_uint32_t idLen,
                                                wb_uint8_t protocol
                                                );

/*!
 *  Clear the filter function of a handle
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbUnbindFilterFromHandle(const WB_HANDLE handle);

/*!
 *  get current msg number in queue
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetMsgNumInRecvQueueByHandle(const WB_HANDLE handle,wb_uint32_t* num);
/*!
 *  Clear the current data in the Handle buffer
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearRecvQueueByHandle(const WB_HANDLE handle);

/*!
 *  Register/clear receive callback function for handle
 * \param@in handle：a handle object
 * \param@in callback：A pointer of callback
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetRecvCallBackToHandle(const WB_HANDLE handle,
                                                  FUNCTIONCALLBACK callback);
WB_SHARED_EXPORT int    wbClearRecvCallBackFromHandle(const WB_HANDLE handle);


/*!
 *  Receive messages through handle
 * \param@in handle：a handle object
 * \param@in/out msg：user input a pointer of a RxDataMessage array and function will put the readed msgs in it.
 * \param@in/out msgNum：When calling, the number of array elements is passed in,
 *  and when returning, the actual number of messages read is passed out
 * \param@in maxWaitTime：Maximum waiting time (in ms), infinite when 0
 * \return Function execution result，see wizbus_error.h defined.
 * */
/// @date: 2025.05.29 change by mahg
/// @brief:为保持接口参数一致，msgNum 类型由wb_uint16_t 改为 wb_uint32_t
WB_SHARED_EXPORT int    wbRecvMsgByHandle(const WB_HANDLE handle,
                                       RxDataMessage* msg,
                                       wb_uint32_t *msgNum,
                                       wb_uint32_t maxWaitTime
                                       );
/**
 * @brief wbRecvMsgBlockedByHandle：从句柄接收固定个数消息
 * @param handle：句柄
 * @param msg：消息缓冲
 * @param msgNum：消息个数
 * @param maxWaitTime：最长等待时间
 * @return
 */
WB_SHARED_EXPORT int    wbRecvMsgBlockedByHandle(const WB_HANDLE handle,
                                       RxDataMessage* msg,
                                       wb_uint32_t *msgNum,
                                       wb_uint32_t maxWaitTime
                                       );

#if defined(WIN32)

typedef void* BLF_FILE_HANDLE;


/*!
 * \brief wbCreatBlfLog creat blf file
 * \param filePath blf file path
 * \param fileHandle blf file handle for operating file
 * \return
 */
WB_SHARED_EXPORT int    wbCreatBlfLog(const wb_int8_t *filePath,
                                      BLF_FILE_HANDLE *fileHandle
                                      );

/*!
 * \brief wbWriteBlfLog write frame to blf file
 * \param fileHandle blf file handle from wbCreatBlfLog
 * \param msg the recorded message frame
 * \param chnIndex channel index,for example:CAN1=1
 * \return
 */
WB_SHARED_EXPORT int    wbWriteBlfLog(BLF_FILE_HANDLE fileHandle,
                                      const RxDataMessage* msg,
                                      int chnIndex);
//write blf logEs

/*!
 * \brief wbWriteBlfLogEx write frame to blf file by frame id
 * \param fileHandle blf file handle from wbCreatBlfLog
 * \param id the recorded message frame
 * \param data frame data
 * \param dataLen data length
 * \param time receive or send time stamp
 * \param isTx mark of direction
 * \param option bus parameter
 * \param protocol bus type
 * \param chnIndex channel index,for example:CAN1=1
 * \return
 */
WB_SHARED_EXPORT int    wbWriteBlfLogEx(BLF_FILE_HANDLE fileHandle,
                                        wb_uint32_t id,
                                        wb_uint8_t* data,
                                        wb_uint16_t dataLen,
                                        wb_uint64_t time,
                                        wb_uint8_t isTx,
                                        wb_uint16_t option,
                                        wb_uint8_t protocol,
                                        int chnIndex);


/*!
 * \brief wbCloseBlfLog close blf log
 * \param fileHandle blf file handle from wbCreatBlfLog
 * \return
 */
WB_SHARED_EXPORT int    wbCloseBlfLog(BLF_FILE_HANDLE fileHandle);
#endif

/*!
 * \brief encodeDataByRaw modify message data from raw data
 * \param dest:目标要编码的数据首地址
 * \param startBit:起始bit位（信号的起始bit）
 * \param bitSize :要编码的长度（信号的bit数）
 * \param isBigEndian:大端还是小端字节序
 * \param rawData :信号值
 * \return
 */
WB_SHARED_EXPORT int encodeDataByRaw(wb_uint8_t* dest,wb_uint32_t startBit,wb_uint8_t bitSize,wb_uint8_t isBigEndian,wb_uint64_t rawData);
/*!
 * \brief encodeDataByPhy modify message data from physical value
 * \param dest :目标要编码的数据首地址
 * \param startBit:起始bit位（信号的起始bit）
 * \param bitSize:要编码的长度（信号的bit数）
 * \param isBigEndian:大端还是小端字节序
 * \param factor 系数
 * \param offset 偏移
 * \param phy physical value
 * \return
 */
WB_SHARED_EXPORT int encodeDataByPhy(wb_uint8_t* dest,wb_uint32_t startBit,wb_uint8_t bitSize,wb_uint8_t isBigEndian,double factor,double offset,double phy);

//UDS calc key from seed
WB_SHARED_EXPORT int calcUdsKeyFromSeed(const char* dllPath,
                                        wb_uint8_t* seed,
                                        wb_uint16_t seedLen,
                                        wb_uint32_t accType,
                                        const char* variantData,
                                        wb_int32_t* calRet,
                                        wb_uint8_t* keyBuffer,
                                        wb_uint16_t keyBufferLen,
                                        wb_uint16_t* keyLen);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // _SPXLAPI_H_
