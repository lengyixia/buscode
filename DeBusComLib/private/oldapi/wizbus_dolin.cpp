#include "wizbus_dolin.h"
#include "Debus_LIN.h"

int wbEnableDoLin(const wb_int8_t *chnName, wb_uint8_t enable)
{
    return EnableDoLin(chnName, enable);
}

int wbGetDoLinEnableState(const wb_int8_t *chnName, wb_uint8_t *enable)
{
    return GetDoLinEnableState(chnName, enable);
}

int wbSetDoLinMode(const wb_int8_t *chnName, wb_uint8_t mode)
{
    return SetDoLinMode(chnName, mode);
}

int wbGetDoLinMode(const wb_int8_t *chnName, wb_uint8_t *mode)
{
    return GetDoLinMode(chnName, mode);
}

int wbSetDoLinPadding(const wb_int8_t *chnName, wb_uint8_t enable, wb_uint8_t padding)
{
    return SetDoLinPadding(chnName, enable, padding);
}

int wbGetDoLinPadding(const wb_int8_t *chnName, wb_uint8_t *enable, wb_uint8_t *padding)
{
    return GetDoLinPadding(chnName, enable, padding);
}

int wbSetDoLinStMin(const wb_int8_t *chnName, wb_uint8_t stValue)
{
    return SetDoLinStMin(chnName, stValue);
}

int wbGetDoLinStMin(const wb_int8_t *chnName, wb_uint8_t *stValue)
{
    return GetDoLinStMin(chnName, stValue);
}

int wbSetDoLinMasterNad(const wb_int8_t *chnName, wb_uint8_t nadValue)
{
    return SetDoLinMasterNad(chnName, nadValue);
}

int wbGetDoLinMasterNad(const wb_int8_t *chnName, wb_uint8_t *nadValue)
{
    return GetDoLinMasterNad(chnName, nadValue);
}

int wbSetDoLinSlaveNad(const wb_int8_t *chnName, wb_uint8_t nadValue)
{
    return SetDoLinSlaveNad(chnName, nadValue);
}

int wbGetDoLinSlaveNad(const wb_int8_t *chnName, wb_uint8_t *nadValue)
{
    return GetDoLinSlaveNad(chnName, nadValue);
}

int wbSendDoLinData(const wb_int8_t *chnName, wb_uint8_t *data, wb_uint16_t dataLen, wb_uint32_t maxTime)
{
    return SendDoLinData(chnName, data, dataLen, maxTime);
}

int wbSendDoLinDataWithOption(const wb_int8_t *chnName, wb_uint8_t *data, wb_uint16_t dataLen, wb_uint8_t useNad7f, wb_uint32_t maxTime)
{
    return SendDoLinDataWithOption(chnName, data, dataLen, useNad7f, maxTime);
}

int wbRecvDoLinData(const wb_int8_t *chnName, wb_uint8_t *linId, wb_uint8_t *nad, wb_uint8_t *data, wb_uint16_t *dataLen, wb_uint16_t maxWaitTime)
{
    return RecvDoLinData(chnName, linId, nad, data, dataLen, maxWaitTime);
}

int wbClearDoLinRespBuffer(const wb_int8_t *chnName)
{
    return ClearDoLinRespBuffer(chnName);
}

int wbSetRecvDoLinDataCallBack(const wb_int8_t *chnName, DIAGRESPCALLBack callback)
{
    return SetRecvDoLinDataCallBack(chnName, callback);
}

int wbClearRecvDoLinDataCallBack(const wb_int8_t *chnName)
{
    return ClearRecvDoLinDataCallBack(chnName);
}

int wbSendDoLinDataWaitResp(const wb_int8_t *chnName, wb_uint8_t *data, wb_uint16_t dataLen, wb_uint8_t useNad7f, wb_uint32_t maxSendReqTime, wb_uint8_t needResp, wb_uint16_t recvRespDelay, wb_uint32_t maxRecvRespTime, wb_uint32_t maxTimeIfNRC78, wb_uint8_t *recvNRC78Times, wb_uint8_t *respNad, wb_uint8_t *respData, wb_uint16_t *respDataLen)
{
    return SendDoLinDataWaitResp(chnName, data, dataLen, useNad7f, maxSendReqTime, needResp, recvRespDelay, maxRecvRespTime, maxTimeIfNRC78, recvNRC78Times, respNad, respData, respDataLen);
}

int wbAddDiagnosticReqToSchedule(const char *chnName, const char *scheduleTableName, const char *diagName, const LinDiagScheduleTableMsg *diagMsg)
{
    return AddDiagnosticReqToSchedule(chnName, scheduleTableName, diagName, diagMsg);
}

int wbRemoveDiagnosticReqFromSchedule(const char *chnName, const char *scheduleTableName, const char *diagName)
{
    return RemoveDiagnosticReqFromSchedule(chnName, scheduleTableName, diagName);
}

int wbChangeDiagnosticReqDataInSchedule(const char *chnName, const char *scheduleTableName, const char *diagName, const wb_uint8_t *data, wb_uint16_t dataLen)
{
    return ChangeDiagnosticReqDataInSchedule(chnName, scheduleTableName, diagName, data, dataLen);
}
