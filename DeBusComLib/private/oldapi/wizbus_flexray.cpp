#include "wizbus_flexray.h"
#include "Debus_FLEXRAY.h"
#include "Debus_Common.h"

int wbGetAvaliableFrChns(wb_int8_t *portinfo, wb_uint16_t len)
{
    return GetFrChns(portinfo,len);
}

int wbOpenFrChn(const wb_int8_t *chnName, wb_uint16_t rxQueueSize)
{
    return OpenFrChn(chnName, rxQueueSize);
}

int wbCloseFrChn(const wb_int8_t *chnName)
{
    return CloseFrChn(chnName);
}

int wbEnableRecvByFrChn(const wb_int8_t *chnName, wb_int8_t enable)
{
    return EnableRecvByFrChn(chnName, enable);
}

int wbSetInsideAssistNodeEnable(const wb_int8_t *chnName, wb_int8_t enable)
{
    return SetInsideAssistNodeEnable(chnName, enable);
}

int wbGetInsideAssistNodeEnable(const wb_int8_t *chnName, wb_int8_t *enable)
{
    return GetInsideAssistNodeEnable(chnName, enable);
}

int wbSetFrControllerState(const wb_int8_t *chnName, wb_int8_t state)
{
    return SetFrControllerState(chnName, state);
}

int wbSendFrMsg(const wb_int8_t *chnName, wb_uint8_t option, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition, wb_uint8_t *data, wb_uint8_t datalen)
{
    return SendFrMsg(chnName, option, slotid, offset, repetition, data, datalen);
}

int wbSetFrTimeTriggerMsg(const wb_int8_t *chnName, wb_uint8_t option, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition, wb_uint8_t *data, wb_uint8_t datalen)
{
    return SetFrTimeTriggerMsg(chnName, option, slotid, offset, repetition, data, datalen);
}

int wbEnableFrTimeTriggerMsg(const wb_int8_t *chnName, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition, wb_uint8_t enable)
{
    return EnableFrTimeTriggerMsg(chnName, slotid, offset, repetition, enable);
}

int wbSaveFrTimeTriggerMsg(const wb_int8_t *chnName, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition)
{
    return SaveFrTimeTriggerMsg(chnName, slotid, offset,repetition);
}

int wbDelFrTimeTriggerMsg(const wb_int8_t *chnName, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition)
{
    return DelFrTimeTriggerMsg(chnName, slotid, offset, repetition);
}

int wbDelAllFrTimeTriggerMsg(const wb_int8_t *chnName)
{
    return DelAllFrTimeTriggerMsg(chnName);
}

int wbClearFrRecvQueue(const wb_int8_t *chnName)
{
    return ClearFrRecvQueue(chnName);
}

int wbSetFrRecvFilter(const wb_int8_t *chnName, const wbMessageFilter *filter)
{
    return SetRecvFilter(chnName,filter);
}

int wbSetFrRecvFilterParamit(const wb_int8_t *chnName, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *filterPara1, wb_uint32_t filterPara2, wb_uint8_t protocol)
{
    return SetRecvFilterParamit(chnName,direction, filterType, filterMode, filterPara1,filterPara2,protocol);
}

int wbGetFrRecvFilter(const wb_int8_t *chnName, wbMessageFilter *filter)
{
    return GetRecvFilter(chnName,filter);
}

int wbClearFrRecvFilter(const wb_int8_t *chnName)
{
    return ClearRecvFilter(chnName);
}

int wbRecvFrMsg(const wb_int8_t *chnName, wb_uint8_t *flag, wb_uint16_t *id, wb_uint8_t *offset, wb_uint8_t *repetition, wb_uint8_t *cycleCount, wb_uint8_t *data, wb_uint8_t *dataLen, wb_uint64_t *timeStamp, wb_uint16_t *errcode, wb_int8_t* msgName, wb_uint32_t maxWaitTime)
{
    return RecvFrMsg(chnName, flag, id, offset, repetition, cycleCount, data, dataLen, timeStamp, errcode, msgName,  maxWaitTime);
}

int wbSetFrRecvCallBack(const wb_int8_t *chnName, FrRecvCallBack cb)
{
    return SetFrRecvCallBack(chnName, cb);
}

int wbClearFrReadCallBack(const wb_int8_t *chnName)
{
    return ClearFrRecvCallBack(chnName);
}

int wbLoadFibexFile(const char *chnName, const char *fibexPath)
{
    return LoadFrDbFile(chnName, fibexPath);
}

int wbSetFibexHandle(const char *chnName, PFibex handle)
{
    return SetFrDbHandle(chnName, handle,0);
}

int wbUnloadFibexFile(const char *chnName)
{
    return UnloadFrDbFile(chnName);
}

int wbGetFibexEcuList(const char *chnName, char *ecuName, wb_uint16_t length)
{
    return GetFrEcuListInDb(chnName,ecuName,length);
}

int wbGetFibexHandle(const char *chnName, PFibex *handle)
{
    int tp;
    return GetFrDbHandle(chnName,handle,&tp);
}

int wbExportEcuParaToFile(const char *chnName, const char *ecuName, const char *filePath)
{
    return ExportEcuParaToFile(chnName, ecuName, filePath);
}

int wbGetFrProtocolParaInFibex(const char *chnName, const char *ecuName, Fr_ControllerParamit *para)
{
    return GetFrProtocolParaInDb(chnName,ecuName,para);
}

int wbSetFrProtocolPara(const char *chnName, const char *ecuName, wb_uint8_t toSlave)
{
    return SetFrProtocolPara(chnName, ecuName, toSlave);
}

int wbSetFrProtocolParaExt(const char *chnName, const Fr_ControllerParamit *para, const char *ecuName, wb_uint8_t toSlave)
{
    return SetFrProtocolParaExt(chnName, para, ecuName, toSlave);
}

int wbChangeFrSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_int64_t rawValue)
{
    return ChangeFrSignalRawValue(chnName, frameName, signalName, rawValue);
}

int wbChangeFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    return ChangeFrSignalPhyValue(chnName, frameName, signalName, phyNalue);
}

int wbSendFrFrameOnce(const char *chnName, const char *frameName, wb_uint8_t option)
{
    return SendFrFrameOnce(chnName, frameName, option);
}

int wbStartSendFrFrame(const char *chnName, const char *frameName, wb_uint8_t option)
{
    return StartSendFrFrame(chnName, frameName, option);
}

int wbStopSendFrFrame(const char *chnName, const char *frameName)
{
    return StopSendFrFrame(chnName,frameName);
}

int wbSaveFrFrameToDevice(const char *chnName, const char *frameName)
{
    return SaveFrFrameToDevice(chnName, frameName);
}

int wbDelFrFrameFromDevice(const char *chnName, const char *frameName)
{
    return DelFrFrameFromDevice(chnName, frameName);
}

int wbGetFrSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_uint64_t *rawValue)
{
    return GetFrSignalRawValue(chnName, frameName, signalName, rawValue);
}

int wbGetFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    return GetFrSignalPhyValue(chnName, frameName, signalName, phyValue);
}

int wbGetFrSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, wb_uint16_t rawDataLen, double *phyValue)
{
    return GetFrSignalPhyValueFromRaw(chnName, frameName, signalName, rawData, rawDataLen, phyValue);
}

int wbSetFrSignalPhyValueToFrameRaw(const char *chnName, wb_uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    return SetFrSignalPhyValueToFrameRaw(chnName, rawData, dataLen, frameName, signalName, phyValue);
}

int wbSetFrSignalRawValueToFrameRaw(const char *chnName, wb_uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, wb_uint64_t rawValue)
{
    return SetFrSignalRawValueToFrameRaw(chnName, rawData, dataLen, frameName, signalName, rawValue);
}

int wbGetAllFrFrameNames(const char *chnName, char msgsName[][120], int *number)
{
    return GetAllFrFrameNames(chnName, msgsName, number);
}

int wbGetAllFrFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number, bool getOutputFrame)
{
    return GetAllFrFrameNamesInEcu(chnName, ecuName, msgsName, number, getOutputFrame);
}

int wbGetAllFrSignalNames(const char *chnName, char signalNames[][120], int *number)
{
    return GetAllFrSignalNames(chnName, signalNames, number);
}

int wbGetFrSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
{
    return GetFrSignalsInFrame(chnName, frameName, signalNames, length);
}

int wbGetFrFrameInfo(const char *chnName, const char *frameName, FibexFrameInfo *msgInfo)
{
    return GetFrFrameInfo(chnName, frameName,msgInfo);
}

int wbGetFrSignalInfo(const char *chnName, const char *signalName, FibexSignalInfo *signalInfo)
{
    return GetFrSignalInfo(chnName, signalName, signalInfo);
}
