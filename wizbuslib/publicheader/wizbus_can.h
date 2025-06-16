#ifndef WIZBUS_CAN_H
#define WIZBUS_CAN_H

#include "wizbus_types.h"
#include "wizbus_message.h"

/*@author:
 *This file contains interfaces for CAN data transmission and CAN bus settings.
 *The interfaces in this file have undergone certain protocol checks.
 *If you use the interfaces in this file to operate the LIN interface, the function will return an error.
 *If you only need to develop a programme of the CAN bus,
 *using the interfaces in this file can basically meet your development needs.
 *Of course, you can also use interfaces in wizbus_basic.h.
 */

using namespace wizbus;
#ifdef __cplusplus
extern "C" {
#endif
/*!
 *  Prototype of callback function for receiving detailed information of CAN messages,
 *  used in situations where RxDataMessage structure is not suitable for receiving
 * \param  see the paramitor notes
 * \return none
 * */
typedef void (*CanRecvCallBack)(
                            wb_uint8_t ,        /*flag：bit7：canfd indicator，
                                                        bit6: brs indicator
                                                        bit5：remote frame indicator ，
                                                        bit0：tx/rx indicator
                                                        */

                            wb_uint32_t ,       /*id*/
                            wb_uint8_t ,        /*data len*/
                            wb_uint8_t* ,       /*data ptr*/
                            wb_uint64_t,        /*time stamp*/
                            wb_uint16_t,         /*error code */
                            wb_int8_t* ,         /*msg name*/
                            wb_int8_t*         /*channel name */                          
                            );

/*!
 *  Retrieve all  CAN interfaces of the current bus,
 *  and the list of port names returned is a comma separated string, such as "can1, can2, can3".
 *  The application layer parses each port name
 * \param@in/out Chns: user input a pointer of a wb_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetAvaliableCanChns( wb_int8_t *chns,
                                                wb_uint16_t len);
/*!
 *  Open a CAN chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rxQueueSize：The port receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbOpenCanChn(const wb_int8_t *chnName,
                                           wb_uint16_t rxQueueSize);

/*!
 *  Set whether data can be received through chn's name
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：value to be set,0: Do not receive, 1: Receive
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbEnableRecvByCanChn(const wb_int8_t *chnName,
                                                 wb_int8_t enable);

/*!
 *  Close an already opened chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbCloseCanChn(const wb_int8_t *chnName);


/*!
 *  Set the CAN baud rate for this channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in baudrate：Baudrate, see CanBaudrate enumeration definition wizbus_types.h file.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetCanBaudrate(const wb_int8_t *chnName,
                                                wb_uint64_t baudrate);

/*!
 *  Retrieve the baudrate of the CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out baudrate：user input a pointer of a wb_uint64_t and function will put baudrate to it
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanBaudrate(const wb_int8_t *chnName,
                                               wb_uint64_t* baudrate);

/*!
 *  Set whether to enable the load rate statistics function of this CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：value to be set,1：enable，0：diable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbEnableCanBusloadCal(const wb_int8_t *chnName,
                                      wb_uint8_t enable);

/*!
 *  Obtain the busload enable status of the channel.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out enable：user input a pointer of a wb_uint8_t and function will put enable to it
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanBusloadCalState(const wb_int8_t *chnName,
                                      wb_uint8_t* enable);

/*!
 *  Read the busload rate of the CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out percent：user input a pointer of a wb_uint16_t and function will put percent to it.
 * Percent's range 0-10000，the true rate is equal percent/100.0
 * \param@in/out time：user input a pointer of a wb_uint64_t and function will put time stamp to it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbReadCanBusLoad(const wb_int8_t *chnName,
                                               wb_uint16_t* percent,
                                               wb_uint64_t* time);

/*!
 *  Set the bus load rate read callback function.
 * \param@in portName/handle: the dest to operate
 * \param@in obj: a callback pointer
 * \return none
 * */
WB_SHARED_EXPORT int    wbSetCanBusloadCallback(const wb_int8_t *chnName,
                                           BusLoadCallBack callback);

/*!
 *  Clear callback function for receiving busload rate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearCanBusloadCallback(const wb_int8_t *chnName);


/*!
 *  Read the current fault status of the channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out rxEffNumber：Fault count generated during reception
 * \param@in/out txEffNumber：Fault count generated during transmission
 * \param@in/out lostNumber：The number of frames discarded due to bus failures, overloading, and other reasons
 * \param@in/out time：user input a pointer of a wb_uint64_t and function will put time stamp to it
 * \return Function execution result，see wizbus_error.h defined.
 * */

WB_SHARED_EXPORT int    wbReadCanErrorStatistics(const wb_int8_t *chnName,
                                            wb_uint8_t* rxErrNumber,
                                            wb_uint8_t* txErrNumber,
                                            wb_uint32_t* lostNumber,
                                            wb_uint64_t* time);
/*!
 *  Set CAN error frame statistics callback function
 * \param@in portName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return none
 * */
WB_SHARED_EXPORT int    wbSetCanErrorCallback(const wb_int8_t *chnName,
                                      BusErrorCallBack callback);
WB_SHARED_EXPORT int    wbClearCanErrorCallback(const wb_int8_t *chnName);


/*!
 *  Obtain whether to enable CAN-FD function and whether to use variable baud rate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out enable：Whether to enable CANFD, 1: enable, 0: disable
 * \param@in/out brsEnable：Whether to enable brs, 1: enable, 0: disable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanfdOption(const wb_int8_t *chnName,
                                      wb_uint8_t *enable,
                                      wb_uint8_t *brsEnable
                                      );
/*!
 *  Set whether to enable CAN-FD function and whether to use variable baud rate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：Whether to enable CANFD, 1: enable, 0: disable
 * \param@in brsEnable：Whether to enable brs, 1: enable, 0: disable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetCanfdOption(const wb_int8_t *chnName,
                                      wb_uint8_t enable,
                                      wb_uint8_t brsEnable
                                      );

/*!
 *  Set data segment baudrate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in baudrate：data segment baudrate
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetCanDataBaudrate(const wb_int8_t *chnName,
                                                   wb_uint64_t baudrate);
/*!
 *  Get data segment baudrate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out baudrate：data segment baudrate
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanDataBaudrate(const wb_int8_t *chnName,
                                                   wb_uint64_t* baudrate);

/*!
 *  Obtain the operating mode of the CAN port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in mode：0：normal mode(default)，1：listen only mode
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetCanWorkMode(const wb_int8_t *chnName,
                                               wb_uint8_t mode  //0：normal mode，1：listen only mode
                                      );
/*!
 *  Get the operating mode of the CAN port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out mode：0：0：normal mode(default)，1：listen only mode
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanWorkMode(const wb_int8_t *chnName,
                                               wb_uint8_t* mode  //0：normal mode，1：listen only mode
                                  );

/*!
 *  Obtain the transceiver transmission mode for the CAN port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in mode：0 turbo mode,1:fifo mode
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetCanTxQueueType(const wb_int8_t *chnName,
                                                  wb_uint8_t mode);
/*!
 *  Set the transceiver transmission mode for the CAN port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out mode：0 turbo mode,1:fifo mode
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanTxQueueType(const wb_int8_t *chnName,
                                                  wb_uint8_t *mode);

/*!
 *  Set whether the CAN port is enabled with a 120 Ω terminal resistor
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：0 disable,1:enable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbEnableCanResistor(const wb_int8_t *chnName,
                                                  wb_uint8_t enable);
/*!
 *  Obtain whether the CAN port is enabled with a 120 Ω terminal resistor
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：0 disable,1:enable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanResistorState(const wb_int8_t *chnName,
                                                    wb_uint8_t* enable
                                  );

/*!
 *  Set the filtering parameters for a CAN channel to receive messages. Only one filter can be set for each channel at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in filter：A pointer of a TxDataMessage that contains the filter's details
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetCanRecvFilter(const wb_int8_t *chnName,
                                           const wbMessageFilter *filter
                                           );
/*!
 *  Set the filtering parameters for a channel to receive messages. Only one filter can be set for each channel at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in Expand the structure of wbMessage Filter, please refer to the description of wbMessage Filter for detailed functions
 * \return Function execution result，see wizbus_error.h defined.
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
 *  Obtain filter information for a channel that has already been configured
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out filter ：A pointer of a TxDataMessage whitch funciton will put the filter's details in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanRecvFilter(const wb_int8_t *chnName,
                                           wbMessageFilter *filter
                                        );

/*!
 *  Clear the filter function of a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearCanRecvFilter(const wb_int8_t *chnName);


/*!
 *  Set user-defined sampling points for the CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in sample: the sample value to be set
 * \param@in option：indicator if the paramitor is user defined. 1:yes,0:no
 * \param@in isDataField：indicator if set the arbit paramit or datafield paramit(CANFD).
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetCanSamplePoint(const wb_int8_t *chnName,
                                            const SamplePoint* sample,
                                                  wb_uint8_t option,
                                                  wb_uint8_t isDataField
                                               );
/*!
 *  get current sampling points for the CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in sample: A pionter to a SamplePoint for put data to it.
 * \param@in option：indicator if the paramitor is user defined. 1:yes,0:no
 * \param@in isDataField：indicator if get the arbit paramit or datafield paramit(CANFD).
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanSamplePoint(const wb_int8_t *chnName,
                                                  wb_uint8_t* option,
                                                  SamplePoint* sample,
                                                  wb_uint8_t  isDataField
                                           );

/*!
 *  get current sample point list by rate.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rate: rate to be check.
 * \param@in sampleList: a pionter to a  SamplePoint array for putting samplepionts in.
 * \param@in sampleListLen: the elements number of the SamplePoint array.
 * \param@in isDataField：indicator if set the arbit paramit or datafield paramit(CANFD).
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetCanSamplePointList(const wb_int8_t *chnName,
                                         wb_uint64_t rate,
                                         SamplePoint* sampleList,
                                         wb_uint16_t* sampleListLen,
                                         wb_uint8_t  isDataField
                                         );

/*!
 *  Send CAN data frames
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id：frame id
 * \param@in data：a pointer to a data arr that to be send
 * \param@in dataLen：data arr's length
 * \param@in option：send option：bit7：canfd，bit6：brs
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendCanDataMsg(const wb_int8_t *chnName,
                                               wb_uint32_t id,
                                               wb_uint8_t* data,
                                               wb_uint8_t dataLen,
                                               wb_uint8_t option
                                              );

/*!
 *   Send CAN remote frames
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'，目前下位机不支持
 * \param@in id：frame id
 * \param@in dlc：request data len
 * \param@in useCanfd：if is CANFD
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendCanRemoteMsg(const wb_int8_t *chnName,
                                                 wb_uint32_t id,
                                                 wb_uint8_t dlc,
                                                 wb_uint8_t useCanfd=false
                                                );
/*!
 *  Read a CAN message, which is stored in a simple data type (non structured)
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out flag：Other identifiers for this message, bit7: canfd indication, bit6: brs indication, bit0: tx indication)
 * \param@in/out id：msg id
 * \param@in/out data：user input a pointer of a uchar array and function will put the readed data in it
 * \param@in/out dataLen：When calling, the length of the data array is passed in, and when returning, the actual length of the data read is passed out
 * \param@in/out timeStamp：msg's timestamp
 * \param@in/out errCode：error code
 * \param@in maxWaitTime：max read time(ms)
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbRecvCanMsg(const wb_int8_t *chnName,
                                           wb_uint8_t* flag,
                                           wb_uint32_t* id,
                                           wb_uint8_t* data,
                                           wb_uint8_t* dataLen,
                                           wb_uint64_t* timeStamp,
                                           wb_uint16_t* errCode ,
                                           wb_uint32_t maxWaitTime
                                       );
/// @date: 2025.01.14 change by mahg
/// @brief:Add a paramit msgName,when load dbc,CAN output the msgName.
WB_SHARED_EXPORT int    wbRecvCanMsgExt(const wb_int8_t *chnName,
                                              wb_uint8_t* flag,
                                              wb_uint32_t* id,
                                              wb_uint8_t* data,
                                              wb_uint8_t* dataLen,
                                              wb_uint64_t* timeStamp,
                                              wb_uint16_t* errCode ,
                                              wb_int8_t   msgName[120] ,
                                              wb_uint32_t maxWaitTime
                                  );


/*!
 *  Clear the receive buffer data of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearCanRecvQueue(wb_int8_t *chnName);

/*!
 *  By registering callback functions to receive messages, the same port can only register one callback function at a time.
 *  After registering the function, using the wbRecvMsg function will not be able to read messages. Users can use it as needed
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in callback：A pointer of a callback.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetCanRecvCallBack(wb_int8_t *chnName,
                                              CanRecvCallBack callback);
/*!
 *  Clear the receive callback function of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearCanRecvCallBack(wb_int8_t *chnName);


/*!
 *  Create a  received handle, through which a handle can receive messages from multiple channels,
 *  and the handle defaults to receiving enabled messages
 * \param@in recvHandle：A pointer of a WB_HANDLE whitch funciton will put the created handle in it.
 * \param@in rxQueueSize:The handle receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbCreateCanRecvHandle(WB_HANDLE* phandle,wb_uint16_t rxQueueSize);
/*!
 *  Destroy a created handle
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbDestroyCanRecvHandle(WB_HANDLE handle);

/*!
 *  Add/Remove Listening channel to Handle
 * \param@in handle：a handle object
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbBindChnToCanHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
WB_SHARED_EXPORT int    wbUnbindChnFromCanHandle(const WB_HANDLE handle,const wb_int8_t *chnName);


/*!
 *Set the filtering parameters for a handle to receive messages. Only one filter can be set for each handle at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in handle：a handle object
 * \param@in filter：A pointer of a TxDataMessage that contains the filter's details
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbBindFilterToCanHandle(const WB_HANDLE handle,
                                                 const wbMessageFilter *filter
                                                );

/*!
 *Set the filtering parameters for a handle to receive messages. Only one filter can be set for each handle at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in handle：a handle object
 * \param@in Expand the structure of wbMessage Filter, please refer to the description of wbMessage Filter for detailed functions
 * \return Function execution result，see wizbus_error.h defined.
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
 *  Clear the filter function of a handle
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbUnbindFilterFromCanHandle(const WB_HANDLE handle);


/*!
 *  Clear the current data in the Handle buffer
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearRecvQueueByCanHandle(const WB_HANDLE handle);

/*!
 *  Register/clear receive callback function for handle
 * \param@in handle：a handle object
 * \param@in callback：A pointer of callback
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetRecvCallBackToCanHandle(const WB_HANDLE handle,
                                             CanRecvCallBack callback);
WB_SHARED_EXPORT int    wbClearRecvCallBackFromCanHandle(const WB_HANDLE handle);


/*!
 *  Read a CAN message by handle, which is stored in a simple data type (non structured)
 * \param@in handle: a handle object
 * \param@in/out flag：Other identifiers for this message, bit7: canfd indication, bit6: brs indication, bit0: tx indication)
 * \param@in/out id：msg id
 * \param@in/out data：user input a pointer of a uchar array and function will put the readed data in it
 * \param@in/out dataLen：When calling, the length of the data array is passed in,
 * and when returning, the actual length of the data read is passed out
 * \param@in/out timeStamp：msg's timestamp
 * \param@in/out errCode：error code
 * \param@in maxWaitTime：max read time(ms)
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbRecvMsgByCanHandle(const WB_HANDLE handle,
                                                wb_uint8_t* flag,
                                                wb_uint32_t* id,
                                                wb_uint8_t* data,
                                                wb_uint8_t* dataLen,
                                                wb_uint64_t* timeStamp,
                                                wb_uint16_t* errCode,
                                                wb_uint32_t maxWaitTime,
                                                wb_int8_t portName[20]
                                         );
/// @date: 2025.01.14 change by mahg
/// @brief:add msgName para
WB_SHARED_EXPORT int    wbRecvMsgByCanHandleExt(const WB_HANDLE handle,
                                          wb_uint8_t* flag,
                                          wb_uint32_t* id,
                                          wb_uint8_t* data,
                                          wb_uint8_t* dataLen,
                                          wb_uint64_t* timeStamp,
                                          wb_uint16_t* errCode,
                                          wb_uint32_t maxWaitTime,
                                          /// @date: 2025.01.14 change by mahg
                                          /// @brief:add msgName para
                                          wb_int8_t   msgName[120] ,
                                          wb_int8_t portName[20]
                                          );


//CAN DBC
typedef void* PDbc;

WB_SHARED_EXPORT int wbLoadDbcFile(const char* chnName,const char* dbcPath);
WB_SHARED_EXPORT int wbUnloadDbcFile(const char* chnName);
WB_SHARED_EXPORT int wbGetDbcEcuList(const char* chnName,
                                       char* ecuName,
                                       wb_uint16_t length);
WB_SHARED_EXPORT int wbSetDbcHandle(const char* chnName,PDbc handle);
WB_SHARED_EXPORT int wbGetDbcHandle(const char* chnName,PDbc* handle);

WB_SHARED_EXPORT int wbChangeCanSignalRawValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              wb_int64_t rawValue);

/*!
 * Modify the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in phyNalue: the dest value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbChangeCanSignalPhyValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              double phyNalue);

WB_SHARED_EXPORT int  wbSendCanFrame(const char* chnName,
                                        const char *frameName,
                                        wb_uint8_t  option);

WB_SHARED_EXPORT int  wbGetCanSignalRawValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           wb_uint64_t* rawValue);
/*!
 * Get the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the DBC
 * \param@in signal_name: signal name in the frame.
 * \param@in/out rawValue: a pionter to a double for putting phy value in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetCanSignalPhyValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           double* phyValue);

WB_SHARED_EXPORT int  wbGetCanSignalPhyValueFromRaw(const char* chnName,
                                                  const char *frameName,
                                                  const char *signalName,
                                                  const char* rawData,
                                                  wb_uint16_t dataLen,
                                                  double* phyValue);
WB_SHARED_EXPORT int  wbSetCanSignalPhyValueToFrameRaw(const char* chnName,
                                                      wb_uint8_t* rawData,
                                                      wb_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      double phyValue);
WB_SHARED_EXPORT int  wbSetCanSignalRawValueToFrameRaw(const char* chnName,
                                                      wb_uint8_t* rawData,
                                                      wb_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      wb_uint64_t rawValue);
WB_SHARED_EXPORT int wbGetAllCanFrameNames(const char* chnName,
                                          char msgsName[][120],
                                          int *number);

WB_SHARED_EXPORT int wbGetAllCanFrameNamesInEcu(const char* chnName,
                                                const char* ecuName,
                                                char msgsName[][120],
                                                int *number);
WB_SHARED_EXPORT int wbGetAllCanSignalNames(const char* chnName,
                                           char signalNames[][120],
                                           int *number);

/*!
 * Get the all signals in a frame in the fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frameName: the frame name to be check.
 * \param@in/out signalNames: a Two-dimensional array's pionter,funciton will put msges' names in it.
 * \param@in/out number: input the row number of the two-dimensional array,output the real signals's number.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbGetCanSignalsInFrame(const char* chnName,
                                           const char* frameName,
                                           char signalNames[][120],
                                           int *length);

WB_SHARED_EXPORT int wbMakeDataFromDBC(const char* chnName,
                                       const char* frameName,
                                       wb_uint32_t* canId,
                                       wb_uint8_t* data,
                                       wb_uint32_t dataLen,
                                       wb_uint32_t* realDataLen
                                       );
//CAN E2E和发送带有E2E校验的CAN Msg相关函数，由用户自定义的E2E函数来计算E2E,当内置的E2E计算方法无法满足需求时使用
WB_SHARED_EXPORT int  wbSendCanFrameHasE2E(const char* chnName,
                                    const char *frameName,
                                    wb_uint8_t  option,
                                    int rollingCounter,
                                    updateE2eCallbackFunc f);

WB_SHARED_EXPORT int  wbSendCanDataHasE2E(const char* chnName,
                                  const char* frameName,
                                  wb_uint32_t canId,
                                  wb_uint8_t  option,
                                  const wb_uint8_t* data,
                                  wb_uint32_t dataLen,
                                  int rollingCounter,
                                  updateE2eCallbackFunc f
                                  );

//CAN E2E和发送带有E2E校验的CAN Msg相关函数，由SDK内部的E2E函数计算

//添加用于计算E2E的参数
WB_SHARED_EXPORT int  wbAddCalcE2eOption(const char* chnName,
                                        const char* frameName,
                                        const CanE2EOption* option);

WB_SHARED_EXPORT int  wbSendCanFrameHasE2eExt(const char* chnName,
                                          const char *frameName,
                                          wb_uint8_t  option,
                                          int rollingCounter);

WB_SHARED_EXPORT int  wbSendCanDataHasE2eExt(const char* chnName,
                                         const char* frameName,
                                         wb_uint32_t canId,
                                         wb_uint8_t  option,
                                         const wb_uint8_t* data,
                                         wb_uint32_t dataLen,
                                         int rollingCounter
                                         );

#ifdef __cplusplus
}
#endif

#endif // WIZBUS_CAN_H
