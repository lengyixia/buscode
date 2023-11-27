#ifndef WIZBUS_DOCAN_H
#define WIZBUS_DOCAN_H
#include "wizbus_types.h"
typedef void (*DOCANRECVFUNC)(wb_uint8_t* data,wb_uint16_t datalen);
#ifdef __cplusplus
extern "C" {
#endif

//启用DoCan功能,在启动 Docan功能前需打开该端口
WB_SHARED_EXPORT int    wbEnableDoCanByChn(const wb_int8_t *chnName,
                                      wb_uint8_t enable);
//清除之前DoCan设定
WB_SHARED_EXPORT int    wbClearDoCanConfig(const wb_int8_t *chnName);

//是否使用canfd功能,enable:0:不启用，1 ：启用
//参数dlc：设定诊断时canfd一帧的数据长度：有效值为8、12、16、20、24、32、48、64
WB_SHARED_EXPORT int    wbEnableDoCanCanfd(const wb_int8_t *chnName,
                                           wb_uint8_t enable,
                                           wb_uint8_t dlc
                                           );

//设定发送请求和回复的ID
WB_SHARED_EXPORT int    wbSetDoCanIds(const wb_int8_t *chnName,
                                             wb_uint32_t reqId, //请求的ID
                                             wb_uint32_t resId  //应答的ID
                                            );
//设定发送请求时是否添加扩展ID
WB_SHARED_EXPORT int    wbSetDoCanReqExtId(const wb_int8_t *chnName,
                                           wb_uint8_t reqExtId,
                                           wb_uint8_t enable
                                           );
//设定发送请求时，不足一帧部分填充的值,当为canfd诊断时，不设定默认填充0，当为 can时，默认不填充
WB_SHARED_EXPORT int    wbSetDoCanReqPaddingData(const wb_int8_t *chnName,
                                                 wb_uint8_t padding,
                                                 bool enable
                                                 );

WB_SHARED_EXPORT int    wbSetDoCanRespExtId(const wb_int8_t *chnName,
                                           wb_uint8_t respExtId,
                                           wb_uint8_t enable
                                           );

//设置发送Flow control时最小间隔时间字段填充的值, 设定发送方发送连续帧的最小时间间隔
WB_SHARED_EXPORT int    wbSetDoCanFlowControlSTmin(const wb_int8_t *chnName,
                                                            wb_uint8_t stmin
                                                     );
//设置发送Flow control时，blocksize值，当 blocksize为0时，告诉对方没有流控帧了，可以无限制发送
WB_SHARED_EXPORT int    wbSetDoCanFlowControlBlockSize(const wb_int8_t *chnName,
                                                             wb_uint8_t blocksize
                                                        );
//设置发送Flow control时，不足8字节部分填充的数据
WB_SHARED_EXPORT int    wbSetDoCanFlowControlPaddingData(const wb_int8_t *chnName,
                                                           wb_uint8_t padding,
                                                           wb_uint8_t enable
                                                    );

//发送诊断数据，该函数为非阻塞函数
WB_SHARED_EXPORT int    wbSendDoCanData(const wb_int8_t *chnName,
                                             wb_uint8_t* data,  //诊断数据
                                             wb_uint16_t dataLen, //诊断数据长度
                                             wb_uint8_t option  //选项：bit0：当使用canfd时是否使用brs
                                        );
/*接收诊断数据，注意：当先发送诊断请求，再调用此函数接收对方的回复时，
maxWaitTime需设定一个足够长的时间（最长时间可设为1s），等待下位机的回复传送完成 */
WB_SHARED_EXPORT int    wbRecvDoCanData(const wb_int8_t *chnName,
                                        wb_uint8_t* data,  //数据
                                        wb_uint16_t* dataLen, //数据长度
                                        wb_uint16_t maxWaitTime //最长读取时间
                                        );
WB_SHARED_EXPORT int    wbSetRecvDoCanDataCallBack(const wb_int8_t *chnName,
                                        DOCANRECVFUNC callback
                                        );
WB_SHARED_EXPORT int    wbClearRecvDoCanDataCallBack(const wb_int8_t *chnName
                                                );

#ifdef __cplusplus
} // extern "C"
#endif
#endif // WIZBUS_DOCAN_H
