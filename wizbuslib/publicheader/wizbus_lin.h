#ifndef WIZBUS_LIN_H
#define WIZBUS_LIN_H
#include "wizbus_types.h"
#include "wizbus_message.h"

#ifdef __cplusplus
extern "C" {
#endif
using namespace wizbus;

/*!
 *  Prototype of callback function for receiving detailed information of Fr messages,
 *  used in situations where RxDataMessage structure is not suitable for receiving
 * \param  see in the paramitor notes
 * \return none
 * */
typedef void (*LinRecvCallBack)(
                            wb_uint8_t /*option: bit0:tx/rx指示*/,
                            wb_uint8_t /*id*/,
                            wb_uint8_t /*dataLen*/,
                            wb_uint8_t* /*data*/,
                            wb_uint8_t /*checksum*/,
                            wb_uint64_t,/*timestamp*/
                            wb_uint16_t,/*errorcode*/
                            wb_int8_t* ,/*msg name*/
                            wb_int8_t*/*channel name*/
                            );
/*!
 *  Retrieve all LIN interfaces of the current bus,
 *  and the list of channel names returned is a comma separated string, such as "Lin1, Lin2, Lin3".
 *  The application layer parses each channel name
 * \param@in/out Chns: user input a pointer of a wb_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetAvaliableLinChns(wb_int8_t *chns,
                                           wb_uint16_t len);
/*!
 *  Open a Lin chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rxQueueSize：The port receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbOpenLinChn(const wb_int8_t *chnName, wb_uint16_t rxQueueSize);

/*!
 *  Set whether data can be received through chn's name
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：value to be set,0: Do not receive, 1: Receive
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbEnableRecvByLinChn(const wb_int8_t *chnName,
                                                 wb_int8_t enable);

/*!
 *  Close an already opened chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbCloseLinChn(const wb_int8_t *chnName);

/*!
 *  Set the LIN baudrate for this channel,the baudrate must be in [1K,20K]
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rate: lin baudrate,must be in [1K,20K].
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetLinBaudrate(const wb_int8_t *chnName,wb_uint16_t rate);

/*!
 *  Get the LIN baudrate for this channel,the baudrate must be in [1K,20K]
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out rate: lin baudrate,must be in [1K,20K].
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetLinBaudrate(const wb_int8_t *chnName,wb_uint16_t *rate);


/*!
 *  Set/Get the LIN VERSION for this channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out version: 0：lin1.3 1:lin2.0,see at LinVersion.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetLinVersion(const wb_int8_t *chnName,wb_uint8_t version);
WB_SHARED_EXPORT int  wbGetLinVersion(const wb_int8_t *chnName,wb_uint8_t *version);

/*!
 *  Send a Lin data head in master mode
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id: lin id ,id must be in [0x00,0x3f]
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbLinMasterSendHead(const wb_int8_t *chnName,wb_uint8_t id);


/*!
 *  Send a Lin data frame in master mode
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id: lin id ,id must be in [0x00,0x3f]
 * \param@in data：a pointer to a data arr that to be send
 * \param@in dataLen：data arr's length,must be less or equal than 8
 * \param@in autoCheckSum：if need to add check sum,1:need,0；noneed
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbLinMasterSendHeadWithData(const wb_int8_t *chnName,
                                               wb_uint8_t id,
                                               wb_uint8_t* data,
                                               wb_uint8_t dataLen,
                                               wb_uint8_t autoCheckSum );

/*!
 *  Set a slave data to wizbus in slave mode
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id: lin id ,id must be in [0x00,0x3f]
 * \param@in data：a pointer to a data arr that to be send
 * \param@in dataLen：data arr's length,must be less or equal than 8
 * \param@in autoCheckSum：if need to add check sum,1:need,0；noneed
 * \param@in saveFlag：indicator if is operating the static msg(saved able msg) or the dynamic msg.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetLinSlaveData(const wb_int8_t *chnName,
                                             wb_uint8_t id,
                                             wb_uint8_t* data,
                                             wb_uint8_t dataLen,
                                             wb_uint8_t autoCheckSum,
                                             wb_uint8_t saveFlag=0
                                             );

/*!
 *  Enable/disavle a slave data in wizbus
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id: lin id ,if id  in [0x00,0x3f] enable/disable one msg,if id =0xff,enable/disable all msg
 * \param@in enable：1:eanble,0:disable
 * \param@in saveFlag：indicator if is operating the static msg(saved able msg) or the dynamic msg.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbEnableLinSlaveData(const wb_int8_t *chnName,
                                       wb_uint8_t id,
                                       wb_uint8_t enable,
                                       wb_uint8_t saveFlag=0
                                          );

/*!
 *  clear slave data in wizbus
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id: lin id ,if id  in [0x00,0x3f] clear one msg,if id =0xff,clear all msg
 * \param@in saveFlag：indicator if is operating the static msg(saved able msg) or the dynamic msg.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbClearLinSlaveData(const wb_int8_t *chnName,
                                          wb_uint8_t id,
                                          wb_uint8_t saveFlag=0
                                          );

/*!
 *  get all configured lin ids
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out ids:  a pionter of a wb_uint8_t array for function put ids in it.
 * \param@in/out idNum: intput the size of the array and output real number of ids in wizbus.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetSlaveIds(const wb_int8_t *chnName,
                                          wb_uint8_t* ids,
                                          wb_uint8_t* idNum,
                                          wb_uint8_t saveFlag=0
                                   );

/*!
 *  get the detail paramitor of msg according to id.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id:  the id to be checked.
 * \param@in/out enable: a pionter of a wb_uint8_t to store if the msg is enable,1:eanble,0:disable.
 * \param@in/out autoCheckSum: a pionter of a wb_uint8_t to store if need to calc checksum,1:need,0:no need.
 * \param@in/out data: a pionter of a wb_uint8_t array to store data.
 * \param@in/out data: a pionter of a wb_uint8_t  input array size and output real data size.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetSlaveDataById(const wb_int8_t *chnName,
                                               wb_uint8_t id,
                                               wb_uint8_t* enable,
                                               wb_uint8_t* autoCheckSum,
                                               wb_uint8_t* data,
                                               wb_uint8_t* dataLen,
                                               wb_uint8_t saveFlag=0);

/*!
 *  Set the filtering parameters for a LIN channel to receive messages. Only one filter can be set for each channel at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in filter：A pointer of a TxDataMessage that contains the filter's details
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetLinRecvFilter(const wb_int8_t *chnName,const wbMessageFilter *filter);

/*!
 *  Set the filtering parameters for a channel to receive messages. Only one filter can be set for each channel at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in Expand the structure of wbMessage Filter, please refer to the description of wbMessage Filter for detailed functions
 * \return Function execution result，see wizbus_error.h defined.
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
 *  Clear the filter function of a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbClearLinRecvFilter(const wb_int8_t *chnName);


/*!
 *  Clear the receive buffer data of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbClearLinRecvQueue(const wb_int8_t *chnName);

/*!
 *  Read a LIN message, which is stored in a simple data type (non structured)
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out flag：Other identifiers for this message, bit7: canfd indication, bit6: brs indication, bit0: tx indication)
 * \param@in/out id：msg id
 * \param@in/out data：user input a pointer of a uchar array and function will put the readed data in it
 * \param@in/out dataLen：When calling, the length of the data array is passed in,
 * and when returning, the actual length of the data read is passed out
 * \param@in/out checkSum：lin msg's checksum
 * \param@in/out timeStamp：msg's timestamp
 * \param@in/out errCode：error code
 * \param@in maxWaitTime：max read time(ms)
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbRecvLinMsg(const wb_int8_t *chnName,
                                         wb_uint8_t* flag,
                                         wb_uint8_t* id,
                                         wb_uint8_t* data,
                                         wb_uint8_t* dataLen,
                                         wb_uint8_t* checkSum,
                                         wb_uint64_t* timestamp,
                                         wb_uint16_t* errorcode,
                                         wb_uint32_t maxWaitTime
                                         );

WB_SHARED_EXPORT int  wbRecvLinMsgExt(const wb_int8_t *chnName,
                                  wb_uint8_t* flag,
                                  wb_uint8_t* id,
                                  wb_uint8_t* data,
                                  wb_uint8_t* dataLen,
                                  wb_uint8_t* checkSum,
                                  wb_uint64_t* timestamp,
                                  wb_uint16_t* errorcode,
                                  wb_int8_t   msgName[120] ,   // 此消息的名称
                                  wb_uint32_t maxWaitTime
                                  );


/*!
 *  By registering callback functions to receive messages, the same channel can only register one callback function at a time.
 *  After registering the function, using the wbRecvMsg function will not be able to read messages. Users can use it as needed
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in callback：A pointer of a callback.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetLinRecvCallBack(const wb_int8_t *chnName,LinRecvCallBack callback);
WB_SHARED_EXPORT int  wbClearLinRecvCallBack(const wb_int8_t *chnName);



/*!
 *  Create a  received handle, through which a handle can receive messages from multiple channels,
 *  and the handle defaults to receiving enabled messages
 * \param@in recvHandle：A pointer of a WB_HANDLE whitch funciton will put the created handle in it.
 * \param@in rxQueueSize:The handle receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbCreateLinRecvHandle(WB_HANDLE* phandle,wb_uint16_t bufferSize);
WB_SHARED_EXPORT int  wbDestroyLinRecvHandle(WB_HANDLE handle);

/*!
 *  Add/Remove Listening channel to Handle
 * \param@in handle：a handle object
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbBindChnToLinHandle(const WB_HANDLE handle,const wb_int8_t *chnName);
WB_SHARED_EXPORT int  wbUnbindChnFromLinHandle(const WB_HANDLE handle,const wb_int8_t *chnName);


/*!
 *Set the filtering parameters for a handle to receive messages. Only one filter can be set for each handle at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in handle：a handle object
 * \param@in filter：A pointer of a TxDataMessage that contains the filter's details
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbBindFilterToLinHandle(const WB_HANDLE handle,
                                                const wbMessageFilter *filter
                                                );

/*!
 *Set the filtering parameters for a handle to receive messages. Only one filter can be set for each handle at the same time,
 *  and the later settings will overwrite the earlier settings
 * \param@in handle：a handle object
 * \param@in Expand the structure of wbMessage Filter, please refer to the description of wbMessage Filter for detailed functions
 * \return Function execution result，see wizbus_error.h defined.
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
 *  Clear the filter function of a handle
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbUnbindFilterFromLinHandle(const WB_HANDLE handle);

/*!
 *  Clear the current data in the Handle buffer
 * \param@in handle：a handle object
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbClearRecvQueueByLinHandle(const WB_HANDLE handle);

/*!
 *  Register/clear receive callback function for handle
 * \param@in handle：a handle object
 * \param@in callback：A pointer of callback
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetRecvCallBackToLinHandle(const WB_HANDLE handle,
                                                  LinRecvCallBack callback);
WB_SHARED_EXPORT int  wbClearRecvCallBackFromLinHandle(const WB_HANDLE handle);


/*!
 *  Read a LIN message by handle, which is stored in a simple data type (non structured)
 * \param@in handle：a handle object
 * \param@in/out flag：Other identifiers for this message, bit7: canfd indication, bit6: brs indication, bit0: tx indication)
 * \param@in/out id：msg id
 * \param@in/out data：user input a pointer of a uchar array and function will put the readed data in it
 * \param@in/out dataLen：When calling, the length of the data array is passed in,
 * and when returning, the actual length of the data read is passed out
 * \param@in/out checkSum：lin msg's checksum
 * \param@in/out timeStamp：msg's timestamp
 * \param@in/out errCode：error code
 * \param@in maxWaitTime：max read time(ms)
 * \return Function execution result，see wizbus_error.h defined.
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
WB_SHARED_EXPORT int  wbRecvMsgByLinHandleExt(const WB_HANDLE handle,
                                          wb_uint8_t* flag, //bit0:1 tx
                                          wb_uint8_t* id, //LIN消息Id
                                          wb_uint8_t* data,//接收数据的数组
                                          wb_uint8_t* dataLen, //本帧接收到的数据长度
                                          wb_uint8_t* checkSum,
                                          wb_uint64_t* timeStamp, //消息时间
                                          wb_uint16_t* errCode , //错误码
                                          wb_uint32_t maxWaitTime , //最长读取时间 ms
                                          wb_int8_t   msgName[120] ,   // 此消息的名称
                                          wb_int8_t chnName[MAX_PORTNAME_LEN]   // 此消息的端口名
                                          );


typedef void* PLdf;

WB_SHARED_EXPORT int wbLoadLdfFile(const char* chnName,const char* ldfPath);
WB_SHARED_EXPORT int wbUnloadLdfFile(const char* chnName);
WB_SHARED_EXPORT int wbGetLdfEcuList(const char* chnName,
                                     char* ecuName,
                                     wb_uint16_t length);
WB_SHARED_EXPORT int wbSetLdfHandle(const char* chnName,PLdf handle);
WB_SHARED_EXPORT int wbGetLdfHandle(const char* chnName,PLdf* handle);

WB_SHARED_EXPORT int wbChangeLinSignalRawValue(const char* chnName,
                                               const char *frameName,
                                               const char *signalName,
                                               wb_int64_t rawValue);

/*!
 * Modify the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the LDF
 * \param@in signal_name: signal name in the frame.
 * \param@in phyNalue: the dest value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int   wbChangeLinSignalPhyValue(const char* chnName,
                                               const char *frameName,
                                               const char *signalName,
                                               double phyNalue);
WB_SHARED_EXPORT int  wbLinMasterSendFrameId(const char* chnName,
                                          const char *frameName
                                          );
WB_SHARED_EXPORT int  wbLinMasterSendFrame(const char* chnName,
                                    const char *frameName,
                                    wb_uint8_t  autoCheckSum=1,
                                    wb_uint8_t  userChecksum=0
                                          );
WB_SHARED_EXPORT int  wbLinSlaveSetFrame(const char* chnName,
                                          const char *frameName,
                                          wb_uint8_t  autoCheckSum=1,
                                          wb_uint8_t  userChecksum=0
                                            );
WB_SHARED_EXPORT int  wbLinSlaveDelFrame(const char* chnName,
                                        const char *frameName
                                        );

WB_SHARED_EXPORT int  wbGetLinSignalRawValue(const char* chnName,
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
WB_SHARED_EXPORT int  wbGetLinSignalPhyValue(const char* chnName,
                                            const char *frameName,
                                            const char *signalName,
                                            double* phyValue);

WB_SHARED_EXPORT int  wbGetLinSignalPhyValueFromRaw(const char* chnName,
                                                   const char *frameName,
                                                   const char *signalName,
                                                   const char* rawData,
                                                   wb_uint16_t rawDataLen,
                                                   double* phyValue);

WB_SHARED_EXPORT int  wbSetLinSignalPhyValueToFrameRaw(const char* chnName,
                                                      wb_uint8_t* rawData,
                                                      wb_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      double phyValue);
WB_SHARED_EXPORT int  wbSetLinSignalRawValueToFrameRaw(const char* chnName,
                                                      wb_uint8_t* rawData,
                                                      wb_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      wb_uint64_t rawValue);

WB_SHARED_EXPORT int wbGetAllLinFrameNames(const char* chnName,
                                           char msgsName[][120],
                                           int *number);

WB_SHARED_EXPORT int wbGetAllLinFrameNamesInEcu(const char* chnName,
                                                const char* ecuName,
                                                char msgsName[][120],
                                                int *number,
                                                bool getOutputFrame
                                                );
WB_SHARED_EXPORT int wbGetAllLinSignalNames(const char* chnName,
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
WB_SHARED_EXPORT int wbGetLinSignalsInFrame(const char* chnName,
                                            const char* frameName,
                                            char signalNames[][120],
                                            int *length);



//LIN schedule table
WB_SHARED_EXPORT int wbCreateScheduleTable(const char* chnName,const char* scheduleTableName);
WB_SHARED_EXPORT int wbDestroyScheduleTable(const char* chnName,const char* scheduleTableName);
WB_SHARED_EXPORT int wbAddScheduleData(const char* chnName,const char* scheduleTableName,wb_uint8_t id,
                                                    wb_uint8_t* data=nullptr,
                                                    wb_uint8_t dataLen=0,
                                                    wb_uint8_t autoCheckSum=true,
                                                    wb_uint8_t checkSumData=0,
                                                    wb_uint32_t delayTime=30);
WB_SHARED_EXPORT int wbAddScheduleLdfFrame(const char* chnName,
                                           const char* scheduleTableName,
                                           const char* frameName,
                                           wb_uint8_t sendData=0,
                                           wb_uint8_t useUserChecksum=0,
                                           wb_uint8_t userCheckSum=0,
                                           wb_uint32_t delayTime=30);
WB_SHARED_EXPORT int wbRemoveScheduleData(const char* chnName,const char* scheduleTableName,wb_uint8_t id);
WB_SHARED_EXPORT int wbRemoveScheduleLdfFrame(const char* chnName,const char* scheduleTableName,const char* frameName);
WB_SHARED_EXPORT int wbStartScheduleTable(const char* chnName,const char* scheduleTableName);
WB_SHARED_EXPORT int wbStopScheduleTable(const char* chnName);


#ifdef __cplusplus
}
#endif
#endif // WIZBUS_LIN_H
