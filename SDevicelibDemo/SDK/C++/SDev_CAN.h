#ifndef SDEV_CAN_H
#define SDEV_CAN_H

#include "SDev_Types.h"
#include "SDev_Common.h"
/*@author:
 *This file contains interfaces for CAN data transmission and CAN bus settings.
 *The interfaces in this file have undergone certain protocol checks.
 *If you use the interfaces in this file to operate the LIN interface, the function will return an error.
 *If you only need to develop a programme of the CAN bus,
 *using the interfaces in this file can basically meet your development needs.
 *Of course, you can also use interfaces in SDev_Common.h.
 */

using namespace SDevice;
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
                            c_uint8_t ,        /*flag：bit7：canfd indicator，
                                                        bit6: brs indicator
                                                        bit5：remote frame indicator ，
                                                        bit0：tx/rx indicator
                                                        */

                            c_uint32_t ,       /*id*/
                            c_uint8_t ,        /*data len*/
                            c_uint8_t* ,       /*data ptr*/
                            c_uint64_t,        /*time stamp*/
                            c_uint16_t,         /*error code */
                            c_int8_t* ,         /*msg name*/
                            c_int8_t*         /*channel name */
                            );

/*!
 *  Retrieve all  CAN interfaces of the current bus,
 *  and the list of port names returned is a comma separated string, such as "can1, can2, can3".
 *  The application layer parses each port name
 * \param@in/out Chns: user input a pointer of a c_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetCanChns( c_int8_t *chns,
                                        c_uint16_t len);
/*!
 *  Open a CAN chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rxQueueSize：The port receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_OpenCanChn(const c_int8_t *chnName,
                                           c_uint16_t rxQueueSize);

/*!
 *  Set whether data can be received through chn's name
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：value to be set,0: Do not receive, 1: Receive
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_EnableRecvByCanChn(const c_int8_t *chnName,
                                                 c_int8_t enable);

/*!
 *  Close an already opened chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_CloseCanChn(const c_int8_t *chnName);


/*!
 *  Set the CAN baud rate for this channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in baudrate：Baudrate, see CanBaudrate enumeration definition SDev_types.h file.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetCanBaudrate(const c_int8_t *chnName,
                                                c_uint64_t baudrate);

/*!
 *  Retrieve the baudrate of the CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out baudrate：user input a pointer of a c_uint64_t and function will put baudrate to it
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetCanBaudrate(const c_int8_t *chnName,
                                               c_uint64_t* baudrate);

/*!
 *  Set whether to enable the load rate statistics function of this CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：value to be set,1：enable，0：diable
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_EnableCanBusloadCal(const c_int8_t *chnName,
                                      c_uint8_t enable);

/*!
 *  Obtain the busload enable status of the channel.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out enable：user input a pointer of a c_uint8_t and function will put enable to it
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetCanBusloadCalState(const c_int8_t *chnName,
                                      c_uint8_t* enable);

/*!
 *  Read the busload rate of the CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out percent：user input a pointer of a c_uint16_t and function will put percent to it.
 * Percent's range 0-10000，the true rate is equal percent/100.0
 * \param@in/out time：user input a pointer of a c_uint64_t and function will put time stamp to it.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_ReadCanBusLoad(const c_int8_t *chnName,
                                               c_uint16_t* percent,
                                               c_uint64_t* time);

/*!
 *  Set the bus load rate read callback function.
 * \param@in portName/handle: the dest to operate
 * \param@in obj: a callback pointer
 * \return none
 * */
SDEVICE_EXPORT int    SDev_SetCanBusloadCallback(const c_int8_t *chnName,
                                           BusLoadCallBack callback);

/*!
 *  Clear callback function for receiving busload rate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_ClearCanBusloadCallback(const c_int8_t *chnName);


/*!
 *  Read the current fault status of the channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out rxEffNumber：Fault count generated during reception
 * \param@in/out txEffNumber：Fault count generated during transmission
 * \param@in/out lostNumber：The number of frames discarded due to bus failures, overloading, and other reasons
 * \param@in/out time：user input a pointer of a c_uint64_t and function will put time stamp to it
 * \return Function execution result，see ReturnCode defined.
 * */

SDEVICE_EXPORT int    SDev_ReadCanErrorStatistics(const c_int8_t *chnName,
                                            c_uint8_t* rxErrNumber,
                                            c_uint8_t* txErrNumber,
                                            c_uint32_t* lostNumber,
                                            c_uint64_t* time);
/*!
 *  Set CAN error frame statistics callback function
 * \param@in portName/handle: the dest to operate
 * \param@in obj: a callback obj
 * \return none
 * */
SDEVICE_EXPORT int    SDev_SetCanErrorCallback(const c_int8_t *chnName,
                                      BusErrorCallBack callback);
SDEVICE_EXPORT int    SDev_ClearCanErrorCallback(const c_int8_t *chnName);


/*!
 *  Obtain whether to enable CAN-FD function and whether to use variable baud rate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out enable：Whether to enable CANFD, 1: enable, 0: disable
 * \param@in/out brsEnable：Whether to enable brs, 1: enable, 0: disable
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetCanfdOption(const c_int8_t *chnName,
                                      c_uint8_t *enable,
                                      c_uint8_t *brsEnable
                                      );
/*!
 *  Set whether to enable CAN-FD function and whether to use variable baud rate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：Whether to enable CANFD, 1: enable, 0: disable
 * \param@in brsEnable：Whether to enable brs, 1: enable, 0: disable
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetCanfdOption(const c_int8_t *chnName,
                                      c_uint8_t enable,
                                      c_uint8_t brsEnable
                                      );

/*!
 *  Set data segment baudrate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in baudrate：data segment baudrate
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetCanDataBaudrate(const c_int8_t *chnName,
                                                   c_uint64_t baudrate);
/*!
 *  Get data segment baudrate
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out baudrate：data segment baudrate
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetCanDataBaudrate(const c_int8_t *chnName,
                                                   c_uint64_t* baudrate);

/*!
 *  Obtain the operating mode of the CAN port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in mode：0：normal mode(default)，1：listen only mode
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetCanWorkMode(const c_int8_t *chnName,
                                               c_uint8_t mode  //0：normal mode，1：listen only mode
                                      );
/*!
 *  Get the operating mode of the CAN port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out mode：0：0：normal mode(default)，1：listen only mode
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetCanWorkMode(const c_int8_t *chnName,
                                               c_uint8_t* mode  //0：normal mode，1：listen only mode
                                  );

/*!
 *  Obtain the transceiver transmission mode for the CAN port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in mode：0 turbo mode,1:fifo mode
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetCanTxQueueType(const c_int8_t *chnName,
                                                  c_uint8_t mode);
/*!
 *  Set the transceiver transmission mode for the CAN port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out mode：0 turbo mode,1:fifo mode
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetCanTxQueueType(const c_int8_t *chnName,
                                                  c_uint8_t *mode);

/*!
 *  Set whether the CAN port is enabled with a 120 Ω terminal resistor
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：0 disable,1:enable
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_EnableCanResistor(const c_int8_t *chnName,
                                                  c_uint8_t enable);
/*!
 *  Obtain whether the CAN port is enabled with a 120 Ω terminal resistor
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：0 disable,1:enable
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetCanResistorState(const c_int8_t *chnName,
                                                    c_uint8_t* enable
                                  );

/*!
 *  Set user-defined sampling points for the CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in sample: the sample value to be set
 * \param@in option：indicator if the paramitor is user defined. 1:yes,0:no
 * \param@in isDataField：indicator if set the arbit paramit or datafield paramit(CANFD).
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetCanSamplePoint(const c_int8_t *chnName,
                                            const SamplePoint* sample,
                                                  c_uint8_t option,
                                                  c_uint8_t isDataField
                                               );
/*!
 *  get current sampling points for the CAN channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in sample: A pionter to a SamplePoint for put data to it.
 * \param@in option：indicator if the paramitor is user defined. 1:yes,0:no
 * \param@in isDataField：indicator if get the arbit paramit or datafield paramit(CANFD).
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetCanSamplePoint(const c_int8_t *chnName,
                                                  c_uint8_t* option,
                                                  SamplePoint* sample,
                                                  c_uint8_t  isDataField
                                           );

/*!
 *  get current sample point list by rate.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rate: rate to be check.
 * \param@in sampleList: a pionter to a  SamplePoint array for putting samplepionts in.
 * \param@in sampleListLen: the elements number of the SamplePoint array.
 * \param@in isDataField：indicator if set the arbit paramit or datafield paramit(CANFD).
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetCanSamplePointList(const c_int8_t *chnName,
                                         c_uint64_t rate,
                                         SamplePoint* sampleList,
                                         c_uint16_t* sampleListLen,
                                         c_uint8_t  isDataField
                                         );

/*!
 *  Send CAN data frames
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id：frame id
 * \param@in data：a pointer to a data arr that to be send
 * \param@in dataLen：data arr's length
 * \param@in option：send option：bit7：canfd，bit6：brs
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SendCanDataMsg(const c_int8_t *chnName,
                                               c_uint32_t id,
                                               c_uint8_t* data,
                                               c_uint8_t dataLen,
                                               c_uint8_t option
                                              );

/*!
 *   Send CAN remote frames
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'，目前下位机不支持
 * \param@in id：frame id
 * \param@in dlc：request data len
 * \param@in useCanfd：if is CANFD
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SendCanRemoteMsg(const c_int8_t *chnName,
                                                 c_uint32_t id,
                                                 c_uint8_t dlc,
                                                 c_uint8_t useCanfd=false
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
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_RecvCanMsg(const c_int8_t *chnName,
                                           c_uint8_t* flag,
                                           c_uint32_t* id,
                                           c_uint8_t* data,
                                           c_uint8_t* dataLen,
                                           c_uint64_t* timeStamp,
                                           c_uint16_t* errCode ,
                                           c_uint32_t maxWaitTime
                                       );
/// @date: 2025.01.14 change by mahg
/// @brief:Add a paramit msgName,when load dbc,CAN output the msgName.
SDEVICE_EXPORT int    SDev_RecvCanMsgExt(const c_int8_t *chnName,
                                              c_uint8_t* flag,
                                              c_uint32_t* id,
                                              c_uint8_t* data,
                                              c_uint8_t* dataLen,
                                              c_uint64_t* timeStamp,
                                              c_uint16_t* errCode ,
                                              c_int8_t   msgName[120] ,
                                              c_uint32_t maxWaitTime
                                  );


/*!
 *  Clear the receive buffer data of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_ClearCanRecvQueue(c_int8_t *chnName);

/*!
 *  By registering callback functions to receive messages, the same port can only register one callback function at a time.
 *  After registering the function, using the wbRecvMsg function will not be able to read messages. Users can use it as needed
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in callback：A pointer of a callback.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetCanRecvCallBack(c_int8_t *chnName,
                                              CanRecvCallBack callback);
/*!
 *  Clear the receive callback function of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_ClearCanRecvCallBack(c_int8_t *chnName);

//CAN DBC
/*!
 * \brief SDev_LoadCanDbFile 加载解析dbc文件
 * \param chnName CAN通道名，比如CAN1
 * \param dbcPath dbc 文件路径
 * \return Function execution result，see ReturnCode defined.
 */
SDEVICE_EXPORT int SDev_LoadCanDbFile(const char* chnName,const char* databasePath);
/*!
 * \brief SDev_UnloadCanDbFile 清空加载解析好的dbc文件
 * \param chnName CAN通道名，比如CAN1
 * \return Function execution result，see ReturnCode defined.
 */
SDEVICE_EXPORT int SDev_UnloadCanDbFile(const char* chnName);
/*!
 * \brief SDev_GetCanEcuListInDb 获取dbc里的ECU名称列表，不同名称使用','隔开
 * \param chnName CAN 通道名 CAN1
 * \param ecuName 缓冲区，名称
 * \param length 缓冲大小，单位字节
 * \return Function execution result，see ReturnCode defined.
 */
SDEVICE_EXPORT int SDev_GetCanEcuListInDb(const char* chnName,
                                       char* ecuName,
                                       c_uint16_t length);
/*!
 * \brief SDev_SetCanDbHandle 创建通道与DBC句柄的对应关系
 * \param chnName CAN 通道名 CAN1
 * \param handle DBC 句柄，与某个通道对应
 * \return Function execution result，see ReturnCode defined.
 */
SDEVICE_EXPORT int SDev_SetCanDbHandle(const char* chnName,PDatabase handle,int handleType=0);

/*!
 * \brief SDev_GetCanDbHandle 通过通道名获取对应的句柄
 * \param chnName CAN 通道名 CAN1
 * \param handle DBC 句柄，与某个通道对应
 * \return Function execution result，see ReturnCode defined.
 */
SDEVICE_EXPORT int SDev_GetCanDbHandle(const char* chnName,PDatabase* handle,int* handleType);

/*!
 * \brief SDev_ChangeCanSignalRawValue 修改解析后内存中某个信号的值
 * \param chnName CAN 通道名 CAN1
 * \param frameName 帧名
 * \param signalName 信号名
 * \param rawValue 新值
 * \return
 */
SDEVICE_EXPORT int SDev_ChangeCanSignalRawValue(const char* chnName,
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
SDEVICE_EXPORT int   SDev_ChangeCanSignalPhyValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              double phyNalue);

/*!
 * \brief SDev_SendCanFrame 使用dbc发送一帧消息
 * \param chnName CAN 通道名 CAN1
 * \param frameName 帧名
 * \param option 配置是否启用CAN FD和BRS
 * \return
 */
SDEVICE_EXPORT int  SDev_SendCanFrame(const char* chnName,
                                        const char *frameName,
                                        c_uint8_t  option);

/*!
 * \brief SDev_GetCanSignalRawValue 获取DBC中某个信号的值
 * \param chnName CAN 通道名 CAN1
 * \param frameName 帧名
 * \param signalName 信号名
 * \param rawValue 信号值
 * \return
 */
SDEVICE_EXPORT int  SDev_GetCanSignalRawValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           c_uint64_t* rawValue);
/*!
 * Get the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the DBC
 * \param@in signal_name: signal name in the frame.
 * \param@in/out rawValue: a pionter to a double for putting phy value in it.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetCanSignalPhyValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           double* phyValue);
//获取物理值的字符串形式-暂未实现
SDEVICE_EXPORT int  SDev_GetCanSignalPhyValueStr(const char* chnName,
                                            const char *frameName,
                                            const char *signalName,
                                            char** phyValueStr);

/*!
 * \brief SDev_GetCanSignalPhyValueFromRaw 将某个信号的原始值转换为物理值
 * \param chnName CAN 通道名 CAN1
 * \param frameName 帧名
 * \param signalName 信号名
 * \param rawData 原始值
 * \param dataLen 原始值字节数
 * \param phyValue 物理值
 * \return
 */
SDEVICE_EXPORT int  SDev_GetCanSignalPhyValueFromRaw(const char* chnName,
                                                  const char *frameName,
                                                  const char *signalName,
                                                  const char* rawData,
                                                  c_uint16_t dataLen,
                                                  double* phyValue);
SDEVICE_EXPORT int  SDev_GetCanSignalRawValueFromRaw(const char* chnName,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    const char* rawData,
                                                    c_uint16_t dataLen,
                                                    c_uint64_t* rawValue);
/*!
 * \brief SDev_SetCanSignalPhyValueToFrameRaw 使用新的物理值更新某一帧消息中一个信号的值
 * \param chnName CAN 通道名 CAN1
 * \param rawData 原始值
 * \param dataLen 原始值字节数
 * \param frameName 被更新帧名
 * \param signalName 被更新信号名
 * \param phyValue 新物理值
 * \return
 */
SDEVICE_EXPORT int  SDev_SetCanSignalPhyValueToFrameRaw(const char* chnName,
                                                      c_uint8_t* rawData,
                                                      c_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      double phyValue);
/*!
 * \brief SDev_SetCanSignalRawValueToFrameRaw
 * \param chnName CAN 通道名 CAN1
 * \param rawData 原始值
 * \param dataLen 原始值字节数
 * \param frameName 被更新帧名
 * \param signalName 被更新信号名
 * \param rawValue 新原始值
 * \return
 */
SDEVICE_EXPORT int  SDev_SetCanSignalRawValueToFrameRaw(const char* chnName,
                                                      c_uint8_t* rawData,
                                                      c_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      c_uint64_t rawValue);

/*!
 * \brief SDev_GetAllCanFrameNames 获取所有消息名称，使用','分隔
 * \param chnName CAN 通道名 CAN1
 * \param msgsName 消息名缓存
 * \param number 消息数
 * \return
 */
SDEVICE_EXPORT int SDev_GetAllCanFrameNames(const char* chnName,
                                          char msgsName[][120],
                                          int *number);

/*!
 * \brief SDev_GetAllCanFrameNamesInEcu 获取某个ECU相关的所有消息名，使用','分隔
 * \param chnName CAN 通道名 CAN1
 * \param ecuName ECU名称
 * \param msgsNames 消息名称缓冲区
 * \param number 消息帧数
 * \return
 */
SDEVICE_EXPORT int SDev_GetAllCanFrameNamesInEcu(const char* chnName,
                                                const char* ecuName,
                                                char msgsName[][120],
                                                int *number);
/*!
 * \brief SDev_GetAllCanSignalNames 获取一个dbc中所有信号的名称，使用','分隔
 * \param chnName CAN 通道名 CAN1
 * \param signalNames 信号名缓冲区
 * \param number 信号数目
 * \return
 */
SDEVICE_EXPORT int SDev_GetAllCanSignalNames(const char* chnName,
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
SDEVICE_EXPORT int SDev_GetCanSignalsInFrame(const char* chnName,
                                           const char* frameName,
                                           char signalNames[][120],
                                           int *length);

/*!
 * \brief SDev_SendCanFrameHasE2E 发送带有E2E校验的CAN Msg，由用户自定义的E2E函数来计算E2E,当内置的E2E计算方法无法满足需求时使用
 * \param chnName CAN 通道名 CAN1
 * \param frameName 消息名
 * \param option 是否使用CAN FD和BRS
 * \param rollingCounter 自增校验值
 * \param f 回调函数,用户传入的计算E2E的函数指针，SDK调用此函数计算E2E并填充数据
 * \return
 */
SDEVICE_EXPORT int  SDev_SendCanFrameHasE2E(const char* chnName,
                                    const char *frameName,
                                    c_uint8_t  option,
                                    int rollingCounter,
                                    updateE2eCallbackFunc f);
/**
 * @brief SDev_MakeDataFromDb 从dbc帧中获取数据帧参数
 * @param chnName CAN 通道名 CAN1
 * @param frameName 帧名
 * @param canId 帧ID
 * @param data 帧数据缓冲
 * @param dataLen 缓冲字节数
 * @param realDataLen 实际填充到缓冲区的字节数
 * @return
 */
SDEVICE_EXPORT int SDev_MakeDataFromDb(const char* chnName,
                                       const char* frameName,
                                       c_uint32_t* canId,
                                       c_uint8_t* data,
                                       c_uint32_t dataLen,
                                       c_uint32_t* realDataLen
                                       );

/**
 * @brief SDev_SendCanDataHasE2E 使用用户自定义的回调函数计算e2e值，并发送
 * @param chnName 通道名
 * @param frameName 帧名
 * @param canId 帧ID
 * @param data 帧数据
 * @param dataLen 数据长度
 * @param rollingCounter 滚动计数器
 * @param f 用户定义的计算e2e值回调函数
 * @return
 */
SDEVICE_EXPORT int  SDev_SendCanDataHasE2E(const char* chnName,
                                  const char* frameName,
                                  c_uint32_t canId,
                                  c_uint8_t  option,
                                  const c_uint8_t* data,
                                  c_uint32_t dataLen,
                                  int rollingCounter,
                                  updateE2eCallbackFunc f
                                  );

//CAN E2E和发送带有E2E校验的CAN Msg相关函数，由SDK内部的E2E函数计算

//添加用于计算E2E的参数
/**
 * @brief SDev_AddCalcE2eOption
 * @param chnName：通道名
 * @param frameName：帧名
 * @param option：指明使用哪种方式计算e2e
 * @return
 */
SDEVICE_EXPORT int  SDev_AddCalcE2eOption(const char* chnName,
                                        const char* frameName,
                                        const CanE2EOption* option);
/**
 * @brief SDev_SendCanFrameHasE2eExt：使用数据库发送有e2e的CAN帧
 * @param chnName：通道名
 * @param frameName：帧名
 * @param option：是否启用CANFD和BRS
 * @param rollingCounter：滚动计数器
 * @return
 */
SDEVICE_EXPORT int  SDev_SendCanFrameHasE2eExt(const char* chnName,
                                          const char *frameName,
                                          c_uint8_t  option,
                                          int rollingCounter);
/**
 * @brief SDev_SendCanDataHasE2eExt：使用发送带有e2e的自定义CAN帧,需用户自行在data中添加e2e
 * @param chnName：通道名
 * @param frameName：帧名
 * @param canId：帧ID
 * @param option：是否启用CANFD和BRS
 * @param data：数据
 * @param dataLen：数据字节数
 * @param rollingCounter：滚动计数器
 * @return
 */
SDEVICE_EXPORT int  SDev_SendCanDataHasE2eExt(const char* chnName,
                                         const char* frameName,
                                         c_uint32_t canId,
                                         c_uint8_t  option,
                                         const c_uint8_t* data,
                                         c_uint32_t dataLen,
                                         int rollingCounter
                                         );

//for labview
SDEVICE_EXPORT void  SDev_SetE2EOptionE2ESigName(
                                         CanE2EOption* option,
                                         const char* e2eSigName,
                                         const char* sigsToCalE2e,
                                         const char* sigsPosition
                                        );



/*!
 *  Enable/Disable docan for a channel.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable ：1:enable,0:disable.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_EnableDoCanByChn(const c_int8_t *chnName,
                                        c_uint8_t enable);
SDEVICE_EXPORT int    SDev_GetDoCanEnableState(const c_int8_t *chnName,
                                           c_uint8_t* enable);

/*!
 *  Clear docan settings in a channel.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_ClearDoCanConfig(const c_int8_t *chnName);


/*!
 *  Set whether to use the canfd in DOCAN
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in enable：1:enable，0：disable
 * \param@in dlc：one frame data len in CANFD,the value must be 8、12、16、20、24、32、48、64
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_EnableDoCanCanfd(const c_int8_t *chnName,
                                        c_uint8_t enable,
                                        c_uint8_t dlc
                                        );
SDEVICE_EXPORT int    SDev_GetDoCanCanfdState(const c_int8_t *chnName,
                                          c_uint8_t* enable,
                                          c_uint8_t* dlc
                                          );

/*!
 *  Set req ID and resp ID
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in reqId：the ID in use when SDevcie send DOCAN data.
 * \param@in resId：the ID in use when SDevice recieve DOCAN data.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetDoCanIds(const c_int8_t *chnName,
                                   c_uint32_t reqId, //请求的ID
                                   c_uint32_t resId  //应答的ID
                                   );
SDEVICE_EXPORT int    SDev_GetDoCanIds(const c_int8_t *chnName,
                                   c_uint32_t* reqId, //请求的ID
                                   c_uint32_t* resId  //应答的ID
                                   );


/*!
 *  Set req ext ID
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in reqExtId：the ext ID in use when SDevice send DOCAN data.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetDoCanReqExtId(const c_int8_t *chnName,
                                        c_uint8_t reqExtId,
                                        c_uint8_t enable
                                        );
SDEVICE_EXPORT int    SDev_GetDoCanReqExtId(const c_int8_t *chnName,
                                        c_uint8_t* reqExtId,
                                        c_uint8_t* enable
                                        );

/*!
 *  When setting a request to be sent, the value filled in less than one frame is not set to 0
 *  by default when using CANFD diagnosis,
 *  and not filled by default when using CAN diagnosis
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in padding：the padding value to be set.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetDoCanReqPadding(const c_int8_t *chnName,
                                              c_uint8_t padding,
                                              c_uint8_t enable
                                              );
SDEVICE_EXPORT int    SDev_GetDoCanReqPadding(const c_int8_t *chnName,
                                              c_uint8_t* padding,
                                              c_uint8_t* enable
                                              );

/*!
 *  Set resp ext ID
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in respExtId：the resp ext ID in use when SDevice recieve DOCAN data.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetDoCanRespExtId(const c_int8_t *chnName,
                                         c_uint8_t respExtId,
                                         c_uint8_t enable
                                         );
SDEVICE_EXPORT int    SDev_GetDoCanRespExtId(const c_int8_t *chnName,
                                         c_uint8_t* respExtId,
                                         c_uint8_t* enable
                                         );

/*!
 *  Set the value to fill in the minimum interval time field when sending Flow control,
 *  and set the minimum time interval for the sender to send consecutive frames
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in stmin：the stmin value to be set.
 * \return Function execution result，see ReturnCode defined.
 * */
[[deprecated("Users do not need to call this function in most situations!")]]
SDEVICE_EXPORT int    SDev_SetDoCanFlowControlSTmin(const c_int8_t *chnName,
                                                c_uint8_t stmin
                                                );
SDEVICE_EXPORT int    SDev_GetDoCanFlowControlSTmin(const c_int8_t *chnName,
                                                c_uint8_t* stmin
                                                );

/*!
 *  When setting the send Flow control, the blocksize value is set to 0.
 *   When the blocksize is 0, it tells the other party that there are no flow control frames left
 *   and that unlimited sending can be allowed
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in blocksize：the blocksize value to be set.
 * \return Function execution result，see ReturnCode defined.
 * */
[[deprecated("Users do not need to call this function in most situations!")]]
SDEVICE_EXPORT int    SDev_SetDoCanFlowControlBlockSize(const c_int8_t *chnName,
                                                    c_uint8_t blocksize
                                                    );
SDEVICE_EXPORT int    SDev_GetDoCanFlowControlBlockSize(const c_int8_t *chnName,
                                                    c_uint8_t* blocksize
                                                    );
/*!
 *  Set filling data with less than 8 bytes of data when sending Flow control.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in padding：the padding value to be set.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetDoCanFlowControlPadding(const c_int8_t *chnName,
                                                      c_uint8_t padding,
                                                      c_uint8_t enable
                                                      );
SDEVICE_EXPORT int    SDev_GetDoCanFlowControlPadding(const c_int8_t *chnName,
                                                      c_uint8_t* padding,
                                                      c_uint8_t* enable
                                                      );

SDEVICE_EXPORT int    SDev_EnableDoCanByChn2(const c_int8_t *chnName,
                                            c_uint8_t enable,
                                            c_uint8_t enableDoCanOnFd,
                                            c_uint8_t DocanfdDLC);
SDEVICE_EXPORT int    SDev_SetDoCanExtId2(const c_int8_t *chnName,
                                         c_uint8_t enableReqExtId,
                                         c_uint8_t reqExtId,
                                         c_uint8_t enableRespExtId,
                                         c_uint8_t respExtId
                                         );
SDEVICE_EXPORT int    SDev_SetDoCanPadding2(const c_int8_t *chnName,
                                           c_uint8_t enableReqPadding,
                                           c_uint8_t reqPadding,
                                           c_uint8_t enableFCPadding,
                                           c_uint8_t fcPadding
                                           );
/*!
 *  Send a DOCAN diagnose data.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in data：a pionter of the data bo be send.
 * \param@in dataLen：length of the data to be send.
 * \param@in option：1:use brs when CANFD,0:not use.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SendDoCanData(const c_int8_t *chnName,
                                     c_uint8_t* data,  //诊断数据
                                     c_uint16_t dataLen, //诊断数据长度
                                     c_uint8_t option,  //选项：bit6：当使用canfd时是否使用brs
                                     c_uint32_t maxTime=1000);
/*!
 *  Receive diagnostic data,
 *  note that when sending a diagnostic request first and then calling this function to receive the other party's response,
 *  MaxWaitTime needs to be set for a sufficiently long time (the longest time can be set to 1 second),
 *  waiting for the response from the lower computer to complete the transmission
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in data：a pointer of a uchar array and function will put the readed data in it
 * \param@in dataLen：length of the data to be send.
 * \param@in option：1:use brs when CANFD,0:not use.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_RecvDoCanData(const c_int8_t *chnName,
                                     c_uint8_t* data,  //数据
                                     c_uint16_t* dataLen, //数据长度
                                         c_uint16_t maxWaitTime //最长读取时间
                                         );
/*!
 * \brief SDev_ClearDoCanRespBuffer 清除DOCAN 接收缓冲区的数据
 * \param chnName
 * \return
 */
SDEVICE_EXPORT int    SDev_ClearDoCanRespBuffer(const c_int8_t *chnName
                                                );

/*!
     *  Set a callback function for reading DOCAN data
     * \param@in devname: the dest device to operate
     * \param@in obj: a callback pointer
     * \return Function execution result，see ReturnCode defined.
     * */
SDEVICE_EXPORT int    SDev_SetRecvDoCanDataCallBack(const c_int8_t *chnName,
                                                 DIAGRESPCALLBack callback
                                                 );

/*!
     *  Clear the callback function for reading DOCAN data
     * \param@in devname: the dest device to operate
     * \return Function execution result，see ReturnCode defined.
     * */
SDEVICE_EXPORT int    SDev_ClearRecvDoCanDataCallBack(const c_int8_t *chnName
                                                   );


/*!
 * \brief SDev_SendDoCanDataWaitResp:发送诊断请求并等待回复,函数内部处理0x78等问题
 * \param chnName：通道名
 * \param data :request数据
 * \param dataLen ：request数据长度
 * \param option  //bit6：是否使用brs发送
 * \param maxSendReqTime 最长发送请求的时间
 * \param needResp 是否需要回复，有些场景，抑制正响应时把此值设为true，减少等待时间
 * \param maxRecvRespTime 从发完请求到接收到回复的最长等待时间
 * \param maxTimeIfNRC78  如果回复是NRC78(繁忙)，继续等待的时间
 * \param recvNRC78  接收到NRC78的次数
 * \param respData   诊断回复的数据，由用户预先分配数组
 * \param respDataLen 诊断回复的数据长度，输入用户分配的数组的大小，输出：时间的回复的数据的长度
 * \return
 */
SDEVICE_EXPORT int    SDev_SendDoCanDataWaitResp(const c_int8_t *chnName,
                                              c_uint8_t*  data,
                                              c_uint16_t  dataLen,
                                              c_uint8_t   option,  //选项：bit0：当使用canfd时是否使用brs
                                              c_uint32_t  maxSendReqTime, //ms
                                              c_uint8_t   needResp,
                                              c_uint32_t  maxRecvRespTime, //ms
                                              c_uint32_t  maxTimeIfNRC78, //ms
                                              c_uint8_t*  recvNRC78,
                                              c_uint8_t*  respData,
                                              c_uint16_t* respDataLen
                                              );

//DOCAN自动发送TesterPresent功能
/*!
 * \brief SDev_StartDoCanAutoTesterPresent : 启动/停止 由SDK自动发送tester present功能，启动后当经过最长maxDelayTime时间没有发请求数据时，
 * SDK会发一帧tester presnet
 * \param chnName：通道名
 * \param option ：bit6:是否使用brs
 * \param maxDelayTime :最长等待时间
 * \param respCallback :回调函数，用于接收tester present的回复，可以为nullptr
 * \return
 */
SDEVICE_EXPORT int SDev_StartDoCanAutoTesterPresent(const c_int8_t *chnName,c_uint8_t option,c_uint32_t  maxDelayTime,DIAGRESPCALLBack respCallback);
SDEVICE_EXPORT int SDev_StopDoCanAutoTesterPresent(const c_int8_t *chnName);
#ifdef __cplusplus
}
#endif

#endif // SDEV_CAN_H
