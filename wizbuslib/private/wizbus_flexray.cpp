#include "wizbus_flexray.h"
#include <list>
#include <string>
#include "wizbus_error.h"
#include "usermanager.h"
#include "icommunication.h"
#include "wizbusfrfibex.h"

static int sendFrSetCommandCheckOk(const std::string &portname,const wbByteArray& command,bool isDiagnose)
{
    wbByteArray response;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,command,isDiagnose,response,MAX_RESPONSE_TIME);
    if(ret)
        return ret;
    if(response.size()<13)
        return ERR_DEVICE_RESPONSE_INVALID;
    wbByteArray errcode(response.end()-10,response.end()-8);
    if(errcode.at(1)!=0)//命令执行错误
    {
        Usermanager->setLastErrorCode(errcode);
        return ERR_DEVICE_EXEC_COMMAND_FAIL;
    }
    return SUCCESS;
}


int wbGetAvaliableFrChns(wb_int8_t *portinfo, wb_uint16_t len)
{
    std::list<std::string> list;
    auto ret=CommInstance->getAllPorts(WizbusFLEXRAY,list);
    if(SUCCESS!=ret)
        return ret;
    std::string str;
    for(auto& s:list)
    {
        if(!str.empty())
            str.push_back(',');
        str.append(s);
    }
    if(len<str.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(portinfo,str.c_str(),len);
    return SUCCESS;
}

int wbOpenFrChn(const wb_int8_t *portname, wb_uint16_t buffersize)
{

    std::string port(portname);
    if(Usermanager->isPortOpen(port))
        return SUCCESS;
    if(!CommInstance->isPortNameValid(port))
        return NO_PORT_FOUND;
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->OpenPort(port,buffersize);
}

int wbEnableRecvByFrChn(const wb_int8_t *chnName, wb_int8_t enable)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->setEnablePolling(port,enable);
}

int wbCloseFrChn(const wb_int8_t *portname)
{
    std::string port(portname);
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->ClosePort(port);
}

int wbSetFrControllerState(const wb_int8_t *chnName, wb_int8_t state)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x01};
    arr.emplace_back(state);

    return sendFrSetCommandCheckOk(port,arr,false);
}

int wbSendFrMsg(const wb_int8_t *portname, wb_uint8_t option, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition, wb_uint8_t *data, wb_uint8_t datalen)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    TxDataMessage txmess;
    txmess.m_Id.flexrayId.slotId=slotid;
    txmess.m_Id.flexrayId.offset=offset;
    txmess.m_Id.flexrayId.repetition=repetition;
    txmess.data=data;
    txmess.dataLen=datalen;
    txmess.option.FrOption.frOption=option;
    return Usermanager->sendMessage(port,&txmess,false);
}

static void analysisFrdata(FrRecvCallBack callback,PRxMsg&& messag)
{
    wb_uint8_t ff=0;
    ff=messag->option.CanOption.option;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.moduleName<<8|messag->m_errCode.errCode;
    callback(ff,messag->m_Id.flexrayId.slotId,messag->m_Id.flexrayId.offset,messag->m_Id.flexrayId.repetition,messag->option.FrOption.cycleCount,messag->dataLeng,messag->data
             ,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

int wbSetFrRecvCallBack(const wb_int8_t *portname, FrRecvCallBack cb)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    auto func=std::bind(analysisFrdata,cb,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,func);
}

int wbEnableFrTimeTriggerMsg(const wb_int8_t *portname, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition, wb_uint8_t enable)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int idex=-1;
    int ret=Usermanager->getFrMsgIndex(port,id,idex);
    if(ret)
        return ret;
    if(idex==-1)
        return  ERR_TOO_MANY_FR_MSG;
    wbByteArray cmd{0x10};
    //flexray设定的index字段
    cmd.emplace_back(0x01);
    cmd.emplace_back(idex);

    //counter 字段
    cmd.emplace_back(0);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(enable?0x00:0x01);//操作编码
    return Usermanager->sendChnSetCommand(portname,cmd,false);
}

int wbRecvFrMsg(const wb_int8_t *portname,
                     wb_uint8_t *option,
                     wb_uint16_t *id,
                     wb_uint8_t *offset,
                     wb_uint8_t *repetition,
                     wb_uint8_t* cycleCount, //flexray消息的cycle count
                     wb_uint8_t *dataptr,
                     wb_uint8_t *readDataLen,
                     wb_uint64_t *timeinfo,
                     wb_uint16_t *errcode,
                     wb_int8_t*   msgName , //用户至少分配120字节的数组
                     wb_uint32_t maxWaitTime)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    RxDataMessage rxMess;
    memset(&rxMess,0,sizeof(RxDataMessage));
    wb_uint16_t leng=1;
    int ret=Usermanager->readMessage(port,&rxMess,&leng,maxWaitTime);
    if(ret)
        return ret;
    if((*readDataLen)<rxMess.dataLeng)
    {
        return ERR_NO_ENOUGH_SPACE;
    }
    wb_uint8_t ff=0;
    ff=rxMess.option.FrOption.frOption;
    rxMess.isTx?SET_BIT(ff,0):ff;
    *option=ff;
    * id=rxMess.m_Id.flexrayId.slotId;
    * offset=rxMess.m_Id.flexrayId.offset;
    * repetition=rxMess.m_Id.flexrayId.repetition;
    * cycleCount=rxMess.option.FrOption.cycleCount;
    memcpy(dataptr,rxMess.data,rxMess.dataLeng);
    * readDataLen=rxMess.dataLeng;
    memcpy(timeinfo,&rxMess.m_timestamp,sizeof(wb_uint64_t));
    *errcode=rxMess.m_errCode.moduleName<<8|rxMess.m_errCode.errCode;
    strcpy(msgName,rxMess.frameName);
    return SUCCESS;
}

int wbClearFrRecvQueue(const wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearRxMessageBuffer(port);
}

int wbClearFrReadCallBack(const wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearRxMessageCallBack(port);
}

int wbSetFrRecvFilter(const wb_int8_t *chnName, const wbMessageFilter *filter)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->addmessageFilter(port,filter);
}

int wbSetFrRecvFilterParamit(const wb_int8_t *chnName, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *filterPara1, wb_uint32_t filterPara2, wb_uint8_t protocol)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protoocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbMessageFilter filter;
    filter.directionFilter=direction;
    filter.filterType=filterType;
    filter.filterMode=filterMode;
    filter.idList=filterPara1;
    filter.idLeng=filterPara2;
    filter.protocol=protocol;
    return Usermanager->addmessageFilter(port,&filter);
}

int wbGetFrRecvFilter(const wb_int8_t *chnName, wbMessageFilter *filter)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protoocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->getmessageFilter(port,filter);
}

int wbClearFrRecvFilter(const wb_int8_t *chnName)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protoocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearMessageFilter(port);
}

int wbCreateFrRecvHandle(WB_HANDLE *phandle, wb_uint16_t bufferSize)
{
    return Usermanager->creatRecvHandel(phandle,bufferSize);
}

int wbDestroyFrRecvHandle(WB_HANDLE handle)
{
    Usermanager->removeRecvHandle(handle);
    return SUCCESS;
}

int wbBindChnToFrHandle(const WB_HANDLE handle, const wb_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->addListenPort(handle,port);
}

int wbUnbindChnFromFrHandle(const WB_HANDLE handle, const wb_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->removeListenPort(handle,port);
}

int wbBindFilterToFrHandle(const WB_HANDLE handle, const wbMessageFilter *filter)
{
    return Usermanager->setHandleMessageFilter(handle,WizbusFLEXRAY,filter);
}

int wbSetFilterParaOfFrHandle(const WB_HANDLE handle,
                                wb_uint8_t direction,
                                wb_uint8_t filterType,
                                wb_uint8_t filterMode,
                                MessageID *filterPara1,
                                wb_uint32_t filterPara2,
                                wb_uint8_t protocol)
{
    wbMessageFilter filter;
    filter.directionFilter=direction;
    filter.filterType=filterType;
    filter.filterMode=filterMode;
    filter.idList=filterPara1;
    filter.idLeng=filterPara2;
    filter.protocol=protocol;
    return Usermanager->setHandleMessageFilter(handle,WizbusFLEXRAY,&filter);
}

int wbUnbindFilterFromFrHandle(const WB_HANDLE handle)
{
    return Usermanager->clearHandleMessageFilter(handle);
}

int wbClearRecvQueueByFrHandle(const WB_HANDLE handle)
{
    return Usermanager->clearHandleRxBuffer(handle);
}

int wbSetRecvCallBackToFrHandle(const WB_HANDLE handle, FrRecvCallBack callback)
{
    auto func=std::bind(analysisFrdata,callback,std::placeholders::_1);
    return Usermanager->setHandleRxCallBack(handle,func);
}

int wbClearRecvCallBackFromFrHandle(const WB_HANDLE handle)
{
    return Usermanager->clearHandleRxCallBack(handle);
}

int wbRecvMsgByFrHandle(const WB_HANDLE handle,
                            wb_uint8_t *option,
                            wb_uint16_t *id,
                            wb_uint8_t *offset,
                            wb_uint8_t *repetition,
                            wb_uint8_t* cycleCount, //flexray消息cyclecount
                            wb_uint8_t *dataptr,
                            wb_uint8_t *readDataLen,
                            wb_uint64_t *timeinfo,
                            wb_uint16_t* errcode , //错误码
                            wb_int8_t msgName[120],   // 此消息的端口名
                            wb_int8_t chnName[20],   // 此消息的端口名
                            wb_uint32_t maxWaitTime //最长读取时间 ms
                            )
{
    RxDataMessage rxMess;
    wb_uint16_t leng=1;
    int ret=Usermanager->readMessage(handle,&rxMess,&leng,maxWaitTime);
    if(ret)
        return ret;
    if(*readDataLen<rxMess.dataLeng)
        return ERR_NO_ENOUGH_SPACE;
    wb_uint8_t ff=0;
    ff=rxMess.option.FrOption.frOption;
    rxMess.isTx?SET_BIT(ff,0):ff;
    *option=ff;
    * id=rxMess.m_Id.flexrayId.slotId;
    * offset=rxMess.m_Id.flexrayId.offset;
    * repetition=rxMess.m_Id.flexrayId.repetition;
    * cycleCount=rxMess.option.FrOption.cycleCount;

    memcpy(dataptr,rxMess.data,rxMess.dataLeng);
    * readDataLen=rxMess.dataLeng;

    memcpy(timeinfo,&rxMess.m_timestamp,sizeof(wb_uint64_t));
    *errcode=rxMess.m_errCode.moduleName<<8|rxMess.m_errCode.errCode;
    strncpy(chnName,rxMess.chnName,MAX_PORTNAME_LEN);
    strcpy(msgName,rxMess.frameName);
    return SUCCESS;
}

int wbSetFrTimeTriggerMsg(const wb_int8_t *chnName, wb_uint8_t option, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition, wb_uint8_t *data, wb_uint8_t datalen)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protoocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int idex=-1;
    int ret=Usermanager->requestFrMsgIndex(port,id,idex,false);
    if(ret)
        return ret;
    if(idex==-1)
        return  ERR_TOO_MANY_FR_MSG;
    wbByteArray cmd{0x10};
    //flexray设定的index字段
    cmd.emplace_back(0x01);
    cmd.emplace_back(idex);

    //counter 字段
    cmd.emplace_back(0);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(0x00);//操作编码

    // [4]:
    //- bit7: Reserved
    //- bit6: Payload Preamble Indicator
    //- bit5: Null Frame Indicator: 0: Null Frame; 1: Data Frame; ref: FR spec V2.1 4.2.3
    //- bit4: Sync Frame Indicator
    //- bit3: Startup Frame Indicator
    //- [2..0]: Frame_ID[10:8]

    char op=0;
    SET_BIT(op,5);
    op|=((slotid>>8)&0x03);
    cmd.emplace_back(op);
    // BYTE5[5]: Frame_ID[ 7:0]
    cmd.emplace_back(slotid);
    // BYTE[6]:
    // - [7..3]: Reserved
    //- bit2: Tx Flag: 0: Event Triggered, 1: Time Triggered
    //- bit1: Channel A
    //- bit0: Channel B
    char fg=0;
    SET_BIT(fg,2);
    SET_BIT(fg,1);
    cmd.emplace_back(fg);
    // BYTE[7]: Base Cycle
    cmd.emplace_back(offset);
    // BYTE[8]: Repetition
    cmd.emplace_back(repetition);

    //BYTE[9-N]:数据
    cmd.insert(cmd.end(),data,data+datalen);
    return Usermanager->sendChnSetCommand(port,cmd,false);
}

int wbDelFrTimeTriggerMsg(const wb_int8_t *chnName, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protoocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int idex=-1;
    int ret=Usermanager->requestFrMsgIndex(port,id,idex,false);
    if(ret)
        return ret;
    if(idex==-1)
        return  ERR_TOO_MANY_FR_MSG;
    wbByteArray cmd{0x10};
    //flexray设定的index字段
    cmd.emplace_back(0x01);
    cmd.emplace_back(idex);

    //counter 字段
    cmd.emplace_back(0);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(0x10);//操作编码
    return Usermanager->sendChnSetCommand(port,cmd,false);
}

int wbDelAllFrTimeTriggerMsg(const wb_int8_t *chnName)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protoocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;

    wbByteArray cmd{0x10};
    //flexray设定的index字段
    cmd.emplace_back(0x01);
    cmd.emplace_back(0x00);

    //counter 字段
    cmd.emplace_back(0);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(0x30);//操作编码
    return Usermanager->sendChnSetCommand(port,cmd,false);
}

int wbLoadFibexFile(const char *chnName, const char *fibexPath)
{
    if(!CommInstance->isPortNameValid(chnName))
        return NO_PORT_FOUND;
    typedef int(*FUNC)(const char*,const char*);

    FUNC func=(FUNC)Usermanager->getFibexFuncAddr("LoadFibexFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,fibexPath);
    if(ret)
        return ret;

    typedef int(*FUNC2)(const char*,std::function<void (int,wizbus::MessageID &,std::string &)>& func);
    FUNC2 fun2=(FUNC2)Usermanager->getFibexFuncAddr("getChnCalcIdFunc");
    std::function<void (int,wizbus::MessageID &id,std::string &framename)> funccallback=nullptr;
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    ret=fun2(chnName,funccallback);
    if(ret==SUCCESS)
        Usermanager->registerFrIdCalcFunc(chnName,funccallback);
    return ret;
}

int wbUnloadFibexFile(const char *chnName)
{
    typedef int(*FUNC)(const char*);
    FUNC func=(FUNC)Usermanager->getFibexFuncAddr("UnloadFibexFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    Usermanager->delFrIdCalcFunc(chnName);
    int ret=func(chnName);
    return ret;
}

int wbGetFibexEcuList(const char *chnName, char *ecuName, wb_uint16_t length)
{
    typedef int(*FUNC)(const char*,char*,wb_uint16_t);
    FUNC func=(FUNC)Usermanager->getFibexFuncAddr("GetFibexEcuList");
    if(!func)
        return GET_DLL_FUNC_ERROR;

   return  func(chnName,ecuName,length);
}

int wbExportEcuParaToFile(const char *chnName, const char *ecuName, const char *filePath)
{
    typedef int(*FUNC)(const char*,const char*,const char*);
    FUNC func=(FUNC)Usermanager->getFibexFuncAddr("ExportEcuParaToFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;

    return  func(chnName,ecuName,filePath);
}

int wbImportEcuParaFromFile(const char *chnName, const char *filePath)
{
    typedef int(*FUNC)(const char*,const char*);
    FUNC func=(FUNC)Usermanager->getFibexFuncAddr("ImportEcuParaFromFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;

    return  func(chnName,filePath);
}
int   wbSetFrProtocolPara( const char *chnName,
                        const char* ecuName,
                        wb_uint8_t toSlave //0：设定主机参数，1：设定从机参数
                        )
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protoocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    typedef int(*FUNC)(const char*,const char*,wb_uint8_t,std::vector<wbByteArray>&);
    FUNC func=(FUNC)Usermanager->getFibexFuncAddr("mkSetFrProtocolParaCmd");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    std::vector<wbByteArray> cmdlist;
    int ret=  func(chnName,ecuName,toSlave,cmdlist);
    if(!ret)
    {
        for(auto& cmd:cmdlist)
        {
           ret= Usermanager->sendChnSetCommand(port,cmd,false);
           if(ret)
               return ret;
        }
    }

    //set ecu name
    wbByteArray nm;
    if(toSlave)
    {
        nm.emplace_back(0xEE);
        nm.emplace_back(0xe4);
    }
    nm.emplace_back(0x13);
    nm.insert(nm.end(),ecuName,ecuName+strlen(ecuName)+1);
    nm.emplace_back(0x01);
    ret=Usermanager->sendChnSetCommand(port,nm,false);
    return ret;

}

int wbChangeFrSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_int64_t rawValue)
{
    typedef int(*FUNC)(const char*,const char*,const char*,wb_int64_t);
    FUNC func=(FUNC)Usermanager->getFibexFuncAddr("ChangeFrSignalRawValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawValue);
    if(!ret)
    {
     MessageID id;
     typedef int(*FUNC2)(const char*,const char*,MessageID&);
     FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("getMsgIdByName");
     if(!fun2)
         return GET_DLL_FUNC_ERROR;
     ret=fun2(chnName,frameName,id);
     if(!ret)
     {
         int index=-1;
         ret=Usermanager->getFrMsgIndex(chnName,id,index);
         if(!ret&&index!=-1){
             typedef int(*FUNC3)(const char*,const char*,int,std::vector<wbByteArray>&);
             FUNC3 fun3= (FUNC3)Usermanager->getFibexFuncAddr("mkStartSendFrFrameCmd");
             if(fun3)
             {
                 std::vector<wbByteArray> cmdList;
                 ret=fun3(chnName,frameName,index,cmdList);

                 for(auto& cmd:cmdList)
                 {
                     ret=Usermanager->sendChnSetCommand(chnName,cmd,false);
                     if(ret)
                         return ret;
                 }
             }
         }
     }
    }
    return ret;
}

int wbChangeFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    typedef int(*FUNC)(const char*,const char*,const char*,double);
    FUNC func=(FUNC)Usermanager->getFibexFuncAddr("ChangeFrSignalPhyValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,phyNalue);
    if(!ret)
    {
        MessageID id;
        typedef int(*FUNC2)(const char*,const char*,MessageID&);
        FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("getMsgIdByName");
        if(!fun2)
            return GET_DLL_FUNC_ERROR;
        ret=fun2(chnName,frameName,id);
        if(!ret)
        {
            int index=-1;
            ret=Usermanager->getFrMsgIndex(chnName,id,index);
            if(!ret&&index!=-1){
                typedef int(*FUNC3)(const char*,const char*,int,std::vector<wbByteArray>&);
                FUNC3 fun3= (FUNC3)Usermanager->getFibexFuncAddr("mkStartSendFrFrameCmd");
                if(fun3)
                {
                    std::vector<wbByteArray> cmdList;
                    ret=fun3(chnName,frameName,index,cmdList);

                    for(auto& cmd:cmdList)
                    {
                        ret=Usermanager->sendChnSetCommand(chnName,cmd,false);
                        if(ret)
                            return ret;
                    }
                }
            }
        }
    }
    return ret;
}

int wbStartSendFrFrame(const char *chnName, const char *frameName)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protoocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    MessageID id;
    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("getMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    int ret=fun2(chnName,frameName,id);
    if(!ret)
    {
        int index=-1;
        ret=Usermanager->requestFrMsgIndex(port,id,index);
        if(!ret&&index!=-1){
            typedef int(*FUNC3)(const char*,const char*,int,std::vector<wbByteArray>&);
            FUNC3 fun3= (FUNC3)Usermanager->getFibexFuncAddr("mkStartSendFrFrameCmd");
            if(fun3)
            {
                std::vector<wbByteArray> cmdList;
                fun3(chnName,frameName,index,cmdList);
                for(auto& cmd:cmdList)
                {
                    ret=Usermanager->sendChnSetCommand(port,cmd,false);
                    if(ret)
                        return ret;
                }
            }
        }
    }
    return ret;
}

int wbStopSendFrFrame(const char *chnName, const char *frameName)
{
    MessageID id;
    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("getMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    int ret=fun2(chnName,frameName,id);
    if(!ret)
    {
        ret=wbEnableFrTimeTriggerMsg(chnName,id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition,false);
    }
    return ret;
}

int wbSaveFrFrameToDevice(const char *chnName, const char *frameName)
{
    MessageID id;
    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("getMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    int ret=fun2(chnName,frameName,id);
    if(!ret)
    {
        ret=wbSaveFrTimeTriggerMsg(chnName,id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition);
    }
    return ret;
}

int wbSaveFrTimeTriggerMsg(const wb_int8_t *chnName, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protoocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray cmd{0x10};
    //flexray设定的index字段
    cmd.emplace_back(0x01);
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int index=-1;
    int ret=Usermanager->getFrMsgIndex(port,id,index);
    if(!ret)
        return ret;
    if(index==-1)
        return ERR_PARA_NOT_CONFIGURED;
    cmd.emplace_back(index);

    //counter 字段
    cmd.emplace_back(0);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(0xA0);//操作编码
    return Usermanager->sendChnSetCommand(port,cmd,false);
}

int  wbDelFrFrameFromDevice(const char* chnName,
                           const char *frameName)
{

    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("getMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
     MessageID id;
    int ret=fun2(chnName,frameName,id);
    if(!ret)
    {
        ret=wbDelFrTimeTriggerMsg(chnName,id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition);
    }
    return ret;
}

int  wbGetFrSignalRawValue(const char* chnName,
                          const char *frameName,
                          const char *signalName,
                          wb_uint64_t* rawValue)
{
    typedef int(*FUNC2)(const char*,const char*,const char*,wb_uint64_t*);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("GetFrSignalRawValue");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,frameName,signalName,rawValue);

}

int wbGetFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    typedef int(*FUNC2)(const char*,const char*,const char*,double*);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("GetFrSignalPhyValue");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,frameName,signalName,phyValue);
}

int wbGetAllFrFrameNames(const char *chnName, char msgsName[][FRAMENAME_LEN], int *number)
{
    typedef int(*FUNC2)(const char*,char msgsName[][FRAMENAME_LEN],int*);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("GetAllFrFrameNames");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,msgsName,number);
}

int wbGetAllFrSignalNames(const char *chnName, char signalNames[][FRAMENAME_LEN], int *number)
{
    typedef int(*FUNC2)(const char*,char msgsName[][FRAMENAME_LEN],int*);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("GetAllFrSignalNames");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,signalNames,number);
}

int wbGetFrSignalsInFrame(const char* chnName,
                        const char* frameName,
                        char signalNames[][120],
                        int *length)
{
    typedef int(*FUNC2)(const char*,const char*,char msgsName[][FRAMENAME_LEN],int*);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("GetFrSignalsInFrame");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,frameName,signalNames,length);
}

int wbGetFrFrameInfo(const char *chnName, const char *frameName, FibexFrameInfo *msgInfo)
{
    typedef int(*FUNC2)(const char*,const char*,FibexFrameInfo*);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("GetFrFrameInfo");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,frameName,msgInfo);

}

int wbGetFrSignalInfo(const char *chnName, const char *signalName, FibexSignalInfo *signalInfo)
{
    typedef int(*FUNC2)(const char*,const char*,FibexSignalInfo*);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("GetFrSignalInfo");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,signalName,signalInfo);
}

int wbSendFrFrameOnce(const char *chnName, const char *frameName)
{
    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getFibexFuncAddr("getMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    ZeroMemory(&id,sizeof(id));
    int ret=fun2(chnName,frameName,id);
    if(ret)
        return ret;

    typedef int(*FUNC3)(const char*,const char*,wbByteArray&);
    FUNC3 fun3=(FUNC3)Usermanager->getFibexFuncAddr("getFrameRawData");
    if(!fun3)
        return GET_DLL_FUNC_ERROR;
    wbByteArray data;

    ret=fun3(chnName,frameName,data);
    if(ret==SUCCESS)
    {
        return wbSendFrMsg(chnName,0x04,id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition,data.data(),data.size());
    }
    return ret;
}

int wbGetFibexHandle(const char *chnName, PFibex *handle)
{
  typedef int(*FUNC)(const char*, PFibex *);
  FUNC func=(FUNC)Usermanager->getFibexFuncAddr("GetFibexByChn");
  if(!func)
      return GET_DLL_FUNC_ERROR;
  return func(chnName,handle);
}

int wbSetFibexHandle(const char *chnName, PFibex handle)
{
    if(!CommInstance->isPortNameValid(chnName))
        return NO_PORT_FOUND;
    typedef int(*FUNC)(const char*, PFibex);
    FUNC func=(FUNC)Usermanager->getFibexFuncAddr("SetFibexByChn");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret= func(chnName,handle);
    if(ret)
        return ret;

    typedef int(*FUNC2)(const char*,std::function<void (int,wizbus::MessageID &,std::string &)>& func);
    FUNC2 fun2=(FUNC2)Usermanager->getFibexFuncAddr("getChnCalcIdFunc");
    std::function<void (int,wizbus::MessageID &id,std::string &framename)> funccallback=nullptr;
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    ret=fun2(chnName,funccallback);
    if(ret==SUCCESS)
        Usermanager->registerFrIdCalcFunc(chnName,funccallback);
    return ret;
}
