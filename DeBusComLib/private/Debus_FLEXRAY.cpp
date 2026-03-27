#include "Debus_FLEXRAY.h"
#include <list>
#include <string>
#include "Debus_Types.h"
#include "usermanager.h"
#include "icommunication.h"
#include "factoryglobal.h"


static int sendFrSetCommandCheckOk(const std::string &portname,const uByteArray& command,bool isDiagnose)
{
    uByteArray response;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,Proto_FLEXRAY,command,isDiagnose,response,MAX_RESPONSE_TIME);
    if(ret)
        return ret;
    if(response.size()<13)
        return ERR_DEVICE_RESPONSE_INVALID;
    uByteArray errcode(response.end()-10,response.end()-8);
    if(errcode.at(1)!=0)//命令执行错误
    {
        Usermanager->setLastErrorCode(errcode);
        return ERR_DEVICE_EXEC_COMMAND_FAIL;
    }
    return SUCCESS;
}


int  GetFrChns(c_int8_t *portinfo, c_uint16_t len)
{
    std::list<std::string> list;
    auto ret=CommInstance->getAllPorts(Proto_FLEXRAY,list);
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

int  OpenFrChn(const c_int8_t *portname, c_uint16_t buffersize)
{

    std::string port(portname);
    if(Usermanager->portIsOpen(port))
        return SUCCESS;
    if(!CommInstance->getIsPortHasRequested())
        CommInstance->getAllPorts();
    if(!CommInstance->isPortNameValid(port))
        return NO_PORT_FOUND;
    auto protocol=CommInstance->getPortProtocol(port);
    if(Proto_FLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->OpenPort(port,buffersize);
}

int  EnableRecvByFrChn(const c_int8_t *chnName, c_int8_t enable)
{
    std::string port(chnName);
    return Usermanager->setEnablePolling(port,Proto_FLEXRAY,enable);
}

int  CloseFrChn(const c_int8_t *portname)
{
    std::string port(portname);
    auto protocol=Usermanager->getPortProtol(port);
    if(Proto_FLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->ClosePort(port);
}

int  SetFrControllerState(const c_int8_t *chnName, c_int8_t state)
{
    std::string port(chnName);
    uByteArray arr{0x01};
    arr.emplace_back(state);

    return sendFrSetCommandCheckOk(port,arr,false);
}

int  SendFrMsg(const c_int8_t *portname, c_uint8_t option, c_uint16_t slotid, c_uint8_t offset, c_uint8_t repetition, c_uint8_t *data, c_uint8_t datalen)
{
    std::string port(portname);
    TxDataMessage txmess;
    txmess.m_Id.flexrayId.slotId=slotid;
    txmess.m_Id.flexrayId.offset=offset;
    txmess.m_Id.flexrayId.repetition=repetition;
    txmess.data=data;
    txmess.dataLen=datalen;
    txmess.option.FrOption.frOption=option;
    return Usermanager->sendMessage(port,Proto_FLEXRAY,&txmess,false);
}

static void analysisFrdata(FrRecvCallBack callback,PRxMsg&& messag)
{
    c_uint8_t ff=0;
    ff=messag->option.CanOption.option;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    callback(ff,messag->m_Id.flexrayId.slotId,messag->m_Id.flexrayId.offset,messag->m_Id.flexrayId.repetition,messag->option.FrOption.cycleCount,messag->dataLeng,
             messag->data.normalLenData
             ,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

int  SetFrRecvCallBack(const c_int8_t *portname, FrRecvCallBack cb)
{
    std::string port(portname);
    auto func=std::bind(analysisFrdata,cb,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,Proto_FLEXRAY,func);
}

int  EnableFrTimeTriggerMsg(const c_int8_t *portname, c_uint16_t slotid, c_uint8_t offset, c_uint8_t repetition, c_uint8_t enable)
{
    std::string port(portname);
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int idex=-1;
    int ret=Usermanager->getFrMsgIndex(port,id,idex);
    if(ret)
        return ret;
    if(idex==-1)
        return  ERR_FR_MSG_NOT_CONFIG;
    uByteArray cmd{0x10};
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
    return Usermanager->sendChnSetCommand(portname,Proto_FLEXRAY,cmd,false);
}

int  RecvFrMsg(const c_int8_t *portname,
                     c_uint8_t *option,
                     c_uint16_t *id,
                     c_uint8_t *offset,
                     c_uint8_t *repetition,
                     c_uint8_t* cycleCount, //flexray消息的cycle count
                     c_uint8_t *dataptr,
                     c_uint8_t *readDataLen,
                     c_uint64_t *timeinfo,
                     c_uint16_t *errcode,
                     c_int8_t*   msgName , //用户至少分配120字节的数组
                     c_uint32_t maxWaitTime)
{
    std::string port(portname);
    RxDataMessage rxMess{};
    c_uint32_t leng=1;
    int ret=Usermanager->readMessage(port,Proto_FLEXRAY,&rxMess,&leng,maxWaitTime);
    if(ret)
        return ret;
    if((*readDataLen)<rxMess.dataLeng)
    {
        return ERR_NO_ENOUGH_SPACE;
    }
    c_uint8_t ff=0;
    ff=rxMess.option.FrOption.frOption;
    rxMess.isTx?SET_BIT(ff,0):ff;
    *option=ff;
    * id=rxMess.m_Id.flexrayId.slotId;
    * offset=rxMess.m_Id.flexrayId.offset;
    * repetition=rxMess.m_Id.flexrayId.repetition;
    * cycleCount=rxMess.option.FrOption.cycleCount;
    memcpy(dataptr,rxMess.data.normalLenData,rxMess.dataLeng);
    * readDataLen=rxMess.dataLeng;
    memcpy(timeinfo,&rxMess.m_timestamp,sizeof(c_uint64_t));
    *errcode=rxMess.m_errCode.errCodeRaw;
    strncpy(msgName,rxMess.frameName,120);
    return SUCCESS;
}

int  ClearFrRecvQueue(const c_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->clearRxMessageBuffer(port,Proto_FLEXRAY);
}

int  ClearFrRecvCallBack(const c_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->clearRxMessageCallBack(port,Proto_FLEXRAY);
}

int  SetFrTimeTriggerMsg(const c_int8_t *chnName, c_uint8_t option, c_uint16_t slotid, c_uint8_t offset, c_uint8_t repetition, c_uint8_t *data, c_uint8_t datalen)
{
    std::string port(chnName);
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int idex=-1;
    int ret=Usermanager->requestFrMsgIndex(port,id,idex);
    if(ret)
        return ret;
    if(idex==-1)
        return  ERR_TOO_MANY_FR_MSG;
    typedef int(*FUNC2)(const char*,int,c_uint8_t,c_uint8_t,int,c_uint8_t,const uByteArray&,std::vector<uByteArray>&,c_uint8_t,c_uint8_t);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbMkStartSendFrameDataCmd");
    if(fun2)
    {
        uByteArray dataarr(data,data+datalen);
        std::vector<uByteArray> cmdList;
        int ret= fun2(chnName,slotid,offset,repetition,idex,option,dataarr,cmdList,0x00,0x00);
        if(ret==SUCCESS)
        {
            for(auto& cmd:cmdList)
            {
                ret=Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
                if(ret)
                    return ret;
            }
            return ret;
        }
    }

    uByteArray cmd{0x10};

    //flexray设定的index字段
    cmd.push_back(idex>>8);
    cmd.push_back(idex);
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

    char op=option<<3;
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
    SET_BIT(fg,2); //Time Triggered
    /// @date: 2026.01.22 change by mahg
    /// @brief:option中bit6，7字段控制哪个通道发送
    if(option&0x80)
        SET_BIT(fg,1);
    if(option&0x40)
        SET_BIT(fg,0);
    //为了兼容以前的程序:在老程序中bit6，7没用，都为0，默认使用A通道发送
    if((option&0xc0)==0)
        SET_BIT(fg,1);
    cmd.emplace_back(fg);
    // BYTE[7]: Base Cycle
    cmd.emplace_back(offset);
    // BYTE[8]: Repetition
    cmd.emplace_back(repetition);

    //BYTE[9-N]:数据
    cmd.insert(cmd.end(),data,data+datalen);
    return Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
}

int  DelFrTimeTriggerMsg(const c_int8_t *chnName, c_uint16_t slotid, c_uint8_t offset, c_uint8_t repetition)
{
    std::string port(chnName);
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int idex=-1;
    int ret=Usermanager->getFrMsgIndex(port,id,idex);
    if(ret)
        return ret;
    if(idex==-1)
        return  ERR_FR_MSG_NOT_CONFIG;
    Usermanager->removeFrMsgIndex(port,id);
    uByteArray cmd{0x10};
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
    return Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
}

int  DelAllFrTimeTriggerMsg(const c_int8_t *chnName)
{
    std::string port(chnName);

    uByteArray cmd{0x10};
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
    return Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
}

int  LoadFrDbFile(const char *chnName, const char *fibexPath)
{
    using namespace DeBusDevice;
    if(!CommInstance->isPortNameValid(chnName))
        return NO_PORT_FOUND;
    typedef int(*FUNC)(const char*,const char*);

    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbLoadFibexFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,fibexPath);
    if(ret)
        return ret;

    typedef int(*FUNC2)(const char*,std::function<void (int,MessageID &,std::string &)>& func);
    FUNC2 fun2=(FUNC2)Usermanager->getDatabaseFuncAddr("dbGetChnCalcIdFunc");
    std::function<void (int,MessageID &id,std::string &framename)> funccallback=nullptr;
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    ret=fun2(chnName,funccallback);
    if(ret==SUCCESS)
        Usermanager->registerIdCalcFunc(chnName,funccallback);
    return ret;
}

int  UnloadFrDbFile(const char *chnName)
{
    typedef int(*FUNC)(const char*);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbUnloadFibexFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    Usermanager->delIdCalcFunc(chnName);
    int ret=func(chnName);
    return ret;
}

int  GetFrEcuListInDb(const char *chnName, char *ecuName, c_uint16_t length)
{
    typedef int(*FUNC)(const char*,char*,c_uint16_t);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetFibexEcuList");
    if(!func)
        return GET_DLL_FUNC_ERROR;

   return  func(chnName,ecuName,length);
}

int  ExportEcuParaToFile(const char *chnName, const char *ecuName, const char *filePath)
{
    typedef int(*FUNC)(const char*,const char*,const char*);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbSaveEcuParaToFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;

    return  func(chnName,ecuName,filePath);
}

int  ImportEcuParaFromFile(const char* filePath,Fr_ControllerParamit* para)
{
    return OTHER_UNKNOWN_ERROR;
}
int    SetFrProtocolPara( const char *chnName,
                        const char* ecuName,
                        c_uint8_t toSlave //0：设定主机参数，1：设定从机参数
                        )
{
    std::string port(chnName);
    typedef int(*FUNC)(const char*,const char*,c_uint8_t,std::vector<uByteArray>&);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbMkSetFrProtocolParaCmd");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    std::vector<uByteArray> cmdlist;
    int ret=  func(chnName,ecuName,toSlave,cmdlist);
    if(!ret)
    {
        for(auto& cmd:cmdlist)
        {
           ret= Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
           if(ret)
               return ret;
        }
    }

    //set ecu name
    uByteArray nm;
    if(toSlave)
    {
        nm.emplace_back(0xEE);
        nm.emplace_back(0xe4);
    }
    nm.emplace_back(0x13);
    nm.insert(nm.end(),ecuName,ecuName+strlen(ecuName)+1);
    nm.emplace_back(0x01);
    ret=Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,nm,false);
    return ret;

}

int  ChangeFrSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_int64_t rawValue)
{
    typedef int(*FUNC)(const char*,const char*,const char*,c_int64_t);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbSetFrSignalRawValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawValue);
    return ret;
}

int  ChangeFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    typedef int(*FUNC)(const char*,const char*,const char*,double);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbSetFrSignalPhyValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,phyNalue);
    return ret;
}

int  StartSendFrFrame(const char *chnName, const char *frameName, c_uint8_t option)
{
    std::string port(chnName);
    MessageID id;
    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    int ret=fun2(chnName,frameName,id);
    if(!ret)
    {
        int index=-1;
        ret=Usermanager->requestFrMsgIndex(port,id,index);
        if(!ret&&index!=-1){
            typedef int(*FUNC3)(const char*,const char*,int,c_uint8_t,std::vector<uByteArray>&,c_uint8_t);
            FUNC3 fun3= (FUNC3)Usermanager->getDatabaseFuncAddr("dbMkStartSendFrFrameCmd");
            if(fun3)
            {
                std::vector<uByteArray> cmdList;
                fun3(chnName,frameName,index,option,cmdList,0x00);
                for(auto& cmd:cmdList)
                {
                    ret=Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
                    if(ret)
                        return ret;
                }
            }
        }
    }
    return ret;
}

int  StopSendFrFrame(const char *chnName, const char *frameName)
{
    MessageID id;
    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    int ret=fun2(chnName,frameName,id);
    if(!ret)
    {
        ret= EnableFrTimeTriggerMsg(chnName,id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition,false);
    }
    return ret;
}

int  SaveFrFrameToDevice(const char *chnName, const char *frameName)
{
    MessageID id;
    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    int ret=fun2(chnName,frameName,id);
    if(!ret)
    {
        ret= SaveFrTimeTriggerMsg(chnName,id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition);
    }
    return ret;
}

int  SaveFrTimeTriggerMsg(const c_int8_t *chnName, c_uint16_t slotid, c_uint8_t offset, c_uint8_t repetition)
{
    std::string port(chnName);
    uByteArray cmd{0x11};
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int index=-1;
    int ret=Usermanager->getFrMsgIndex(port,id,index);
    if(ret)
        return ret;
    if(index==-1)
        return ERR_FR_MSG_NOT_CONFIG;
    pushToVector(cmd, (uint16_t)index);

    //counter 字段
    cmd.emplace_back(0);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(0xA0);//操作编码
    return Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
}

int   DelFrFrameFromDevice(const char* chnName,
                           const char *frameName)
{

    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
     MessageID id;
    int ret=fun2(chnName,frameName,id);
    if(!ret)
    {
        ret= DelFrTimeTriggerMsg(chnName,id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition);
    }
    return ret;
}

int   GetFrSignalRawValue(const char* chnName,
                          const char *frameName,
                          const char *signalName,
                          c_uint64_t* rawValue)
{
    typedef int(*FUNC2)(const char*,const char*,const char*,c_uint64_t*);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetFrSignalRawValue");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,frameName,signalName,rawValue);

}

int  GetFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    typedef int(*FUNC2)(const char*,const char*,const char*,double*);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetFrSignalPhyValue");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,frameName,signalName,phyValue);
}

int  GetAllFrFrameNames(const char *chnName, char msgsName[][FRAMENAME_LEN], int *number)
{
    typedef int(*FUNC2)(const char*,char msgsName[][FRAMENAME_LEN],int*);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetAllFrFrameNames");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,msgsName,number);
}

int  GetAllFrSignalNames(const char *chnName, char signalNames[][FRAMENAME_LEN], int *number)
{
    typedef int(*FUNC2)(const char*,char msgsName[][FRAMENAME_LEN],int*);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetAllFrSignalNames");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,signalNames,number);
}

int  GetFrSignalsInFrame(const char* chnName,
                        const char* frameName,
                        char signalNames[][120],
                        int *length)
{
    typedef int(*FUNC2)(const char*,const char*,char msgsName[][FRAMENAME_LEN],int*);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetFrSignalsInFrame");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,frameName,signalNames,length);
}

int  GetFrFrameInfo(const char *chnName, const char *frameName, FibexFrameInfo *msgInfo)
{
    typedef int(*FUNC2)(const char*,const char*,FibexFrameInfo*);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetFrFrameInfo");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,frameName,msgInfo);

}

int  GetFrSignalInfo(const char *chnName, const char *signalName, FibexSignalInfo *signalInfo)
{
    typedef int(*FUNC2)(const char*,const char*,FibexSignalInfo*);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetFrSignalInfo");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,signalName,signalInfo);
}

int  SendFrFrameOnce(const char *chnName, const char *frameName, c_uint8_t option)
{
    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    #if defined(__WIN32__)
        ZeroMemory(&id,sizeof(id));
    #elif defined(__linux__)
        bzero(&id,sizeof(id));
    #endif

    int ret=fun2(chnName,frameName,id);
    if(ret)
        return ret;

    typedef int(*FUNC3)(const char*,const char*,uByteArray&);
    FUNC3 fun3=(FUNC3)Usermanager->getDatabaseFuncAddr("dbGetFrameRawData");
    if(!fun3)
        return GET_DLL_FUNC_ERROR;
    uByteArray data;

    ret=fun3(chnName,frameName,data);
    if(ret==SUCCESS)
    {
        return  SendFrMsg(chnName,option,id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition,data.data(),data.size());
    }
    return ret;
}

int  GetFrDbHandle(const char *chnName, PDatabase *handle,int* type)
{
  typedef int(*FUNC)(const char*, PDatabase *);
  FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetFibexByChn");
  if(!func)
      return GET_DLL_FUNC_ERROR;
  return func(chnName,handle);
}

int  SetFrDbHandle(const char *chnName, PDatabase handle,int type)
{
    if(!CommInstance->isPortNameValid(chnName))
        return NO_PORT_FOUND;
    typedef int(*FUNC)(const char*, PDatabase);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbSetFibexByChn");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret= func(chnName,handle);
    if(ret)
        return ret;
    if(!handle) //为清除handle
    {
        Usermanager->delIdCalcFunc(chnName);
        return SUCCESS;
    }
    typedef int(*FUNC2)(const char*,std::function<void (int,MessageID &,std::string &)>& func);
    FUNC2 fun2=(FUNC2)Usermanager->getDatabaseFuncAddr("dbGetChnCalcIdFunc");
    std::function<void (int,MessageID &id,std::string &framename)> funccallback=nullptr;
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    ret=fun2(chnName,funccallback);
    if(ret==SUCCESS)
        Usermanager->registerIdCalcFunc(chnName,funccallback);
    return ret;
}

int  GetAllFrFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][FRAMENAME_LEN], int *number, bool getOutputFrame)
{
    typedef int(*FUNC2)(const char*,const char*,char msgsName[][FRAMENAME_LEN],int*,bool);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetAllFrFrameNamesInEcu");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    return fun2(chnName,ecuName,msgsName,number,getOutputFrame);
}

int  GetFrSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t rawDataLen, double *phyValue)
{
    typedef int(*FUNC)(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, double *phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbCalcFrSignalPhyValueFromRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawData,rawDataLen,phyValue);
    return ret;
}

int  SetFrSignalPhyValueToFrameRaw(const char *chnName, c_uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    typedef int(*FUNC)(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbSetFrSignalPhyValueToFrameRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,rawData,dataLen,frameName,signalName,phyValue);
    return ret;
}

int  SetFrSignalRawValueToFrameRaw(const char *chnName, c_uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t rawValue)
{
    typedef int(*FUNC)(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbSetFrSignalRawValueToFrameRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,rawData,dataLen,frameName,signalName,rawValue);
    return ret;
}

int  SetInsideAssistNodeEnable(const c_int8_t *chnName, c_int8_t enable)
{
    std::string port(chnName);
    uByteArray arr{0xee,0xe4,0x12};
    arr.emplace_back(enable?0x01:0x00);

    return sendFrSetCommandCheckOk(port,arr,false);
}

int  GetInsideAssistNodeEnable(const c_int8_t *chnName, c_int8_t *enable)
{
    std::string port(chnName);
    uByteArray arr{0xee,0xe4,0x12};
    uByteArray response;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(port,Proto_FLEXRAY,arr,false,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<16)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(5);
        return SUCCESS;
    }
    return ret;
}

int  GetFrSignalRawValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t rawDataLen, c_uint64_t *rawValue)
{
    typedef int(*FUNC)(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, c_uint64_t *phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbCalcFrSignalRawValueFromRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawData,rawDataLen,rawValue);
    return ret;
}

int GetFrProtocolParaInDb(const char *chnName, const char *ecuName, Fr_ControllerParamit *para)
{
    return OTHER_UNKNOWN_ERROR;
}

int SetFrProtocolParaExt(const char *chnName, const Fr_ControllerParamit *para, const char *ecuName, c_uint8_t toSlave)
{
    return OTHER_UNKNOWN_ERROR;
}

int SetFrTimeTriggerMsgUsrRollingCounter(const c_int8_t *chnName, c_uint8_t option, c_uint16_t slotid, c_uint8_t offset, c_uint8_t repetition, c_uint8_t *data, c_uint8_t datalen, const FrUserDefinedRollCounter *cycleCountCtr)
{
    std::string port(chnName);
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int idex=-1;
    int ret=Usermanager->requestFrMsgIndex(port,id,idex);
    if(ret)
        return ret;
    if(idex==-1)
        return  ERR_TOO_MANY_FR_MSG;

    //组装Rolling counter控制报文并发送--------------
    uByteArray cmd{0x09};
    //整体操作编码
    cmd.emplace_back(cycleCountCtr->globalCtrl);
    //flexray设定的index字段
    cmd.push_back(idex>>8);
    cmd.push_back(idex);
    //单体操作编码
    cmd.emplace_back(cycleCountCtr->singalCtrl);
    cmd.emplace_back(cycleCountCtr->mode);
    cmd.emplace_back(cycleCountCtr->bitSize);
    pushToVector(cmd,cycleCountCtr->startBit);
    pushToVector(cmd,cycleCountCtr->minValue);
    pushToVector(cmd,cycleCountCtr->maxValue);
    Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
    //--------------------------

    cmd.clear();
    cmd.emplace_back(0x10);
    cmd.push_back(idex>>8);
    cmd.push_back(idex);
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

    char op=option<<3;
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
    SET_BIT(fg,2); //Time Triggered
    /// @date: 2026.01.22 change by mahg
    /// @brief:option中bit6，7字段控制哪个通道发送
    if(option&0x80)
        SET_BIT(fg,1);
    if(option&0x40)
        SET_BIT(fg,0);
    //为了兼容以前的程序:在老程序中bit6，7没用，都为0，默认使用A通道发送
    if((option&0xc0)==0)
        SET_BIT(fg,1);
    cmd.emplace_back(fg);
    // BYTE[7]: Base Cycle
    cmd.emplace_back(offset);
    // BYTE[8]: Repetition
    cmd.emplace_back(repetition);

    //BYTE[9-N]:数据
    cmd.insert(cmd.end(),data,data+datalen);
    return Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
}

int SetFrTimeTriggerMsgExt(const c_int8_t *chnName, c_uint8_t option, c_uint16_t slotid, c_uint8_t offset, c_uint8_t repetition,
                           c_uint8_t *data, c_uint8_t datalen, c_uint8_t operateType,c_uint8_t canBeSaved)
{
    std::string port(chnName);
    MessageID id;
    id.flexrayId.slotId=slotid;
    id.flexrayId.offset=offset;
    id.flexrayId.repetition=repetition;
    int idex=-1;
    int ret=Usermanager->requestFrMsgIndex(port,id,idex);
    if(ret)
        return ret;
    if(idex==-1)
        return  ERR_TOO_MANY_FR_MSG;
    typedef int(*FUNC2)(const char*,int,c_uint8_t,c_uint8_t,int,c_uint8_t,const uByteArray&,std::vector<uByteArray>&,c_uint8_t,c_uint8_t);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbMkStartSendFrameDataCmd");
    if(fun2)
    {
        uByteArray dataarr(data,data+datalen);
        std::vector<uByteArray> cmdList;
        int ret= fun2(chnName,slotid,offset,repetition,idex,option,dataarr,cmdList,operateType,canBeSaved);
        if(ret==SUCCESS)
        {
            for(auto& cmd:cmdList)
            {
                ret=Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
                if(ret)
                    return ret;
            }
            return ret;
        }
    }

    uByteArray cmd;
    if(canBeSaved) //保存
    {
        cmd.push_back(0x11);
    }
    else
        cmd.push_back(0x10);

    //flexray设定的index字段
    cmd.push_back(idex>>8);
    cmd.push_back(idex);
    //counter 字段
    cmd.emplace_back(0);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    if (operateType == 0x7f)
    {
        cmd.emplace_back(0x00);
    }
    else
    {
        cmd.emplace_back(operateType);
    }

    // [4]:
    //- bit7: Reserved
    //- bit6: Payload Preamble Indicator
    //- bit5: Null Frame Indicator: 0: Null Frame; 1: Data Frame; ref: FR spec V2.1 4.2.3
    //- bit4: Sync Frame Indicator
    //- bit3: Startup Frame Indicator
    //- [2..0]: Frame_ID[10:8]

    char op=option<<3;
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
    SET_BIT(fg,2); //Time Triggered
    /// @date: 2026.01.22 change by mahg
    /// @brief:option中bit6，7字段控制哪个通道发送
    if(option&0x80)
        SET_BIT(fg,1);
    if(option&0x40)
        SET_BIT(fg,0);
    //为了兼容以前的程序:在老程序中bit6，7没用，都为0，默认使用A通道发送
    if((option&0xc0)==0)
        SET_BIT(fg,1);
    cmd.emplace_back(fg);
    // BYTE[7]: Base Cycle
    cmd.emplace_back(offset);
    // BYTE[8]: Repetition
    cmd.emplace_back(repetition);

    //BYTE[9-N]:数据
    cmd.insert(cmd.end(),data,data+datalen);
    return Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);

}

int SetFrFrame(const char *chnName, const char *frameName,
               c_uint8_t option, c_uint8_t operateType,c_uint8_t canBeSaved)
{
    std::string port(chnName);
    MessageID id;
    typedef int(*FUNC2)(const char*,const char*,MessageID&);
    FUNC2 fun2= (FUNC2)Usermanager->getDatabaseFuncAddr("dbGetMsgIdByName");
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    int ret=fun2(chnName,frameName,id);
    if(!ret)
    {
        int index=-1;
        ret=Usermanager->requestFrMsgIndex(port,id,index);
        if(!ret&&index!=-1){
            typedef int(*FUNC3)(const char*,const char*,int,c_uint8_t,std::vector<uByteArray>&,c_uint8_t,c_uint8_t);
            FUNC3 fun3= (FUNC3)Usermanager->getDatabaseFuncAddr("dbMkStartSendFrFrameCmd");
            if(fun3)
            {
                std::vector<uByteArray> cmdList;
                fun3(chnName,frameName,index,option,cmdList,operateType,canBeSaved);
                for(auto& cmd:cmdList)
                {
                    ret=Usermanager->sendChnSetCommand(port,Proto_FLEXRAY,cmd,false);
                    if(ret)
                        return ret;
                }
            }
        }
    }
    return ret;
}
