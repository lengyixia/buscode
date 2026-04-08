#ifndef DEBUS_FLEXRAY_H
#define DEBUS_FLEXRAY_H

#include "Debus_Types.h"

using namespace DeBusDevice;



#ifdef __cplusplus
extern "C" {
#endif

/*!
 *  Retrieve all  FR interfaces of the current bus,
 *  and the list of channel names returned is a comma separated string, such as "fr1, fr2, fr3".
 *  The application layer parses each channel name
 * \param@in/out Chns: user input a pointer of a c_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   GetFrChns(c_int8_t *portinfo, c_uint16_t len);
/*!
 *  Open a FR chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rxQueueSize：The port receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   OpenFrChn(const c_int8_t *chnName, c_uint16_t rxQueueSize);

/*!
 *  Close an already opened chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   CloseFrChn(const c_int8_t *chnName);


/*!
 *  Set whether data can be received through chn's name
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：value to be set,0: Do not receive, 1: Receive
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   EnableRecvByFrChn(const c_int8_t *chnName,
                                       c_int8_t enable);


/**
 * @brief  SetInsideAssistNodeEnable：set the flexray inside node enable or not.
 * @param chnName：channel name
 * @param enable：（enable=0）=disable assist node,（enable!=0）=enable assist node
 * @return
 */
DEBUS_EXPORT int   SetInsideAssistNodeEnable(const c_int8_t *chnName,
                                         c_int8_t enable);
/**
 * @brief  GetInsideAssistNodeEnable：get the flexray inside node enable or not.
 * @param chnName：channel name
 * @param enable：（enable=0）=disable assist node,（enable!=0）=enable assist node
 * @return
 */
DEBUS_EXPORT int   GetInsideAssistNodeEnable(const c_int8_t *chnName,
                                                 c_int8_t* enable);


/*!
 *  Set FR Controller State
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in state：state to be set,see the FR_CONTROLLER_STATE.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   SetFrControllerState(const c_int8_t *chnName,
                                                   c_int8_t state);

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
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   SendFrMsg(const c_int8_t *chnName,
                                        c_uint8_t  option,
                                        c_uint16_t slotid,
                                        c_uint8_t offset,
                                        c_uint8_t repetition,
                                        c_uint8_t* data,
                                        c_uint8_t datalen
                                             );
/*!
 *  Set a time trigger msg to the DeBusDevice.One wibsus support max 127 pieces msges.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in option：bit0:start up frame indicator,bit1:sync frame indicator,bit2:Data/nullFrame,bit3:payload preamble indicator
 * \param@in slotid：frame slot id
 * \param@in offset：frame offset
 * \param@in repetition：frame repetition
 * \param@in data：a pointer to a data arr that to be send
 * \param@in dataLen：data arr's length
 * \param@in option：other options of this frame
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int     SetFrTimeTriggerMsg(const c_int8_t *chnName,
                                                    c_uint8_t  option,
                                                    c_uint16_t slotid,
                                                    c_uint8_t offset,
                                                    c_uint8_t repetition,
                                                    c_uint8_t* data,
                                                    c_uint8_t datalen
                                             );
//功能同SetFrTimeTriggerMsg，添加了operateType 参数：
//0x00:turn msg on
//0x01:turn msg off
//0x10:delete msg
//0x30:delete all msg
//0x7f:save msg
DEBUS_EXPORT int     SetFrTimeTriggerMsgExt(const c_int8_t *chnName,
                                     c_uint8_t  option,
                                     c_uint16_t slotid,
                                     c_uint8_t offset,
                                     c_uint8_t repetition,
                                     c_uint8_t* data,
                                     c_uint8_t datalen,
                                     c_uint8_t operateType,
                                     c_uint8_t canBeSaved
                                     );
/// @date: 2026.03.19 change by mahg
/// @brief:让用户能发送自定义的带rouling counter的数据
DEBUS_EXPORT int     SetFrTimeTriggerMsgUsrRollingCounter(const c_int8_t *chnName,
                                     c_uint8_t  option,
                                     c_uint16_t slotid,
                                     c_uint8_t offset,
                                     c_uint8_t repetition,
                                     c_uint8_t* data,
                                     c_uint8_t datalen,
                                     const FrUserDefinedRollCounter* cycleCountCtr
                                     );
/*!
 *  Enable/disable a time trigger msg in the DeBusDevice.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in slotid：frame slot id
 * \param@in offset：frame offset
 * \param@in repetition：frame repetition
 * \param@in enable：1:enable,0:diable
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int     EnableFrTimeTriggerMsg(const c_int8_t *chnName,
                                                c_uint16_t slotid,
                                                c_uint8_t offset,
                                                c_uint8_t repetition,
                                                c_uint8_t enable
                                                );

/*!
 *  Save a time trigger fr msg to the DeBusDevice.One wibsus support max 2 pieces fr msges saved.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in slotid：frame slot id
 * \param@in offset：frame offset
 * \param@in repetition：frame repetition
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int     SaveFrTimeTriggerMsg(const c_int8_t *chnName,
                                              c_uint16_t slotid,
                                              c_uint8_t offset,
                                              c_uint8_t repetition
                                              );
/*!
 *  Delete a time trigger fr msg in the DeBusDevice.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in slotid：frame slot id
 * \param@in offset：frame offset
 * \param@in repetition：frame repetition
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int     DelFrTimeTriggerMsg(const c_int8_t *chnName,
                                             c_uint16_t slotid,
                                             c_uint8_t offset,
                                             c_uint8_t repetition);

/*!
 *  Delete all time trigger fr msg in the DeBusDevice.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int     DelAllFrTimeTriggerMsg(const c_int8_t *chnName);

/*!
 *  Clear the receive buffer data of a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int     ClearFrRecvQueue(const c_int8_t *chnName);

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
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int     RecvFrMsg(const c_int8_t *chnName,
                                       c_uint8_t* flag,//bit0:tx/rx标志，bit6：CHNNEL B标志，bit7：CHANNEL A标志
                                       c_uint16_t* id,
                                       c_uint8_t* offset,
                                       c_uint8_t* repetition,
                                       c_uint8_t* cycleCount,
                                       c_uint8_t* data,
                                       c_uint8_t* dataLen,
                                       c_uint64_t* timeStamp ,
                                       c_uint16_t* errcode ,
                                       c_int8_t   msgName[120] ,
                                       c_uint32_t maxWaitTime
                                       );
/*!
 *  By registering callback functions to receive messages, the same port can only register one callback function at a time.
 *  After registering the function, using the wbRecvMsg function will not be able to read messages. Users can use it as needed
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in callback：A pointer of a callback.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int  SetFrRecvCallBack(const c_int8_t *chnName,
                                               FrRecvCallBack);
/*!
 *  Clear the receive callback function of a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int  ClearFrRecvCallBack(const c_int8_t *chnName);



/*!
 *  Load a fibex database for a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in fibexPath ：the fibex path to be loaded.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    LoadFrDbFile(const char* chnName,const char* databasePath);
/*!
 * set a user opened fibex handle to channel.
 * users should not use the handle when the fibex had ben unloaded.
 * users can cast the handle to class ASAM::FIBEX::File  to use it.
 * users should not delete the handle.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in handle : a fibex handle .
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    SetFrDbHandle(const char* chnName,PDatabase handle,int type=0);
/*!
 *  Unload the loaded fibex database in a channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    UnloadFrDbFile(const char* chnName);

/*!
 * get the ecu names in a fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in/out ecuname: user input a pointer of a c_int8_t array and function will put the result ecu names here,
 * seperated by ",",such as "CEM,VGM,ASDM".
 * \param length the array size
 * \return Function execution result，see ReturnCode defined.
 * */

DEBUS_EXPORT int    GetFrEcuListInDb(const char* chnName,
                                       char* ecuName,
                                       c_uint16_t length);
/*!
 * get a fibex handle of a channel,or the handle will be nullptr if the channel did not load a fibex.
 * users should not use the handle when the fibex had ben unloaded.
 * users can cast the handle to class ASAM::FIBEX::File  to use it.
 * users should not delete the handle.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in handle : a handle to store the fibex handle.
 * \return Function execution result，see ReturnCode defined.
 * */

DEBUS_EXPORT int    GetFrDbHandle(const char* chnName,PDatabase* handle,int *type);


/*!
 * export a ECU paramitor in fibex to a file.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in ecuname :ecu name
 * \param@in filePath: export dest file path
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    ExportEcuParaToFile(const char* chnName,
                                           const char* ecuName,
                                           const char* filePath);
/*!
 * get a controller paramite of a ECU in fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in ecuname :ecu name
 * \param@in para: a pionter of a Fr_ControllerParamit to store paramit.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    GetFrProtocolParaInDb(const char* chnName,const char* ecuName,Fr_ControllerParamit* para);

/*!
 * import a ECU paramitor from a file to DeBusDevice,the file must be wbExportEcuParaToFile maked.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in filePath:  file to be import
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    ImportEcuParaFromFile(const char* filePath,Fr_ControllerParamit* para);

/*!
 * set FR controller paramitor to DeBusDevice
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in ecuname: target paramitor name
 * \param@in toSlave: Is it configured to the slave? For 5282, there are 2 Felxrays inside,
 * and the slave is only used as a cold start node and cannot communicate with the outside;
 * For 5252, there is only one internal flexray, which is set to false
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    SetFrProtocolPara( const char *chnName,
                                            const char* ecuName,
                                            c_uint8_t toSlave //0：设定主机参数，1：设定从机参数
                                         );

/*!
 * set FR controller paramitor to DeBusDevice
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in para: bus parameter struct
 * \param@in ecuname: target paramitor name
 * \param@in toSlave: Is it configured to the slave? For 5282, there are 2 Felxrays inside,
 * and the slave is only used as a cold start node and cannot communicate with the outside;
 * For 5252, there is only one internal flexray, which is set to false
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    SetFrProtocolParaExt(const char* chnName,
                                              const Fr_ControllerParamit* para,
                                              const char* ecuName,
                                              c_uint8_t toSlave);

/*!
 * Modify the raw value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in rawValue: the dest value to be set.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    ChangeFrSignalRawValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              c_int64_t rawValue);

/*!
 * Modify the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in phyNalue: the dest value to be set.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int    ChangeFrSignalPhyValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              double phyValue);

/*!
 * send a frame in database one time.
 * \param portname the chn's name to operate,which is a string end with '\0'
 * \param frameName: frame in the fibex.
 * \param @in option：是否为冷启动帧，正常设置为0
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   SendFrFrameOnce(const char* chnName,
                                        const char *frameName,
                                         c_uint8_t  option);

/*!
 *  Set a time trigger msg to the DeBusDevice.One wibsus support max 127 pieces msges.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in frameName：frame name in the fibex.
 * \param@in option：是否为冷启动帧，正常设置为0
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   StartSendFrFrame(const char* chnName,
                                        const char *frameName,
                                        c_uint8_t  option);
/// @date: 2026.03.25 change by mahg
/// @brief:新增，操作编码参数
DEBUS_EXPORT int   SetFrFrame(const char* chnName,
                                  const char *frameName,
                                  c_uint8_t  option,
                                  c_uint8_t operateType,
                                  c_uint8_t canBeSaved
                            );
/*!
 *  stop a time trigger msg named 'frameName' in the DeBusDevice.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in frameName：frame name in fibex
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   StopSendFrFrame(const char* chnName,
                                       const char *frameName);

/*!
 *  Save a time trigger fr msg to the DeBusDevice.One wibsus support max 2 pieces fr msges saved.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in frameName：frame name in fibex
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   SaveFrFrameToDevice(const char* chnName,
                                           const char *frameName);
/*!
 *  Delete a time trigger fr msg in the DeBusDevice.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in frameName：frame name in fibex
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   DelFrFrameFromDevice(const char* chnName,
                                            const char *frameName);

/*!
 * Get the raw value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in/out rawValue: a pionter to a c_uint64_t for putting raw value in it.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   GetFrSignalRawValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           c_uint64_t* rawValue);
/*!
 * Get the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in/out rawValue: a pionter to a double for putting phy value in it.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int   GetFrSignalPhyValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           double* phyValue);
/**
 * @brief  GetFrSignalPhyValueFromRaw：将某个FlexRay信号的原始值转换为物理值
 * @param chnName：通道名，比如fr1
 * @param frameName：帧名
 * @param signalName：信号名
 * @param rawData：原始值
 * @param rawDataLen：原始值字节数
 * @param phyValue：转换得到的物理值
 * @return
 */
DEBUS_EXPORT int   GetFrSignalPhyValueFromRaw(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           const char* rawData,
                                           c_uint16_t rawDataLen,
                                           double* phyValue);
DEBUS_EXPORT int   GetFrSignalRawValueFromRaw(const char* chnName,
                                                   const char *frameName,
                                                   const char *signalName,
                                                   const char* rawData,
                                                   c_uint16_t rawDataLen,
                                                   c_uint64_t* rawValue);
/**
 * @brief  SetFrSignalPhyValueToFrameRaw：使用某一个信号的物理值填充用户的原始值
 * @param chnName：通道名
 * @param rawData：被修改原始值
 * @param dataLen：被修改原始值字节数
 * @param frameName：帧名
 * @param signalName：信号名
 * @param phyValue：物理值
 * @return
 */
DEBUS_EXPORT int   SetFrSignalPhyValueToFrameRaw(const char* chnName,
                                                      c_uint8_t* rawData,
                                                      c_uint16_t dataLen,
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
DEBUS_EXPORT int   SetFrSignalRawValueToFrameRaw(const char* chnName,
                                                      c_uint8_t* rawData,
                                                      c_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      c_uint64_t rawValue);

/*!
 * Get the all msges in the fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in/out msgsName: a Two-dimensional array's pionter,funciton will put msges' names in it.
 * \param@in/out number: input the row number of the two-dimensional array,output the real msges's number.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int  GetAllFrFrameNames(const char* chnName,
                                          char msgsName[][120],
                                          int *number);

/**
 * @brief  GetAllFrFrameNamesInEcu：Get the all msges in the fibex in one ECU called ecuName.
 * @param chnName：通道名
 * @param ecuName：ECU名称
 * @param msgsName：帧名缓冲区
 * @param number：填充到缓冲的实际帧名
 * @param getOutputFrame：是否只读取发送帧名，true:值读取发送帧名，false:读取所有类型
 * @return
 */
DEBUS_EXPORT int  GetAllFrFrameNamesInEcu(const char* chnName,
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
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int  GetAllFrSignalNames(const char* chnName,
                                           char signalNames[][120],
                                           int *number);

/*!
 * Get the all signals in a frame in the fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frameName: the frame name to be check.
 * \param@in/out signalNames: a Two-dimensional array's pionter,funciton will put msges' names in it.
 * \param@in/out number: input the row number of the two-dimensional array,output the real signals's number.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int  GetFrSignalsInFrame(const char* chnName,
                                           const char* frameName,
                                           char signalNames[][120],
                                           int *length);

/*!
 * Get a FR frame's detail paramitor.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frameName: the frame name to be check.
 * \param@in/out msgInfo: a pionter of a FibexFrameInfo to  put paramitor in it.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int  GetFrFrameInfo(const char* chnName,
                                      const char* frameName,
                                      FibexFrameInfo *msgInfo);
/*!
 * Get a FR frame's detail paramitor.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in signalName: the signal name to be check.
 * \param@in/out signalInfo: a pionter of a FibexSignalInfo to  put paramitor in it.
 * \return Function execution result，see ReturnCode defined.
 * */
DEBUS_EXPORT int  GetFrSignalInfo(const char* chnName,
                                       const char* signalName,
                                       FibexSignalInfo *signalInfo);

#ifdef __cplusplus
}
#endif
#endif
