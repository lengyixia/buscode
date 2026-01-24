#include "wizbus_basic.h"
#include "Debus_Common.h"



int getDllPath(char *path, wb_uint16_t len)
{
    return getDebusDllPath(path,len);
}


int wbLibInit()
{
    return DebusLibInit();
}

int wbLibInitAndStartIengine(const char *ienginePath, bool asWinService)
{
    return DebusLibInitExt(ienginePath,asWinService);
}

int wbLibExit()
{
    return DebusLibExit();
}

int wbGetPortCommWithIengine(wb_uint16_t *port, wb_uint8_t *state)
{
    return GetPortCommWithDeBusManager(port,state);
}

int setCommWithIengineStateCallBack(CommStateCallBack cb)
{
    return SetCommWithDeBusManagerStateCallBack(cb);
}

int clearCommWithIengineStateCallBack()
{
    return ClearCommWithDeBusManagerStateCallBack();
}

int wbSetLogLevel(wb_uint8_t level, const char *logDir)
{
    return SetLogLevel(level,logDir);
}

int wbGetLibVersion(wb_int8_t *version, wb_uint16_t len)
{
    return GetLibVersion(version,len);
}

int wbGetLastDeviceErrorCode(wb_uint8_t *errorH, wb_uint8_t *errorL)
{
    return GetLastDeviceErrorCode(errorH,errorL);
}

int wbGetAvaliableChns(wb_int8_t *Chns, wb_uint16_t len)
{
    return GetAvaliableChns(Chns,len);
}

int wbGetDeviceNameByChn(const wb_int8_t *ChnName, wb_int8_t *DevName, wb_uint8_t devNameLen)
{
    return GetDeviceNameByChn(ChnName,DevName,devNameLen);
}

int wbSetChnsChangeCallBack(PortInfoCallBack callback)
{
    return SetChnsChangeCallBack(callback);
}

int wbClearChnsChangeCallBack()
{
    return ClearChnsChangeCallBack();
}

int wbGetProtocolByChnName(const wb_int8_t *chnName, wb_uint8_t *protocol)
{
    return GetProtocolByChnName(chnName,protocol);
}

int wbOpenChn(const wb_int8_t *chnName, wb_uint16_t rxQueueSize)
{
    return OpenChn(chnName,rxQueueSize);
}

bool wbGetChnOpenState(const wb_int8_t *chnName)
{
    return GetChnOpenState(chnName);
}

int wbEnableRecvByChn(const wb_int8_t *chnName, wb_int8_t enable)
{
    return EnableRecvByChn(chnName,enable);
}

int wbCloseChn(const wb_int8_t *chnName)
{
    return CloseChn(chnName);
}

int wbSendChnSetCmd(const wb_int8_t *chnName, const wb_uint8_t *cmd, wb_uint32_t cmdLen)
{
    return SendChnSetCmd(chnName,cmd,cmdLen);
}

int wbSendChnSetCmdWaitResponse(const wb_int8_t *chnName, const wb_uint8_t *cmd, wb_uint32_t cmdLen, wb_uint8_t *resp, wb_uint32_t *respLen, wb_uint32_t maxWaitTime)
{
    return SendChnSetCmdWaitResponse(chnName,cmd,cmdLen,resp,respLen,maxWaitTime);
}

int wbSetCycleMsgInHw(const wb_int8_t *chnName, wb_int16_t index, wb_uint16_t cycle, wb_uint16_t delay, TxDataMessage *message)
{
    return SetCycleMsgInHw(chnName,index,cycle,delay,message);
}

int wbSetCycleMsgInHw_2(const wb_int8_t *chnName, wb_int16_t index, wb_uint16_t cycle, wb_uint16_t delay, MessageID id, wb_uint16_t dataLen, wb_uint8_t *dataPtr, OPTION option)
{
    return SetCycleMsgInHw_2(chnName, index, cycle,delay, id, dataLen, dataPtr, option);
}

int wbEnableCycleMsgInHw(const wb_int8_t *chnName, wb_int16_t index, wb_uint8_t enable)
{
    return EnableCycleMsgInHw(chnName,index,enable);
}

int wbDelCycleMsgInHw(const wb_int8_t *chnName, wb_int16_t index)
{
    return DelCycleMsgInHw(chnName,index);
}

int wbGetCycleMsgInHw(const wb_int8_t *portname, wb_int16_t index, wb_uint8_t *enable, wb_uint16_t *cycle, wb_uint16_t *delay, RxDataMessage *msg)
{
    return GetCycleMsgInHw(portname,index,enable,cycle,delay,msg);
}

int wbGetCycleMsgInHw_2(const wb_int8_t *portname, wb_int16_t index, wb_uint8_t *enable, wb_uint16_t *cycle, wb_uint16_t *delay, MessageID *id, wb_uint8_t *data, wb_uint16_t *dataLen, OPTION *option)
{
    return GetCycleMsgInHw_2(portname, index, enable, cycle, delay, id, data, dataLen, option);
}

int wbSetRecvFilter(const wb_int8_t *chnName, const tagMessageFilter *filter)
{
    return SetRecvFilter(chnName,filter);
}

int wbSetRecvFilterInHw(const wb_int8_t *chnName, const tagMessageFilter *filter)
{
    return 0;
}

int wbSetRecvFilterParamit(const wb_int8_t *chnName, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *idList, wb_uint32_t idLen, wb_uint8_t protocol)
{
    return SetRecvFilterParamit(chnName,direction,filterType,filterMode,idList,idLen,protocol);
}

int wbGetRecvFilter(const wb_int8_t *chnName, tagMessageFilter *filter)
{
    return GetRecvFilter(chnName,filter);
}

int wbClearRecvFilter(const wb_int8_t *chnName)
{
    return ClearRecvFilter(chnName);
}

int wbGetMsgNumInRecvQueue(const wb_int8_t *chnName, wb_uint32_t *number)
{
    return GetMsgNumInRecvQueue(chnName,number);
}

int wbClearRecvQueue(const wb_int8_t *chnName)
{
    return ClearRecvQueue(chnName);
}

int wbSendMsg(const wb_int8_t *chnName, TxDataMessage *msg)
{
    return SendMsg(chnName,msg);
}

int wbRecvMsg(const wb_int8_t *chnName, RxDataMessage *msg, wb_uint32_t *msgNum, wb_uint32_t maxWaitTime)
{
    return RecvMsg(chnName,msg,msgNum,maxWaitTime);
}

int wbRecvMsgBlocked(const wb_int8_t *chnName, RxDataMessage *msg, wb_uint32_t *msgNum, wb_uint32_t maxWaitTime)
{
    return RecvMsgBlocked(chnName,msg,msgNum,maxWaitTime);
}

int wbSetMsgRecvCallBack(const wb_int8_t *chnName, FUNCTIONCALLBACK callback)
{
    return SetMsgRecvCallBack(chnName,callback);
}

int wbClearMsgRecvCallBack(const wb_int8_t *chnName)
{
    return ClearMsgRecvCallBack(chnName);
}

int wbCreateRecvHandle(WB_HANDLE *recvHandle, wb_uint16_t rxQueueSize)
{
    return CreateRecvHandle(recvHandle,rxQueueSize);
}

int wbDestroyRecvHandle(const WB_HANDLE handle)
{
    return DestroyRecvHandle(handle);
}

int wbDestroyAllRecvHandle()
{
    return DestroyAllRecvHandle();
}

int wbBindChnToHandle(const WB_HANDLE handle, const wb_int8_t *chnName)
{
    return BindChnToHandle(handle,chnName);
}

int wbUnbindChnFromHandle(const WB_HANDLE handle, const wb_int8_t *chnName)
{
    return UnbindChnFromHandle(handle,chnName);
}

int wbBindFilterToHandle(const WB_HANDLE handle, PROTOCOL_T p, const wbMessageFilter *filter)
{
    return BindFilterToHandle(handle,p,filter);
}

int wbSetFilterParaOfHandle(const WB_HANDLE handle, PROTOCOL_T p, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *idList, wb_uint32_t idLen, wb_uint8_t protocol)
{
    return SetFilterParaOfHandle(handle,p,direction,filterType,filterMode, idList,idLen, protocol);
}

int wbUnbindFilterFromHandle(const WB_HANDLE handle)
{
    return UnbindFilterFromHandle(handle);
}

int wbGetMsgNumInRecvQueueByHandle(const WB_HANDLE handle, wb_uint32_t *num)
{
    return GetMsgNumInRecvQueueByHandle(handle, num);
}

int wbClearRecvQueueByHandle(const WB_HANDLE handle)
{
    return ClearRecvQueueByHandle(handle);
}

int wbSetRecvCallBackToHandle(const WB_HANDLE handle, FUNCTIONCALLBACK callback)
{
    return SetRecvCallBackToHandle(handle, callback);
}

int wbClearRecvCallBackFromHandle(const WB_HANDLE handle)
{
    return ClearRecvCallBackFromHandle(handle);
}

int wbRecvMsgByHandle(const WB_HANDLE handle, RxDataMessage *msg, wb_uint32_t *msgNum, wb_uint32_t maxWaitTime)
{
    return RecvMsgByHandle(handle, msg, msgNum, maxWaitTime);
}

int wbRecvMsgBlockedByHandle(const WB_HANDLE handle, RxDataMessage *msg, wb_uint32_t *msgNum, wb_uint32_t maxWaitTime)
{
    return RecvMsgBlockedByHandle(handle, msg, msgNum, maxWaitTime);
}

#ifdef _WIN32
int wbCreatBlfLog(const wb_int8_t *filePath, BLF_FILE_HANDLE *fileHandle)
{
    return CreatBlfLog(filePath, fileHandle);
}

int wbWriteBlfLog(BLF_FILE_HANDLE fileHandle, const RxDataMessage *msg, int chnIndex)
{
    return WriteBlfLog(fileHandle, msg, chnIndex);
}

int wbWriteBlfLogEx(BLF_FILE_HANDLE fileHandle, wb_uint32_t id, wb_uint8_t *data, wb_uint16_t dataLen, wb_uint64_t time, wb_uint8_t isTx, wb_uint16_t option, wb_uint8_t protocol, int chnIndex)
{
    return WriteBlfLogEx(fileHandle, id, data, dataLen, time, isTx, option, protocol, chnIndex);
}

int wbCloseBlfLog(BLF_FILE_HANDLE fileHandle)
{
    return CloseBlfLog(fileHandle);
}
#endif
