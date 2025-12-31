#include "wizbus_lin.h"
#include "Debus_LIN.h"
#include "Debus_Common.h"

int wbGetAvaliableLinChns(wb_int8_t *chns, wb_uint16_t len)
{
    return GetLinChns(chns,len);
}


int wbOpenLinChn(const wb_int8_t *chnName, wb_uint16_t rxQueueSize)
{
    return OpenLinChn(chnName, rxQueueSize);
}

int wbEnableRecvByLinChn(const wb_int8_t *chnName, wb_int8_t enable)
{
    return EnableRecvByLinChn(chnName, enable);
}

int wbCloseLinChn(const wb_int8_t *chnName)
{
    return CloseLinChn(chnName);
}

int wbSetLinBaudrate(const wb_int8_t *chnName, wb_uint16_t rate)
{
    return SetLinBaudrate(chnName, rate);
}

int wbGetLinBaudrate(const wb_int8_t *chnName, wb_uint16_t *rate)
{
    return GetLinBaudrate(chnName,rate);
}

int wbSetLinVersion(const wb_int8_t *chnName, wb_uint8_t version)
{
    return SetLinVersion(chnName, version);
}

int wbGetLinVersion(const wb_int8_t *chnName, wb_uint8_t *version)
{
    return GetLinVersion(chnName, version);
}

int wbLinMasterSendHead(const wb_int8_t *chnName, wb_uint8_t id)
{
    return LinMasterSendHead(chnName, id);
}

int wbLinMasterSendHeadWithData(const wb_int8_t *chnName, wb_uint8_t id, wb_uint8_t *data, wb_uint8_t dataLen, wb_uint8_t autoCheckSum)
{
    return LinMasterSendHeadWithData(chnName, id, data, dataLen, autoCheckSum);
}

int wbSetLinSlaveData(const wb_int8_t *chnName, wb_uint8_t id, wb_uint8_t *data, wb_uint8_t dataLen, wb_uint8_t autoCheckSum, wb_uint8_t saveFlag)
{
    return SetLinSlaveData(chnName, id, data,dataLen, autoCheckSum, saveFlag);
}

int wbEnableLinSlaveData(const wb_int8_t *chnName, wb_uint8_t id, wb_uint8_t enable, wb_uint8_t saveFlag)
{
    return EnableLinSlaveData(chnName, id, enable, saveFlag);
}

int wbClearLinSlaveData(const wb_int8_t *chnName, wb_uint8_t id, wb_uint8_t saveFlag)
{
    return ClearLinSlaveData(chnName, id, saveFlag);
}

int wbGetSlaveIds(const wb_int8_t *chnName, wb_uint8_t *ids, wb_uint8_t *idNum, wb_uint8_t saveFlag)
{
    return GetSlaveIds(chnName, ids, idNum,saveFlag);
}

int wbGetSlaveDataById(const wb_int8_t *chnName, wb_uint8_t id, wb_uint8_t *enable, wb_uint8_t *autoCheckSum, wb_uint8_t *data, wb_uint8_t *dataLen, wb_uint8_t saveFlag)
{
    return GetSlaveDataById(chnName, id, enable, autoCheckSum, data, dataLen, saveFlag);
}

int wbSetLinRecvFilter(const wb_int8_t *chnName, const wbMessageFilter *filter)
{
    return SetRecvFilter(chnName,filter);
}

int wbSetLinRecvFilterParamit(const wb_int8_t *chnName, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *idList, wb_uint32_t idLen, wb_uint8_t protocol)
{
    return SetRecvFilterParamit(chnName, direction, filterType, filterMode, idList, idLen, protocol);
}

int wbClearLinRecvFilter(const wb_int8_t *chnName)
{
    return ClearRecvFilter(chnName);
}

int wbClearLinRecvQueue(const wb_int8_t *chnName)
{
    return ClearLinRecvQueue(chnName);
}

int wbRecvLinMsg(const wb_int8_t *chnName, wb_uint8_t *flag, wb_uint8_t *id, wb_uint8_t *data, wb_uint8_t *dataLen, wb_uint8_t *checkSum, wb_uint64_t *timestamp, wb_uint16_t *errorcode, wb_uint32_t maxWaitTime)
{
    return RecvLinMsg(chnName, flag, id, data,dataLen, checkSum, timestamp, errorcode, maxWaitTime);
}

int wbRecvLinMsgExt(const wb_int8_t *chnName, wb_uint8_t *flag, wb_uint8_t *id, wb_uint8_t *data, wb_uint8_t *dataLen, wb_uint8_t *checkSum, wb_uint64_t *timestamp, wb_uint16_t *errorcode, wb_int8_t* msgName, wb_uint32_t maxWaitTime)
{
    return RecvLinMsgExt(chnName, flag, id, data, dataLen, checkSum, timestamp, errorcode, msgName, maxWaitTime);
}

int wbSetLinRecvCallBack(const wb_int8_t *chnName, LinRecvCallBack callback)
{
    return SetLinRecvCallBack(chnName, callback);
}

int wbClearLinRecvCallBack(const wb_int8_t *chnName)
{
    return ClearLinRecvCallBack(chnName);
}

int wbLoadLdfFile(const char *chnName, const char *ldfPath)
{
    return LoadLinDbFile(chnName,ldfPath);
}

int wbUnloadLdfFile(const char *chnName)
{
    return UnloadLinDbFile(chnName);
}

int wbGetLdfEcuList(const char *chnName, char *ecuName, wb_uint16_t length)
{
    return GetLinEcuListInDb(chnName,ecuName,length);
}

int wbSetLdfHandle(const char *chnName, PLdf handle)
{
    return SetLinDbHandle(chnName,handle,0);
}

int wbGetLdfHandle(const char *chnName, PLdf *handle)
{
    int type;
    return GetLinDbHandle(chnName,handle,&type);
}

int wbChangeLinSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_int64_t rawValue)
{
    return ChangeLinSignalRawValue(chnName, frameName, signalName, rawValue);
}

int wbChangeLinSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    return ChangeLinSignalPhyValue(chnName, frameName, signalName, phyNalue);
}

int wbLinMasterSendFrameId(const char *chnName, const char *frameName)
{
    return LinMasterSendFrameId(chnName, frameName);
}

int wbLinMasterSendFrame(const char *chnName, const char *frameName, wb_uint8_t autoCheckSum, wb_uint8_t userChecksum)
{
    return LinMasterSendFrame(chnName, frameName, autoCheckSum, userChecksum);
}

int wbLinSlaveSetFrame(const char *chnName, const char *frameName, wb_uint8_t autoCheckSum, wb_uint8_t userChecksum)
{
    return LinSlaveSetFrame(chnName, frameName, autoCheckSum, userChecksum);
}

int wbLinSlaveDelFrame(const char *chnName, const char *frameName)
{
    return LinSlaveDelFrame(chnName, frameName);
}

int wbGetLinSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_uint64_t *rawValue)
{
    return GetLinSignalRawValue(chnName, frameName, signalName, rawValue);
}

int wbGetLinSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    return GetLinSignalPhyValue(chnName, frameName, signalName, phyValue);
}

int wbGetLinSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, wb_uint16_t rawDataLen, double *phyValue)
{
    return GetLinSignalPhyValueFromRaw(chnName, frameName, signalName, rawData, rawDataLen, phyValue);
}

int wbSetLinSignalPhyValueToFrameRaw(const char *chnName, wb_uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    return SetLinSignalPhyValueToFrameRaw(chnName, rawData, dataLen, frameName, signalName, phyValue);
}

int wbSetLinSignalRawValueToFrameRaw(const char *chnName, wb_uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, wb_uint64_t rawValue)
{
    return SetLinSignalRawValueToFrameRaw(chnName, rawData, dataLen, frameName, signalName, rawValue);
}

int wbGetAllLinFrameNames(const char *chnName, char msgsName[][120], int *number)
{
    return GetAllLinFrameNames(chnName, msgsName, number);
}

int wbGetAllLinFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number, bool getOutputFrame)
{
    return GetAllLinFrameNamesInEcu(chnName, ecuName, msgsName, number, getOutputFrame);
}

int wbGetAllLinSignalNames(const char *chnName, char signalNames[][120], int *number)
{
    return GetAllLinSignalNames(chnName,signalNames, number);
}

int wbGetLinSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
{
    return GetLinSignalsInFrame(chnName, frameName, signalNames, length);
}

int wbCreateScheduleTable(const char *chnName, const char *scheduleTableName)
{
    return CreateScheduleTable(chnName, scheduleTableName);
}

int wbDestroyScheduleTable(const char *chnName, const char *scheduleTableName)
{
    return DestroyScheduleTable(chnName, scheduleTableName);
}

int wbAddScheduleData(const char *chnName, const char *scheduleTableName, wb_uint8_t id, wb_uint8_t *data, wb_uint8_t dataLen, wb_uint8_t autoCheckSum, wb_uint8_t checkSumData, wb_uint32_t delayTime)
{
    return AddScheduleData(chnName, scheduleTableName, id, data, dataLen, autoCheckSum, checkSumData, delayTime);

}

int wbAddScheduleLdfFrame(const char *chnName, const char *scheduleTableName, const char *frameName, wb_uint8_t sendData, wb_uint8_t useUserChecksum, wb_uint8_t userCheckSum, wb_uint32_t delayTime)
{
    return AddScheduleLdfFrame(chnName, scheduleTableName, frameName, sendData, useUserChecksum, userCheckSum, delayTime);
}

int wbRemoveScheduleData(const char *chnName, const char *scheduleTableName, wb_uint8_t id)
{
    return RemoveScheduleData(chnName, scheduleTableName, id);
}

int wbRemoveScheduleLdfFrame(const char *chnName, const char *scheduleTableName, const char *frameName)
{
    return RemoveScheduleLdfFrame(chnName, scheduleTableName, frameName);
}

int wbStartScheduleTable(const char *chnName)
{
    return StartScheduleTable(chnName);
}

int wbStopScheduleTable(const char *chnName)
{
    return StopScheduleTable(chnName);
}
