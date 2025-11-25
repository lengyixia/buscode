#include "wizbus_basic.h"
#include "wizbus_error.h"
#include "SDev_Common.h"
#include <string>

int wbOpenChn(const wb_int8_t *portname, wb_uint16_t maxBuffer)
{
    return SDev_OpenChn(portname,maxBuffer);
}

int wbCloseChn(const wb_int8_t *chnName)
{
    return SDev_CloseChn(chnName);
}

int wbClearRecvFilter(const wb_int8_t *portname)
{
    return SDev_ClearRecvFilter(portname);
}

int wbSendMsg(const wb_int8_t *portname, wizbus::TxDataMessage* mess)
{
    return SDev_SendMsg(portname,mess);
}

int wbSetMsgRecvCallBack(const wb_int8_t *chnName, wizbus::FUNCTIONCALLBACK callback)
{
    return SDev_SetMsgRecvCallBack(chnName,callback);
}

int wbClearMsgRecvCallBack(const wb_int8_t *portname)
{
    return SDev_ClearMsgRecvCallBack(portname);
}

int wbGetLibVersion(wb_int8_t *version, wb_uint16_t length)
{
    return SDev_GetLibVersion(version,length);
}

int wbLibExit()
{
    return SDev_LibExit();
}

int wbClearRecvQueue(const wb_int8_t *portname)
{
    return SDev_ClearRecvQueue(portname);
}

#ifdef INIT_ON_LOAD_DLL
//测试:由于无法执行复杂操作，所以不能在此函数执行初始化和exit相关操作
//定义dll的入口和出口函数
#ifdef _WIN32
BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        // 当DLL被加载时执行
        break;
    case DLL_THREAD_ATTACH:
        // 当创建线程时执行
        break;
    case DLL_THREAD_DETACH:
        // 当线程结束时执行
        break;
    case DLL_PROCESS_DETACH:
        // 当DLL被卸载或进程终止时执行
        break;
    }
    return TRUE;
}
#else //linux
//动态库被加载时执行
__attribute__((constructor)) void lib_init() {
    //由用户调用init初始化
}

//动态库被卸载时执行
__attribute__((destructor)) void lib_cleanup() {
}

#endif
#endif

int wbLibInit()
{
    return SDev_LibInit();
}

int wbRecvMsg(const wb_int8_t *portname, wizbus::RxDataMessage *message, wb_uint32_t *realReadNum, wb_uint32_t maxWaitTime)
{
    return SDev_RecvMsg(portname,message,realReadNum,maxWaitTime);
}

int wbSetLogLevel(wb_uint8_t level,const char* logDir)
{
    return SDev_SetLogLevel(level,logDir);
}

int wbSetRecvFilter(const wb_int8_t *portname, const wbMessageFilter *filter)
{
    return SDev_SetRecvFilter(portname,filter);

}

int wbGetRecvFilter(const wb_int8_t *portname, wbMessageFilter *filter)
{
    return SDev_GetRecvFilter(portname,filter);
}

int wbCreateRecvHandle(WB_HANDLE *h, wb_uint16_t maxBuffer)
{
    return SDev_CreateRecvHandle(h,maxBuffer);
}

int wbDestroyRecvHandle(const WB_HANDLE handle)
{
    return SDev_DestroyRecvHandle(handle);
}

int wbBindChnToHandle(const WB_HANDLE handle, const wb_int8_t *portname)
{
    return SDev_BindChnToHandle(handle,portname);
}

int wbUnbindChnFromHandle(const WB_HANDLE handle, const wb_int8_t *portname)
{
    return SDev_UnbindChnFromHandle(handle,portname);

}

int wbBindFilterToHandle(const WB_HANDLE handle, PROTOCOL pt, const wbMessageFilter *filter)
{
    return SDev_BindFilterToHandle(handle,pt,filter);
}

int wbUnbindFilterFromHandle(const WB_HANDLE handle)
{
    return SDev_UnbindFilterFromHandle(handle);
}

int wbClearRecvQueueByHandle(const WB_HANDLE handle)
{
    return SDev_ClearRecvQueueByHandle(handle);
}

int wbSetRecvCallBackToHandle(const WB_HANDLE handle,
                            wizbus::FUNCTIONCALLBACK callback)
{
    return SDev_SetRecvCallBackToHandle(handle,callback);
}

int wbClearRecvCallBackFromHandle(const WB_HANDLE handle)
{
    return SDev_ClearRecvCallBackFromHandle(handle);
}

int wbRecvMsgByHandle(const WB_HANDLE handle,
                        wizbus::RxDataMessage* message, /*接收消息的数组*/
                        wb_uint32_t *bufferlen, /*接收数组长度*/
                        wb_uint32_t maxWaitTime /*最长等待时间，为0时读取10ms*/
                        )
{
  return SDev_RecvMsgByHandle(handle,message,bufferlen,maxWaitTime);
}



int wbGetProtocolByChnName(const wb_int8_t *chnName, wb_uint8_t *protocol)
{
    return SDev_GetProtocolByChnName(chnName,protocol);
}

int wbGetPortCommWithIengine(wb_uint16_t *port, wb_uint8_t *state)
{
    return SDev_GetPortCommWithSDevManager(port,state);
}

int wbSetChnsChangeCallBack(PortInfoCallBack callback)
{
    return SDev_SetChnsChangeCallBack(callback);
}

int wbClearChnsChangeCallBack()
{
    return SDev_ClearChnsChangeCallBack();
}

int setCommWithIengineStateCallBack(CommStateCallBack callback)
{
    return SDev_SetCommWithSDevManagerStateCallBack(callback);
}

int clearCommWithIengineStateCallBack()
{
    return SDev_ClearCommWithSDevManagerStateCallBack();
}

int wbDestroyAllRecvHandle()
{
    return SDev_DestroyAllRecvHandle();
}

int wbGetLastDeviceErrorCode(wb_uint8_t *errorH, wb_uint8_t *errorL)
{
    return SDev_GetLastDeviceErrorCode(errorH,errorL);
}


int wbSetRecvFilterParamit(const wb_int8_t *chnName,
                      wb_uint8_t direction,
                      wb_uint8_t filterType,
                      wb_uint8_t filterMode,
                      wizbus::MessageID *idList,
                      wb_uint32_t idLen,
                      wb_uint8_t protocol)
{
     return SDev_SetRecvFilterParamit(chnName,direction,filterType,filterMode,
                                     idList,idLen,protocol);
}

int wbSetFilterParaOfHandle(const WB_HANDLE handle, PROTOCOL pt, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, wizbus::MessageID *idList, wb_uint32_t idLen, wb_uint8_t protocol)
{
    return SDdev_SetFilterParaOfHandle(handle,pt,direction,filterType,filterMode,idList,idLen,protocol);
}

int wbEnableRecvByChn(const wb_int8_t *chnName, wb_int8_t value)
{
    return SDev_EnableRecvByChn(chnName,value);
}

int    wbEnableCycleMsgInHw(const wb_int8_t *portname,
                         wb_int16_t  index,
                         wb_uint8_t enable
                         )
{
    return SDev_EnableCycleMsgInHw(portname,index,enable);
}

int  wbSetCycleMsgInHw(const wb_int8_t *portname,
                         wb_int16_t  index,  //index
                         wb_uint16_t cycle,//消息周期，ms，flexray消息此参数无用
                         wb_uint16_t delay,//消息延迟，ms，flexray消息此参数无用
                         wizbus::TxDataMessage* message//消息内容
                         )
{
    return SDev_SetCycleMsgInHw(portname,index,cycle,delay,message);
}

int    wbDelCycleMsgInHw(const wb_int8_t *portname,
                         wb_int16_t  index
                         )
{
    return SDev_DelCycleMsgInHw(portname,index);
}

int    wbGetCycleMsgInHw(const wb_int8_t *portname,
                      wb_int16_t  index,  
                      wb_uint8_t* enable,
                      wb_uint16_t *cycle,
                      wb_uint16_t *delay,
                      wizbus::RxDataMessage* msg
                      )
{
    return SDev_GetCycleMsgInHw(portname,index,enable,cycle,delay,msg);
}


int wbGetMsgNumInRecvQueue(const wb_int8_t *chnName, wb_uint32_t *number)
{
    return SDev_GetMsgNumInRecvQueue(chnName,number);
}

int wbGetMsgNumInRecvQueueByHandle(const WB_HANDLE handle, wb_uint32_t *num)
{
    return SDev_GetMsgNumInRecvQueueByHandle(handle,num);
}



int wbSendChnSetCmdWaitResponse(const wb_int8_t *chnName, const wb_uint8_t *cmd, wb_uint32_t cmdLen, wb_uint8_t *resp, wb_uint32_t *respLen, wb_uint32_t maxWaitTime)
{
    return SDev_SendChnSetCmdWaitResponse(chnName,cmd,cmdLen,resp,respLen,maxWaitTime);
}

int wbSendChnSetCmd(const wb_int8_t *chnName, const wb_uint8_t *cmd, wb_uint32_t cmdLen)
{
    return SDev_SendChnSetCmd(chnName,cmd,cmdLen);
}

int wbSetCycleMsgInHw_2(const wb_int8_t *chnName, wb_int16_t index,
                        wb_uint16_t cycle, wb_uint16_t delay,
                        wizbus::MessageID id, wb_uint16_t dataLen,
                        wb_uint8_t *dataPtr, wizbus::OPTION option)
{
    return SDev_SetCycleMsgInHw_2(chnName,index,cycle,delay,id,dataLen,dataPtr,option);
}

int wbGetCycleMsgInHw_2(const wb_int8_t *portname, wb_int16_t index,
                        wb_uint8_t *enable, wb_uint16_t *cycle,
                        wb_uint16_t *delay, wizbus::MessageID *id,
                        wb_uint8_t *data, wb_uint16_t *dataLen,
                        wizbus::OPTION *option)
{
    return SDev_GetCycleMsgInHw_2(portname,index,enable,cycle,delay,id,data,dataLen,option);
}


#if defined(__WIN32__)

int wbCreatBlfLog(const wb_int8_t *filePath, BLF_FILE_HANDLE *fileHandle)
{
    return SDev_CreatBlfLog(filePath,fileHandle);
}



int wbWriteBlfLog(BLF_FILE_HANDLE fileHandle, const wizbus::RxDataMessage* msg, int chnIndex)
{
    return SDev_WriteBlfLog(fileHandle,msg,chnIndex);
}

int wbCloseBlfLog(BLF_FILE_HANDLE fileHandle)
{
    return SDev_CloseBlfLog(fileHandle);
}

int wbWriteBlfLogEx(BLF_FILE_HANDLE fileHandle,
                    wb_uint32_t id,
                    wb_uint8_t *data,
                    wb_uint16_t dataLen,
                    wb_uint64_t time,
                    wb_uint8_t isTx,
                    wb_uint16_t option,
                    wb_uint8_t protocol,
                    int chnIndex)
{
    return SDev_WriteBlfLogEx(fileHandle,id,data,dataLen,time,isTx,option,protocol,chnIndex);
}

#endif

int wbGetDeviceNameByChn(const wb_int8_t *ChnName, wb_int8_t *DevName, wb_uint8_t devNameLen)
{
    return SDev_GetDeviceNameByChn(ChnName,DevName,devNameLen);
}

int getDllPath(char *path, wb_uint16_t len)
{
    std::string apath=GetDynamicLibraryPath();
    if(apath.size()+1>=len)
        return ERR_NO_ENOUGH_SPACE;
    strcpy(path,apath.c_str());
    return SUCCESS;
}

bool wbGetChnOpenState(const wb_int8_t *chnName)
{
    return SDev_GetChnOpenState(chnName);
}

int wbLibInitAndStartIengine(const char *ienginePath, bool asWindService)
{

}

int encodeDataByRaw(wb_uint8_t *dest,
                    wb_uint32_t startBit,
                    wb_uint8_t bitSize,
                    wb_uint8_t isBigEndian,
                    wb_uint64_t rawValue)
{
    unsigned int size = bitSize;

    /* copy bits */
    if (isBigEndian) {
        /* start with MSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = size - 1;
        while(size > 0) {
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                dest[srcBit/8] |= (1<<(srcBit%8));
            } else {
                dest[srcBit/8] &= ~(1<<(srcBit%8));
            }

            /* calculate next position */
            if ((srcBit % 8) == 0) {
                srcBit += 15;
            } else {
                --srcBit;
            }
            --dstBit;
            --size;
        }
    } else {
        /* start with LSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = 0;
        while(size > 0) {
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                dest[srcBit/8] |= (1<<(srcBit%8));
            } else {
                dest[srcBit/8] &= ~(1<<(srcBit%8));
            }

            /* calculate next position */
            ++srcBit;
            ++dstBit;
            --size;
        }
    }

    return SUCCESS;
}

int encodeDataByPhy(wb_uint8_t *dest, wb_uint32_t startBit, wb_uint8_t bitSize, wb_uint8_t isBigEndian, double factor, double offset, double phy)
{
    if(factor<0.000000001&&factor>-0.000000001)
        return ERR_FUNCTION_WRONG_PARAMIT;
    wb_uint64_t raw=(phy-offset)/factor;
    return encodeDataByRaw(dest,startBit,bitSize,isBigEndian,raw);

}

int wbRecvMsgBlocked(const wb_int8_t *chnName, RxDataMessage *msg, wb_uint32_t *msgNum, wb_uint32_t maxWaitTime)
{
    std::string port(chnName);
    return Usermanager->readMessageBlocked(port,NOT_CERTAIN,msg,msgNum,maxWaitTime);
}

int wbRecvMsgBlockedByHandle(const WB_HANDLE handle, RxDataMessage *msg, wb_uint32_t *msgNum, wb_uint32_t maxWaitTime)
{
    return Usermanager->readMessageBlocked(handle,msg,msgNum,maxWaitTime);
}

void parseReturnCodeToString(int ret, CodeString str)
{
    switch ((FunctionReturnCode)ret) {
    case SUCCESS:
        sprintf(str, "SUCCESS");
        return;
    case NO_PORT_FOUND:
        sprintf(str, "NO_PORT_FOUND");
        return;
    case PORT_NOT_OPEN:
        sprintf(str, "PORT_NOT_OPEN");
         return;
    case NO_DEVICE_FOUND:
        sprintf(str, "NO_DEVICE_FOUND");
         return;
    case IENGINE_CONNECT_FAIL:
        sprintf(str, "IENGINE_CONNECT_FAIL");
         return;
    case NO_MESSAGE_RECIEVED:
        sprintf(str, "NO_MESSAGE_RECIEVED");
         return;
    case DEVICE_NOT_SUPORT:
        sprintf(str, "DEVICE_NOT_SUPORT");
         return;
    case LAUCH_IENGINE_FAIL:
        sprintf(str, "LAUCH_IENGINE_FAIL");
         return;
    case INIT_SPDLOG_FAIL:
        sprintf(str, "INIT_SPDLOG_FAIL");
         return;
    case NOT_ENOUGH_MSG_RECV_IN_TIME:
        sprintf(str, "NOT_ENOUGH_MSG_RECV_IN_TIME");
         return;
    case ERR_OPERATE_NOT_MATCH_PROTOCOL:
        sprintf(str, "ERR_OPERATE_NOT_MATCH_PROTOCOL");
         return;
    case ERR_FUNCTION_WRONG_PARAMIT:
        sprintf(str, "ERR_FUNCTION_WRONG_PARAMIT");
         return;
    case ERR_NO_ENOUGH_SPACE:
        sprintf(str, "ERR_NO_ENOUGH_SPACE");
         return;
    case ERR_NO_ENOUGH_MEMORY:
        sprintf(str, "ERR_NO_ENOUGH_MEMORY");
         return;
    case ERR_DEVICE_RESPONSE_TIMEOUT:
        sprintf(str, "ERR_DEVICE_RESPONSE_TIMEOUT");
         return;
    case ERR_DEVICE_EXEC_COMMAND_FAIL:
        sprintf(str, "ERR_DEVICE_EXEC_COMMAND_FAIL");
         return;
    case ERR_DEVICE_RESPONSE_INVALID:
        sprintf(str, "ERR_DEVICE_RESPONSE_INVALID");
         return;
    case ERR_PARA_NOT_CONFIGURED:
        sprintf(str, "ERR_PARA_NOT_CONFIGURED");
         return;
    case ERR_INVALID_HANDLE:
        sprintf(str, "ERR_INVALID_HANDLE");
         return;
    case ERR_TOO_MANY_HANDLE_CREATED:
        sprintf(str, "ERR_TOO_MANY_HANDLE_CREATED");
         return;
    case ERR_TOO_MANY_FR_MSG:
        sprintf(str, "ERR_TOO_MANY_FR_MSG");
         return;
    case ERR_BLF_CREATE_FAIL:
        sprintf(str, "ERR_BLF_CREATE_FAIL");
         return;
    case ERR_BLF_FRAME_TYPE:
        sprintf(str, "ERR_BLF_FRAME_TYPE");
         return;
    case ERR_BLF_WRITE_FRAME:
        sprintf(str, "ERR_BLF_WRITE_FRAME");
         return;
    case ERR_COMPRESSION_FAILED:
        sprintf(str, "ERR_COMPRESSION_FAILED");
         return;
    case ERR_DATA_DETRYPT_ERROR:
        sprintf(str, "ERR_DATA_DETRYPT_ERROR");
         return;
    case ERR_INDEX_NOT_SUPPORT:
        sprintf(str, "ERR_INDEX_NOT_SUPPORT");
         return;
    case NAME_NOT_FOUND_IN_DATABASE:
        sprintf(str, "NAME_NOT_FOUND_IN_DATABASE");
         return;
    case LOAD_DLL_ERROR:
        sprintf(str, "LOAD_DLL_ERROR");
         return;
    case GET_DLL_FUNC_ERROR:
        sprintf(str, "GET_DLL_FUNC_ERROR");
         return;
    case OPEN_DATABASE_FILE_FAIL:
        sprintf(str, "OPEN_DATABASE_FILE_FAIL");
         return;
    case DATABASE_NOT_LOADED:
        sprintf(str, "DATABASE_NOT_LOADED");
        return;
    case WRITE_FILE_FAIL:
        sprintf(str, "WRITE_FILE_FAIL");
        return;
    case DATABASE_PARSE_FAIL:
        sprintf(str, "DATABASE_PARSE_FAIL");
        return;
    case VALUE_OVER_RANGE:
        sprintf(str, "VALUE_OVER_RANGE");
        return;
    case DATABASE_ALREADY_LOADED:
        sprintf(str, "DATABASE_ALREADY_LOADED");
        return;
    case SIGNAL_NAME_NOT_FOUND:
        sprintf(str, "SIGNAL_NAME_NOT_FOUND");
        return;
    case SCHEDULE_NOT_FOUND:
        sprintf(str, "SCHEDULE_NOT_FOUND");
        return;
    case FRAME_E2E_OPTION_NOT_CONFIG:
        sprintf(str, "FRAME_E2E_OPTION_NOT_CONFIG");
        return;
    case FRAME_E2ESIG_NAME_NOT_FOUND:
        sprintf(str, "FRAME_E2ESIG_NAME_NOT_FOUND");
        return;
    case FIND_SIGS_TO_CAL_FAIL:
        sprintf(str, "FIND_SIGS_TO_CAL_FAIL");
        return;
    case FRAME_ROLLSIG_NAME_NOT_FOUND:
        sprintf(str, "FRAME_ROLLSIG_NAME_NOT_FOUND");
        return;
    case RECV_NRC78_OVER_TIMES:
        sprintf(str, "RECV_NRC78_OVER_TIMES");
        return;
    case RECV_Diag_RESP_OVERTIME:
        sprintf(str, "RECV_Diag_RESP_OVERTIME");
        return;
    default:
        break;
    }

    switch ((emErrorCode)ret)
    {
    case WB_FAIL:
        sprintf(str, "WB_FAIL");
        return;
    case WB_FRAME_LEN_TOO_LONG:
        sprintf(str, "WB_FRAME_LEN_TOO_LONG");
        return;
    case WB_FRAME_LEN_TOO_SMALL:
        sprintf(str, "WB_FRAME_LEN_TOO_SMALL");
        return;
    case WB_FRAME_WRONG_FORMAT:
        sprintf(str, "WB_FRAME_WRONG_FORMAT");
        return;
    case WB_FRAME_WRONG_SEQ_NUM:
        sprintf(str, "WB_FRAME_WRONG_SEQ_NUM");
        return;
    case WB_FRAME_WRONG_PRO_VER:
        sprintf(str, "WB_FRAME_WRONG_PRO_VER");
        return;
    case WB_FRAME_WRONG_PRO_ID:
        sprintf(str, "WB_FRAME_WRONG_PRO_ID");
        return;
    case GET_MSG_128_NULL:
        sprintf(str, "GET_MSG_128_NULL");
        return;
    case GET_MSG_512_NULL:
        sprintf(str, "GET_MSG_512_NULL");
        return;
    case GET_MSG_4096_NULL:
        sprintf(str, "GET_MSG_4096_NULL");
        return;
    case GET_MSG_CFG_NULL:
        sprintf(str, "GET_MSG_CFG_NULL");
        return;
    case WB_QUEUE_FULL:
        sprintf(str, "WB_QUEUE_FULL");
        return;
    case HOST_TX_QUEUE_FULL:
        sprintf(str, "HOST_TX_QUEUE_FULL");
        return;
    case HOST_RX_QUEUE_FULL:
        sprintf(str, "HOST_RX_QUEUE_FULL");
        return;
    case WB_HOST_TX_SW_BUF_FULL:
        sprintf(str, "WB_HOST_TX_SW_BUF_FULL");
        return;
    case MSG_WRONG_BUF_TYPE:
        sprintf(str, "MSG_WRONG_BUF_TYPE");
        return;
    case MSG_WRONG_OFFSET:
        sprintf(str, "MSG_WRONG_OFFSET");
        return;
    case APP_MEM_PUT_PTR_NULL:
        sprintf(str, "APP_MEM_PUT_PTR_NULL");
        return;
    case APP_MEM_PUT_WRONG_SIZE:
        sprintf(str, "APP_MEM_PUT_WRONG_SIZE");
        return;
    case CHANNEL_USB_IS_DISABLE:
        sprintf(str, "CHANNEL_USB_IS_DISABLE");
        return;
    case CHANNEL_LWIP_IS_DISABLE:
        sprintf(str, "CHANNEL_LWIP_IS_DISABLE");
        return;
    case PARAM_PTR_NULL:
        sprintf(str, "PARAM_PTR_NULL");
        return;
    case USER_CONFIG_SIZE_TOO_BIG:
        sprintf(str, "USER_CONFIG_SIZE_TOO_BIG");
        return;
    case CAN_TX_FIFO_NO_ROOM:
        sprintf(str, "CAN_TX_FIFO_NO_ROOM");
        return;
    case CAN_TX_AFTER_QUEUE_FULL:
        sprintf(str, "CAN_TX_AFTER_QUEUE_FULL");
        return;
    case CAN_SEND_FIFO_FAIL:
        sprintf(str, "CAN_SEND_FIFO_FAIL");
        return;
    case CAN_WRONG_LEN:
        sprintf(str, "CAN_WRONG_LEN");
        return;
    case CAN_WRONG_CAN_ID:
        sprintf(str, "CAN_WRONG_CAN_ID");
        return;
    case CAN_TX_AFTER_QUEUE_GET_MSG_NULL:
        sprintf(str, "CAN_TX_AFTER_QUEUE_GET_MSG_NULL");
        return;
    case CAN_SEND_HOST_TX_DATA_QUEUE_ERR:
        sprintf(str, "CAN_SEND_HOST_TX_DATA_QUEUE_ERR");
        return;
    case CAN_WRONG_BAUDRATE_ERROR:
        sprintf(str, "CAN_WRONG_BAUDRATE_ERROR");
        return;
    case CAN_WRONG_SAMPLEPOINT_ERROR:
        sprintf(str, "CAN_WRONG_SAMPLEPOINT_ERROR");
        return;
    case CAN_ACK_ERR:
        sprintf(str, "CAN_ACK_ERR");
        return;
    case CAN_BIT0_ERR:
        sprintf(str, "CAN_BIT0_ERR");
        return;
    case CAN_STUFF_ERR:
        sprintf(str, "CAN_STUFF_ERR");
        return;
    case CAN_FORM_ERR:
        sprintf(str, "CAN_FORM_ERR");
        return;
    case CAN_CRC_ERR:
        sprintf(str, "CAN_CRC_ERR");
        return;
    case CAN_FD_IS_NOT_ENABLE:
        sprintf(str, "CAN_FD_IS_NOT_ENABLE");
        return;
    case ISO_QUEUE_FULL:
        sprintf(str, "ISO_QUEUE_FULL");
        return;
    case DOCAN_RECV_NOT_MATCH:
        sprintf(str, "DOCAN_RECV_NOT_MATCH");
        return;
    case DOCAN_RECV_ERR:
        sprintf(str, "DOCAN_RECV_ERR");
        return;
    case DOCAN_RECV_WRONG_LEN:
        sprintf(str, "DOCAN_RECV_WRONG_LEN");
        return;
    case DOCAN_RECV_OVERFLOW:
        sprintf(str, "DOCAN_RECV_OVERFLOW");
        return;
    case DOCAN_RECV_WRONG_SN:
        sprintf(str, "DOCAN_RECV_WRONG_SN");
        return;
    case DOCAN_RECV_PARA:
        sprintf(str, "DOCAN_RECV_PARA");
        return;
    case DOCAN_RECV_TIMEOUT:
        sprintf(str, "DOCAN_RECV_TIMEOUT");
        return;
    case DOCAN_RC_NO_FC:
        sprintf(str, "DOCAN_RC_NO_FC");
        return;
    case DOCAN_RC_NOT_SEND:
        sprintf(str, "DOCAN_RC_NOT_SEND");
        return;
    case DOCAN_RC_NOT_CONFIG:
        sprintf(str, "DOCAN_RC_NOT_CONFIG");
        return;
    case DOCAN_RC_FUN_BUSY:
        sprintf(str, "DOCAN_RC_FUN_BUSY");
        return;
    case DOCAN_RC_TIMEOUT_BS:
        sprintf(str, "DOCAN_RC_TIMEOUT_BS");
        return;
    case DOCAN_RC_TIMEOUT_AR:
        sprintf(str, "DOCAN_RC_TIMEOUT_AR");
        return;
    case DOCAN_RC_UNKNOW_PDU:
        sprintf(str, "DOCAN_RC_UNKNOW_PDU");
        return;
    case DOCAN_RC_OVERFLOW:
        sprintf(str, "DOCAN_RC_OVERFLOW");
        return;
    case CAN_SW_FIFO_IS_FULL:
        sprintf(str, "CAN_SW_FIFO_IS_FULL");
        return;
    case CAN_WRONG_TX_BUF_NUMBER:
        sprintf(str, "CAN_WRONG_TX_BUF_NUMBER");
        return;
    case CAN_LOST_MSG:
        sprintf(str, "CAN_LOST_MSG");
        return;
    case CAN_TX_SW_FIFO_FULL:
        sprintf(str, "CAN_TX_SW_FIFO_FULL");
        return;
    case CAN_OTHER_ERR:
        sprintf(str, "CAN_OTHER_ERR");
        return;
    case USB_IS_NOT_INIT:
        sprintf(str, "USB_IS_NOT_INIT");
        return;
    case CAN_LOST_INTERRUPT:
        sprintf(str, "CAN_LOST_INTERRUPT");
        return;
    case CAN_DATA_BIT0_ERR:
        sprintf(str, "CAN_DATA_BIT0_ERR");
        return;
    case CAN_DATA_STUFF_ERR:
        sprintf(str, "CAN_DATA_STUFF_ERR");
        return;
    case CAN_DATA_FORM_ERR:
        sprintf(str, "CAN_DATA_FORM_ERR");
        return;
    case CAN_DATA_CRC_ERR:
        sprintf(str, "CAN_DATA_CRC_ERR");
        return;
    case CAN_RX_FIFO_IS_NULL:
        sprintf(str, "CAN_RX_FIFO_IS_NULL");
        return;
    case CAN_BUS_OFF_ERR:
        sprintf(str, "CAN_BUS_OFF_ERR");
        return;
    case HOST_IS_NOT_CONNECT:
        sprintf(str, "HOST_IS_NOT_CONNECT");
        return;
    case UPGRADE_MODEL_CHECK_ERR:
        sprintf(str, "UPGRADE_MODEL_CHECK_ERR");
        return;
    case UPGRADE_CUSTOMER_CHECK_ERR:
        sprintf(str, "UPGRADE_CUSTOMER_CHECK_ERR");
        return;
    case UPGRADE_DATE_ERR:
        sprintf(str, "UPGRADE_DATE_ERR");
        return;
    case UPGRADE_HANDSHAKE_ERR:
        sprintf(str, "UPGRADE_HANDSHAKE_ERR");
        return;
    case HOST_TX_BUF_IS_FULL:
        sprintf(str, "HOST_TX_BUF_IS_FULL");
        return;
    case HOST_TX_TIMEOUT:
        sprintf(str, "HOST_TX_TIMEOUT");
        return;
    case HOST_TX_SEND_FAIL:
        sprintf(str, "HOST_TX_SEND_FAIL");
        return;
    case LWIP_IS_NOT_INIT:
        sprintf(str, "LWIP_IS_NOT_INIT");
        return;
    case WB_ERROR_UNEXPECT:
        sprintf(str, "WB_ERROR_UNEXPECT");
        return;
    case PERIOD_MSG_INDEX_ERROR:
        sprintf(str, "PERIOD_MSG_INDEX_ERROR");
        return;
    case LIN_WORONG_VERSION:
        sprintf(str, "LIN_WORONG_VERSION");
        return;
    case LIN_WRONG_ID:
        sprintf(str, "LIN_WRONG_ID");
        return;
    case HOST_RX_PARAM_WRONG:
        sprintf(str, "HOST_RX_PARAM_WRONG");
        return;
    case LWIP_CLIENT_FROM_ERR:
        sprintf(str, "LWIP_CLIENT_FROM_ERR");
        return;
    case WB_FRAME_LEN_IS_ZERO:
        sprintf(str, "WB_FRAME_LEN_IS_ZERO");
        return;
    case LIN_WRONG_BAUDRATE:
        sprintf(str, "LIN_WRONG_BAUDRATE");
        return;
    case LIN_WRONG_SYNC:
        sprintf(str, "LIN_WRONG_SYNC");
        return;
    case LIN_GET_HEADER_TIMEOUT:
        sprintf(str, "LIN_GET_HEADER_TIMEOUT");
        return;
    case LIN_GET_WRONG_PID:
        sprintf(str, "LIN_GET_WRONG_PID");
        return;
    case LIN_WRONG_FRAME_FORMAT:
        sprintf(str, "LIN_WRONG_FRAME_FORMAT");
        return;
    case LIN_WRONG_CHECKSUM:
        sprintf(str, "LIN_WRONG_CHECKSUM");
        return;
    case LIN_NO_RESPONSE:
        sprintf(str, "LIN_NO_RESPONSE");
        return;
    case LIN_ID_MSG_NOT_CONFIG:
        sprintf(str, "LIN_ID_MSG_NOT_CONFIG");
        return;
    case CAN_QUEUE_FULL:
        sprintf(str, "CAN_QUEUE_FULL");
        return;
    case LIN_QUEUE_FULL:
        sprintf(str, "LIN_QUEUE_FULL");
        return;
    case CAN_SEND_TIMEOUT:
        sprintf(str, "CAN_SEND_TIMEOUT");
        return;
    case CAN_TXE_FL_ERR:
        sprintf(str, "CAN_TXE_FL_ERR");
        return;
    case CAN_RECV_ERR:
        sprintf(str, "CAN_RECV_ERR");
        return;
    case LIN_SEND_RESPONSE_ERROR:
        sprintf(str, "LIN_SEND_RESPONSE_ERROR");
        return;
    case DOLIN_TX_TIMEOUT_AS:
        sprintf(str, "DOLIN_TX_TIMEOUT_AS");
        return;
    case DOLIN_TX_TIMEOUT_CS:
        sprintf(str, "DOLIN_TX_TIMEOUT_CS");
        return;
    case DOLIN_RX_UNKNOW_FRAME_TYPE:
        sprintf(str, "DOLIN_RX_UNKNOW_FRAME_TYPE");
        return;
    case DOLIN_RX_WRONG_LEN:
        sprintf(str, "DOLIN_RX_WRONG_LEN");
        return;
    case DOLIN_RX_UNEXPECT_PDU:
        sprintf(str, "DOLIN_RX_UNEXPECT_PDU");
        return;
    case DOLIN_RX_WRONG_SN:
        sprintf(str, "DOLIN_RX_WRONG_SN");
        return;
    case DOLIN_RX_TIMEOUT_CR:
        sprintf(str, "DOLIN_RX_TIMEOUT_CR");
        return;
    case CAN_BUSLOAD_ERR:
        sprintf(str, "CAN_BUSLOAD_ERR");
        return;
    case LIN_STATIC_TABLE_FULL:
        sprintf(str, "LIN_STATIC_TABLE_FULL");
        return;
    case GET_MSG_1500_NULL:
        sprintf(str, "GET_MSG_1500_NULL");
        return;
    default:
        sprintf(str, "UNKNOWN_ERROR_CODE");
        return;
    }
}

void parseErrorCodeToString(emErrorCode code, CodeString str)
{
    parseReturnCodeToString(int(code),str);
}

int calcUdsKeyFromSeed(const char *dllPath, wb_uint8_t *seed, wb_uint16_t seedLen, wb_uint32_t accType, const char* variantData,wb_int32_t *calRet, wb_uint8_t *keyBuffer, wb_uint16_t keyBufferLen, wb_uint16_t *keyLen)
{
    string var=variantData?string(variantData):string();
    wbByteArray key(keyBuffer,keyBuffer+keyBufferLen);
    int ret= Usermanager->generateUDSkeyFromSeed(string(dllPath),wbByteArray(seed,seed+seedLen)
                                               ,accType,var,*calRet,key);
    *keyLen=key.size();
    memcpy(keyBuffer,key.data(),key.size());
    return ret;
}
