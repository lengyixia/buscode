#include "SDev_CAN.h"
#include <list>
#include <string>
#include "SDev_Types.h"
#include "factoryglobal.h"
#include "usermanager.h"
#include "icommunication.h"

std::map<CanBaudrate,c_uint8_t> CanRateMap{
    {BAUDRATE_50000,15},
    {BAUDRATE_100000,14},
    {BAUDRATE_125000,13},
    {BAUDRATE_160000,12},
    {BAUDRATE_200000,11},
    {BAUDRATE_250000,10},
    {BAUDRATE_400000,9},
    {BAUDRATE_500000,8},
    {BAUDRATE_800000,7},
    {BAUDRATE_1000000,6},
    {BAUDRATE_1250000,5},
    {BAUDRATE_1600000,4},
    {BAUDRATE_2000000,3},
    {BAUDRATE_2500000,2},
    {BAUDRATE_4000000,1},
    {BAUDRATE_5000000,0}
};

int SDev_GetCanChns(c_int8_t *portinfo, c_uint16_t length)
{
    std::list<std::string> list;
    auto ret=CommInstance->getAllPorts(WizbusCAN,list);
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
    strncpy(portinfo,str.c_str(),length);
    return SUCCESS;
}

int SDev_OpenCanChn(const c_int8_t *portname, c_uint16_t buffersize)
{
    if(Usermanager->portIsOpen(portname))
        return SUCCESS;
    if(!CommInstance->getIsPortHasRequested())
        CommInstance->getAllPorts();
    if(!CommInstance->isPortNameValid(portname))
        return NO_PORT_FOUND;
    auto protocol=CommInstance->getPortProtocol(portname);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->OpenPort(portname,buffersize);
}

int SDev_CloseCanChn(const c_int8_t *portname)
{
    std::string port(portname);
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->ClosePort(port);
}

static int sendCanSetCommandCheckOk(const std::string& portname,const uByteArray& command,bool isDiagnose)
{
    uByteArray response;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,WizbusCAN,command,isDiagnose,response,MAX_RESPONSE_TIME);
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

static int sendCanSetCommandWaitResponse(const std::string& portname,const uByteArray& command,bool isDiagnose,uByteArray& response,uint32_t maxwaittime)
{
    uByteArray res;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,WizbusCAN,command,isDiagnose,res,MAX_RESPONSE_TIME);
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

int SDev_SetCanBaudrate(const c_int8_t *portname, c_uint64_t baudrate)
{
    if(CanRateMap.find((CanBaudrate)baudrate)==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
    uByteArray arr={0x14};
    arr.emplace_back(CanRateMap[(CanBaudrate)baudrate]);
    int ret=sendCanSetCommandCheckOk(portname,arr,false);
    return ret;
}

int  SDev_SetCanDataBaudrate(const c_int8_t *portname,
                         c_uint64_t baudrate)
{
    if(CanRateMap.find((CanBaudrate)baudrate)==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
    uByteArray arr={0x15};
    arr.emplace_back(CanRateMap[(CanBaudrate)baudrate]);
    int ret=sendCanSetCommandCheckOk(portname,arr,false);
    return ret;
}

int    SDev_EnableCanBusloadCal(const c_int8_t *portname,
                             c_uint8_t enable)
{
    std::string port(portname);
    PortOption option;
    bool su=CommInstance->getPortOption(port,option);
    if(!su)
        return NO_PORT_FOUND;
    uByteArray data{0x21};
    data.emplace_back(enable);
    int ret=sendCanSetCommandCheckOk(portname,data,false);
    return ret;
}


int    SDev_ReadCanErrorStatistics(const c_int8_t *chnName,
                       c_uint8_t *rxEffNumber, c_uint8_t *txEffNumber, c_uint32_t *lostNumber,
                       c_uint64_t* time)
{
    std::string port(chnName);
    return Usermanager->readCanErrors(port,rxEffNumber,txEffNumber,lostNumber,time);
}

int    SDev_GetCanBusloadCalState(const c_int8_t *portname,
                             c_uint8_t *enable)
{
    std::string port(portname);
    uByteArray arr{0x21};
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(0);
    }
    return ret;
}

int    SDev_GetCanDataBaudrate(const c_int8_t *portname,
                         c_uint64_t* baudrate)
{
    std::string port(portname);
    uByteArray arr{0x15};
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        c_uint8_t baud=response.at(0);
        for(auto iter=CanRateMap.begin();iter!=CanRateMap.end();iter++)
        {
            if(iter->second==baud)
            {
                *baudrate= iter->first;
                return SUCCESS;
            }
        }
        return ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;
}

int  SDev_GetCanBaudrate(const c_int8_t *portname, c_uint64_t* baudrate)
{
    std::string port(portname);
    uByteArray arr{0x14};
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        c_uint8_t baud=response.at(0);
        for(auto iter=CanRateMap.begin();iter!=CanRateMap.end();iter++)
        {
            if(iter->second==baud)
            {
                *baudrate= iter->first;
                return SUCCESS;
            }
        }
        return ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;
}

int    SDev_SetCanfdOption(const c_int8_t *portname,
                     c_uint8_t enable,  //是否启用
                     c_uint8_t brsenbale //是否可变波特率
                     )
{
    std::string port(portname);
    uByteArray arr={0x11};
    arr.emplace_back(enable);
    arr.emplace_back(brsenbale);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int    SDev_GetCanfdOption(const c_int8_t *portname,
                     c_uint8_t *enable,
                     c_uint8_t *brs
                     )
{
    std::string port(portname);
    uByteArray arr{0x11};
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(0);
        *brs=response.at(1);
    }
    return ret;
}

int    SDev_SetCanWorkMode(const c_int8_t *portname,
                     c_uint8_t mode  //0：normal mode，1：listen only mode
                     )
{
    std::string port(portname);
    uByteArray arr={0x03};
    arr.emplace_back(mode);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int    SDev_GetCanWorkMode(const c_int8_t *portname,
                     c_uint8_t* mode  //0：normal mode，1：listen only mode
                     )
{
    std::string port(portname);
    uByteArray arr{0x03};
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        *mode=response.at(0);
    }
    return ret;
}

int    SDev_EnableCanResistor(const c_int8_t *portname,
                          c_uint8_t enable  //0：不启用，1：启用
                          )
{
    std::string port(portname);
    uByteArray arr={0x30};
    arr.emplace_back(enable);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int    SDev_GetCanResistorState(const c_int8_t *portname,
                            c_uint8_t* enable  //0：不启用，1：启用
                            )
{
    std::string port(portname);
    uByteArray arr{0x30};
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(0);
    }
    return ret;
}


int    SDev_SetCanSamplePoint(const c_int8_t *portname,
                        const SamplePoint *samplePoint, c_uint8_t option, c_uint8_t isDataField)
{
    if(CanRateMap.find(CanBaudrate(samplePoint->baudrate))==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string port(portname);
    uByteArray arr;
    if(isDataField)
        arr.emplace_back(0x13);
    else
        arr.emplace_back(0x12);
    arr.emplace_back(CanRateMap[((CanBaudrate)samplePoint->baudrate)]);
    uint16_t sample=samplePoint->sample*10;
    sample=changeEndian(sample);
    arr.insert(arr.end(),(char*)(&sample),(char*)(&sample)+2);
    arr.emplace_back(option);
    arr.emplace_back(samplePoint->pro_seg);
    arr.emplace_back(samplePoint->phase_seg1);
    arr.emplace_back(samplePoint->phase_seg2);
    arr.emplace_back(samplePoint->preDivider);
    arr.emplace_back(samplePoint->rJumpwidth);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int    SDev_GetCanSamplePoint(const c_int8_t *chnName,
                        c_uint8_t* option,
                        SamplePoint* sample,
                        c_uint8_t isDataField)
{
    std::string port(chnName);
    uByteArray arr;
    if(isDataField)
        arr.emplace_back(0x13);
    else
        arr.emplace_back(0x12);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<9)
            return ERR_DEVICE_RESPONSE_INVALID;
        c_uint8_t baud=response.at(0);
        sample->baudrate=0;
        for(auto iter=CanRateMap.begin();iter!=CanRateMap.end();iter++)
        {
            if(iter->second==baud)
            {
                sample->baudrate= iter->first;
            }
        }
        if(sample->baudrate==0)
            return ERR_DEVICE_RESPONSE_INVALID;
        uint16_t sampler;
        memcpy(&sampler,response.data()+1,2);
        sampler=changeEndian(sampler);
        sample->sample=sampler/10.0;
        *option=response.at(3);
        sample->pro_seg=response.at(4);
        sample->phase_seg1=response.at(5);
        sample->phase_seg2=response.at(6);
        sample->preDivider=response.at(7);
        sample->rJumpwidth=response.at(8);
    }
    return ret;
}

int    SDev_EnableDoCanByChn(const c_int8_t *portname,
                       c_uint8_t enbale)
{
    std::string port(portname);

    /// @date: 2024.03.05 change by mahg
    /// @brief:增加 af 80 a3 管理设备功能使能的处理
    PortOption option;
    bool su=CommInstance->getPortOption(port,option);
    if(!su)
        return NO_PORT_FOUND;
    uByteArray cmd={0xaf,0x80,0xa3};
    uByteArray resp;
    int ret=Usermanager->sendDevSettingCommandWaitAnswer(std::get<2>(option).first,cmd,resp,1000);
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
            if(arr.at(0)!=0x02)
            {
                newCmd.insert(newCmd.end(),arr.begin(),arr.end());
            }
            else
            {
                value=(arr.at(1)<<8)+arr.at(2);
                //启用或停用这一路ISOTP
                if(enbale)
                    value |= (1<<std::get<1>(option));
                else
                    value &= ~(1<<std::get<1>(option));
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
    ret=Usermanager->sendDevSettingCommand(std::get<2>(option).first,cmd);
    if(ret)
        return ret;
    /// @date: 2025.11.06 change by mahg
    /// @brief:当禁用时，已经从系统层面把A2命令给禁用了，所以禁用时不用发A2命令
    if(enbale)
    {
        uByteArray arr={0x01};
        arr.emplace_back(enbale);
        ret=sendCanSetCommandCheckOk(port,arr,true);
    }
    return ret;
}

int    SDev_GetDoCanEnableState(const c_int8_t *chnName,
                          c_uint8_t* enable)
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x1);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(0);
    }
    return ret;
}

int    SDev_ClearDoCanConfig(const c_int8_t *portname)
{
    std::string port(portname);
    uByteArray arr={0xc0};
    int ret=sendCanSetCommandCheckOk(port,arr,true);
    return ret;
}

int    SDev_EnableDoCanCanfd(const c_int8_t *portname,
                       c_uint8_t enbale, c_uint8_t dlc)
{
    std::string port(portname);
    uByteArray arr={0x02};
    arr.emplace_back(enbale);
    arr.emplace_back(dlc);
    int ret=sendCanSetCommandCheckOk(port,arr,true);
    return ret;
}

int    SDev_GetDoCanCanfdState(const c_int8_t *chnName,
                         c_uint8_t* enable,
                         c_uint8_t* dlc
                         )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x2);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(0);
        *dlc=response.at(1);
    }
    return ret;
}

int    SDev_SetDoCanIds(const c_int8_t *portname,
                  c_uint32_t requestId,
                  c_uint32_t responseID
                  )
{
     std::string port(portname);
    uByteArray arr={0x10};
    requestId=changeEndian(requestId);
    arr.insert(arr.end(),(char*)(&requestId),(char*)(&requestId)+4);
    responseID=changeEndian(responseID);
    arr.insert(arr.end(),(char*)(&responseID),(char*)(&responseID)+4);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    SDev_GetDoCanIds(const c_int8_t *chnName,
                  c_uint32_t* reqId, //请求的ID
                  c_uint32_t* resId  //应答的ID
                  )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x10);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<8)
            return ERR_DEVICE_RESPONSE_INVALID;
        auto v=*(c_uint32_t*)response.data();
        *reqId=changeEndian(v);
        v=*(c_uint32_t*)(response.data()+4);
        *resId=changeEndian(v);
    }
    return ret;
}

int    SDev_SetDoCanReqExtId(const c_int8_t *portname,
                       c_uint8_t requestExtId,
                       c_uint8_t enable
                       )
{
    std::string port(portname);
    uByteArray arr={0x11};
    arr.emplace_back(requestExtId);
    arr.emplace_back(enable);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    SDev_GetDoCanReqExtId(const c_int8_t *chnName,
                       c_uint8_t* reqExtId,
                       c_uint8_t* enable
                       )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x11);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *reqExtId=response.at(0);
        *enable=response.at(1);
    }
    return ret;
}

int    SDev_SetDoCanReqPadding(const c_int8_t *portname,
                             c_uint8_t padding,
                             c_uint8_t enable
                             )
{
     std::string port(portname);
    uByteArray arr={0x12};
    arr.emplace_back(padding);
    arr.emplace_back(enable);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    SDev_GetDoCanReqPadding(const c_int8_t *chnName,
                             c_uint8_t* padding,
                             c_uint8_t* enable
                             )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x12);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *padding=response.at(0);
        *enable=response.at(1);
    }
    return ret;
}

int    SDev_SetDoCanRespExtId(const c_int8_t *portname,
                        c_uint8_t respon_externId,
                        c_uint8_t enable
                        )
{
     std::string port(portname);
    uByteArray arr={0x21};
    arr.emplace_back(respon_externId);
    arr.emplace_back(enable);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    SDev_GetDoCanRespExtId(const c_int8_t *chnName,
                        c_uint8_t* respExtId,
                        c_uint8_t* enable
                        )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x21);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *respExtId=response.at(0);
        *enable=response.at(1);
    }
    return ret;
}

int    SDev_SetDoCanFlowControlSTmin(const c_int8_t *portname,
                               c_uint8_t stmin
                               )
{
     std::string port(portname);
    uByteArray arr={0x32};
    arr.emplace_back(stmin);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    SDev_GetDoCanFlowControlSTmin(const c_int8_t *chnName,
                               c_uint8_t* stmin
                               )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x32);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *stmin=response.at(0);
    }
    return ret;
}

int    SDev_SetDoCanFlowControlBlockSize(const c_int8_t *portname,
                                   c_uint8_t blocksize
                                   )
{
    std::string port(portname);
    uByteArray arr={0x33};
    arr.emplace_back(blocksize);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    SDev_GetDoCanFlowControlBlockSize(const c_int8_t *chnName,
                                   c_uint8_t* blocksize
                                   )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x33);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *blocksize=response.at(0);
    }
    return ret;
}

int    SDev_SetDoCanFlowControlPadding(const c_int8_t *portname,
                                     c_uint8_t padding,
                                     c_uint8_t enable
                                     )
{
     std::string port(portname);
    uByteArray arr={0x34};
    arr.emplace_back(padding);
    arr.emplace_back(enable);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    SDev_GetDoCanFlowControlPadding(const c_int8_t *chnName,
                                     c_uint8_t* padding,
                                     c_uint8_t* enable
                                     )
{
    std::string port(chnName);
    uByteArray arr;
    arr.emplace_back(0x34);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,true,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *padding=response.at(0);
        *enable=response.at(1);
    }
    return ret;
}

int    SDev_SendDoCanData(const c_int8_t *portname,
                    c_uint8_t* data,  //请求
                    c_uint16_t dataLen,
                    c_uint8_t option,
                    c_uint32_t  maxTime)
{
    std::string port(portname);
    TxDataMessage message;
    message.data=data;
    message.dataLen=dataLen;
    message.option.CanOption.option=option;

    int ret=Usermanager->sendMessage(port,WizbusCAN,&message,true,maxTime);
    return ret;
}

int SDev_RecvDoCanData(const c_int8_t *portname,
                    c_uint8_t* requestdata,  //请求
                    c_uint16_t* requestLen, //请求长度
                    c_uint16_t maxWaitTime
                    )
{
     std::string port(portname);
    uByteArray arr;
    int ret=Usermanager->readOneDiagnoseMessage(port,arr,maxWaitTime);
    if(ret==SUCCESS)
    {
        uByteArray data(arr.end()-8-2,arr.end());
        if(data.at(1)) //下位机返回错误
        {
          *requestLen=0;
        /// @date: 2025.06.23 change by mahg
        /// @brief:有错误时不只返回错误，也会返回错误模块
           // return data.at(1);
           return changeEndian(*(c_uint16_t*)(data.data()));
        }

        arr.erase(arr.begin(),
                               arr.begin()+2/*协议头和实例*/+1/*控制字节*/+4/*id字段*/);
        arr.erase(arr.end()-8/*时间戳*/-2/*故障码*/,arr.end());
        if(arr.size()>*requestLen)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(requestdata,arr.data(),arr.size());
        *requestLen=arr.size();
    }
    else
        *requestLen=0;
    return ret;
}

int SDev_SetRecvDoCanDataCallBack(const c_int8_t *portname,
                               DIAGDATA_FUNCTION_OBJ func
                               )
{
    std::string port(portname);
    auto cfunc=std::bind(func,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
    return Usermanager->setDoCanRecvCallBack(port,cfunc);
}

int SDev_ClearRecvDoCanDataCallBack(const c_int8_t *portname
                                 )
{
    std::string port(portname);
    return Usermanager->clearDoCanRecvCallBack(port);
}

int    wbGetCanDataDefaultSamplePoint(const c_int8_t *portname,
                                   c_uint64_t rate,
                                   c_float32_t samplepoint,
                                   c_uint8_t* option,
                                   c_uint8_t* pro_seg,
                                   c_uint8_t* phase_seg1,
                                   c_uint8_t* phase_seg2,
                                   c_uint8_t* preDivider,
                                   c_uint8_t* rJumpwidth
                                   )
{

    if(CanRateMap.find(CanBaudrate(rate))==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
     std::string port(portname);
    uByteArray arr{0x13};
    arr.emplace_back(CanRateMap[(CanBaudrate(rate))]);
    c_uint16_t samp=samplepoint*10;
    samp=changeEndian(samp);
    arr.insert(arr.end(),(char*)(&samp),(char*)(&samp)+2);
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<6)
            return ERR_DEVICE_RESPONSE_INVALID;
        *option=response.at(0);
        *pro_seg=response.at(1);
        *phase_seg1=response.at(2);
        *phase_seg2=response.at(3);
        *preDivider=response.at(4);
        *rJumpwidth=response.at(5);
    }
    return ret;
}

int    SDev_SendCanDataMsg(const c_int8_t *portname,
                         c_uint32_t id, //can消息Id
                         c_uint8_t* data,//数据
                         c_uint8_t dataLen, //数据长度
                         c_uint8_t useCanFd  //是否使用canFd
                         )
{
    std::string port(portname);
    TxDataMessage txmess;
    txmess.m_Id.canId=id;
    txmess.data=data;
    txmess.dataLen=dataLen;
    txmess.option.CanOption.option=useCanFd;
    return Usermanager->sendMessage(port,WizbusCAN,&txmess,false);
}

int    SDev_SendCanRemoteMsg(const c_int8_t *portname,
                           c_uint32_t id, //can消息Id
                           c_uint8_t dlc, //需要获得的数据长度
                           c_uint8_t useCanFd //是否使用canFd
                           )
{
     std::string port(portname);
    TxDataMessage txmess;
    txmess.m_Id.canId=id;
    txmess.dataLen=dlc;
    txmess.option.CanOption.option=useCanFd;
    txmess.option.CanOption.frameType=1;
    return Usermanager->sendMessage(port,WizbusCAN,&txmess,false);
}

int    SDev_RecvCanMsg(const c_int8_t *portname,
                     c_uint8_t* flag,//bit7:canfd指示，bit6：brs指示，bit0：tx指示
                     c_uint32_t* id, //can消息Id
                     c_uint8_t* dataptr,//接收数据的数组
                     c_uint8_t* readDataLen, //本帧接收到的数据长度
                     c_uint64_t* timeinfo, //消息时间
                     c_uint16_t* errcode , //错误码
                     c_uint32_t maxWaitTime  //最长读取时间 ms
                     )
{
    std::string port(portname);
    RxDataMessage rxMess;
    memset(&rxMess,0,sizeof(RxDataMessage));
    c_uint32_t leng=1;
    int ret=Usermanager->readMessage(port,WizbusCAN,&rxMess,&leng,maxWaitTime);
    if(ret)
        return ret;
    if((*readDataLen)<rxMess.dataLeng)
    {
        return ERR_NO_ENOUGH_SPACE;
    }
    c_uint8_t ff=0;
    ff=rxMess.option.CanOption.option;
    rxMess.isTx?SET_BIT(ff,0):ff;
    *flag=ff;
    *id=rxMess.m_Id.canId;
    memcpy(dataptr,rxMess.data,rxMess.dataLeng);
    *readDataLen=rxMess.dataLeng;

    memcpy(timeinfo,&rxMess.m_timestamp,sizeof(c_uint64_t));
    *errcode=rxMess.m_errCode.errCodeRaw;
    return SUCCESS;
}

int    SDev_ClearCanRecvQueue(c_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->clearRxMessageBuffer(port,WizbusCAN);
}

static void analysisCandata(CanRecvCallBack callback,PRxMsg messag)
{
    c_uint8_t ff=0;
    ff=messag->option.CanOption.option;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    callback(ff,messag->m_Id.canId,messag->dataLeng,messag->data
             ,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

int   SDev_ReadCanBusLoad(const c_int8_t *chnName, c_uint16_t* percent, c_uint64_t *time)
{
    std::string port(chnName);
    return Usermanager->readCurrentBusLoad(port,percent,time);
}


int SDev_SetCanRecvCallBack(c_int8_t *portname,
                         CanRecvCallBack callback)
{
    std::string port(portname);
    auto func=std::bind(analysisCandata,callback,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,WizbusCAN,func);
}



int SDev_ClearCanRecvCallBack(c_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->clearRxMessageCallBack(port,WizbusCAN);
}

int  SDev_SetCanBusloadCallback(const c_int8_t *portname,
                             BusLoadCallBack callback)
{
    std::string port(portname);
    auto func=std::bind(callback,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
    return Usermanager->setRecvBusLoadCallback(port,func);
}

int SDev_ClearCanBusloadCallback(const c_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->setRecvBusLoadCallback(port,nullptr);
}

int SDev_SetCanErrorCallback(const c_int8_t *chnName,
                     BusErrorCallBack callback)
{
    std::string port(chnName);
    auto func=std::bind(callback,std::placeholders::_1,
                          std::placeholders::_2,
                          std::placeholders::_3,
                          std::placeholders::_4,
                          std::placeholders::_5
                          );
    return Usermanager->setRecvErrCallback(port,WizbusCAN,func);
}

int SDev_ClearCanErrorCallback(const c_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->clearRecvErrCallback(port);
}

int SDev_EnableRecvByCanChn(const c_int8_t *chnName, c_int8_t enable)
{
    std::string port(chnName);
   return Usermanager->setEnablePolling(port,WizbusCAN,enable);
}

int SDev_SetCanTxQueueType(const c_int8_t *chnName, c_uint8_t mode)
{
    std::string port(chnName);
    uByteArray arr={0x04};
    arr.emplace_back(0x00); //保留字节
    arr.emplace_back(mode);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int SDev_GetCanTxQueueType(const c_int8_t *chnName, c_uint8_t *mode)
{
    std::string port(chnName);
    uByteArray arr{0x04};
    uByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *mode=response.at(1);
    }
    return ret;
}

int SDev_GetCanSamplePointList(const c_int8_t *chnName, c_uint64_t rate, SamplePoint *sampleList, c_uint16_t *sampleListLen, c_uint8_t isDataField)
{
    if(CanRateMap.find(CanBaudrate(rate))==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string port(chnName);
    uByteArray arr;
    if(isDataField)
        arr.emplace_back(0x13);
    else
        arr.emplace_back(0x12);
    uByteArray response;
    arr.emplace_back(CanRateMap[(CanBaudrate(rate))]);
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<8)
            return ERR_DEVICE_RESPONSE_INVALID;
        c_uint64_t rate=0;
        //第一字节为波特率
        for(auto iter=CanRateMap.begin();iter!=CanRateMap.end();iter++)
        {
            if(iter->second==response.at(0))
            {
                rate= iter->first;
            }
        }       
        response.erase(response.begin());
        //后面字节为采样点列表，7个字节为一组
        int  num =response.size()/7;
        if(*sampleListLen<num)
            return ERR_NO_ENOUGH_SPACE;
        for(int i=0;i<num;i++)
        {
            sampleList[i].baudrate=rate;
            uint16_t sampler;
            memcpy(&sampler,response.data()+0+7*i,2);
            sampler=changeEndian(sampler);
            sampleList[i].sample=sampler/10.0;
            //byte2: config mode
            sampleList[i].pro_seg= response.at(2+7*i);
            sampleList[i].phase_seg1= response.at(3+7*i);
            sampleList[i].phase_seg2= response.at(4+7*i);
            sampleList[i].preDivider= response.at(5+7*i);
            sampleList[i].rJumpwidth= response.at(6+7*i);
        }
        *sampleListLen=num;
    }
    return ret;
}

int SDev_LoadCanDbFile(const char *chnName, const char *dbcPath)
{
    if(!CommInstance->isPortNameValid(chnName))
        return NO_PORT_FOUND;
    typedef int(*FUNC)(const char*,const char*);

    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("LoadDbcFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,dbcPath);
    if(ret)
        return ret;

    typedef int(*FUNC2)(const char*,std::function<void (int,MessageID &,std::string &)>& func);
    FUNC2 fun2=(FUNC2)Usermanager->getDatabaseFuncAddr("getCanChnCalcIdFunc");
    std::function<void (int,MessageID &id,std::string &framename)> funccallback=nullptr;
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    ret=fun2(chnName,funccallback);
    if(ret==SUCCESS)
        Usermanager->registerIdCalcFunc(chnName,funccallback);
    return ret;
}

int SDev_UnloadCanDbFile(const char *chnName)
{
    typedef int(*FUNC)(const char*);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("UnloadDbcFile");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    Usermanager->delIdCalcFunc(chnName);
    int ret=func(chnName);
    return ret;
}

int SDev_GetCanEcuListInDb(const char *chnName, char *ecuName, c_uint16_t length)
{
    typedef int(*FUNC)(const char *, char *, c_uint16_t );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("GetDbcEcuList");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,ecuName,length);
    return ret;
}

int SDev_SetCanDbHandle(const char *chnName, PDatabase handle,int handleType)
{
    typedef int(*FUNC)(const char *, PDatabase );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("SetDbcByChn");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,handle);
    if(ret)
        return ret;
    typedef int(*FUNC2)(const char*,std::function<void (int,MessageID &,std::string &)>& func);
    FUNC2 fun2=(FUNC2)Usermanager->getDatabaseFuncAddr("getCanChnCalcIdFunc");
    std::function<void (int,MessageID &id,std::string &framename)> funccallback=nullptr;
    if(!fun2)
        return GET_DLL_FUNC_ERROR;
    ret=fun2(chnName,funccallback);
    if(ret==SUCCESS)
        Usermanager->registerIdCalcFunc(chnName,funccallback);
    return ret;
}

int SDev_GetCanDbHandle(const char *chnName, PDatabase *handle,int* handleType)
{
    typedef int(*FUNC)(const char *, PDatabase* );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("GetDbcByChn");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,handle);
    return ret;
}

int SDev_ChangeCanSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_int64_t rawValue)
{
    typedef int(*FUNC)(const char *, const char*,const char*,c_int64_t );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("ChangeCanSignalRawValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawValue);
    return ret;
}

int SDev_ChangeCanSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    typedef int(*FUNC)(const char *, const char*,const char*,double phyNalue );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("ChangeCanSignalPhyValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,phyNalue);
    return ret;
}

int SDev_SendCanFrame(const char *chnName, const char *frameName, c_uint8_t option)
{
    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("MakeCanMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray data;
    int ret=func(chnName,frameName,id,data);
    if(ret==SUCCESS)
        ret=SDev_SendCanDataMsg(chnName,id.canId,data.data(),data.size(),option);
    return ret;
}

int SDev_GetCanSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_uint64_t *rawValue)
{
    typedef int(*FUNC)(const char *, const char*,const char *signalName, c_uint64_t *rawValue );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("GetCanSignalRawValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawValue);
    return ret;
}

int SDev_GetCanSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    typedef int(*FUNC)(const char *, const char*,const char *signalName, double *phyValue );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("GetCanSignalPhyValue");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,phyValue);
    return ret;
}

int SDev_GetCanSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, double *phyValue)
{
    typedef int(*FUNC)(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, double *phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("CalcCanSignalPhyValueFromRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawData,dataLen,phyValue);
    return ret;
}

int SDev_GetAllCanFrameNames(const char *chnName, char msgsName[][120], int *number)
{
    typedef int(*FUNC)(const char *chnName, char msgsName[][120], int *number);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("GetAllCanFrameNames");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,msgsName,number);
    return ret;
}

int SDev_GetAllCanFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number)
{
    typedef int(*FUNC)(const char *chnName, const char *ecuName, char msgsName[][120], int *number);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("GetAllCanFrameNamesInEcu");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,ecuName,msgsName,number);
    return ret;
}

int SDev_GetAllCanSignalNames(const char *chnName, char signalNames[][120], int *number)
{
    typedef int(*FUNC)(const char *chnName, char signalNames[][120], int *number);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("GetAllCanSignalNames");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,signalNames,number);
    return ret;
}

int SDev_GetCanSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
{
    typedef int(*FUNC)(const char *chnName, const char *frameName, char signalNames[][120], int *number);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("GetCanSignalsInFrame");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalNames,length);
    return ret;
}

int SDev_RecvCanMsgExt(const c_int8_t *portname, c_uint8_t *flag, c_uint32_t *id, c_uint8_t *dataptr, c_uint8_t *readDataLen, c_uint64_t *timeinfo, c_uint16_t *errCode, c_int8_t msgName[120], c_uint32_t maxWaitTime)
{
    std::string port(portname);
    RxDataMessage rxMess;
    memset(&rxMess,0,sizeof(RxDataMessage));
    c_uint32_t leng=1;
    int ret=Usermanager->readMessage(port,WizbusCAN,&rxMess,&leng,maxWaitTime);
    if(ret)
        return ret;
    if((*readDataLen)<rxMess.dataLeng)
    {
        return ERR_NO_ENOUGH_SPACE;
    }
    c_uint8_t ff=0;
    ff=rxMess.option.CanOption.option;
    rxMess.isTx?SET_BIT(ff,0):ff;
    *flag=ff;
    * id=rxMess.m_Id.canId;
    memcpy(dataptr,rxMess.data,rxMess.dataLeng);
    * readDataLen=rxMess.dataLeng;

    memcpy(timeinfo,&rxMess.m_timestamp,sizeof(c_uint64_t));
    *errCode=rxMess.m_errCode.errCodeRaw;
    strcpy(msgName,rxMess.frameName);
    return SUCCESS;
}

int wbRecvMsgByCanHandleExt(const C_HANDLE h, c_uint8_t *flag, c_uint32_t *id, c_uint8_t *data, c_uint8_t *dataLen, c_uint64_t *timeStamp, c_uint16_t *errCode, c_uint32_t maxWaitTime, c_int8_t msgName[120], c_int8_t portName[20])
{
    RxDataMessage rxMess;
    c_uint32_t leng=1;
    int ret=Usermanager->readMessage(h,&rxMess,&leng,maxWaitTime);
    if(ret)
        return ret;
    if(*dataLen<rxMess.dataLeng)
        return ERR_NO_ENOUGH_SPACE;
    c_uint8_t ff=0;
    ff=rxMess.option.CanOption.option;
    rxMess.isTx?SET_BIT(ff,0):ff;
    *flag=ff;
    * id=rxMess.m_Id.canId;
    memcpy(data,rxMess.data,rxMess.dataLeng);
    * dataLen=rxMess.dataLeng;
    memcpy(timeStamp,&rxMess.m_timestamp,sizeof(c_uint64_t));
    *errCode=rxMess.m_errCode.errCodeRaw;
    strncpy(portName,rxMess.chnName,MAX_PORTNAME_LEN);
    strcpy(msgName,rxMess.frameName);
    return SUCCESS;
}


int SDev_SetCanSignalPhyValueToFrameRaw(const char *chnName, c_uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    typedef int(*FUNC)(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("SetCanSignalPhyValueToFrameRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,rawData,dataLen,frameName,signalName,phyValue);
    return ret;
}

int SDev_SetCanSignalRawValueToFrameRaw(const char *chnName, c_uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t rawValue)
{
    typedef int(*FUNC)(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t rawValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("SetCanSignalRawValueToFrameRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,rawData,dataLen,frameName,signalName,rawValue);
    return ret;
}


int SDev_SendCanFrameHasE2E(const char *chnName, const char *frameName, c_uint8_t option, int rollingCounter, updateE2eCallbackFunc f)
{
    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("MakeCanMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray data;
    int ret=func(chnName,frameName,id,data);
    if(ret==SUCCESS)
    {
        if(f)
        {
            f(frameName,id.canId,rollingCounter,data.data(),data.size());
        }
        ret=SDev_SendCanDataMsg(chnName,id.canId,data.data(),data.size(),option);
    }
    return ret;
}

int SDev_MakeDataFromDb(const char *chnName, const char *frameName, c_uint32_t* canId,c_uint8_t *data, c_uint32_t dataLen, c_uint32_t *realDataLen)
{
    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("MakeCanMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray middata;
    int ret=func(chnName,frameName,id,middata);
    if(ret==SUCCESS)
    {
        if(middata.size()>dataLen)
            return ERR_NO_ENOUGH_SPACE;
        *canId=id.canId;
        memcpy(data,middata.data(),middata.size());
        *realDataLen=middata.size();
    }
    return ret;
}

int SDev_SendCanDataHasE2E(const char* chnName,const char* frameName,c_uint32_t canId,c_uint8_t  option,const c_uint8_t *data, c_uint32_t dataLen, int rollingCounter, updateE2eCallbackFunc f)
{
    if(!f)
       return ERR_FUNCTION_WRONG_PARAMIT;
    uByteArray middata(data,data+dataLen);
    f(frameName,canId,rollingCounter,middata.data(),middata.size());
    return SDev_SendCanDataMsg(chnName,canId,middata.data(),middata.size(),option);
}

int SDev_AddCalcE2eOption(const char *chnName, const char *frameName, const CanE2EOption *option)
{
    typedef int(*FUNC)(const char *, const char*,const CanE2EOption*);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("setCalcE2eOption");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    return func(chnName,frameName,option);
}

int SDev_SendCanFrameHasE2eExt(const char *chnName, const char *frameName, c_uint8_t option, int rollingCounter)
{
    typedef int(*FUNC)(const char *, const char*,MessageID& id,
                        uByteArray &data );
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("MakeCanMsgByName");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    MessageID id;
    uByteArray middata;
    int ret=func(chnName,frameName,id,middata);
    if(ret==SUCCESS)
    {
        typedef int(*FUNC2)(const char *, const char*, c_uint8_t*,
                             c_uint32_t,
                             int);
        FUNC2 f=(FUNC2)Usermanager->getDatabaseFuncAddr("calCanE2eData");
        if(!f)
            return  GET_DLL_FUNC_ERROR;
        ret=f(chnName,frameName,middata.data(),middata.size(),rollingCounter);
        if(ret)
            return ret;
        return SDev_SendCanDataMsg(chnName,id.canId,middata.data(),middata.size(),option);
    }
    return ret;
}

int SDev_SendCanDataHasE2eExt(const char *chnName, const char *frameName, c_uint32_t canId, c_uint8_t option, const c_uint8_t *data, c_uint32_t dataLen, int rollingCounter)
{
    typedef int(*FUNC2)(const char *, const char*, c_uint8_t*,
                         c_uint32_t,
                         int);
    FUNC2 f=(FUNC2)Usermanager->getDatabaseFuncAddr("calCanE2eData");
    if(!f)
        return  GET_DLL_FUNC_ERROR;
    uByteArray middata(data,data+dataLen);
    int ret=f(chnName,frameName,middata.data(),middata.size(),rollingCounter);
    if(ret)
        return ret;
    return SDev_SendCanDataMsg(chnName,canId,middata.data(),middata.size(),option);
}



void SDev_SetE2EOptionE2ESigName(CanE2EOption *option, const char *e2eSigName,
                            const char *sigsToCalE2e,const char* sigsPosition)
{
    option->e2eSignalName=  e2eSigName;
    option->calE2eSignalsKey=sigsToCalE2e;
    option->e2eSignalKeyPosition=sigsPosition;
}


int SDev_SendDoCanDataWaitResp(const c_int8_t *chnName,
                            c_uint8_t*  data,
                            c_uint16_t  dataLen,
                            c_uint8_t   option,
                            c_uint32_t  maxSendReqTime, //ms
                            c_uint8_t   needResp,
                            c_uint32_t  maxRecvRespTime, //ms
                            c_uint32_t  maxTimeIfNRC78,//ms
                            c_uint8_t*  recvNRC78,
                            c_uint8_t*  respData,
                            c_uint16_t* respDataLen
                            )
{
    std::string port(chnName);
    TxDataMessage message;
    message.data=data;
    message.dataLen=dataLen;
    message.option.CanOption.option=option<<6;
    uByteArray resp;
    uint8_t nrc78=0;
    int ret=Usermanager->sendDiagnoseMessageWaitResp(port,WizbusCAN,
                                                       &message,
                                                       maxSendReqTime,
                                                       needResp,0,
                                                       resp,
                                                       nrc78,maxRecvRespTime,maxTimeIfNRC78);
    *recvNRC78=nrc78;
    if(ret)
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
        return changeEndian(*(c_uint16_t*)(last.data()));
    }
    resp.erase(resp.begin(),
              resp.begin()+2/*协议头和实例*/+1/*控制字节*/+4/*id字段*/);
    resp.erase(resp.end()-8/*时间戳*/-2/*故障码*/,resp.end());
    if(resp.size()>*respDataLen)
        return ERR_NO_ENOUGH_SPACE;
    memcpy(respData,resp.data(),resp.size());
    *respDataLen=resp.size();
    return SUCCESS;
}

int    SDev_ClearDoCanRespBuffer(const c_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->clearDiagRespBuffer(port,NOT_CERTAIN);
}

int SDev_EnableDoCanByChn2(const c_int8_t *chnName, c_uint8_t enable, c_uint8_t enableDoCanOnFd, c_uint8_t DocanfdDLC)
{
    int ret=SDev_EnableDoCanByChn(chnName,enable);
    if(ret)
        return ret;
    ret=SDev_EnableDoCanCanfd(chnName,enableDoCanOnFd,DocanfdDLC);
    return ret;
}


int SDev_SetDoCanExtId2(const c_int8_t *chnName, c_uint8_t enableReqExtId, c_uint8_t reqExtId, c_uint8_t enableRespExtId, c_uint8_t respExtId)
{
    int ret=SDev_SetDoCanReqExtId(chnName,reqExtId,enableReqExtId);
    if(ret)
        return ret;
    return SDev_SetDoCanRespExtId(chnName,respExtId,enableRespExtId);
}

int SDev_SetDoCanPadding2(const c_int8_t *chnName, c_uint8_t enableReqPadding, c_uint8_t reqPadding, c_uint8_t enableFCPadding, c_uint8_t fcPadding)
{
    int ret=SDev_SetDoCanReqPadding(chnName,reqPadding,enableReqPadding);
    if(ret)
        return ret;
    return SDev_SetDoCanFlowControlPadding(chnName,fcPadding,enableFCPadding);
}


int SDev_StartDoCanAutoTesterPresent(const c_int8_t *chnName, c_uint8_t option, c_uint32_t maxDelayTime, DIAGRESPCALLBack respCallback)
{
    return Usermanager->startAutoTesterPresent(chnName,option,maxDelayTime,respCallback);
}

int SDev_StopDoCanAutoTesterPresent(const c_int8_t *chnName)
{
    return Usermanager->stopAutoTesterPresent(chnName);
}

int SDev_GetCanSignalRawValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, c_uint64_t *rawValue)
{
    typedef int(*FUNC)(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, c_uint64_t *rawValue);
    FUNC func=(FUNC)Usermanager->getDatabaseFuncAddr("CalcCanSignalRawValueFromRaw");
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(chnName,frameName,signalName,rawData,dataLen,rawValue);
    return ret;
}
