#ifndef WIZBUS_DOLIN_H
#define WIZBUS_DOLIN_H
#include "wizbus_types.h"
#include "wizbus_error.h"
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
 * */
WB_SHARED_EXPORT int wbSendDoLinData(const wb_int8_t *chnName,
                                        wb_uint8_t*  data,
                                        wb_uint16_t  dataLen,
                                        wb_uint32_t  maxTime=1000
                                        );

/**
 * @brief wbSendDoLinDataExtWhen：in master mode,send 3C+data，when dataLen is bigger than 0,or send 3D when dataLen is 0.
 *  When user send a request and need response,you may need to call this function twice,first time to send 3C+data,
 *  second to send 3D
 * @param chnName: chn's name to operate,which is a string end with '\0
 * @param data：the data array value to be set.
 * @param dataLen：the data array's size.
 * @param maxTimeBeforeSend3D：the max time wait for 3c response
 * @param alsoSend3D：send 3d after 3c response
 * @param send3DDelay：the time between 3c response and 3d
 * @param maxTimeSend3D：the max time wait for 3d response
 * @return
 */
WB_SHARED_EXPORT int wbSendDoLinDataExt(const wb_int8_t *chnName,
                                     wb_uint8_t*  data,
                                     wb_uint16_t  dataLen,
                                     wb_uint32_t  maxTimeBeforeSend3D, //ms
                                     wb_uint8_t   alsoSend3D,
                                     wb_uint16_t  send3DDelay, //ms
                                     wb_uint32_t  maxTimeSend3D //ms
                                     );

/*!
 *  when in master mode,use this function to recv the slave's response data.
 *  when in slave mode,use this fucntion to recv the master's request
 * \param@in chnName: chn's name to operate,which is a string end with '\0'
 * \param@in data：the data array value to be set.
 * \param@in dataLen：the data array's size.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int wbRecvDoLinData(const wb_int8_t *chnName,
                                     wb_uint8_t* linId,
                                     wb_uint8_t* nad,
                                     wb_uint8_t* data,
                                     wb_uint16_t* dataLen,
                                     wb_uint16_t maxWaitTime //最长读取时间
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


#ifdef __cplusplus
} // extern "C"
#endif
#endif // WIZBUS_DOLIN_H
