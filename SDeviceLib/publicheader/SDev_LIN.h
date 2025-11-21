#ifndef SDEV_LIN_H
#define SDEV_LIN_H
#include "SDev_Types.h"

#ifdef __cplusplus
extern "C" {
#endif
using namespace SDevice;

/*!
 *  Prototype of callback function for receiving detailed information of Fr messages,
 *  used in situations where RxDataMessage structure is not suitable for receiving
 * \param  see in the paramitor notes
 * \return none
 * */
typedef void (*LinRecvCallBack)(
                            c_uint8_t /*option: bit0:tx/rx指示*/,
                            c_uint8_t /*id*/,
                            c_uint8_t /*dataLen*/,
                            c_uint8_t* /*data*/,
                            c_uint8_t /*checksum*/,
                            c_uint64_t,/*timestamp*/
                            c_uint16_t,/*errorcode*/
                            c_int8_t* ,/*msg name*/
                            c_int8_t*/*channel name*/
                            );
/*!
 *  Retrieve all LIN interfaces of the current bus,
 *  and the list of channel names returned is a comma separated string, such as "Lin1, Lin2, Lin3".
 *  The application layer parses each channel name
 * \param@in/out Chns: user input a pointer of a c_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_GetLinChns(c_int8_t *chns,
                                           c_uint16_t len);
/*!
 *  Open a Lin chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rxQueueSize：The port receives a buffer size of up to 20000 frames and a minimum of 1 frame
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_OpenLinChn(const c_int8_t *chnName, c_uint16_t rxQueueSize);

/*!
 *  Set whether data can be received through chn's name
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable：value to be set,0: Do not receive, 1: Receive
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_EnableRecvByLinChn(const c_int8_t *chnName,
                                                 c_int8_t enable);

/*!
 *  Close an already opened chn
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_CloseLinChn(const c_int8_t *chnName);

/*!
 *  Set the LIN baudrate for this channel,the baudrate must be in [1K,20K]
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in rate: lin baudrate,must be in [1K,20K].
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_SetLinBaudrate(const c_int8_t *chnName,c_uint16_t rate);

/*!
 *  Get the LIN baudrate for this channel,the baudrate must be in [1K,20K]
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out rate: lin baudrate,must be in [1K,20K].
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_GetLinBaudrate(const c_int8_t *chnName,c_uint16_t *rate);


/*!
 *  Set/Get the LIN VERSION for this channel
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out version: 0：lin1.3 1:lin2.0,see at LinVersion.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_SetLinVersion(const c_int8_t *chnName,c_uint8_t version);
SDEVICE_EXPORT int  SDev_GetLinVersion(const c_int8_t *chnName,c_uint8_t *version);

/*!
 *  Send a Lin data head in master mode
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id: lin id ,id must be in [0x00,0x3f]
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_LinMasterSendHead(const c_int8_t *chnName,c_uint8_t id);


/*!
 *  Send a Lin data frame in master mode
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id: lin id ,id must be in [0x00,0x3f]
 * \param@in data：a pointer to a data arr that to be send
 * \param@in dataLen：data arr's length,must be less or equal than 8
 * \param@in autoCheckSum：if need to add check sum,1:need,0；noneed
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_LinMasterSendHeadWithData(const c_int8_t *chnName,
                                               c_uint8_t id,
                                               c_uint8_t* data,
                                               c_uint8_t dataLen,
                                               c_uint8_t autoCheckSum );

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
SDEVICE_EXPORT int  SDev_SetLinSlaveData(const c_int8_t *chnName,
                                             c_uint8_t id,
                                             c_uint8_t* data,
                                             c_uint8_t dataLen,
                                             c_uint8_t autoCheckSum,
                                             c_uint8_t saveFlag=0
                                             );

/*!
 *  Enable/disavle a slave data in wizbus
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id: lin id ,if id  in [0x00,0x3f] enable/disable one msg,if id =0xff,enable/disable all msg
 * \param@in enable：1:eanble,0:disable
 * \param@in saveFlag：indicator if is operating the static msg(saved able msg) or the dynamic msg.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_EnableLinSlaveData(const c_int8_t *chnName,
                                       c_uint8_t id,
                                       c_uint8_t enable,
                                       c_uint8_t saveFlag=0
                                          );

/*!
 *  clear slave data in wizbus
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id: lin id ,if id  in [0x00,0x3f] clear one msg,if id =0xff,clear all msg
 * \param@in saveFlag：indicator if isSDev_ClearLinSlaveData operating the static msg(saved able msg) or the dynamic msg.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_ClearLinSlaveData(const c_int8_t *chnName,
                                          c_uint8_t id,
                                          c_uint8_t saveFlag=0
                                          );

/*!
 *  get all configured lin ids
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in/out ids:  a pionter of a c_uint8_t array for function put ids in it.
 * \param@in/out idNum: intput the size of the array and output real number of ids in wizbus.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_GetSlaveIds(const c_int8_t *chnName,
                                          c_uint8_t* ids,
                                          c_uint8_t* idNum,
                                          c_uint8_t saveFlag=0
                                   );

/*!
 *  get the detail paramitor of msg according to id.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in id:  the id to be checked.
 * \param@in/out enable: a pionter of a c_uint8_t to store if the msg is enable,1:eanble,0:disable.
 * \param@in/out autoCheckSum: a pionter of a c_uint8_t to store if need to calc checksum,1:need,0:no need.
 * \param@in/out data: a pionter of a c_uint8_t array to store data.
 * \param@in/out data: a pionter of a c_uint8_t  input array size and output real data size.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_GetSlaveDataById(const c_int8_t *chnName,
                                               c_uint8_t id,
                                               c_uint8_t* enable,
                                               c_uint8_t* autoCheckSum,
                                               c_uint8_t* data,
                                               c_uint8_t* dataLen,
                                               c_uint8_t saveFlag=0);

/*!
 *  Clear the receive buffer data of a port
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_ClearLinRecvQueue(const c_int8_t *chnName);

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
SDEVICE_EXPORT int  SDev_RecvLinMsg(const c_int8_t *chnName,
                                         c_uint8_t* flag,
                                         c_uint8_t* id,
                                         c_uint8_t* data,
                                         c_uint8_t* dataLen,
                                         c_uint8_t* checkSum,
                                         c_uint64_t* timestamp,
                                         c_uint16_t* errorcode,
                                         c_uint32_t maxWaitTime
                                         );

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
 * \param@in msgName：the message name in database
 * \param@in maxWaitTime：max read time(ms)
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_RecvLinMsgExt(const c_int8_t *chnName,
                                  c_uint8_t* flag,
                                  c_uint8_t* id,
                                  c_uint8_t* data,
                                  c_uint8_t* dataLen,
                                  c_uint8_t* checkSum,
                                  c_uint64_t* timestamp,
                                  c_uint16_t* errorcode,
                                  c_int8_t   msgName[120] ,   // 此消息的名称
                                  c_uint32_t maxWaitTime
                                  );


/*!
 *  By registering callback functions to receive messages, the same channel can only register one callback function at a time.
 *  After registering the function, using the wbRecvMsg function will not be able to read messages. Users can use it as needed
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in callback：A pointer of a callback.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_SetLinRecvCallBack(const c_int8_t *chnName,LinRecvCallBack callback);
SDEVICE_EXPORT int  SDev_ClearLinRecvCallBack(const c_int8_t *chnName);

/**
 * @brief wbLoadLdfFile：加载ldf数据库
 * @param chnName：LIN通道名
 * @param ldfPath：ldf数据库文件路径
 * @return
 */
SDEVICE_EXPORT int SDev_LoadLinDbFile(const char* chnName,const char* databasePath);
/**
 * @brief wbUnloadLdfFile：清空加载解析好的数据库，解除与通道的绑定
 * @param chnName：LIN通道名
 * @return
 */
SDEVICE_EXPORT int SDev_UnloadLinDbFile(const char* chnName);
/**
 * @brief wbGetLdfEcuList：获取数据库中所有ECU名称
 * @param chnName：通道名
 * @param ecuName：名称缓存，由用户分配好足够大的空间
 * @param length：缓存大小
 * @return
 */
SDEVICE_EXPORT int SDev_GetLinEcuListInDb(const char* chnName,
                                     char* ecuName,
                                     c_uint16_t length);
/**
 * @brief wbSetLdfHandle：LIN通道与handle建立连接
 * @param chnName：通道名
 * @param handle：与一个通道或者一个数据库相关的句柄
 * @return
 */
SDEVICE_EXPORT int SDev_SetLinDbHandle(const char* chnName,PDatabase handle,int type);
/**
 * @brief wbGetLdfHandle：获取某个通道相关的句柄
 * @param chnName：通道名
 * @param handle：句柄
 * @return
 */
SDEVICE_EXPORT int SDev_GetLinDbHandle(const char *chnName, PDatabase *handle,int* type);

/**
 * @brief wbChangeLinSignalRawValue：修改某个信号的原始值
 * @param chnName：通道名
 * @param frameName：消息名
 * @param signalName：信号名
 * @param rawValue：新值
 * @return
 */
SDEVICE_EXPORT int SDev_ChangeLinSignalRawValue(const char* chnName,
                                               const char *frameName,
                                               const char *signalName,
                                               c_int64_t rawValue);

/*!
 * Modify the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the LDF
 * \param@in signal_name: signal name in the frame.
 * \param@in phyNalue: the dest value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int   SDev_ChangeLinSignalPhyValue(const char* chnName,
                                               const char *frameName,
                                               const char *signalName,
                                               double phyNalue);
/**
 * @brief wbLinMasterSendFrameId：master发送帧头
 * @param chnName：通道名
 * @param frameName：帧名
 * @return
 */
SDEVICE_EXPORT int  SDev_LinMasterSendFrameId(const char* chnName,
                                          const char *frameName
                                          );

/**
 * @brief wbLinMasterSendFrame：master 发送一帧完整帧
 * @param chnName：通道名
 * @param frameName：帧名
 * @param autoCheckSum：使用下位机自动计算校验值
 * @param userChecksum：使用用户填充的校验值
 * @return
 */
SDEVICE_EXPORT int  SDev_LinMasterSendFrame(const char* chnName,
                                    const char *frameName,
                                    c_uint8_t  autoCheckSum=1,
                                    c_uint8_t  userChecksum=0
                                          );
/**
 * @brief wbLinSlaveSetFrame：给slave添加一帧消息
 * @param chnName：通道名
 * @param frameName：帧名
 * @param autoCheckSum：使用下位机自动计算校验值
 * @param userChecksum：使用用户填充的校验值
 * @return
 */
SDEVICE_EXPORT int  SDev_LinSlaveSetFrame(const char* chnName,
                                          const char *frameName,
                                          c_uint8_t  autoCheckSum=1,
                                          c_uint8_t  userChecksum=0
                                            );

/**
 * @brief wbLinSlaveDelFrame：从slave中删除一帧已经配置好的消息
 * @param chnName：通道名
 * @param frameName：帧名
 * @return
 */
SDEVICE_EXPORT int  SDev_LinSlaveDelFrame(const char* chnName,
                                        const char *frameName
                                        );

/**
 * @brief wbGetLinSignalRawValue：获取某个信号的原始值
 * @param chnName：通道名
 * @param frameName：帧名
 * @param signalName：信号名
 * @param rawValue：信号原始值
 * @return
 */
SDEVICE_EXPORT int  SDev_GetLinSignalRawValue(const char* chnName,
                                            const char *frameName,
                                            const char *signalName,
                                            c_uint64_t* rawValue);
/*!
 * Get the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in/out rawValue: a pionter to a double for putting phy value in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int  SDev_GetLinSignalPhyValue(const char* chnName,
                                            const char *frameName,
                                            const char *signalName,
                                            double* phyValue);

/**
 * @brief wbGetLinSignalPhyValueFromRaw:将某个信号的原始值转换为对应物理值
 * @param chnName：通道名
 * @param frameName：帧名
 * @param signalName：信号名
 * @param rawData：原始值
 * @param rawDataLen：原始值字节数
 * @param phyValue：得到的物理值
 * @return
 */
SDEVICE_EXPORT int  SDev_GetLinSignalPhyValueFromRaw(const char* chnName,
                                                   const char *frameName,
                                                   const char *signalName,
                                                   const char* rawData,
                                                   c_uint16_t rawDataLen,
                                                   double* phyValue);
SDEVICE_EXPORT int  SDev_GetLinSignalRawValueFromRaw(const char* chnName,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    const char* rawData,
                                                    c_uint16_t rawDataLen,
                                                    c_uint64_t* rawValue);

/**
 * @brief wbSetLinSignalPhyValueToFrameRaw：使用物理值更新某一个信号的原始值
 * @param chnName：通道名
 * @param rawData：原始值
 * @param dataLen：原始值字节数
 * @param frameName：帧名
 * @param signalName：信号名
 * @param phyValue：物理值
 * @return
 */
SDEVICE_EXPORT int  SDev_SetLinSignalPhyValueToFrameRaw(const char* chnName,
                                                      c_uint8_t* rawData,
                                                      c_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      double phyValue);

/**
 * @brief wbSetLinSignalRawValueToFrameRaw：更新某个信号原始值
 * @param chnName：通道名
 * @param rawData：被修改原始值
 * @param dataLen：被修改原始值字节数
 * @param frameName：帧名
 * @param signalName：信号名
 * @param rawValue：新原始值
 * @return
 */
SDEVICE_EXPORT int  SDev_SetLinSignalRawValueToFrameRaw(const char* chnName,
                                                      c_uint8_t* rawData,
                                                      c_uint16_t dataLen,
                                                      const char *frameName,
                                                      const char *signalName,
                                                      c_uint64_t rawValue);

/**
 * @brief wbGetAllLinFrameNames：获取所有LIN消息帧名
 * @param chnName：通道名
 * @param msgsName：帧名缓冲
 * @param number：帧数
 * @return
 */
SDEVICE_EXPORT int SDev_GetAllLinFrameNames(const char* chnName,
                                           char msgsName[][120],
                                           int *number);
/**
 * @brief wbGetAllLinFrameNamesInEcu：获取某个ECU相关所有消息名称
 * @param chnName：通道名
 * @param ecuName：ECU名称
 * @param msgsName：消息名称缓冲
 * @param number：实际获取到的帧数
 * @param getOutputFrame：true=只要发送帧，false=读取所有帧
 * @return
 */
SDEVICE_EXPORT int SDev_GetAllLinFrameNamesInEcu(const char* chnName,
                                                const char* ecuName,
                                                char msgsName[][120],
                                                int *number,
                                                bool getOutputFrame
                                                );

/**
 * @brief wbGetAllLinSignalNames：读取所有信号名
 * @param chnName：通道名
 * @param signalNames：名称缓冲区
 * @param number：实际填充到缓冲区的名称个数
 * @return
 */
SDEVICE_EXPORT int SDev_GetAllLinSignalNames(const char* chnName,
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
SDEVICE_EXPORT int SDev_GetLinSignalsInFrame(const char* chnName,
                                            const char* frameName,
                                            char signalNames[][120],
                                            int *length);



//LIN schedule table
/**
 * @brief wbCreateScheduleTable：创建LIN调度表
 * @param chnName：通道名
 * @param scheduleTableName：调度表名称
 * @return 执行结果
 */
SDEVICE_EXPORT int SDev_CreateScheduleTable(const char* chnName,const char* scheduleTableName);

/**
 * @brief wbDestroyScheduleTable：销毁LIN调度表
 * @param chnName：通道名
 * @param scheduleTableName：调度表名称
 * @return 执行结果
 */
SDEVICE_EXPORT int SDev_DestroyScheduleTable(const char* chnName,const char* scheduleTableName);

/**
 * @brief wbAddScheduleData：向调度表添加数据
 * @param chnName：通道名
 * @param scheduleTableName：调度表名称
 * @param id：帧ID
 * @param data：数据指针
 * @param dataLen：数据长度
 * @param autoCheckSum：是否让下位机自动计算校验和
 * @param checkSumData：用户自定义校验和数据
 * @param delayTime：延迟时间（ms）
 * @return 执行结果
 */
SDEVICE_EXPORT int SDev_AddScheduleData(const char* chnName,
                                        const char* scheduleTableName,
                                        c_uint8_t id,
                                        c_uint8_t* data=nullptr,
                                        c_uint8_t dataLen=0,
                                        c_uint8_t autoCheckSum=true,
                                        c_uint8_t checkSumData=0,
                                        c_uint32_t delayTime=30);
SDEVICE_EXPORT int SDev_AddScheduleDataExt(const char* chnName,
                                       const char* scheduleTableName,
                                       LinScheduleTableMsg* msg);

/**
 * @brief wbAddScheduleLdfFrame：向调度表添加LDF数据库中的帧
 * @param chnName：通道名
 * @param scheduleTableName：调度表名称
 * @param frameName：帧名称
 * @param sendData：发送数据
 * @param useUserChecksum：是否使用用户校验和
 * @param userCheckSum：用户自定义校验和
 * @param delayTime：延迟时间（ms）
 * @return 执行结果
 */
SDEVICE_EXPORT int SDev_AddScheduleLdfFrame(const char* chnName,
                                           const char* scheduleTableName,
                                           const char* frameName,
                                           c_uint8_t sendData=0, //是否发送数据
                                           c_uint8_t useUserChecksum=0,
                                           c_uint8_t userCheckSum=0,
                                           c_uint32_t delayTime=30);

/**
 * @brief wbRemoveScheduleData：使用帧ID从调度表移除数据
 * @param chnName：通道名
 * @param scheduleTableName：调度表名称
 * @param id：帧ID
 * @return 执行结果
 */
SDEVICE_EXPORT int SDev_RemoveScheduleData(const char* chnName,const char* scheduleTableName,c_uint8_t id);

/**
 * @brief wbRemoveScheduleLdfFrame：使用帧名从调度表移除帧
 * @param chnName：通道名
 * @param scheduleTableName：调度表名称
 * @param frameName：帧名称
 * @return 执行结果
 */
SDEVICE_EXPORT int SDev_RemoveScheduleLdfFrame(const char* chnName,
                                              const char* scheduleTableName,
                                              const char* frameName);

//使能/禁用一个调度表
SDEVICE_EXPORT int SDev_SetScheduleEnabled(const char* chnName,
                                              const char* scheduleTableName,
                                              bool enable);

/**
 * @brief wbStartScheduleTable：启动调度表
 * @param chnName：通道名
 * @param scheduleTableName：调度表名称
 * @return 执行结果
 */
SDEVICE_EXPORT int SDev_StartScheduleTable(const char* chnName);

/**
 * @brief wbStopScheduleTable：停止调度表
 * @param chnName：通道名
 * @return 执行结果
 */
SDEVICE_EXPORT int SDev_StopScheduleTable(const char* chnName);





/*!
 *  Enable/Disable dolin(diagnose by lin) for a channel.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable ：1:enable,0:disable.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int SDev_EnableDoLin(const c_int8_t *chnName,
                                   c_uint8_t enable
                                   );
SDEVICE_EXPORT int SDev_GetDoLinEnableState(const c_int8_t *chnName,
                                           c_uint8_t* enable
                                           );

/*!
 *  Set the wizbus lin mode in DOLIN.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable ：1:slave mode,0:master mode(default).
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int SDev_SetDoLinMode(const c_int8_t *chnName,
                                    c_uint8_t mode
                                    );
SDEVICE_EXPORT int SDev_GetDoLinMode(const c_int8_t *chnName,
                                    c_uint8_t* mode
                                    );
/*!
 *  Set the data filled in dolin when data is less than one frame .
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in padding：the padding value to be set.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int SDev_SetDoLinPadding(const c_int8_t *chnName,
                                       c_uint8_t enable,
                                       c_uint8_t padding  //
                                       );
SDEVICE_EXPORT int SDev_GetDoLinPadding(const c_int8_t *chnName,
                                       c_uint8_t* enable,
                                       c_uint8_t* padding  //
                                       );
/*!
 *  Set the stmin used in dolin.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in stValue：the stmin value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int SDev_SetDoLinStMin(const c_int8_t *chnName,
                                     c_uint8_t stValue  //
                                     );
SDEVICE_EXPORT int SDev_GetDoLinStMin(const c_int8_t *chnName,
                                     c_uint8_t* stValue  //
                                     );
/*!
 *  Set the nadvalue used in dolin when in master mode.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in nadValue：the nad value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int SDev_SetDoLinMasterNad(const c_int8_t *chnName,
                                         c_uint8_t nadValue
                                         );
SDEVICE_EXPORT int SDev_GetDoLinMasterNad(const c_int8_t *chnName,
                                         c_uint8_t* nadValue
                                         );
/*!
 *  Set the nadvalue used in dolin when in slave mode.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in nadValue：the nad value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int SDev_SetDoLinSlaveNad(const c_int8_t *chnName,
                                        c_uint8_t nadValue  //
                                        );
SDEVICE_EXPORT int SDev_GetDoLinSlaveNad(const c_int8_t *chnName,
                                        c_uint8_t* nadValue  //
                                        );
/*!
 *  When in master mode,send 3C+data，when dataLen is bigger than 0,or send 3D when dataLen is 0.
 *  When user send a request and need response,you may need to call this function twice,first time to send 3C+data,
 *  second to send 3D
 *  When in slave mode,send response data .
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in data：the data array value to be set.
 * \param@in dataLen：the data array's size.
 * \return Function execution result，see wizbus_error.h defined.
 *
 * warnning: in master mode,please use wbSendDoLinDataWaitResp instead wbSendDoLinData
 * */
SDEVICE_EXPORT int SDev_SendDoLinData(const c_int8_t *chnName,
                                     c_uint8_t*  data,
                                     c_uint16_t  dataLen,
                                     c_uint32_t  maxTime=1000
                                     );

/// @date: 2025.08.22 change by mahg
/// @brief:DO LIN中有一种情形，需要master发送的NAD为7f，但是用配置的NAD收的情形
/// warnning: in master mode,please use wbSendDoLinDataWaitResp instead wbSendDoLinDataWithOption
SDEVICE_EXPORT int SDev_SendDoLinDataWithOption(const c_int8_t *chnName,
                                               c_uint8_t*  data,
                                               c_uint16_t  dataLen,
                                               c_uint8_t   useNad7f=false,
                                               c_uint32_t  maxTime=1000
                                               );


/*!
 *  when in master mode,use this function to recv the slave's response data.
 *  when in slave mode,use this fucntion to recv the master's request
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in data：the data array value to be set.
 * \param@in dataLen：the data array's size.
 * \return Function execution result，see wizbus_error.h defined.
 *
 * warnning: in master mode,please use wbSendDoLinDataWaitResp instead wbRecvDoLinData
 * */
SDEVICE_EXPORT int SDev_RecvDoLinData(const c_int8_t *chnName,
                                     c_uint8_t* linId,
                                     c_uint8_t* nad,
                                     c_uint8_t* data,
                                     c_uint16_t* dataLen,
                                     c_uint16_t maxWaitTime //最长读取时间
                                     );
SDEVICE_EXPORT int SDev_ClearDoLinRespBuffer(const c_int8_t *chnName
                                            );
/*!
 *  Set the callback function for reading DOLIN data
 * \param@in chnName: the dest device to operate
 * \param@in obj: a callback function piont
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int SDev_SetRecvDoLinDataCallBack(const c_int8_t *chnName,
                                                DIAGRESPCALLBack callback
                                                );
/*!
 *  clear the callback function for reading DOLIN data
 * \param@in chnName: the dest device to operate
 * \return Function execution result，see wizbus_error.h defined.
 * */
SDEVICE_EXPORT int SDev_ClearRecvDoLinDataCallBack(const c_int8_t *chnName
                                                  );

//发送诊断请求并等待回复
SDEVICE_EXPORT int SDev_SendDoLinDataWaitResp(const c_int8_t *chnName,
                                             c_uint8_t*  data,
                                             c_uint16_t  dataLen,        //数据长度
                                             c_uint8_t   useNad7f,       //发送请求时，是否使用NAD 7f
                                             c_uint32_t  maxSendReqTime, //ms，发送3C和数据最长等待时间
                                             c_uint8_t   needResp,       //是否需要接收回复
                                             c_uint16_t  recvRespDelay, //ms，发送万3C数据到发送3D等待的时间
                                             c_uint32_t  maxRecvRespTime, //ms，第一次接收到回复最长等待时间
                                             c_uint32_t  maxTimeIfNRC78,//ms，回复78时继续等待的时间
                                             c_uint8_t*  recvNRC78Times,//收到NRC78回复的次数，最大5次
                                             c_uint8_t*  respNad,
                                             c_uint8_t*  respData,
                                             c_uint16_t* respDataLen
                                             );

/// @date: 2025.11.10 change by mahg
/// @brief:使用调度表来进行诊断，调度表通过wbCreateScheduleTable 函数进行创建
SDEVICE_EXPORT int SDev_AddDiagnosticReqToSchedule(const char* chnName,
                                                  const char* scheduleTableName,
                                                  const char* diagName,
                                                  const SDevice::LinDiagScheduleTableMsg* diagMsg);
SDEVICE_EXPORT int SDev_RemoveDiagnosticReqFromSchedule(const char* chnName,
                                                       const char* scheduleTableName,
                                                       const char* diagName);
SDEVICE_EXPORT int SDev_ChangeDiagnosticReqDataInSchedule(const char* chnName,
                                                         const char* scheduleTableName,
                                                         const char* diagName,
                                                         const c_uint8_t* data,
                                                         c_uint16_t dataLen);

//DOLIN自动发送TesterPresent功能
SDEVICE_EXPORT int SDev_StartDoLinAutoTesterPresent(const c_int8_t *chnName,c_uint32_t  maxDelayTime,DIAGRESPCALLBack respCallback);
SDEVICE_EXPORT int SDev_StopDoLinAutoTesterPresent(const c_int8_t *chnName);

#ifdef __cplusplus
}
#endif
#endif // SDEV_LIN_H
