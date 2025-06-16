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
/*!
 *  Prototype of callback function for receiving detailed information of Fr messages,
 *  used in situations where RxDataMessage structure is not suitable for receiving
 * \param  see in the paramitor notes
 * \return none
 * */
typedef void (*FrRecvCallBack)(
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
                                );
/*!
 *  Retrieve all  FR interfaces of the current bus,
 *  and the list of channel names returned is a comma separated string, such as "fr1, fr2, fr3".
 *  The application layer parses each channel name
 * \param@in/out Chns: user input a pointer of a wb_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetAvaliableFrChns(wb_int8_t *portinfo, wb_uint16_t len);
/*!
 *  Open a FR chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rxQueueSize：The port receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbOpenFrChn(const wb_int8_t *chnName, wb_uint16_t rxQueueSize);

/*!
 *  Close an already opened chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbCloseFrChn(const wb_int8_t *chnName);


/*!
 *  Set whether data can be received through chn's name
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：value to be set,0: Do not receive, 1: Receive
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbEnableRecvByFrChn(const wb_int8_t *chnName,
                                       wb_int8_t enable);


/**
 * @brief wbSetInsideAssistNodeEnable：set the flexray inside node enable or not.
 * @param chnName：channel name
 * @param enable：（enable=0）=disable assist node,（enable!=0）=enable assist node
 * @return
 */
WB_SHARED_EXPORT int  wbSetInsideAssistNodeEnable(const wb_int8_t *chnName,
                                         wb_int8_t enable);
/**
 * @brief wbGetInsideAssistNodeEnable：get the flexray inside node enable or not.
 * @param chnName：channel name
 * @param enable：（enable=0）=disable assist node,（enable!=0）=enable assist node
 * @return
 */
WB_SHARED_EXPORT int  wbGetInsideAssistNodeEnable(const wb_int8_t *chnName,
                                                 wb_int8_t* enable);


/*!
 *  Set FR Controller State
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in state：state to be set,see the FR_CONTROLLER_STATE.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetFrControllerState(const wb_int8_t *chnName,
                                                   wb_int8_t state);

/*!
 *  Send a FR frame once
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in option：bit0:start up frame indicator,bit1:sync frame indicator,bit2:Data/nullFrame,bit3:payload preamble indicator
 * \param@in slotid：frame slot id
 * \param@in offset：frame offset
 * \param@in repetition：frame repetition
 * \param@in data：a pointer to a data arr that to be send
 * \param@in dataLen：data arr's length
 * \param@in option：other options of this frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSendFrMsg(const wb_int8_t *chnName,
                                        wb_uint8_t  option,
                                        wb_uint16_t slotid,
                                        wb_uint8_t offset,
                                        wb_uint8_t repetition,
                                        wb_uint8_t* data,
                                        wb_uint8_t datalen
                                             );
/*!
 *  Set a time trigger msg to the wizbus.One wibsus support max 127 pieces msges.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in option：bit0:start up frame indicator,bit1:sync frame indicator,bit2:Data/nullFrame,bit3:payload preamble indicator
 * \param@in slotid：frame slot id
 * \param@in offset：frame offset
 * \param@in repetition：frame repetition
 * \param@in data：a pointer to a data arr that to be send
 * \param@in dataLen：data arr's length
 * \param@in option：other options of this frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetFrTimeTriggerMsg(const wb_int8_t *chnName,
                                                    wb_uint8_t  option,
                                                    wb_uint16_t slotid,
                                                    wb_uint8_t offset,
                                                    wb_uint8_t repetition,
                                                    wb_uint8_t* data,
                                                    wb_uint8_t datalen
                                             );
/*!
 *  Enable/disable a time trigger msg in the wizbus.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in slotid：frame slot id
 * \param@in offset：frame offset
 * \param@in repetition：frame repetition
 * \param@in enable：1:enable,0:diable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbEnableFrTimeTriggerMsg(const wb_int8_t *chnName,
                                                wb_uint16_t slotid,
                                                wb_uint8_t offset,
                                                wb_uint8_t repetition,
                                                wb_uint8_t enable
                                                );

/*!
 *  Save a time trigger fr msg to the wizbus.One wibsus support max 2 pieces fr msges saved.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in slotid：frame slot id
 * \param@in offset：frame offset
 * \param@in repetition：frame repetition
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSaveFrTimeTriggerMsg(const wb_int8_t *chnName,
                                              wb_uint16_t slotid,
                                              wb_uint8_t offset,
                                              wb_uint8_t repetition
                                              );
/*!
 *  Delete a time trigger fr msg in the wizbus.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in slotid：frame slot id
 * \param@in offset：frame offset
 * \param@in repetition：frame repetition
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbDelFrTimeTriggerMsg(const wb_int8_t *chnName,
                                             wb_uint16_t slotid,
                                             wb_uint8_t offset,
                                             wb_uint8_t repetition);

/*!
 *  Delete all time trigger fr msg in the wizbus.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbDelAllFrTimeTriggerMsg(const wb_int8_t *chnName);

/*!
 *  Clear the receive buffer data of a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearFrRecvQueue(const wb_int8_t *chnName);

/*!
 *  Set the filtering parameters for a FR channel to receive messages.
 *  Only one filter can be set for each channel at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in filter：A pointer of a TxDataMessage that contains the filter's details
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetFrRecvFilter(const wb_int8_t *chnName,
                                        const wbMessageFilter *filter
                                        );
/*!
 *  Set the filtering parameters for a channel to receive messages.
 *  Only one filter can be set for each channel at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in Expand the structure of wbMessage Filter, please refer to the description of wbMessage Filter for detailed functions
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetFrRecvFilterParamit(const wb_int8_t *chnName,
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
WB_SHARED_EXPORT int    wbGetFrRecvFilter(const wb_int8_t *chnName,
                                        wbMessageFilter *filter
                                        );
/*!
 *  Clear the filter function of a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearFrRecvFilter(const wb_int8_t *chnName);

/*!
 *  Read a FR message, which is stored in a simple data type (none structured)
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out flag：Other identifiers for this message, bit0: tx indication)
 * \param@in/out id：msg slot id
 * \param@in/out offset：msg offset
 * \param@in/out repetition：msg repetition
 * \param@in/out cycleCount：msg cycle count
 * \param@in/out data：user input a pointer of a uchar array and function will put the readed data in it
 * \param@in/out dataLen：When calling, the length of the data array is passed in, and when returning, the actual length of the data read is passed out
 * \param@in/out timeStamp：msg's timestamp
 * \param@in/out errCode：error code
 * \param@in/out msgName：user input a pointer of a uchar array(120 bytes) and function will put the msg name in it(if database has been load)
 * \param@in maxWaitTime：max read time(ms)
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbRecvFrMsg(const wb_int8_t *chnName,
                                       wb_uint8_t* flag,
                                       wb_uint16_t* id,
                                       wb_uint8_t* offset,
                                       wb_uint8_t* repetition,
                                       wb_uint8_t* cycleCount,
                                       wb_uint8_t* data,
                                       wb_uint8_t* dataLen,
                                       wb_uint64_t* timeStamp ,
                                       wb_uint16_t* errcode ,
                                       wb_int8_t   msgName[120] ,
                                       wb_uint32_t maxWaitTime
                                       );
/*!
 *  By registering callback functions to receive messages, the same port can only register one callback function at a time.
 *  After registering the function, using the wbRecvMsg function will not be able to read messages. Users can use it as needed
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in callback：A pointer of a callback.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetFrRecvCallBack(const wb_int8_t *chnName,
                                               FrRecvCallBack);
/*!
 *  Clear the receive callback function of a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbClearFrReadCallBack(const wb_int8_t *chnName);

/*!
 *  Create/a  received handle, through which a handle can receive messages from multiple ports,
 *  and the handle defaults to receiving enabled messages
 * \param@in recvHandle：A pointer of a WB_HANDLE whitch funciton will put the created handle in it.
 * \param@in rxQueueSize:The handle receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbCreateFrRecvHandle(WB_HANDLE* phandle,wb_uint16_t bufferSize);
WB_SHARED_EXPORT int  wbDestroyFrRecvHandle(WB_HANDLE handle);

/*!
 *  Add/Remove Listening channel to Handle
 * \param@in handle：a handle object
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbBindChnToFrHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
WB_SHARED_EXPORT int  wbUnbindChnFromFrHandle(const WB_HANDLE handle,const wb_int8_t *chnName);

/*!
 *Set the filtering parameters for a handle to receive messages. Only one filter can be set for each handle at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in handle：a handle object
 * \param@in filter：A pointer of a TxDataMessage that contains the filter's details
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbBindFilterToFrHandle(const WB_HANDLE handle,
                                                const wbMessageFilter *filter
                                                );
/*!
 *Set the filtering parameters for a handle to receive messages. Only one filter can be set for each handle at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in handle：a handle object
 * \param@in Expand the structure of wbMessage Filter, please refer to the description of wbMessage Filter for detailed functions
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetFilterParaOfFrHandle(const WB_HANDLE handle,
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
WB_SHARED_EXPORT int  wbUnbindFilterFromFrHandle(const WB_HANDLE handle);

/*!
 *  Clear the current data in the Handle buffer
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbClearRecvQueueByFrHandle(const WB_HANDLE handle);

/*!
 *  Register/clear receive callback function for handle
 * \param@in handle：a handle object
 * \param@in callback：A pointer of callback
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetRecvCallBackToFrHandle(const WB_HANDLE handle,
                                                  FrRecvCallBack callback);
WB_SHARED_EXPORT int  wbClearRecvCallBackFromFrHandle(const WB_HANDLE handle);

/*!
 *  Read a FR message by a handle, which is stored in a simple data type (none structured)
 * \param@in handle：a handle object
 * \param@in/out flag：Other identifiers for this message, bit0: tx indication)
 * \param@in/out id：msg slot id
 * \param@in/out offset：msg offset
 * \param@in/out repetition：msg repetition
 * \param@in/out cycleCount：msg cycle count
 * \param@in/out data：user input a pointer of a uchar array and function will put the readed data in it
 * \param@in/out dataLen：When calling, the length of the data array is passed in, and when returning, the actual length of the data read is passed out
 * \param@in/out timeStamp：msg's timestamp
 * \param@in/out errCode：error code
 * \param@in/out msgName：user input a pointer of a uchar array(120 bytes) and function will put the msg name in it(if database has been load)
 * \param@in maxWaitTime：max read time(ms)
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbRecvMsgByFrHandle(const WB_HANDLE handle,
                                                wb_uint8_t* flag,
                                                wb_uint16_t* id,
                                                wb_uint8_t* offset,
                                                wb_uint8_t* repetition,
                                                wb_uint8_t* cycleCount,
                                                wb_uint8_t* dataptr,
                                                wb_uint8_t* readDataLen,
                                                wb_uint64_t* timeinfo ,
                                                wb_uint16_t* errcode ,
                                                wb_int8_t msgName[120],
                                                wb_int8_t chnName[20],
                                                wb_uint32_t maxWaitTime
                                              );

typedef void* PFibex;
/*!
 *  Load a fibex database for a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in fibexPath ：the fibex path to be loaded.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbLoadFibexFile(const char* chnName,const char* fibexPath);
/*!
 * set a user opened fibex handle to channel.
 * users should not use the handle when the fibex had ben unloaded.
 * users can cast the handle to class ASAM::FIBEX::File  to use it.
 * users should not delete the handle.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in handle : a fibex handle .
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbSetFibexHandle(const char* chnName,PFibex handle);
/*!
 *  Unload the loaded fibex database in a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbUnloadFibexFile(const char* chnName);

/*!
 * get the ecu names in a fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in/out ecuname: user input a pointer of a wb_int8_t array and function will put the result ecu names here,
 * seperated by ",",such as "CEM,VGM,ASDM".
 * \param length the array size
 * \return Function execution result，see wizbus_error.h defined.
 * */

WB_SHARED_EXPORT int   wbGetFibexEcuList(const char* chnName,
                                       char* ecuName,
                                       wb_uint16_t length);
/*!
 * get a fibex handle of a channel,or the handle will be nullptr if the channel did not load a fibex.
 * users should not use the handle when the fibex had ben unloaded.
 * users can cast the handle to class ASAM::FIBEX::File  to use it.
 * users should not delete the handle.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in handle : a handle to store the fibex handle.
 * \return Function execution result，see wizbus_error.h defined.
 * */

WB_SHARED_EXPORT int   wbGetFibexHandle(const char* chnName,PFibex* handle);


/*!
 * export a ECU paramitor in fibex to a file.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in ecuname :ecu name
 * \param@in filePath: export dest file path
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbExportEcuParaToFile(const char* chnName,
                                           const char* ecuName,
                                           const char* filePath);
/*!
 * get a controller paramite of a ECU in fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in ecuname :ecu name
 * \param@in para: a pionter of a Fr_ControllerParamit to store paramit.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbGetFrProtocolParaInFibex(const char* chnName,const char* ecuName,Fr_ControllerParamit* para);

/*!
 * import a ECU paramitor from a file to wizbus,the file must be wbExportEcuParaToFile maked.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in filePath:  file to be import
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbImportEcuParaFromFile(const char* chnName,
                                             const char* filePath);

/*!
 * set FR controller paramitor to wizbus
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in ecuname: target paramitor name
 * \param@in toSlave: Is it configured to the slave? For 5282, there are 2 Felxrays inside,
 * and the slave is only used as a cold start node and cannot communicate with the outside;
 * For 5252, there is only one internal flexray, which is set to false
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbSetFrProtocolPara( const char *chnName,
                                            const char* ecuName,
                                            wb_uint8_t toSlave //0：设定主机参数，1：设定从机参数
                                         );

/*!
 * set FR controller paramitor to wizbus
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in para: bus parameter struct
 * \param@in ecuname: target paramitor name
 * \param@in toSlave: Is it configured to the slave? For 5282, there are 2 Felxrays inside,
 * and the slave is only used as a cold start node and cannot communicate with the outside;
 * For 5252, there is only one internal flexray, which is set to false
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbSetFrProtocolParaExt(const char* chnName,
                                              const Fr_ControllerParamit* para,
                                              const char* ecuName,
                                              wb_uint8_t toSlave);

/*!
 * Modify the raw value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in rawValue: the dest value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbChangeFrSignalRawValue(const char* chnName,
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
WB_SHARED_EXPORT int   wbChangeFrSignalPhyValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              double phyNalue);

/*!
 * send a frame in database one time.
 * \param portname the chn's name to operate,which is a string end with '\0'
 * \param frameName: frame in the fibex.
 * \param @in option：是否为冷启动帧，正常设置为0
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSendFrFrameOnce(const char* chnName,
                                        const char *frameName,
                                         wb_uint8_t  option);

/*!
 *  Set a time trigger msg to the wizbus.One wibsus support max 127 pieces msges.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in frameName：frame name in the fibex.
 * \param@in option：是否为冷启动帧，正常设置为0
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbStartSendFrFrame(const char* chnName,
                                        const char *frameName,
                                        wb_uint8_t  option);
/*!
 *  stop a time trigger msg named 'frameName' in the wizbus.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in frameName：frame name in fibex
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbStopSendFrFrame(const char* chnName,
                                       const char *frameName);

/*!
 *  Save a time trigger fr msg to the wizbus.One wibsus support max 2 pieces fr msges saved.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in frameName：frame name in fibex
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSaveFrFrameToDevice(const char* chnName,
                                           const char *frameName);
/*!
 *  Delete a time trigger fr msg in the wizbus.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in frameName：frame name in fibex
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbDelFrFrameFromDevice(const char* chnName,
                                            const char *frameName);

/*!
 * Get the raw value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in/out rawValue: a pionter to a wb_uint64_t for putting raw value in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetFrSignalRawValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           wb_uint64_t* rawValue);
/*!
 * Get the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in/out rawValue: a pionter to a double for putting phy value in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetFrSignalPhyValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           double* phyValue);
/**
 * @brief wbGetFrSignalPhyValueFromRaw：将某个FlexRay信号的原始值转换为物理值
 * @param chnName：通道名，比如fr1
 * @param frameName：帧名
 * @param signalName：信号名
 * @param rawData：原始值
 * @param rawDataLen：原始值字节数
 * @param phyValue：转换得到的物理值
 * @return
 */
WB_SHARED_EXPORT int  wbGetFrSignalPhyValueFromRaw(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           const char* rawData,
                                           wb_uint16_t rawDataLen,
                                           double* phyValue);
/**
 * @brief wbSetFrSignalPhyValueToFrameRaw：使用某一个信号的物理值填充用户的原始值
 * @param chnName：通道名
 * @param rawData：被修改原始值
 * @param dataLen：被修改原始值字节数
 * @param frameName：帧名
 * @param signalName：信号名
 * @param phyValue：物理值
 * @return
 */
WB_SHARED_EXPORT int  wbSetFrSignalPhyValueToFrameRaw(const char* chnName,
                                                      wb_uint8_t* rawData,
                                                      wb_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      double phyValue);
/**
 * @brief wbSetFrSignalRawValueToFrameRaw：设置一个信号的原始值
 * @param chnName：通道名
 * @param rawData：被修改原始值
 * @param dataLen：被修改原始值字节数
 * @param frameName：帧名
 * @param signalName：信号名
 * @param rawValue：新值
 * @return
 */
WB_SHARED_EXPORT int  wbSetFrSignalRawValueToFrameRaw(const char* chnName,
                                                      wb_uint8_t* rawData,
                                                      wb_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      wb_uint64_t rawValue);

/*!
 * Get the all msges in the fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in/out msgsName: a Two-dimensional array's pionter,funciton will put msges' names in it.
 * \param@in/out number: input the row number of the two-dimensional array,output the real msges's number.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbGetAllFrFrameNames(const char* chnName,
                                          char msgsName[][120],
                                          int *number);

/**
 * @brief wbGetAllFrFrameNamesInEcu：Get the all msges in the fibex in one ECU called ecuName.
 * @param chnName：通道名
 * @param ecuName：ECU名称
 * @param msgsName：帧名缓冲区
 * @param number：填充到缓冲的实际帧名
 * @param getOutputFrame：是否只读取发送帧名，true:值读取发送帧名，false:读取所有类型
 * @return
 */
WB_SHARED_EXPORT int wbGetAllFrFrameNamesInEcu(const char* chnName,
                                               const char* ecuName,
                                          char msgsName[][120],
                                          int *number,
                                          bool getOutputFrame
                                            );
/*!
 * Get the all signals in the fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in/out signalNames: a Two-dimensional array's pionter,funciton will put msges' names in it.
 * \param@in/out number: input the row number of the two-dimensional array,output the real signals's number.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbGetAllFrSignalNames(const char* chnName,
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
WB_SHARED_EXPORT int wbGetFrSignalsInFrame(const char* chnName,
                                           const char* frameName,
                                           char signalNames[][120],
                                           int *length);

/*!
 * Get a FR frame's detail paramitor.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frameName: the frame name to be check.
 * \param@in/out msgInfo: a pionter of a FibexFrameInfo to  put paramitor in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbGetFrFrameInfo(const char* chnName,
                                      const char* frameName,
                                      FibexFrameInfo *msgInfo);
/*!
 * Get a FR frame's detail paramitor.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in signalName: the signal name to be check.
 * \param@in/out signalInfo: a pionter of a FibexSignalInfo to  put paramitor in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbGetFrSignalInfo(const char* chnName,
                                       const char* signalName,
                                       FibexSignalInfo *signalInfo);

#ifdef __cplusplus
}
#endif
#endif // WIZBUS_CAN_H
