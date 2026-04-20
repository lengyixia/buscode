#include "Debus_LIN.h"
#include "Debus_Types.h"
#include "factoryglobal.h"
#include "Debus_Common.h"
#include "usermanager.h"
#include "icommunication.h"
#include <list>
#include "linport.h"

int  GetLinChns(c_int8_t *chns, c_uint16_t length)
{
    std::list<std::string> list;
    auto ret=CommInstance->getAllPorts(Proto_LIN,list);
    if(SUCCESS!=ret)
        return ret;
    std::string str;
    for(auto& s:list)
    {
        if(!str.empty())
            str.push_back(',');
        str.append(s);
    }
    if(length<str.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(chns,str.c_str(),length);
    return SUCCESS;
}
int  OpenLinChn(const c_int8_t *chnName, c_uint16_t buffersize)
{

    std::string port(chnName);
    if(Usermanager->portIsOpen(port))
        return SUCCESS;
    if(!CommInstance->getIsPortHasRequested())
        CommInstance->getAllPorts();
    if(!CommInstance->isPortNameValid(port))
        return NO_PORT_FOUND;
    auto protocol=CommInstance->getPortProtocol(port);
    if(Proto_LIN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->OpenPort(port,buffersize);
}


static int sendLinSetCommandCheckOk(const std::string &portname,const uByteArray& command,bool isDiagnose)
{
    uByteArray response;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,Proto_LIN,command,isDiagnose,response,MAX_RESPONSE_TIME);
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

static int sendLinSetCommandWaitResponse(const std::string& portname,const uByteArray& command,bool isDiagnose,uByteArray& response,uint32_t maxwaittime)
{
    uByteArray res;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,Proto_LIN,command,isDiagnose,res,MAX_RESPONSE_TIME);
    if(ret)
        return ret;
    if(res.size()<13)
        return ERR_DEVICE_RESPONSE_INVALID;
    uByteArray errcode(res.end()-10,res.end()-8);
    if(errcode.at(1)!=0)//命令执行错误
    {
        Usermanager->setLastErrorCode(errcode);
        return ERR_DEVICE_EXEC_COMMAND_FAIL;
    }
    res.erase(res.begin()+res.size()-10,res.end());
    res.erase(res.begin(),res.begin()+3);

    response.swap(res);
    return SUCCESS;
}

int  CloseLinChn(const c_int8_t *chnName)
{
    std::string port(chnName);
    auto protoocol=Usermanager->getPortProtol(port);
    if(Proto_LIN!=protoocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->ClosePort(port);
}


int  SetLinBaudrate(const c_int8_t *chnName, c_uint16_t rate)
{

    std::string port(chnName);
    if(rate<1000)
        rate=1000;
    if(rate>20000)
        rate=20000;
    uByteArray arr={0x02};
    rate=changeEndian(rate);
    arr.insert(arr.end(),(char*)&rate,(char*)&rate+2);
    int ret=sendLinSetCommandCheckOk(port,arr,false);
    return ret;
}

int  GetLinBaudrate(const c_int8_t *chnName, c_uint16_t *rate)
{
    std::string port(chnName);
    uByteArray arr{0x02};
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        c_uint16_t rt=*(c_uint16_t*)response.data();
        *rate=changeEndian(rt);
        return SUCCESS;
    }
    return ret;
}

int  SetLinVersion(const c_int8_t *chnName, c_uint8_t version)
{
    std::string port(chnName);
    if(version!=0)
        version=1;
    uByteArray arr={0x01};
    arr.emplace_back(version);
    int ret=sendLinSetCommandCheckOk(port,arr,false);
    return ret;
}

int  GetLinVersion(const c_int8_t *chnName, c_uint8_t *version)
{
    std::string port(chnName);
    uByteArray arr{0x01};
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        *version=response.at(0);
        return SUCCESS;
    }
    return ret;
}

int  LinMasterSendHead(const c_int8_t *chnName, c_uint8_t id)
{
    std::string port(chnName);
    TxDataMessage txmess;
    txmess.m_Id.msgid=0;
    txmess.m_Id.linId.linId=id;
    txmess.dataLen=0;
    txmess.option.LinOption.needAddChecksum=0;

    return Usermanager->sendMessage(port,Proto_LIN,&txmess,false);
}

int  LinMasterSendHeadWithData(const c_int8_t *chnName, c_uint8_t id, c_uint8_t *data, c_uint8_t length, c_uint8_t addCheckSum)
{
    std::string port(chnName);
    TxDataMessage txmess;
    txmess.m_Id.msgid=0;
    txmess.m_Id.linId.linId=id;
    txmess.dataLen=length;
    txmess.data=data;
    txmess.option.LinOption.needAddChecksum=addCheckSum;

    return Usermanager->sendMessage(port,Proto_LIN,&txmess,false);
}

int  SetLinSlaveData(const c_int8_t *chnName, c_uint8_t id, c_uint8_t *data, c_uint8_t length, c_uint8_t autoCheckSum, c_uint8_t saveFlag)
{
    std::string port(chnName);
    uByteArray arr={0x10};
    arr.emplace_back(id);
    arr.emplace_back(saveFlag);
    arr.emplace_back(autoCheckSum);
    arr.insert(arr.end(),data,data+length);
    int ret=sendLinSetCommandCheckOk(port,arr,false);
    return ret;
}

int  EnableLinSlaveData(const c_int8_t *chnName, c_uint8_t id, c_uint8_t enable, c_uint8_t saveFlag)
{
    std::string port(chnName);
    uByteArray arr={0x12};
    arr.emplace_back(id);
    arr.emplace_back(saveFlag);
    arr.emplace_back(enable);
    int ret=sendLinSetCommandCheckOk(port,arr,false);
    return ret;
}

int  ClearLinSlaveData(const c_int8_t *chnName, c_uint8_t id,c_uint8_t saveFlag)
{
    std::string port(chnName);
    uByteArray arr={0x11};
    arr.emplace_back(id);
    arr.emplace_back(saveFlag);
    int ret=sendLinSetCommandCheckOk(port,arr,false);
    return ret;
}

int  GetSlaveIds(const c_int8_t *chnName, c_uint8_t *ids, c_uint8_t *idNum,c_uint8_t saveFlag)
{
    std::string port(chnName);
    uByteArray arr{0x14};
    arr.emplace_back(saveFlag);
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin());  //第一个字节是是否操作静态区的标志
        if(*idNum<response.size())
            return ERR_NO_ENOUGH_SPACE;
        *idNum=response.size();
        memcpy(ids,response.data(),response.size());
        return SUCCESS;
    }
    return ret;
}

int  GetSlaveDataById(const c_int8_t *chnName, c_uint8_t id, c_uint8_t *enable, c_uint8_t *autoCheckSum, c_uint8_t *data, c_uint8_t *dataLen,c_uint8_t saveFlag)
{
    std::string port(chnName);
    uByteArray arr{0x13};
    arr.emplace_back(id);
    arr.emplace_back(saveFlag);
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
      if(response.size()<=2)
            return ERR_PARA_NOT_CONFIGURED;
      if(response.size()<=4)
            return ERR_DEVICE_RESPONSE_INVALID;
      *enable=response.at(2);
      *autoCheckSum=response.at(3);
      response.erase(response.begin(),response.begin()+4);
      if(*dataLen<response.size())
            return ERR_NO_ENOUGH_SPACE;
      memcpy(data,response.data(),response.size());
      *dataLen=response.size();
      return SUCCESS;
    }
    return ret;
}

int  RecvLinMsg(const c_int8_t *chnName, c_uint8_t *flag, c_uint8_t *id, c_uint8_t *data, c_uint8_t *dataLen, c_uint8_t *checkSum, c_uint64_t *timestamp, c_uint16_t *errorcode, c_uint32_t maxWaitTime)
{
    std::string port(chnName);
    RxDataMessage rxMess{};
    c_uint32_t leng=1;
    int ret=Usermanager->readMessage(port,Proto_LIN,&rxMess,&leng,maxWaitTime);
    if(ret)
      return ret;
    memcpy(timestamp,&rxMess.m_timestamp,sizeof(c_uint64_t));
    *errorcode=rxMess.m_errCode.errCodeRaw;
    /// @date: 2023.11.30 change by mahg
    /// @brief:正常情况都有校验码，错误时无校验码
    // if(rxMess.option.LinOption.needAddChecksum&0x01)
    //   SET_BIT(fg,1);  改为291行
    *flag=rxMess.isTx?1:0;
    *id=rxMess.m_Id.linId.linId;
    if(rxMess.dataLeng==0)
    {
      * dataLen=0;
      return SUCCESS;
    }
    auto dlc=rxMess.dataLeng;
    if(rxMess.m_errCode.errCode.codeNumber==0)
    {
      dlc-=1;
      //校验和
      SET_BIT(*flag,1);
      *checkSum=rxMess.data.normalLenData[dlc];
    }
    if(*dataLen<dlc)
      return ERR_NO_ENOUGH_SPACE;
    *dataLen=dlc;

    //LIN最后一字节数据为校验和
    memcpy(data,rxMess.data.normalLenData,dlc);
    return SUCCESS;
}

static void analysisLindata(LinRecvCallBack callback,PRxMsg&& messag)
{
    c_uint8_t ff=0;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    callback(ff,messag->m_Id.linId.linId,(uint8_t)messag->dataLeng-1,messag->data.normalLenData
             ,messag->data.normalLenData[messag->dataLeng-1],messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}
int  SetLinRecvCallBack(const c_int8_t *chnName, LinRecvCallBack cb)
{
    std::string port(chnName);
    auto func=std::bind(analysisLindata,cb,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,Proto_LIN,func);
}

int  ClearLinRecvQueue(const c_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->clearRxMessageBuffer(port,Proto_LIN);
}

int  ClearLinRecvCallBack(const c_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->clearRxMessageCallBack(port,Proto_LIN);
}

//以下为DoLin函数

int  EnableDoLin(const c_int8_t *chnName,
                  c_uint8_t enable
                  )
{
    std::string port(chnName);
    /// @date: 2024.03.05 change by mahg
    /// @brief:增加 af 80 a3 管理设备功能使能的处理
    {
    PortOption option;
    auto ret=CommInstance->getPortOption(port,option);
    if(ret)
        return ret;
    uByteArray cmd={0xaf,0x80,0xa3};
    uByteArray resp;
    ret=Usermanager->sendDevSettingCommandWaitAnswer(option->portCommPara->devName,cmd,resp,1000);
    if(ret==SUCCESS)
    {
        // 返回数据示例：
        // af80a3：命令头
        // 000003：CAN
        // 010000::CANFD
        // 020000:ISOTP
        // 030003:LIN
        // 040000:ETHERNET
        // 050000:FR
        // 060000:DOLIN
        // 0f00:故障码
        // 0006127bca08d65d：时间戳
        if(resp.size()<13)
            return ERR_DEVICE_RESPONSE_INVALID;
        resp.erase(resp.begin(),resp.begin()+3);
        resp.erase(resp.end()-8,resp.end());
        if(resp.back()!=EXEC_SUCCESS)
            return ERR_DEVICE_EXEC_COMMAND_FAIL;
        resp.erase(resp.end()-2,resp.end());
        auto start=resp.begin()+3;
        c_uint16_t value=0;
        uByteArray newCmd;
        while(start<=resp.end())
        {
            uByteArray arr(start-3,start);
            if(arr.at(0)!=0x06)
            {
                newCmd.insert(newCmd.end(),arr.begin(),arr.end());
            }
            else
            {
                value=(arr.at(1)<<8)+arr.at(2);
                //启用或停用这一路ISOTP
                if(enable)
                    value |= (1<<option->index);
                else
                    value &= ~(1<<option->index);
                arr[1]=value>>8;
                arr[2]=value;
                newCmd.insert(newCmd.end(),arr.begin(),arr.end());
            }
            start+=3;
        }
        cmd.insert(cmd.end(),newCmd.begin(),newCmd.end());
    }
    else
        return ret;
    ret=Usermanager->sendDevSettingCommand(option->portCommPara->devName,cmd);
    if(ret)
        return ret;
    }
    /// @date: 2025.11.06 change by mahg
    /// @brief:只有使能的时候要发A3使能命令，禁用的时候不需要发
    if(enable)
    {
    uByteArray cmd{0x01};
    cmd.emplace_back(enable);
    int retret= sendLinSetCommandCheckOk(port,cmd,true);
    return retret;
    }

    return SUCCESS;
}

int  GetDoLinEnableState(const c_int8_t *chnName,
                          c_uint8_t* enable
                          )
{

    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x1);
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(0);
    }
    return ret;
}

int  SetDoLinMode(const c_int8_t *chnName,
                   c_uint8_t mode
                   )
{
    std::string port(chnName);
    uByteArray cmd{0x02};
    cmd.emplace_back(mode);
    return sendLinSetCommandCheckOk(port,cmd,true);
}

int  GetDoLinMode(const c_int8_t *chnName,
                   c_uint8_t* mode
                   )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x2);
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *mode=response.at(0);
    }
    return ret;
}

int  SetDoLinPadding(const c_int8_t *chnName,
                      c_uint8_t enable,
                      c_uint8_t padding  //slave or master
                      )
{
    std::string port(chnName);
    uByteArray cmd{0x03};
    cmd.emplace_back(padding);
    cmd.emplace_back(enable);
    return sendLinSetCommandCheckOk(port,cmd,true);
}

int  GetDoLinPadding(const c_int8_t *chnName,
                      c_uint8_t* enable,
                      c_uint8_t* padding  //
                      )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x03);
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(1);
        *padding=response.at(0);
    }
    return ret;
}

int  SetDoLinStMin(const c_int8_t *chnName,
                    c_uint8_t stValue  //slave or master
                    )
{
    std::string port(chnName);
    uByteArray cmd{0x04};
    cmd.emplace_back(stValue);
    return sendLinSetCommandCheckOk(port,cmd,true);
}

int  GetDoLinStMin(const c_int8_t *chnName,
                    c_uint8_t* stValue  //
                    )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x4);
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *stValue=response.at(0);
    }
    return ret;
}

int  SetDoLinMasterNad(const c_int8_t *chnName,
                         c_uint8_t nadValue  //slave or master
                         )
{
    std::string port(chnName);
    uByteArray cmd{0x11};
    cmd.emplace_back(nadValue);
    return sendLinSetCommandCheckOk(port,cmd,true);
}

int  GetDoLinMasterNad(const c_int8_t *chnName,
                        c_uint8_t* nadValue
                        )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x11);
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *nadValue=response.at(0);
    }
    return ret;
}

int  SetDoLinSlaveNad(const c_int8_t *chnName,
                       c_uint8_t nadValue  //
                       )
{
    std::string port(chnName);
    uByteArray cmd{0x21};
    cmd.emplace_back(nadValue);
    return sendLinSetCommandCheckOk(port,cmd,true);
}

int  GetDoLinSlaveNad(const c_int8_t *chnName,
                       c_uint8_t* nadValue  //
                       )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x21);
    uByteArray response;
    int ret=sendLinSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *nadValue=response.at(0);
    }
    return ret;
}

int  SendDoLinData(const c_int8_t *chnName,
                    c_uint8_t*  data,
                    c_uint16_t  dataLeng,
                    c_uint32_t  maxTime
                    )
{
    std::string port(chnName);
    TxDataMessage message;
    message.data=data;
    message.dataLen=dataLeng;
    message.m_Id.msgid=0;
    message.option.LinOption.needAddChecksum=0;

    int ret=Usermanager->sendMessage(port,Proto_LIN,&message,true,maxTime);
    return ret;
}

int  SendDoLinDataWithOption(const c_int8_t *chnName,
                              c_uint8_t*  data,
                              c_uint16_t  dataLen,
                              c_uint8_t   useNad7f,
                              c_uint32_t  maxTime
                              )
{
    std::string port(chnName);
    TxDataMessage message;
    message.data=data;
    message.dataLen=dataLen;
    message.m_Id.msgid=0;
    message.option.LinOption.needAddChecksum=useNad7f;

    int ret=Usermanager->sendMessage(port,Proto_LIN,&message,true,maxTime);
    return ret;
}


int  RecvDoLinData(const c_int8_t *chnName,
                    c_uint8_t* linId,
                    c_uint8_t* nad,
                    c_uint8_t* recBuffer,
                    c_uint16_t *leng,
                    c_uint16_t maxWaitTime //最长读取时间
                    )
{
    std::string port(chnName);
    uByteArray arr;
    int ret=Usermanager->readOneDiagnoseMessage(port,arr,maxWaitTime);
    if(ret==SUCCESS)
    {
        uByteArray data(arr.end()-8-2,arr.end());
        if(data.at(1)) //下位机返回错误
        {
          *leng=0;
            /// @date: 2025.06.23 change by mahg
            /// @brief:有错误时不只返回错误，也会返回错误模块
            // return data.at(1);
            return changeEndian(*(c_uint16_t*)(data.data()));
        }
        *linId=arr.at(5);
        *nad=arr.at(6);

        arr.erase(arr.begin(),
                  arr.begin()+2/*协议头和实例*/+1/*控制字节*/+4/*id字段*/);
        arr.erase(arr.end()-8/*时间戳*/-2/*故障码*/,arr.end());

        if(arr.size()>*leng)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(recBuffer,arr.data(),arr.size());
        *leng=arr.size();
    }
    else
        *leng=0;
    return ret;
}

int  SetRecvDoLinDataCallBack(const c_int8_t *chnName,
                               DIAGRESPCALLBack callback
                               )
{
    std::string port(chnName);
    auto cfunc=std::bind(callback,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
    return Usermanager->setDoLinRecvCallBack(port,cfunc);
}

int  ClearRecvDoLinDataCallBack(const c_int8_t *chnName
                                 )
{
    std::string port(chnName);
    return Usermanager->clearDoLinRecvCallBack(port);
}

int  EnableRecvByLinChn(const c_int8_t *chnName, c_int8_t enable)
{
    std::string port(chnName);
    return Usermanager->setEnablePolling(port,Proto_LIN,enable);
}

int  LoadLinDbFile(const char *chnName, const char *ldfPath)
{
    if(!CommInstance->isPortNameValid(chnName))
        return NO_PORT_FOUND;
    typedef int(*FUNC)(const char*,const char*);

    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbLoadLdfFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,ldfPath);
    if(ret)
        return ret;

    typedef int(*FUNC2)(const char*,std::function<void (int,MessageID &,std::string &)>& func);
    FUNC2 fun2=(FUNC2)Usermanager->getDatabaseFuncAddr("dbGetLinChnCalcIdFunc");
    std::function<void (int,MessageID &id,std::string &framename)> funccallback=nullptr;
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    ret=fun2(chnName,funccallback);
    if(ret==SUCCESS)
        Usermanager->registerIdCalcFunc(chnName,funccallback);
    return ret;
}

int  UnloadLinDbFile(const char *chnName)
{
    typedef int(*FUNC)(const char*);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbUnloadLdfFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    Usermanager->delIdCalcFunc(chnName);
    int ret=func(chnName);
    return ret;
}

int  GetLinEcuListInDb(const char *chnName, char *ecuName, c_uint16_t length)
{
    typedef int(*FUNC)(const char *, char *, c_uint16_t );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetLdfEcuList");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,ecuName,length);
    return ret;
}

int  SetLinDbHandle(const char *chnName, PDatabase handle,int type)
{
    if(!handle) //为清除handle
    {
        return UnloadLinDbFile(chnName);
    }
    typedef int(*FUNC)(const char *,  PDatabase );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbSetLdfHandle");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,handle);
    if(ret)
        return ret;

    typedef int(*FUNC2)(const char*,std::function<void (int,MessageID &,std::string &)>& func);
    FUNC2 fun2=(FUNC2)Usermanager->getDatabaseFuncAddr("dbGetLinChnCalcIdFunc");
    std::function<void (int,MessageID &id,std::string &framename)> funccallback=nullptr;
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    ret=fun2(chnName,funccallback);
    if(ret==SUCCESS)
        Usermanager->registerIdCalcFunc(chnName,funccallback);
    return ret;
}

int  GetLinDbHandle(const char *chnName, PDatabase *handle,int* type)
{
    typedef int(*FUNC)(const char *, PDatabase* );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetLdfHandle");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,handle);
    return ret;
}

int  ChangeLinSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_int64_t rawValue)
{
    typedef int(*FUNC)(const char *, const char*,const char*,c_int64_t );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbChangeLinSignalRawValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawValue);
    return ret;
}

int  ChangeLinSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    typedef int(*FUNC)(const char *, const char*,const char*,double phyNalue );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbChangeLinSignalPhyValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,phyNalue);
    return ret;
}

int  LinMasterSendFrameId(const char *chnName, const char *frameName)
{
    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbMakeLinMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray data;
    int ret=func(chnName,frameName,id,data);
    if(ret==SUCCESS)
        ret= LinMasterSendHead(chnName,id.linId.linId);
    return ret;
}

int  LinMasterSendFrame(const char *chnName, const char *frameName, c_uint8_t autoCheckSum,c_uint8_t userchecnsum)
{
    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbMakeLinMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray data;
    int ret=func(chnName,frameName,id,data);
    if(ret==SUCCESS)
    {
        if(!autoCheckSum)
            data.push_back(userchecnsum);
        ret= LinMasterSendHeadWithData(chnName,id.linId.linId,data.data(),data.size(),autoCheckSum);
    }
    return ret;
}

int  LinSlaveSetFrame(const char *chnName, const char *frameName, c_uint8_t autoCheckSum,c_uint8_t userchecnsum)
{
    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbMakeLinMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray data;
    int ret=func(chnName,frameName,id,data);
    if(ret==SUCCESS)
    {
        if(!autoCheckSum)
            data.push_back(userchecnsum);
        ret= SetLinSlaveData(chnName,id.linId.linId,data.data(),data.size(),autoCheckSum,false);
        if(ret==SUCCESS)
        {
            ret= EnableLinSlaveData(chnName,id.linId.linId,true,false);
        }
    }
    return ret;
}

int  GetLinSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_uint64_t *rawValue)
{
    typedef int(*FUNC)(const char *, const char*,const char *signalName, c_uint64_t *rawValue );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetLinSignalRawValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawValue);
    return ret;
}

int  GetLinSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    typedef int(*FUNC)(const char *, const char*,const char *signalName, double *phyValue );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetLinSignalPhyValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,phyValue);
    return ret;
}

int  GetLinSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t rawDataLen, double *phyValue)
{
    typedef int(*FUNC)(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, double *phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetLinSignalPhyValueFromRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawData,rawDataLen,phyValue);
    return ret;
}

int  GetAllLinFrameNames(const char *chnName, char msgsName[][120], int *number)
{
    typedef int(*FUNC)(const char *chnName, char msgsName[][120], int *number);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetAllLinFrameNames");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,msgsName,number);
    return ret;
}

int  GetAllLinFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number, bool getOutputFrame)
{
    typedef int(*FUNC)(const char *chnName, const char *ecuName, char msgsName[][120], int *number);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetAllLinFrameNamesInEcu");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,ecuName,msgsName,number);
    return ret;
}

int  GetAllLinSignalNames(const char *chnName, char signalNames[][120], int *number)
{
    typedef int(*FUNC)(const char *chnName, char signalNames[][120], int *number);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetAllLinSignalNames");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,signalNames,number);
    return ret;
}

int  GetLinSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
{
    typedef int(*FUNC)(const char *chnName, const char *frameName, char signalNames[][120], int *number);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetLinSignalsInFrame");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalNames,length);
    return ret;
}

int wbRecvMsgByLinHandleExt(const C_HANDLE handle, c_uint8_t *flag, c_uint8_t *id, c_uint8_t *dataptr,
                            c_uint8_t *readDataLen, c_uint8_t *checkSum, c_uint64_t *timeInfo,
                            c_uint16_t *errCode, c_uint32_t maxWaitTime, c_int8_t msgName[], c_int8_t portName[])
{
    RxDataMessage rxMess={};
    c_uint32_t leng=1;
    int ret= RecvMsgByHandle(handle,&rxMess,&leng,maxWaitTime);
    if(ret)
        return ret;
    memcpy(timeInfo,&rxMess.m_timestamp,sizeof(c_uint64_t));
    strncpy(portName,rxMess.chnName,MAX_PORTNAME_LEN);
    strncpy(msgName,rxMess.frameName,120);
    *errCode=rxMess.m_errCode.errCodeRaw;

    *flag=rxMess.isTx?1:0;
    *id=rxMess.m_Id.linId.linId;
    if(rxMess.dataLeng==0)
    {
        * readDataLen=0;
        return SUCCESS;
    }
    auto dlc=rxMess.dataLeng;
    if(rxMess.m_errCode.errCode.codeNumber==0)
    {
        dlc-=1;
        //校验和
        SET_BIT(*flag,1);
        *checkSum=rxMess.data.normalLenData[dlc];
    }
    if(*readDataLen<dlc)
        return ERR_NO_ENOUGH_SPACE;
    *readDataLen=dlc;

    //LIN最后一字节数据为校验和
    memcpy(dataptr,rxMess.data.normalLenData,dlc);

    return SUCCESS;
}

int  RecvLinMsgExt(const c_int8_t *chnName, c_uint8_t *flag, c_uint8_t *id,
                    c_uint8_t *data, c_uint8_t *dataLen, c_uint8_t *checkSum,
                    c_uint64_t *timestamp, c_uint16_t *errorcode, c_int8_t* msgName, c_uint32_t maxWaitTime)
{
    std::string port(chnName);
    RxDataMessage rxMess{};
    c_uint32_t leng=1;
    int ret=Usermanager->readMessage(port,Proto_LIN,&rxMess,&leng,maxWaitTime);
    if(ret)
        return ret;
    memcpy(timestamp,&rxMess.m_timestamp,sizeof(c_uint64_t));
    *errorcode=rxMess.m_errCode.errCodeRaw;
    /// @date: 2023.11.30 change by mahg
    /// @brief:正常情况都有校验码，错误时无校验码
    // if(rxMess.option.LinOption.needAddChecksum&0x01)
    //   SET_BIT(fg,1);  改为291行
    *flag=rxMess.isTx?1:0;
    *id=rxMess.m_Id.linId.linId;
    if(rxMess.dataLeng==0)
    {
        * dataLen=0;
        return SUCCESS;
    }
    auto dlc=rxMess.dataLeng;
    if(rxMess.m_errCode.errCode.codeNumber==0)
    {
        dlc-=1;
        //校验和
        SET_BIT(*flag,1);
        *checkSum=rxMess.data.normalLenData[dlc];
    }
    if(*dataLen<dlc)
        return ERR_NO_ENOUGH_SPACE;
    *dataLen=dlc;

    //LIN最后一字节数据为校验和
    memcpy(data,rxMess.data.normalLenData,dlc);
    strncpy(msgName,rxMess.frameName,120);
    return SUCCESS;
}

int  LinSlaveDelFrame(const char *chnName, const char *frameName)
{
    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbMakeLinMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray data;
    int ret=func(chnName,frameName,id,data);
    if(ret==SUCCESS)
    {
        ret= ClearLinSlaveData(chnName,id.linId.linId);
    }
    return ret;
}

int  CreateScheduleTable(const char *chnName, const char *scheduleTableName)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;

    std::static_pointer_cast<LinPort>(openPort.second)->creatSchedule(std::string(scheduleTableName));
    return SUCCESS;

}

int  SetLinSignalPhyValueToFrameRaw(const char *chnName, c_uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    typedef int(*FUNC)(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbSetLinSignalPhyValueToFrameRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,rawData,dataLen,frameName,signalName,phyValue);
    return ret;
}

int  SetLinSignalRawValueToFrameRaw(const char *chnName, c_uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t rawValue)
{
    typedef int(*FUNC)(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbSetLinSignalRawValueToFrameRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,rawData,dataLen,frameName,signalName,rawValue);
    return ret;
}

int  DestroyScheduleTable(const char *chnName, const char *scheduleTableName)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;

    std::static_pointer_cast<LinPort>(openPort.second)->destroySchedule(std::string(scheduleTableName));
    return SUCCESS;
}

int  AddScheduleData(const char *chnName, const char *scheduleTableName, c_uint8_t id, c_uint8_t *data, c_uint8_t dataLen, c_uint8_t autoCheckSum, c_uint8_t checkSumData, c_uint32_t delayTime)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    LINID linId;
    linId.linId=id;
    PScheduleData shdata=std::make_unique<NormalScheduleData>(linId,data,dataLen,autoCheckSum,checkSumData,delayTime);
    std::static_pointer_cast<LinPort>(openPort.second)->addScheduleData(std::string(scheduleTableName),shdata);
    return SUCCESS;
}

int  AddScheduleLdfFrame(const char *chnName, const char *scheduleTableName, const char *frameName, c_uint8_t sendData, c_uint8_t useUserChecksum, c_uint8_t userCheckSum, c_uint32_t delayTime)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;

    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbMakeLinMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray data;
    int ret=func(chnName,frameName,id,data);
    if(ret==SUCCESS)
    {
        if(!sendData)
            data.clear();
        PScheduleData shdata=std::make_unique<NormalScheduleData>(id.linId,data.data(),data.size(),bool(useUserChecksum),userCheckSum,delayTime);
        std::static_pointer_cast<LinPort>(openPort.second)->addScheduleData(std::string(scheduleTableName),shdata);
        return SUCCESS;
    }
    return ret;
}

int  RemoveScheduleData(const char *chnName, const char *scheduleTableName, c_uint8_t id)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    LINID linId;
    linId.linId=id;
    linId.reserved1=0;
    std::static_pointer_cast<LinPort>(openPort.second)->removeScheduleData(std::string(scheduleTableName),linId);
    return SUCCESS;
}

int  RemoveScheduleLdfFrame(const char *chnName, const char *scheduleTableName, const char *frameName)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;

    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbMakeLinMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray data;
    int ret=func(chnName,frameName,id,data);
    if(ret==SUCCESS)
    {
        std::static_pointer_cast<LinPort>(openPort.second)->removeScheduleData(std::string(scheduleTableName),id.linId);
        return SUCCESS;
    }
    return ret;
}

int  StartScheduleTable(const char *chnName)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    std::static_pointer_cast<LinPort>(openPort.second)->startSchedule();
    return SUCCESS;
}

int  StopScheduleTable(const char *chnName)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    std::static_pointer_cast<LinPort>(openPort.second)->stopSchedule();
    return SUCCESS;
}

int  SendDoLinDataWaitResp(const c_int8_t *chnName,
                            c_uint8_t*  data,
                            c_uint16_t  dataLen,
                            c_uint8_t   useNad7f,
                            c_uint32_t  maxSendReqTime, //ms
                            c_uint8_t   needResp,
                            c_uint16_t  recvRespDelay, //ms
                            c_uint32_t  maxRecvRespTime, //ms
                            c_uint32_t  maxTimeIfNRC78,//ms
                            c_uint8_t*  recvNRC78,
                            c_uint8_t* respNad,
                            c_uint8_t* respData,
                            c_uint16_t* respDataLen
                            )
{
    std::string port(chnName);
    TxDataMessage message;
    message.data=data;
    message.dataLen=dataLen;
    message.m_Id.msgid=0;
    message.option.LinOption.needAddChecksum=useNad7f;
    uByteArray resp;
    uint8_t nrc78=0;
    int ret=Usermanager->sendDiagnoseMessageWaitResp(port,Proto_LIN,
                                                       &message,
                                                       maxSendReqTime,
                                                       needResp,recvRespDelay,
                                                       resp,
                                                       nrc78,maxRecvRespTime,maxTimeIfNRC78);
    *recvNRC78=nrc78;
    if(ret||message.dataLen==0)
    {
        *respDataLen=0;
        return ret;
    }
    if(!needResp)
        return SUCCESS;
    uByteArray last(resp.end()-8-2,resp.end());
    if(last.at(1)) //下位机返回错误
    {
        *respDataLen=0;
        /// @date: 2025.06.23 change by mahg
        /// @brief:有错误时不只返回错误，也会返回错误模块
        // return data.at(1);
        return changeEndian(*(c_uint16_t*)(last.data()));
    }
    *respNad=resp.at(6);

    resp.erase(resp.begin(),
              resp.begin()+2/*协议头和实例*/+1/*控制字节*/+4/*id字段*/);
    resp.erase(resp.end()-8/*时间戳*/-2/*故障码*/,resp.end());

    if(resp.size()>*respDataLen)
        return ERR_NO_ENOUGH_SPACE;
    memcpy(respData,resp.data(),resp.size());
    *respDataLen=resp.size();
    return SUCCESS;
}

int  ClearDoLinRespBuffer(const c_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->clearDiagRespBuffer(port,NOT_CERTAIN);
}

int  AddScheduleDataExt(const char *chnName, const char *scheduleTableName, LinScheduleTableMsg *msg)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    PScheduleData shdata=std::make_unique<NormalScheduleData>(msg->id,msg->data,msg->dataLen,msg->useUserCheckSum,msg->UserCheckSum,msg->delay);
    std::static_pointer_cast<LinPort>(openPort.second)->addScheduleData(std::string(scheduleTableName),shdata);
    return SUCCESS;
}

int  SetScheduleEnabled(const char *chnName, const char *scheduleTableName, bool enable)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return std::static_pointer_cast<LinPort>(openPort.second)->setSchetableEnabled(std::string(scheduleTableName),enable);
}


int  AddDiagnosticReqToSchedule(const char *chnName, const char *scheduleTableName, const char *diagName, const DeBusDevice::LinDiagScheduleTableMsg *diagMsg)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    PScheduleData shdata(new DiagScheduleData(diagName,diagMsg));
    std::static_pointer_cast<LinPort>(openPort.second)->addScheduleData(std::string(scheduleTableName),shdata);
    return SUCCESS;
}

int  RemoveDiagnosticReqFromSchedule(const char *chnName, const char *scheduleTableName, const char *diagName)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    std::static_pointer_cast<LinPort>(openPort.second)->removeScheduleData(std::string(scheduleTableName),std::string(diagName));
    return SUCCESS;
}

int  ChangeDiagnosticReqDataInSchedule(const char *chnName, const char *scheduleTableName, const char *diagName, const c_uint8_t *data, c_uint16_t dataLen)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    PScheduleData shdata=std::make_shared<DiagScheduleData>(diagName,data,dataLen);
    std::static_pointer_cast<LinPort>(openPort.second)->changeScheduleData(std::string(scheduleTableName),shdata);
    return SUCCESS;
}

int  StartDoLinAutoTesterPresent(const c_int8_t *chnName, c_uint32_t maxDelayTime, DIAGRESPCALLBack respCallback)
{
    return Usermanager->startAutoTesterPresent(chnName,0,maxDelayTime,respCallback);
}

int  StopDoLinAutoTesterPresent(const c_int8_t *chnName)
{
    return Usermanager->stopAutoTesterPresent(chnName);
}

int  GetLinSignalRawValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t rawDataLen, c_uint64_t *rawValue)
{
    typedef int(*FUNC)(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, c_uint64_t *phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbGetLinSignalRawValueFromRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawData,rawDataLen,rawValue);
    return ret;
}

int ModifyScheduleData(const char *chnName, const char *scheduleTableName, c_uint8_t id, c_uint8_t *data, c_uint8_t dataLen, c_uint8_t autoCheckSum, c_uint8_t checkSumData, c_uint32_t delayTime)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    LINID linId;
    linId.linId=id;
    PScheduleData shdata=std::make_unique<NormalScheduleData>(linId,data,dataLen,autoCheckSum,checkSumData,delayTime);
    std::static_pointer_cast<LinPort>(openPort.second)->addScheduleData(std::string(scheduleTableName),shdata);
    return SUCCESS;
}

int AddScheduleLdfFrameExt(const char *chnName, const char *scheduleTableName, const char *frameName, c_uint8_t *data, c_uint8_t dataLen, c_uint8_t useUserChecksum, c_uint8_t userCheckSum, c_uint32_t delayTime)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;

    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbMakeLinMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray dbdata;
    int ret=func(chnName,frameName,id,dbdata);
    if(ret==SUCCESS)
    {
        PScheduleData shdata=std::make_unique<NormalScheduleData>(id.linId,data,dataLen,bool(useUserChecksum),userCheckSum,delayTime);
        std::static_pointer_cast<LinPort>(openPort.second)->addScheduleData(std::string(scheduleTableName),shdata);
        return SUCCESS;
    }
    return ret;
}

int ModifyScheduleLdfFrameData(const char *chnName, const char *scheduleTableName, const char *frameName, c_uint8_t *data, c_uint8_t dataLen, c_uint8_t useUserChecksum, c_uint8_t userCheckSum, c_uint32_t delayTime)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==Proto_UNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=Proto_LIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;

    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("dbMakeLinMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray dbdata;
    int ret=func(chnName,frameName,id,dbdata);
    if(ret==SUCCESS)
    {
        return ModifyScheduleData(chnName,scheduleTableName,id.linId.linId,data,dataLen,useUserChecksum,userCheckSum,delayTime);
    }
    return ret;
}
