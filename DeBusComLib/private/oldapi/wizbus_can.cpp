#include "wizbus_can.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"


int wbGetAvaliableCanChns(wb_int8_t *chns, wb_uint16_t len)
{
    return GetCanChns(chns,len);
}

int wbOpenCanChn(const wb_int8_t *chnName, wb_uint16_t rxQueueSize)
{
    return OpenCanChn(chnName,rxQueueSize);
}

int wbEnableRecvByCanChn(const wb_int8_t *chnName, wb_int8_t enable)
{
    return EnableRecvByCanChn(chnName,enable);
}

int wbCloseCanChn(const wb_int8_t *chnName)
{
    return CloseCanChn(chnName);
}

int wbSetCanBaudrate(const wb_int8_t *chnName, wb_uint64_t baudrate)
{
    return SetCanBaudrate(chnName, baudrate);
}

int wbGetCanBaudrate(const wb_int8_t *chnName, wb_uint64_t *baudrate)
{
    return GetCanBaudrate(chnName, baudrate);
}

int wbEnableCanBusloadCal(const wb_int8_t *chnName, wb_uint8_t enable)
{
    return EnableCanBusloadCal(chnName, enable);
}

int wbGetCanBusloadCalState(const wb_int8_t *chnName, wb_uint8_t *enable)
{
    return GetCanBusloadCalState(chnName, enable);
}

int wbReadCanBusLoad(const wb_int8_t *chnName, wb_uint16_t *percent, wb_uint64_t *time)
{
    return ReadCanBusLoad(chnName, percent, time);
}

int wbSetCanBusloadCallback(const wb_int8_t *chnName, BusLoadCallBack callback)
{
    return SetCanBusloadCallback(chnName, callback);
}

int wbClearCanBusloadCallback(const wb_int8_t *chnName)
{
    return ClearCanBusloadCallback(chnName);
}

int wbReadCanErrorStatistics(const wb_int8_t *chnName, wb_uint8_t *rxErrNumber, wb_uint8_t *txErrNumber, wb_uint32_t *lostNumber, wb_uint64_t *time)
{
    return ReadCanErrorStatistics(chnName, rxErrNumber, txErrNumber, lostNumber, time);
}

int wbSetCanErrorCallback(const wb_int8_t *chnName, BusErrorCallBack callback)
{
    return SetCanErrorCallback(chnName, callback);
}

int wbClearCanErrorCallback(const wb_int8_t *chnName)
{
    return ClearCanErrorCallback(chnName);
}

int wbGetCanfdOption(const wb_int8_t *chnName, wb_uint8_t *enable, wb_uint8_t *brsEnable)
{
    return GetCanfdOption(chnName, enable, brsEnable);
}

int wbSetCanfdOption(const wb_int8_t *chnName, wb_uint8_t enable, wb_uint8_t brsEnable)
{
    return SetCanfdOption(chnName, enable, brsEnable);
}

int wbSetCanDataBaudrate(const wb_int8_t *chnName, wb_uint64_t baudrate)
{
    return SetCanDataBaudrate(chnName, baudrate);
}

int wbGetCanDataBaudrate(const wb_int8_t *chnName, wb_uint64_t *baudrate)
{
    return GetCanDataBaudrate(chnName, baudrate);
}

int wbSetCanWorkMode(const wb_int8_t *chnName, wb_uint8_t mode)
{
    return SetCanWorkMode(chnName,  mode);
}

int wbGetCanWorkMode(const wb_int8_t *chnName, wb_uint8_t *mode)
{
    return GetCanWorkMode(chnName, mode);
}

int wbSetCanTxQueueType(const wb_int8_t *chnName, wb_uint8_t mode)
{
    return SetCanTxQueueType(chnName,  mode);
}

int wbGetCanTxQueueType(const wb_int8_t *chnName, wb_uint8_t *mode)
{
    return GetCanTxQueueType(chnName, mode);
}

int wbEnableCanResistor(const wb_int8_t *chnName, wb_uint8_t enable)
{
    return EnableCanResistor(chnName, enable);
}

int wbGetCanResistorState(const wb_int8_t *chnName, wb_uint8_t *enable)
{
    return GetCanResistorState(chnName, enable);
}

int wbSetCanRecvFilter(const wb_int8_t *chnName, const wbMessageFilter *filter)
{
    return SetRecvFilter(chnName, filter);
}

int wbSetCanRecvFilterParamit(const wb_int8_t *chnName, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *filterPara1, wb_uint32_t filterPara2, wb_uint8_t protocol)
{
    return SetRecvFilterParamit(chnName, direction, filterType, filterMode, filterPara1, filterPara2, protocol);
}

int wbGetCanRecvFilter(const wb_int8_t *chnName, wbMessageFilter *filter)
{
    return GetRecvFilter(chnName,filter);
}

int wbClearCanRecvFilter(const wb_int8_t *chnName)
{
    return ClearRecvFilter(chnName);
}

int wbSetCanSamplePoint(const wb_int8_t *chnName, const SamplePoint *sample, wb_uint8_t option, wb_uint8_t isDataField)
{
    return SetCanSamplePoint(chnName, sample, option, isDataField);
}

int wbGetCanSamplePoint(const wb_int8_t *chnName, wb_uint8_t *option, SamplePoint *sample, wb_uint8_t isDataField)
{
    return GetCanSamplePoint(chnName, option, sample, isDataField);
}

int wbGetCanSamplePointList(const wb_int8_t *chnName, wb_uint64_t rate, SamplePoint *sampleList, wb_uint16_t *sampleListLen, wb_uint8_t isDataField)
{
    return GetCanSamplePointList(chnName, rate, sampleList, sampleListLen, isDataField);
}

int wbSendCanDataMsg(const wb_int8_t *chnName, wb_uint32_t id, wb_uint8_t *data, wb_uint8_t dataLen, wb_uint8_t option)
{
    return SendCanDataMsg(chnName, id, data, dataLen, option);
}

int wbSendCanRemoteMsg(const wb_int8_t *chnName, wb_uint32_t id, wb_uint8_t dlc, wb_uint8_t useCanfd)
{
    return SendCanRemoteMsg(chnName, id, dlc, useCanfd);
}

int wbRecvCanMsg(const wb_int8_t *chnName, wb_uint8_t *flag, wb_uint32_t *id, wb_uint8_t *data, wb_uint8_t *dataLen, wb_uint64_t *timeStamp, wb_uint16_t *errCode, wb_uint32_t maxWaitTime)
{
    return RecvCanMsg(chnName, flag, id, data, dataLen, timeStamp, errCode, maxWaitTime);
}

int wbRecvCanMsgExt(const wb_int8_t *chnName, wb_uint8_t *flag, wb_uint32_t *id, wb_uint8_t *data, wb_uint8_t *dataLen, wb_uint64_t *timeStamp, wb_uint16_t *errCode, wb_int8_t* msgName, wb_uint32_t maxWaitTime)
{
    return RecvCanMsgExt(chnName, flag, id, data, dataLen, timeStamp, errCode, msgName, maxWaitTime);
}

int wbClearCanRecvQueue(wb_int8_t *chnName)
{
    return ClearCanRecvQueue(chnName);
}

int wbSetCanRecvCallBack(wb_int8_t *chnName, CanRecvCallBack callback)
{
    return SetCanRecvCallBack(chnName, callback);
}

int wbClearCanRecvCallBack(wb_int8_t *chnName)
{
    return ClearCanRecvCallBack(chnName);
}

int wbLoadDbcFile(const char *chnName, const char *dbcPath)
{
    return LoadCanDbFile(chnName,dbcPath);
}

int wbUnloadDbcFile(const char *chnName)
{
    return UnloadCanDbFile(chnName);
}

int wbGetDbcEcuList(const char *chnName, char *ecuName, wb_uint16_t length)
{
    return GetCanEcuListInDb(chnName,ecuName,length);
}

int wbSetDbcHandle(const char *chnName, PDbc handle)
{
    return SetCanDbHandle(chnName,handle,0);
}

int wbGetDbcHandle(const char *chnName, PDbc *handle)
{
    int handleType;
    return GetCanDbHandle(chnName,handle,&handleType);
}

int wbChangeCanSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_int64_t rawValue)
{
    return ChangeCanSignalRawValue(chnName, frameName, signalName, rawValue);
}

int wbChangeCanSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    return ChangeCanSignalPhyValue(chnName, frameName, signalName, phyNalue);
}

int wbSendCanFrame(const char *chnName, const char *frameName, wb_uint8_t option)
{
    return SendCanFrame(chnName, frameName, option);
}

int wbGetCanSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_uint64_t *rawValue)
{
    return GetCanSignalRawValue(chnName, frameName, signalName, rawValue);
}

int wbGetCanSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    return GetCanSignalPhyValue(chnName, frameName, signalName, phyValue);
}

int wbGetCanSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, wb_uint16_t dataLen, double *phyValue)
{
    return GetCanSignalPhyValueFromRaw(chnName, frameName, signalName, rawData, dataLen, phyValue);
}

int wbSetCanSignalPhyValueToFrameRaw(const char *chnName, wb_uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    return SetCanSignalPhyValueToFrameRaw(chnName, rawData, dataLen, frameName, signalName, phyValue);
}

int wbSetCanSignalRawValueToFrameRaw(const char *chnName, wb_uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, wb_uint64_t rawValue)
{
    return SetCanSignalRawValueToFrameRaw(chnName, rawData, dataLen, frameName, signalName, rawValue);
}

int wbGetAllCanFrameNames(const char *chnName, char msgsName[][120], int *number)
{
    return GetAllCanFrameNames(chnName, msgsName, number);
}

int wbGetAllCanFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number)
{
    return GetAllCanFrameNamesInEcu(chnName, ecuName, msgsName, number);
}

int wbGetAllCanSignalNames(const char *chnName, char signalNames[][120], int *number)
{
    return GetAllCanSignalNames(chnName, signalNames, number);
}

int wbGetCanSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
{
    return GetCanSignalsInFrame(chnName, frameName, signalNames, length);
}

int wbSendCanFrameHasE2E(const char *chnName, const char *frameName, wb_uint8_t option, int rollingCounter, updateE2eCallbackFunc f)
{
    return SendCanFrameHasE2E(chnName, frameName, option, rollingCounter, f);
}

int wbMakeDataFromDBC(const char *chnName, const char *frameName, wb_uint32_t *canId, wb_uint8_t *data, wb_uint32_t dataLen, wb_uint32_t *realDataLen)
{
    return MakeDataFromDb(chnName, frameName, canId, data, dataLen, realDataLen);
}

int wbSendCanDataHasE2E(const char *chnName, const char *frameName, wb_uint32_t canId, wb_uint8_t option, const wb_uint8_t *data, wb_uint32_t dataLen, int rollingCounter, updateE2eCallbackFunc f)
{
    return SendCanDataHasE2E(chnName, frameName, canId, option, data, dataLen, rollingCounter, f);

}

int wbAddCalcE2eOption(const char *chnName, const char *frameName, const CanE2EOption *option)
{
    return AddCalcE2eOption(chnName, frameName, option);
}

int wbSendCanFrameHasE2eExt(const char *chnName, const char *frameName, wb_uint8_t option, int rollingCounter)
{
    return SendCanFrameHasE2eExt(chnName, frameName, option, rollingCounter);
}

int wbSendCanDataHasE2eExt(const char *chnName, const char *frameName, wb_uint32_t canId, wb_uint8_t option, const wb_uint8_t *data, wb_uint32_t dataLen, int rollingCounter)
{
    return SendCanDataHasE2eExt(chnName, frameName, canId, option, data, dataLen, rollingCounter);
}

