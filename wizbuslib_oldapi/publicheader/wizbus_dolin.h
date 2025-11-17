#ifndef WIZBUS_DOLIN_H
#define WIZBUS_DOLIN_H
#include "wizbus_types.h"
#include "wizbus_message.h"
typedef void (*DOLINRECVFUNC)(wb_uint8_t linId,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t datalen,int error);
#ifdef __cplusplus
extern "C" {
#endif
/*!
 *  Enable/Disable dolin(diagnose by lin) for a channel.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable ：1:enable,0:disable.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbEnableDoLin(const wb_int8_t *chnName,
                                         wb_uint8_t enable
                                        );
WB_SHARED_EXPORT int wbGetDoLinEnableState(const wb_int8_t *chnName,
                                   wb_uint8_t* enable
                                   );

/*!
 *  Set the wizbus lin mode in DOLIN.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable ：1:slave mode,0:master mode(default).
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetDoLinMode(const wb_int8_t *chnName,
                                        wb_uint8_t mode
                                        );
WB_SHARED_EXPORT int wbGetDoLinMode(const wb_int8_t *chnName,
                                    wb_uint8_t* mode
                                    );
/*!
 *  Set the data filled in dolin when data is less than one frame .
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in padding：the padding value to be set.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetDoLinPadding(const wb_int8_t *chnName,
                                        wb_uint8_t enable,
                                        wb_uint8_t padding  //
                                        );
WB_SHARED_EXPORT int wbGetDoLinPadding(const wb_int8_t *chnName,
                                       wb_uint8_t* enable,
                                       wb_uint8_t* padding  //
                                       );
/*!
 *  Set the stmin used in dolin.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in stValue：the stmin value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetDoLinStMin(const wb_int8_t *chnName,
                                       wb_uint8_t stValue  //
                                       );
WB_SHARED_EXPORT int wbGetDoLinStMin(const wb_int8_t *chnName,
                                     wb_uint8_t* stValue  //
                                     );
/*!
 *  Set the nadvalue used in dolin when in master mode.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in nadValue：the nad value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetDoLinMasterNad(const wb_int8_t *chnName,
                                        wb_uint8_t nadValue
                                        );
WB_SHARED_EXPORT int wbGetDoLinMasterNad(const wb_int8_t *chnName,
                                         wb_uint8_t* nadValue
                                         );
/*!
 *  Set the nadvalue used in dolin when in slave mode.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in nadValue：the nad value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetDoLinSlaveNad(const wb_int8_t *chnName,
                                          wb_uint8_t nadValue  //
                                          );
WB_SHARED_EXPORT int wbGetDoLinSlaveNad(const wb_int8_t *chnName,
                                        wb_uint8_t* nadValue  //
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
WB_SHARED_EXPORT int wbSendDoLinData(const wb_int8_t *chnName,
                                        wb_uint8_t*  data,
                                        wb_uint16_t  dataLen,
                                        wb_uint32_t  maxTime=1000
                                        );

/// @date: 2025.08.22 change by mahg
/// @brief:DO LIN中有一种情形，需要master发送的NAD为7f，但是用配置的NAD收的情形
/// warnning: in master mode,please use wbSendDoLinDataWaitResp instead wbSendDoLinDataWithOption
WB_SHARED_EXPORT int wbSendDoLinDataWithOption(const wb_int8_t *chnName,
                                     wb_uint8_t*  data,
                                     wb_uint16_t  dataLen,
                                     wb_uint8_t   useNad7f=false,
                                     wb_uint32_t  maxTime=1000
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
WB_SHARED_EXPORT int wbRecvDoLinData(const wb_int8_t *chnName,
                                     wb_uint8_t* linId,
                                     wb_uint8_t* nad,
                                     wb_uint8_t* data,
                                     wb_uint16_t* dataLen,
                                     wb_uint16_t maxWaitTime //最长读取时间
                                     );
WB_SHARED_EXPORT int wbClearDoLinRespBuffer(const wb_int8_t *chnName
                                     );
/*!
 *  Set the callback function for reading DOLIN data
 * \param@in chnName: the dest device to operate
 * \param@in obj: a callback function piont
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbSetRecvDoLinDataCallBack(const wb_int8_t *chnName,
                                     DOLINRECVFUNC callback
                                     );
/*!
 *  clear the callback function for reading DOLIN data
 * \param@in chnName: the dest device to operate
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbClearRecvDoLinDataCallBack(const wb_int8_t *chnName
                                                );

//发送诊断请求并等待回复
WB_SHARED_EXPORT int wbSendDoLinDataWaitResp(const wb_int8_t *chnName,
                                             wb_uint8_t*  data,
                                             wb_uint16_t  dataLen,        //数据长度
                                             wb_uint8_t   useNad7f,       //发送请求时，是否使用NAD 7f
                                             wb_uint32_t  maxSendReqTime, //ms，发送3C和数据最长等待时间
                                             wb_uint8_t   needResp,       //是否需要接收回复
                                             wb_uint16_t  recvRespDelay, //ms，发送万3C数据到发送3D等待的时间
                                             wb_uint32_t  maxRecvRespTime, //ms，第一次接收到回复最长等待时间
                                             wb_uint32_t  maxTimeIfNRC78,//ms，回复78时继续等待的时间
                                             wb_uint8_t*  recvNRC78Times,//收到NRC78回复的次数，最大5次
                                             wb_uint8_t*  respNad,
                                             wb_uint8_t*  respData,
                                             wb_uint16_t* respDataLen
                                                  );

/// @date: 2025.11.10 change by mahg
/// @brief:使用调度表来进行诊断，调度表通过wbCreateScheduleTable 函数进行创建
WB_SHARED_EXPORT int wbAddDiagnosticReqToSchedule(const char* chnName,
                                       const char* scheduleTableName,
                                       const char* diagName,
                                       const wizbus::LinDiagScheduleTableMsg* diagMsg);
WB_SHARED_EXPORT int wbRemoveDiagnosticReqFromSchedule(const char* chnName,
                                                   const char* scheduleTableName,
                                                   const char* diagName);
WB_SHARED_EXPORT int wbChangeDiagnosticReqDataInSchedule(const char* chnName,
                                                       const char* scheduleTableName,
                                                       const char* diagName,
                                                       const wb_uint8_t* data,
                                                       wb_uint16_t dataLen);

///


#ifdef __cplusplus
} // extern "C"
#endif
#endif // WIZBUS_DOLIN_H
