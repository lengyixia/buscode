#ifndef WIZBUS_DOCAN_H
#define WIZBUS_DOCAN_H
#include "wizbus_types.h"
typedef void (*DOCANRECVFUNC)(wb_uint8_t* data,wb_uint16_t datalen);
#ifdef __cplusplus
extern "C" {
#endif

//启用DoCan功能
WB_SHARED_EXPORT int    wbEnableDoCanByChn(const wb_uint8_t *chnName,
                                      wb_uint8_t enable);
//清除之前DoCan设定
WB_SHARED_EXPORT int    wbClearDoCanConfig(const wb_uint8_t *chnName);

//是否使用canfd功能,enable:0:不启用，1 ：启用
//参数dlc：设定诊断时canfd一帧的数据长度：有效值为8、12、16、20、24、32、48、64
WB_SHARED_EXPORT int    wbEnableDoCanCanfd(const wb_uint8_t *chnName,
                                           wb_uint8_t enable,
                                           wb_uint8_t dlc
                                           );

//设定发送请求和回复的ID
WB_SHARED_EXPORT int    wbSetDoCanIds(const wb_uint8_t *chnName,
                                             wb_uint32_t reqId, //请求的ID
                                             wb_uint32_t resId  //应答的ID
                                            );
//设置发送给前端的Flow Control ID ，不设定时使用和request 相同的ID
WB_SHARED_EXPORT int    wbSetDoCanFlowControlId(const wb_uint8_t *chnName,
                                             wb_uint32_t fcid,  //flowcontrol ID
                                             bool enable);
//设定发送请求时是否添加扩展ID
WB_SHARED_EXPORT int    wbSetDoCanReqExtId(const wb_uint8_t *chnName,
                                           wb_uint8_t reqExtId,
                                           wb_uint8_t enable
                                           );
//设定发送请求时，不足一帧部分填充的值,当为canfd诊断时，不设定默认填充0，当为 can时，默认不填充
WB_SHARED_EXPORT int    wbSetDoCanReqPaddingData(const wb_uint8_t *chnName,
                                                 wb_uint8_t padding,
                                                 bool enable
                                                 );

WB_SHARED_EXPORT int    wbSetDoCanRespExtId(const wb_uint8_t *chnName,
                                           wb_uint8_t respExtId,
                                           wb_uint8_t enable
                                           );

//设置发送Flow control时是否添加 external id
WB_SHARED_EXPORT int    wbSetDoCanFlowControlExtId(const wb_uint8_t *chnName,
                                               wb_uint8_t fcExtId,
                                               wb_uint8_t enable
                                               );
//设置发送Flow control时最小间隔时间字段填充的值, 设定发送方发送连续帧的最小时间间隔
WB_SHARED_EXPORT int    wbSetDoCanFlowControlSTmin(const wb_uint8_t *chnName,
                                                            wb_uint8_t stmin
                                                     );
//设置发送Flow control时，blocksize值，当 blocksize为0时，告诉对方没有流控帧了，可以无限制发送
WB_SHARED_EXPORT int    wbSetDoCanFlowControlBlockSize(const wb_uint8_t *chnName,
                                                             wb_uint8_t blocksize
                                                        );
//设置发送Flow control时，不足8字节部分填充的数据
WB_SHARED_EXPORT int    wbSetDoCanFlowControlPaddingData(const wb_uint8_t *chnName,
                                                           wb_uint8_t padding,
                                                           wb_uint8_t enable
                                                    );

//设定当tester以连续帧下发大数据时，被检测设备上传流控帧的id
WB_SHARED_EXPORT int    wbSetDoCanFlowControlRecvId(const wb_uint8_t *chnName,
                                                                wb_uint32_t fcId,
                                                                bool enable);

WB_SHARED_EXPORT int    wbSendDoCanData(const wb_uint8_t *chnName,
                                             wb_uint8_t* data,  //诊断数据
                                             wb_uint16_t dataLen, //诊断数据长度
                                             wb_uint8_t option  //选项：bit0：当使用canfd时是否使用brs
                                        );

WB_SHARED_EXPORT int    wbRecvDoCanData(const wb_uint8_t *chnName,
                                        wb_uint8_t* data,  //数据
                                        wb_uint16_t* dataLen, //数据长度
                                        wb_uint16_t maxWaitTime //最长读取时间
                                        );
WB_SHARED_EXPORT int    wbSetRecvDoCanDataCallBack(const wb_uint8_t *chnName,
                                        DOCANRECVFUNC callback
                                        );
WB_SHARED_EXPORT int    wbClearRecvDoCanDataCallBack(const wb_uint8_t *chnName
                                                );

#ifdef __cplusplus
} // extern "C"
#endif
#endif // WIZBUS_DOCAN_H
