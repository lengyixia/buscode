#ifndef WIZBUS_DOCAN_H
#define WIZBUS_DOCAN_H
#include "wizbus_types.h"

/*
 * The package includes some interfaces for diagnostic development and settings using CAN interfaces,
 * and you may need to cooperate with interfaces in The wizbus_can.h (such as opening a port before operation),
 * Interfaces in this file have undergone certain protocol checks.
 * The interface in this file is designed based on some parameters specified in the ISO 15765 protocol file
 */

typedef void (*DOCANRECVFUNC)(const wb_uint8_t* data,wb_uint16_t datalen,int error);
#ifdef __cplusplus
extern "C" {
#endif

/*!
 *  Enable/Disable docan for a channel.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \param@in enable ：1:enable,0:disable.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbEnableDoCanByChn(const wb_int8_t *chnName,
                                                 wb_uint8_t enable);
WB_SHARED_EXPORT int    wbGetDoCanEnableState(const wb_int8_t *chnName,
                                        wb_uint8_t* enable);

/*!
 *  Clear docan settings in a channel.
 * \param@in chnName：the chn's name to operate,which is a string end with '\0'
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearDoCanConfig(const wb_int8_t *chnName);


/*!
 *  Set whether to use the canfd in DOCAN
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in enable：1:enable，0：disable
 * \param@in dlc：one frame data len in CANFD,the value must be 8、12、16、20、24、32、48、64
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbEnableDoCanCanfd(const wb_int8_t *chnName,
                                           wb_uint8_t enable,
                                           wb_uint8_t dlc
                                           );
WB_SHARED_EXPORT int    wbGetDoCanCanfdState(const wb_int8_t *chnName,
                                        wb_uint8_t* enable,
                                        wb_uint8_t* dlc
                                        );

/*!
 *  Set req ID and resp ID
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in reqId：the ID in use when Wizbus send DOCAN data.
 * \param@in resId：the ID in use when Wizbus recieve DOCAN data.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetDoCanIds(const wb_int8_t *chnName,
                                             wb_uint32_t reqId, //请求的ID
                                             wb_uint32_t resId  //应答的ID
                                            );
WB_SHARED_EXPORT int    wbGetDoCanIds(const wb_int8_t *chnName,
                                   wb_uint32_t* reqId, //请求的ID
                                   wb_uint32_t* resId  //应答的ID
                                   );
/*!
 *  Set req ext ID
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in reqExtId：the ext ID in use when Wizbus send DOCAN data.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetDoCanReqExtId(const wb_int8_t *chnName,
                                           wb_uint8_t reqExtId,
                                           wb_uint8_t enable
                                           );
WB_SHARED_EXPORT int    wbGetDoCanReqExtId(const wb_int8_t *chnName,
                                        wb_uint8_t* reqExtId,
                                        wb_uint8_t* enable
                                        );

/*!
 *  When setting a request to be sent, the value filled in less than one frame is not set to 0
 *  by default when using CANFD diagnosis,
 *  and not filled by default when using CAN diagnosis
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in padding：the padding value to be set.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetDoCanReqPaddingData(const wb_int8_t *chnName,
                                                 wb_uint8_t padding,
                                                 wb_uint8_t enable
                                                 );
WB_SHARED_EXPORT int    wbGetDoCanReqPaddingData(const wb_int8_t *chnName,
                                              wb_uint8_t* padding,
                                              wb_uint8_t* enable
                                              );

/*!
 *  Set resp ext ID
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in respExtId：the resp ext ID in use when Wizbus recieve DOCAN data.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetDoCanRespExtId(const wb_int8_t *chnName,
                                           wb_uint8_t respExtId,
                                           wb_uint8_t enable
                                           );
WB_SHARED_EXPORT int    wbGetDoCanRespExtId(const wb_int8_t *chnName,
                                         wb_uint8_t* respExtId,
                                         wb_uint8_t* enable
                                         );

/*!
 *  Set the value to fill in the minimum interval time field when sending Flow control,
 *  and set the minimum time interval for the sender to send consecutive frames
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in stmin：the stmin value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetDoCanFlowControlSTmin(const wb_int8_t *chnName,
                                                         wb_uint8_t stmin
                                                     );
WB_SHARED_EXPORT int    wbGetDoCanFlowControlSTmin(const wb_int8_t *chnName,
                                                wb_uint8_t* stmin
                                                );

/*!
 *  When setting the send Flow control, the blocksize value is set to 0.
 *   When the blocksize is 0, it tells the other party that there are no flow control frames left
 *   and that unlimited sending can be allowed
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in blocksize：the blocksize value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetDoCanFlowControlBlockSize(const wb_int8_t *chnName,
                                                             wb_uint8_t blocksize
                                                        );
WB_SHARED_EXPORT int    wbGetDoCanFlowControlBlockSize(const wb_int8_t *chnName,
                                                    wb_uint8_t* blocksize
                                                    );
/*!
 *  Set filling data with less than 8 bytes of data when sending Flow control.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in padding：the padding value to be set.
 * \param@in enable：1:use,0:not use.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetDoCanFlowControlPaddingData(const wb_int8_t *chnName,
                                                           wb_uint8_t padding,
                                                           wb_uint8_t enable
                                                    );
WB_SHARED_EXPORT int    wbGetDoCanFlowControlPaddingData(const wb_int8_t *chnName,
                                                      wb_uint8_t* padding,
                                                      wb_uint8_t* enable
                                                      );

/*!
 *  Send a DOCAN diagnose data.
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in data：a pionter of the data bo be send.
 * \param@in dataLen：length of the data to be send.
 * \param@in option：1:use brs when CANFD,0:not use.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendDoCanData(const wb_int8_t *chnName,
                                             wb_uint8_t* data,  //诊断数据
                                             wb_uint16_t dataLen, //诊断数据长度
                                             wb_uint8_t option,  //选项：bit0：当使用canfd时是否使用brs
                                             wb_uint32_t maxTime=1000);
/*!
 *  Receive diagnostic data,
 *  note that when sending a diagnostic request first and then calling this function to receive the other party's response,
 *  MaxWaitTime needs to be set for a sufficiently long time (the longest time can be set to 1 second),
 *  waiting for the response from the lower computer to complete the transmission
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in data：a pointer of a uchar array and function will put the readed data in it
 * \param@in dataLen：length of the data to be send.
 * \param@in option：1:use brs when CANFD,0:not use.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbRecvDoCanData(const wb_int8_t *chnName,
                                        wb_uint8_t* data,  //数据
                                        wb_uint16_t* dataLen, //数据长度
                                        wb_uint16_t maxWaitTime //最长读取时间
                                        );
WB_SHARED_EXPORT int    wbClearDoCanRespBuffer(const wb_int8_t *chnName
                                     );

/*!
 *  Set a callback function for reading DOCAN data
 * \param@in devname: the dest device to operate
 * \param@in obj: a callback pointer
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetRecvDoCanDataCallBack(const wb_int8_t *chnName,
                                        DOCANRECVFUNC callback
                                        );

/*!
 *  Clear the callback function for reading DOCAN data
 * \param@in devname: the dest device to operate
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbClearRecvDoCanDataCallBack(const wb_int8_t *chnName
                                                );

//发送诊断请求并等待回复
WB_SHARED_EXPORT int    wbSendDoCanDataWaitResp(const wb_int8_t *chnName,
                                             wb_uint8_t*  data,
                                             wb_uint16_t  dataLen,
                                             wb_uint8_t   option,  //选项：bit0：当使用canfd时是否使用brs
                                             wb_uint32_t  maxSendReqTime, //ms
                                             wb_uint8_t   needResp,
                                             wb_uint32_t  maxRecvRespTime, //ms
                                             wb_uint32_t  maxTimeIfNRC78, //ms
                                             wb_uint8_t*  recvNRC78,
                                             wb_uint8_t*  respData,
                                             wb_uint16_t* respDataLen
                                             );
#ifdef __cplusplus
} // extern "C"
#endif
#endif // WIZBUS_DOCAN_H
