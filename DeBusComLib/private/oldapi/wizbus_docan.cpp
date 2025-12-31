#include "wizbus_docan.h"
#include "Debus_CAN.h"

int wbEnableDoCanByChn(const wb_int8_t *chnName, wb_uint8_t enable)
{
    return  EnableDoCanByChn(chnName, enable);
}
int wbGetDoCanEnableState(const wb_int8_t *chnName, wb_uint8_t *enable)
{
    return GetDoCanEnableState(chnName, enable);
}

int wbClearDoCanConfig(const wb_int8_t *chnName)
{
    return ClearDoCanConfig(chnName);
}

int wbEnableDoCanCanfd(const wb_int8_t *chnName, wb_uint8_t enable, wb_uint8_t dlc)
{
    return EnableDoCanCanfd(chnName, enable, dlc);
}

int wbGetDoCanCanfdState(const wb_int8_t *chnName, wb_uint8_t *enable, wb_uint8_t *dlc)
{
    return GetDoCanCanfdState(chnName, enable, dlc);
}

int wbSetDoCanIds(const wb_int8_t *chnName, wb_uint32_t reqId, wb_uint32_t resId)
{
    return SetDoCanIds(chnName, reqId, resId);
}

int wbGetDoCanIds(const wb_int8_t *chnName, wb_uint32_t *reqId, wb_uint32_t *resId)
{
    return GetDoCanIds(chnName, reqId, resId);
}

int wbSetDoCanReqExtId(const wb_int8_t *chnName, wb_uint8_t reqExtId, wb_uint8_t enable)
{
    return SetDoCanReqExtId(chnName, reqExtId, enable);
}

int wbGetDoCanReqExtId(const wb_int8_t *chnName, wb_uint8_t *reqExtId, wb_uint8_t *enable)
{
    return GetDoCanReqExtId(chnName, reqExtId, enable);
}

int wbSetDoCanReqPaddingData(const wb_int8_t *chnName, wb_uint8_t padding, wb_uint8_t enable)
{
    return SetDoCanReqPadding(chnName, padding, enable);
}

int wbGetDoCanReqPaddingData(const wb_int8_t *chnName, wb_uint8_t *padding, wb_uint8_t *enable)
{
    return GetDoCanReqPadding(chnName, padding, enable);
}

int wbSetDoCanRespExtId(const wb_int8_t *chnName, wb_uint8_t respExtId, wb_uint8_t enable)
{
    return SetDoCanRespExtId(chnName, respExtId, enable);
}

int wbGetDoCanRespExtId(const wb_int8_t *chnName, wb_uint8_t *respExtId, wb_uint8_t *enable)
{
    return GetDoCanRespExtId(chnName, respExtId, enable);
}

int wbSetDoCanFlowControlSTmin(const wb_int8_t *chnName, wb_uint8_t stmin)
{
    return SetDoCanFlowControlSTmin(chnName, stmin);
}

int wbGetDoCanFlowControlSTmin(const wb_int8_t *chnName, wb_uint8_t *stmin)
{
    return GetDoCanFlowControlSTmin(chnName, stmin);
}

int wbSetDoCanFlowControlBlockSize(const wb_int8_t *chnName, wb_uint8_t blocksize)
{
    return SetDoCanFlowControlBlockSize(chnName, blocksize);
}

int wbGetDoCanFlowControlBlockSize(const wb_int8_t *chnName, wb_uint8_t *blocksize)
{
    return GetDoCanFlowControlBlockSize(chnName, blocksize);
}

int wbSetDoCanFlowControlPaddingData(const wb_int8_t *chnName, wb_uint8_t padding, wb_uint8_t enable)
{
    return SetDoCanFlowControlPadding(chnName, padding, enable);
}

int wbGetDoCanFlowControlPaddingData(const wb_int8_t *chnName, wb_uint8_t *padding, wb_uint8_t *enable)
{
    return GetDoCanFlowControlPadding(chnName, padding, enable);
}

int wbSendDoCanData(const wb_int8_t *chnName, wb_uint8_t *data, wb_uint16_t dataLen, wb_uint8_t option, wb_uint32_t maxTime)
{
    return SendDoCanData(chnName, data, dataLen, option, maxTime);
}

int wbRecvDoCanData(const wb_int8_t *chnName, wb_uint8_t *data, wb_uint16_t *dataLen, wb_uint16_t maxWaitTime)
{
    return RecvDoCanData(chnName, data, dataLen, maxWaitTime);
}

int wbClearDoCanRespBuffer(const wb_int8_t *chnName)
{
    return ClearDoCanRespBuffer(chnName);
}

int wbSetRecvDoCanDataCallBack(const wb_int8_t *chnName, DIAGRESPCALLBack callback)
{
    return SetRecvDoCanDataCallBack(chnName, callback);
}

int wbClearRecvDoCanDataCallBack(const wb_int8_t *chnName)
{
    return ClearRecvDoCanDataCallBack(chnName);
}

int wbSendDoCanDataWaitResp(const wb_int8_t *chnName, wb_uint8_t *data, wb_uint16_t dataLen, wb_uint8_t option, wb_uint32_t maxSendReqTime, wb_uint8_t needResp, wb_uint32_t maxRecvRespTime, wb_uint32_t maxTimeIfNRC78, wb_uint8_t *recvNRC78, wb_uint8_t *respData, wb_uint16_t *respDataLen)
{
    return SendDoCanDataWaitResp(chnName, data, dataLen, option, maxSendReqTime, needResp, maxRecvRespTime, maxTimeIfNRC78, recvNRC78, respData, respDataLen);
}
