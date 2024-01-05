#include "wizbus_flexray.h"
#include <list>
#include <string>
#include "wizbus_error.h"
#include "usermanager.h"
#include "icommunication.h"

static int sendFrSetCommandCheckOk(const wb_int8_t *portname,const wbByteArray& command,bool isDiagnose)
{
    std::string port(portname);
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray response;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(port,command,isDiagnose,response,MAX_RESPONSE_TIME);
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
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->setEnablePolling(port,enable);
}

int wbCloseFrChn(const wb_int8_t *portname)
{
    std::string port(portname);
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->ClosePort(port);
}

int wbSetFrControllerState(const wb_int8_t *chnName, wb_int8_t state)
{
    wbByteArray arr{0x01};
    arr.emplace_back(state);

    return sendFrSetCommandCheckOk(chnName,arr,false);
}

int wbSendFrMsg(const wb_int8_t *portname, wb_uint8_t option, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition, wb_uint8_t *data, wb_uint8_t datalen)
{
    TxDataMessage txmess;
    txmess.m_Id.flexrayId.slotId=slotid;
    txmess.m_Id.flexrayId.offset=offset;
    txmess.m_Id.flexrayId.repetition=repetition;
    txmess.data=data;
    txmess.dataLen=datalen;
    txmess.option.FrOption.frOption=option;
    return Usermanager->sendMessage(std::string((char*)portname),&txmess,false);
}

static void analysisFrdata(FrRecvCallBack callback,RxDataMessage* messag)
{
    wb_uint8_t ff=0;
    ff=messag->option.CanOption.option;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.moduleName<<8|messag->m_errCode.errCode;
    callback(ff,messag->m_Id.flexrayId.slotId,messag->m_Id.flexrayId.offset,messag->m_Id.flexrayId.repetition,messag->dataLeng,messag->data
             ,messag->m_timestamp.alltime,ecode,messag->PortName);
}

int wbSetFrRecvCallBack(const wb_int8_t *portname, FrRecvCallBack cb)
{
    std::string port(portname);
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    auto func=std::bind(analysisFrdata,cb,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,func);
}

int wbEnableFrTimeTriggerMsg(const wb_int8_t *portname, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition, wb_uint8_t enable)
{
    std::string port(portname);
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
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
    cmd.emplace_back(enable?0x00:0x01);//操作编码
    return Usermanager->sendChnSetCommand(portname,cmd,false);
}

int wbRecvFrMsg(const wb_int8_t *portname,
                     wb_uint8_t *option,
                     wb_uint16_t *id,
                     wb_uint8_t *offset,
                     wb_uint8_t *repetition,
                     wb_uint8_t *dataptr,
                     wb_uint8_t *readDataLen,
                     wb_uint64_t *timeinfo,
                     wb_uint16_t *errcode,
                     wb_uint32_t maxWaitTime)
{
    std::string port(portname);
    auto protocol=CommInstance->getPortProtocol(port);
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

    memcpy(dataptr,rxMess.data,rxMess.dataLeng);
    * readDataLen=rxMess.dataLeng;

    memcpy(timeinfo,&rxMess.m_timestamp,sizeof(wb_uint64_t));
    *errcode=rxMess.m_errCode.moduleName<<8|rxMess.m_errCode.errCode;
    return SUCCESS;
}

int wbClearFrRecvQueue(const wb_int8_t *portname)
{
    std::string port(portname);
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearRxMessageBuffer(port);
}

int wbClearFrReadCallBack(const wb_int8_t *portname)
{
    std::string port(portname);
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearRxMessageCallBack(port);
}

int wbSetFrRecvFilter(const wb_int8_t *chnName, const wbMessageFilter *filter)
{
    std::string port(chnName);
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->addmessageFilter(port,filter);
}

int wbSetFrRecvFilterParamit(const wb_int8_t *chnName, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *filterPara1, wb_uint32_t filterPara2, wb_uint8_t protocol)
{
    std::string port(chnName);
    auto protocold=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocold)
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
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->getmessageFilter(port,filter);
}

int wbClearFrRecvFilter(const wb_int8_t *chnName)
{
    std::string port(chnName);
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearMessageFilter(port);
}

int wbCreatFrRecvHandle(WB_HANDLE *phandle, wb_uint16_t bufferSize)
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
    return Usermanager->setHandleMessageFilter(handle,filter);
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
    return Usermanager->setHandleMessageFilter(handle,&filter);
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
                            wb_uint8_t *dataptr,
                            wb_uint8_t *readDataLen,
                            wb_uint64_t *timeinfo,
                            wb_uint16_t *errcode,
                            wb_uint32_t maxWaitTime,
                            wb_int8_t portName[])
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

    memcpy(dataptr,rxMess.data,rxMess.dataLeng);
    * readDataLen=rxMess.dataLeng;

    memcpy(timeinfo,&rxMess.m_timestamp,sizeof(wb_uint64_t));
    *errcode=rxMess.m_errCode.moduleName<<8|rxMess.m_errCode.errCode;
    strncpy(portName,rxMess.PortName,MAX_PORTNAME_LEN);
    return SUCCESS;
}

int wbSetFrTimeTriggerMsg(const wb_int8_t *chnName, wb_uint8_t option, wb_uint16_t slotid, wb_uint8_t offset, wb_uint8_t repetition, wb_uint8_t *data, wb_uint8_t datalen)
{
    std::string port(chnName);
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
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
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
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
    auto protocol=CommInstance->getPortProtocol(port);
    if(WizbusFLEXRAY!=protocol)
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
