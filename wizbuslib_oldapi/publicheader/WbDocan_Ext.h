#ifndef WBDOCAN_EXT_H
#define WBDOCAN_EXT_H
//此头文件中API是wizbus_docan.h中结构的补充，把几个功能合并成一个接口，以减少用户调用步骤
#include "wizbus_types.h"

#ifdef __cplusplus
extern "C" {
#endif
WB_SHARED_EXPORT int    DyEnableDoCANByChn(const wb_int8_t *chnName,
                                                 wb_uint8_t enable,
                                                 wb_uint8_t enableDoCanOnFd,
                                                 wb_uint8_t DocanfdDLC);
WB_SHARED_EXPORT int    DySetDoCANExtId(const wb_int8_t *chnName,
                                        wb_uint8_t enableReqExtId,
                                        wb_uint8_t reqExtId,
                                        wb_uint8_t enableRespExtId,
                                        wb_uint8_t respExtId
                                        );
WB_SHARED_EXPORT int    DySetDoCANPadding(const wb_int8_t *chnName,
                                  wb_uint8_t enableReqPadding,
                                  wb_uint8_t reqPadding,
                                  wb_uint8_t enableFCPadding,
                                  wb_uint8_t fcPadding
                                  );


#ifdef __cplusplus
}
#endif
#endif // WBDOCAN_EXT_H
