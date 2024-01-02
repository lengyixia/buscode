#ifndef WIZBUS_DOLIN_H
#define WIZBUS_DOLIN_H
#include "wizbus_types.h"
typedef void (*DOLINRECVFUNC)(wb_uint8_t linId,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t datalen);
#ifdef __cplusplus
extern "C" {
#endif
//启用下位机 dolin功能，并设定 工作模式
WB_SHARED_EXPORT int wbEnableDoLin(const wb_int8_t *chnName,
                                         wb_uint8_t enable
                                        );
WB_SHARED_EXPORT int wbSetDoLinMode(const wb_int8_t *chnName,
                                        wb_uint8_t mode
                                        );
//设定在数据不满时的padding数据
WB_SHARED_EXPORT int wbSetDoLinPadding(const wb_int8_t *chnName,
                                        wb_uint8_t enable,
                                        wb_uint8_t padding  //
                                        );
//设定St Min 值
WB_SHARED_EXPORT int wbSetDoLinStMin(const wb_int8_t *chnName,
                                       wb_uint8_t stValue  //
                                       );
//master 发送 nad
WB_SHARED_EXPORT int wbSetDoLinMasterNad(const wb_int8_t *chnName,
                                        wb_uint8_t nadValue
                                        );
//工作在 slave时设定下位机 nad
WB_SHARED_EXPORT int wbSetDoLinSlaveNad(const wb_int8_t *chnName,
                                          wb_uint8_t nadValue  //
                                          );
//
WB_SHARED_EXPORT int wbSendDoLinData(const wb_int8_t *chnName,
                                        wb_uint8_t*  data,
                                        wb_uint16_t  dataLeng
                                        );

WB_SHARED_EXPORT int wbRecvDoLinData(const wb_int8_t *chnName,
                                     wb_uint8_t* linId,
                                     wb_uint8_t* nad,
                                     wb_uint8_t* recBuffer,
                                     wb_uint16_t* leng,
                                     wb_uint16_t maxWaitTime //最长读取时间
                                     );
//设置接受lin诊断数据的回调函数
WB_SHARED_EXPORT int wbSetRecvDoLinDataCallBack(const wb_int8_t *chnName,
                                     DOLINRECVFUNC callback
                                     );
WB_SHARED_EXPORT int wbClearRecvDoLinDataCallBack(const wb_int8_t *chnName
                                                );


#ifdef __cplusplus
} // extern "C"
#endif
#endif // WIZBUS_DOLIN_H
