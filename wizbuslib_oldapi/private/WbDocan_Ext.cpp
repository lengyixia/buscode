#include "WbDocan_Ext.h"
#include "wizbus_docan.h"

int DyEnableDoCANByChn(const wb_int8_t *chnName, wb_uint8_t enable, wb_uint8_t enableDoCanOnFd, wb_uint8_t DocanfdDLC)
{
    int ret=wbEnableDoCanByChn(chnName,enable);
    if(ret)
        return ret;
    ret=wbEnableDoCanCanfd(chnName,enableDoCanOnFd,DocanfdDLC);
    return ret;
}


int DySetDoCANExtId(const wb_int8_t *chnName, wb_uint8_t enableReqExtId, wb_uint8_t reqExtId, wb_uint8_t enableRespExtId, wb_uint8_t respExtId)
{
    int ret=wbSetDoCanReqExtId(chnName,reqExtId,enableReqExtId);
    if(ret)
        return ret;
    return wbSetDoCanRespExtId(chnName,respExtId,enableRespExtId);
}

int DySetDoCANPadding(const wb_int8_t *chnName, wb_uint8_t enableReqPadding, wb_uint8_t reqPadding, wb_uint8_t enableFCPadding, wb_uint8_t fcPadding)
{
    int ret=wbSetDoCanReqPaddingData(chnName,reqPadding,enableReqPadding);
    if(ret)
        return ret;
    return wbSetDoCanFlowControlPaddingData(chnName,fcPadding,enableFCPadding);
}
