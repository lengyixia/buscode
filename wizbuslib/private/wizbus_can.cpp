#include "wizbus_can.h"
#include <list>
#include <string>
#include "wizbus_error.h"
#include "wizbus_docan.h"
#include "factoryglobal.h"
#include "usermanager.h"
#include "icommunication.h"

std::map<CanBaudrate,wb_uint8_t> CanRateMap{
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

int wbGetAvaliableCanChns(wb_int8_t *portinfo, wb_uint16_t length)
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

int wbOpenCanChn(const wb_int8_t *portname, wb_uint16_t buffersize)
{
    if(Usermanager->isPortOpen(portname))
        return SUCCESS;
    if(!CommInstance->isPortNameValid(portname))
        return NO_PORT_FOUND;
    auto protocol=CommInstance->getPortProtocol(portname);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->OpenPort(portname,buffersize);
}

int wbCloseCanChn(const wb_int8_t *portname)
{
    std::string port(portname);
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->ClosePort(port);
}

static int sendCanSetCommandCheckOk(const std::string& portname,const wbByteArray& command,bool isDiagnose)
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

static int sendCanSetCommandWaitResponse(const std::string& portname,const wbByteArray& command,bool isDiagnose,wbByteArray& response,uint32_t maxwaittime)
{
    wbByteArray res;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,command,isDiagnose,res,MAX_RESPONSE_TIME);
    if(ret)
        return ret;
    if(res.size()<13)
        return ERR_DEVICE_RESPONSE_INVALID;
    wbByteArray errcode(res.end()-10,res.end()-8);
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

int wbSetCanBaudrate(const wb_int8_t *portname, wb_uint64_t baudrate)
{
    if(CanRateMap.find((CanBaudrate)baudrate)==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!Usermanager->isPortOpen(portname))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(portname);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x14};
    arr.emplace_back(CanRateMap[(CanBaudrate)baudrate]);
    int ret=sendCanSetCommandCheckOk(portname,arr,false);
    return ret;
}

int  wbSetCanDataBaudrate(const wb_int8_t *portname,
                         wb_uint64_t baudrate)
{
    if(CanRateMap.find((CanBaudrate)baudrate)==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!Usermanager->isPortOpen(portname))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(portname);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x15};
    arr.emplace_back(CanRateMap[(CanBaudrate)baudrate]);
    int ret=sendCanSetCommandCheckOk(portname,arr,false);
    return ret;
}

int    wbEnableCanBusloadCal(const wb_int8_t *portname,
                             wb_uint8_t enable)
{
    if(!Usermanager->isPortOpen(portname))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(portname);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray data{0x21};
    data.emplace_back(enable);
    int ret=sendCanSetCommandCheckOk(portname,data,false);
    return ret;
}


int    wbReadCanErrorStatistics(const wb_int8_t *chnName,
                       wb_uint8_t *rxEffNumber, wb_uint8_t *txEffNumber, wb_uint32_t *lostNumber,
                       wb_uint64_t* time)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->readCanErrors(port,rxEffNumber,txEffNumber,lostNumber,time);
}

int    wbGetCanBusloadCalState(const wb_int8_t *portname,
                             wb_uint8_t *enable)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x21};
    wbByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(0);
    }
    return ret;
}

int    wbGetCanDataBaudrate(const wb_int8_t *portname,
                         wb_uint64_t* baudrate)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x15};
    wbByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        wb_uint8_t baud=response.at(0);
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

int  wbGetCanBaudrate(const wb_int8_t *portname, wb_uint64_t* baudrate)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x14};
    wbByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        wb_uint8_t baud=response.at(0);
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

int    wbSetCanfdOption(const wb_int8_t *portname,
                     wb_uint8_t enable,  //是否启用
                     wb_uint8_t brsenbale //是否可变波特率
                     )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x11};
    arr.emplace_back(enable);
    arr.emplace_back(brsenbale);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int    wbGetCanfdOption(const wb_int8_t *portname,
                     wb_uint8_t *enable,
                     wb_uint8_t *brs
                     )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x11};
    wbByteArray response;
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

int    wbSetCanWorkMode(const wb_int8_t *portname,
                     wb_uint8_t mode  //0：normal mode，1：listen only mode
                     )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x03};
    arr.emplace_back(mode);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int    wbGetCanWorkMode(const wb_int8_t *portname,
                     wb_uint8_t* mode  //0：normal mode，1：listen only mode
                     )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x03};
    wbByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        *mode=response.at(0);
    }
    return ret;
}

int    wbEnableCanResistor(const wb_int8_t *portname,
                          wb_uint8_t enable  //0：不启用，1：启用
                          )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x30};
    arr.emplace_back(enable);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int    wbGetCanResistorState(const wb_int8_t *portname,
                            wb_uint8_t* enable  //0：不启用，1：启用
                            )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x30};
    wbByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(0);
    }
    return ret;
}

int    wbSetCanRecvFilter(const wb_int8_t *portname,
                       const wbMessageFilter *filter
                       )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->addmessageFilter(port,filter);
}

int    wbGetCanRecvFilter(const wb_int8_t *portname,
                       wbMessageFilter *filter
                       )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->getmessageFilter(port,filter);
}
int    wbClearCanRecvFilter(const wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearMessageFilter(port);
}

int    wbSetCanSamplePoint(const wb_int8_t *portname,
                        wb_uint64_t rate,
                        wb_float32_t samplepoint,
                        wb_uint8_t option,
                        wb_uint8_t pro_seg,
                        wb_uint8_t phase_seg1,
                        wb_uint8_t phase_seg2,
                        wb_uint8_t preDivider,
                        wb_uint8_t rJumpwidth
                        )
{
    if(CanRateMap.find(CanBaudrate(rate))==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x12};
    arr.emplace_back(CanRateMap[((CanBaudrate)rate)]);
    uint16_t sample=samplepoint*10;
    sample=changeEndian(sample);
    arr.insert(arr.end(),(char*)(&sample),(char*)(&sample)+2);
    arr.emplace_back(option);
    arr.emplace_back(pro_seg);
    arr.emplace_back(phase_seg1);
    arr.emplace_back(phase_seg2);
    arr.emplace_back(preDivider);
    arr.emplace_back(rJumpwidth);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int    wbGetCanSamplePoint(const wb_int8_t *portname,
                            wb_uint64_t* rate,
                            wb_float32_t *samplepoint,
                            wb_uint8_t* option,
                            wb_uint8_t* pro_seg,
                            wb_uint8_t* phase_seg1,
                            wb_uint8_t* phase_seg2,
                            wb_uint8_t* preDivider,
                            wb_uint8_t* rJumpwidth
                            )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x12};
    wbByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<9)
            return ERR_DEVICE_RESPONSE_INVALID;
        wb_uint8_t baud=response.at(0);
        *rate=0;
        for(auto iter=CanRateMap.begin();iter!=CanRateMap.end();iter++)
        {
            if(iter->second==baud)
            {
                *rate= iter->first;
            }
        }
        if(*rate==0)
            return ERR_DEVICE_RESPONSE_INVALID;
        uint16_t sample;
        memcpy(&sample,response.data()+1,2);
        sample=changeEndian(sample);
        *samplepoint=sample/10.0;
        *option=response.at(3);
        *pro_seg=response.at(4);
        *phase_seg1=response.at(5);
        *phase_seg2=response.at(6);
        *preDivider=response.at(7);
        *rJumpwidth=response.at(8);
    }
    return ret;
}

int    wbGetDefaultCanSamplePoint(const wb_int8_t *portname,
                               wb_uint64_t rate,
                               wb_float32_t samplepoint,
                               wb_uint8_t* option,
                               wb_uint8_t* pro_seg,
                               wb_uint8_t* phase_seg1,
                               wb_uint8_t* phase_seg2,
                               wb_uint8_t* preDivider,
                               wb_uint8_t* rJumpwidth
                               )
{
    if(CanRateMap.find(CanBaudrate(rate))==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x12};
    wbByteArray response;
    arr.emplace_back(CanRateMap[(CanBaudrate(rate))]);
    wb_uint16_t samp=samplepoint*10;
    samp=changeEndian(samp);
    arr.insert(arr.end(),(char*)(&samp),(char*)(&samp)+2);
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

int    wbSetCanDataSamplePoint(const wb_int8_t *portname,
                            wb_uint64_t rate,
                            wb_float32_t samplepoint,
                            wb_uint8_t option,
                            wb_uint8_t pro_seg,
                            wb_uint8_t phase_seg1,
                            wb_uint8_t phase_seg2,
                            wb_uint8_t preDivider,
                            wb_uint8_t rJumpwidth
                            )
{
    if(CanRateMap.find(CanBaudrate(rate))==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x13};
    arr.emplace_back(CanRateMap[((CanBaudrate)rate)]);
    uint16_t sample=samplepoint*10;
    sample=changeEndian(sample);
    arr.insert(arr.end(),(char*)(&sample),(char*)(&sample)+2);
    arr.emplace_back(option);
    arr.emplace_back(pro_seg);
    arr.emplace_back(phase_seg1);
    arr.emplace_back(phase_seg2);
    arr.emplace_back(preDivider);
    arr.emplace_back(rJumpwidth);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int    wbGetCanDataSamplePoint(const wb_int8_t *portname,
                                wb_uint64_t* rate,
                                wb_float32_t *samplepoint,
                                wb_uint8_t* option,
                                wb_uint8_t* pro_seg,
                                wb_uint8_t* phase_seg1,
                                wb_uint8_t* phase_seg2,
                                wb_uint8_t* preDivider,
                                wb_uint8_t* rJumpwidth
                                )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x13};
    wbByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<9)
            return ERR_DEVICE_RESPONSE_INVALID;
        wb_uint8_t baud=response.at(0);
        *rate=0;
        for(auto iter=CanRateMap.begin();iter!=CanRateMap.end();iter++)
        {
            if(iter->second==baud)
            {
                *rate= iter->first;
            }
        }
        if(*rate==0)
            return ERR_DEVICE_RESPONSE_INVALID;
        uint16_t sample;
        memcpy(&sample,response.data()+1,2);
        sample=changeEndian(sample);
        *samplepoint=sample/10.0;
        *option=response.at(3);
        *pro_seg=response.at(4);
        *phase_seg1=response.at(5);
        *phase_seg2=response.at(6);
        *preDivider=response.at(7);
        *rJumpwidth=response.at(8);
    }
    return ret;
}

int    wbEnableDoCanByChn(const wb_int8_t *portname,
                       wb_uint8_t enbale)
{
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x01};
    arr.emplace_back(enbale);
    int ret=sendCanSetCommandCheckOk(port,arr,true);
    return ret;
}

int    wbClearDoCanConfig(const wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0xc0};
    int ret=sendCanSetCommandCheckOk(port,arr,true);
    return ret;
}

int    wbEnableDoCanCanfd(const wb_int8_t *portname,
                       wb_uint8_t enbale, wb_uint8_t dlc)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x02};
    arr.emplace_back(enbale);
    arr.emplace_back(dlc);
    int ret=sendCanSetCommandCheckOk(port,arr,true);
    return ret;
}

int    wbSetDoCanIds(const wb_int8_t *portname,
                  wb_uint32_t requestId,
                  wb_uint32_t responseID
                  )
{
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x10};
    requestId=changeEndian(requestId);
    arr.insert(arr.end(),(char*)(&requestId),(char*)(&requestId)+4);
    responseID=changeEndian(responseID);
    arr.insert(arr.end(),(char*)(&responseID),(char*)(&responseID)+4);
    return sendCanSetCommandCheckOk(port,arr,true);
}



int    wbSetDoCanReqExtId(const wb_int8_t *portname,
                       wb_uint8_t requestExtId,
                       wb_uint8_t enable
                       )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x11};
    arr.emplace_back(requestExtId);
    arr.emplace_back(enable);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    wbSetDoCanReqPaddingData(const wb_int8_t *portname,
                             wb_uint8_t padding,
                             bool enable
                             )
{
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x12};
    arr.emplace_back(padding);
    arr.emplace_back(enable);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    wbSetDoCanRespExtId(const wb_int8_t *portname,
                        wb_uint8_t respon_externId,
                        wb_uint8_t enable
                        )
{
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x21};
    arr.emplace_back(respon_externId);
    arr.emplace_back(enable);
    return sendCanSetCommandCheckOk(port,arr,true);
}


int    wbSetDoCanFlowControlSTmin(const wb_int8_t *portname,
                               wb_uint8_t stmin
                               )
{
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x32};
    arr.emplace_back(stmin);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    wbSetDoCanFlowControlBlockSize(const wb_int8_t *portname,
                                   wb_uint8_t blocksize
                                   )
{
    std::string port(portname);

    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x33};
    arr.emplace_back(blocksize);
    return sendCanSetCommandCheckOk(port,arr,true);
}

int    wbSetDoCanFlowControlPaddingData(const wb_int8_t *portname,
                                     wb_uint8_t padding,
                                     wb_uint8_t enable
                                     )
{
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x34};
    arr.emplace_back(padding);
    arr.emplace_back(enable);
    return sendCanSetCommandCheckOk(port,arr,true);
}


int    wbSendDoCanData(const wb_int8_t *portname,
                    wb_uint8_t* data,  //请求
                    wb_uint16_t dataLen, wb_uint8_t option)
{
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    TxDataMessage message;
    message.data=data;
    message.dataLen=dataLen;
    message.option.CanOption.option=option<<6;

    int ret=Usermanager->sendMessage(port,&message,true);
    return ret;
}

int wbRecvDoCanData(const wb_int8_t *portname,
                    wb_uint8_t* requestdata,  //请求
                    wb_uint16_t* requestLen, //请求长度
                    wb_uint16_t maxWaitTime
                    )
{
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr;
    int ret=Usermanager->readOneDiagnoseMessage(port,arr,maxWaitTime);
    if(ret==SUCCESS)
    {
        arr.erase(arr.begin(),
                               arr.begin()+2/*协议头和实例*/+1/*控制字节*/+4/*id字段*/);
        arr.erase(arr.end()-8/*时间戳*/-2/*故障码*/,arr.end());
        if(arr.size()>*requestLen)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(requestdata,arr.data(),arr.size());
        *requestLen=arr.size();
    }
    return ret;
}

int wbSetRecvDoCanDataCallBack(const wb_int8_t *portname,
                               DOCANRECVFUNC func
                               )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    auto cfunc=std::bind(func,std::placeholders::_1,std::placeholders::_2);
    return Usermanager->setDoCanRecvCallBack(port,cfunc);
}

int wbClearRecvDoCanDataCallBack(const wb_int8_t *portname
                                 )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearDoCanRecvCallBack(port);
}

int    wbGetCanDataDefaultSamplePoint(const wb_int8_t *portname,
                                   wb_uint64_t rate,
                                   wb_float32_t samplepoint,
                                   wb_uint8_t* option,
                                   wb_uint8_t* pro_seg,
                                   wb_uint8_t* phase_seg1,
                                   wb_uint8_t* phase_seg2,
                                   wb_uint8_t* preDivider,
                                   wb_uint8_t* rJumpwidth
                                   )
{

    if(CanRateMap.find(CanBaudrate(rate))==CanRateMap.end())
        return ERR_FUNCTION_WRONG_PARAMIT;
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x13};
    arr.emplace_back(CanRateMap[(CanBaudrate(rate))]);
    wb_uint16_t samp=samplepoint*10;
    samp=changeEndian(samp);
    arr.insert(arr.end(),(char*)(&samp),(char*)(&samp)+2);
    wbByteArray response;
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

int    wbSendCanDataMsg(const wb_int8_t *portname,
                         wb_uint32_t id, //can消息Id
                         wb_uint8_t* data,//数据
                         wb_uint8_t dataLen, //数据长度
                         wb_uint8_t useCanFd  //是否使用canFd
                         )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    TxDataMessage txmess;
    txmess.m_Id.canId=id;
    txmess.data=data;
    txmess.dataLen=dataLen;
    txmess.option.CanOption.option=useCanFd;
    return Usermanager->sendMessage(port,&txmess,false);
}

int    wbSendCanRemoteMsg(const wb_int8_t *portname,
                           wb_uint32_t id, //can消息Id
                           wb_uint8_t dlc, //需要获得的数据长度
                           wb_uint8_t useCanFd //是否使用canFd
                           )
{
     std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    TxDataMessage txmess;
    txmess.m_Id.canId=id;
    txmess.dataLen=dlc;
    txmess.option.CanOption.option=useCanFd;
    txmess.option.CanOption.frameType=1;
    return Usermanager->sendMessage(port,&txmess,false);
}

int    wbRecvCanMsg(const wb_int8_t *portname,
                     wb_uint8_t* flag,//bit7:canfd指示，bit6：brs指示，bit0：tx指示
                     wb_uint32_t* id, //can消息Id
                     wb_uint8_t* dataptr,//接收数据的数组
                     wb_uint8_t* readDataLen, //本帧接收到的数据长度
                     wb_uint64_t* timeinfo, //消息时间
                     wb_uint16_t* errcode , //错误码
                     wb_uint32_t maxWaitTime  //最长读取时间 ms
                     )
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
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
    ff=rxMess.option.CanOption.option;
    rxMess.isTx?SET_BIT(ff,0):ff;
    *flag=ff;
    * id=rxMess.m_Id.canId;
    memcpy(dataptr,rxMess.data,rxMess.dataLeng);
    * readDataLen=rxMess.dataLeng;

    memcpy(timeinfo,&rxMess.m_timestamp,sizeof(wb_uint64_t));
    *errcode=rxMess.m_errCode.moduleName<<8|rxMess.m_errCode.errCode;
    return SUCCESS;
}

int    wbClearCanRecvQueue(wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearRxMessageBuffer(port);
}

static void analysisCandata(CanRecvCallBack callback,PRxMsg messag)
{
    wb_uint8_t ff=0;
    ff=messag->option.CanOption.option;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.moduleName<<8|messag->m_errCode.errCode;
    callback(ff,messag->m_Id.canId,messag->dataLeng,messag->data
             ,messag->m_timestamp.alltime,ecode,messag->PortName);
}

int    wbReadCanBusLoad(const wb_int8_t *chnName, wb_uint16_t* percent, wb_uint64_t *time)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->readCurrentBusLoad(port,percent,time);
}


int    wbSetCanRecvCallBack(wb_int8_t *portname,
                         CanRecvCallBack callback)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    auto func=std::bind(analysisCandata,callback,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,func);
}

int    wbCreatCanRecvHandle(WB_HANDLE* handle,wb_uint16_t buffersize)
{
    return Usermanager->creatRecvHandel(handle,buffersize);
}

int    wbDestroyCanRecvHandle(WB_HANDLE handle)
{
    Usermanager->removeRecvHandle(handle);
    return SUCCESS;
}

int    wbBindChnToCanHandle(const WB_HANDLE handle, const wb_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->addListenPort(handle,port);
}

int    wbUnbindChnFromCanHandle(const WB_HANDLE handle, const wb_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->removeListenPort(handle,port);
}

int    wbBindFilterToCanHandle(const WB_HANDLE handle,
                               const wbMessageFilter *filter
                               )
{
    return Usermanager->setHandleMessageFilter(handle,filter);
}

int    wbUnbindFilterFromCanHandle(const WB_HANDLE hanel)
{
    return Usermanager->clearHandleMessageFilter(hanel);
}

int    wbClearRecvQueueByCanHandle(const WB_HANDLE h)
{
    return Usermanager->clearHandleRxBuffer(h);
}

int    wbClearCanRecvCallBack(wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearRxMessageCallBack(port);
}

int  wbSetCanBusloadCallback(const wb_int8_t *portname,
                             BusLoadCallBack callback)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    auto func=std::bind(callback,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
    return Usermanager->setRecvBusLoadCallback(port,func);
}

int  wbClearCanBusloadCallback(const wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearRecvBusLoadCallback(port);
}

int    wbSetCanErrorCallback(const wb_int8_t *chnName,
                     BusErrorCallBack callback)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    auto func=std::bind(callback,std::placeholders::_1,
                          std::placeholders::_2,
                          std::placeholders::_3,
                          std::placeholders::_4,
                          std::placeholders::_5
                          );
    return Usermanager->setRecvErrCallback(port,func);
}

int    wbClearCanErrorCallback(const wb_int8_t *chnName)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->clearRecvErrCallback(port);
}

int    wbSetRecvCallBackToCanHandle(const WB_HANDLE handle,
                                 CanRecvCallBack callback)
{
    auto func=std::bind(analysisCandata,callback,std::placeholders::_1);
    return Usermanager->setHandleRxCallBack(handle,func);
}

int    wbClearRecvCallBackFromCanHandle(const WB_HANDLE h)
{
    return Usermanager->clearHandleRxCallBack(h);
}

int    wbRecvMsgByCanHandle(const WB_HANDLE h,
                             wb_uint8_t* flag,//bit0:canfd,bit1:remote frame,bit2:txframe
                             wb_uint32_t* id, //can消息Id
                             wb_uint8_t* dataptr,//接收数据的数组
                             wb_uint8_t* readDataLen, //本帧接收到的数据长度
                             wb_uint64_t* timeinfo, //消息时间
                             wb_uint16_t* errcode , //错误码
                             wb_uint32_t maxWaitTime , //最长读取时间 ms
                             wb_int8_t portname[20]   // 此消息的端口名
                             )
{
    RxDataMessage rxMess;
    wb_uint16_t leng=1;
    int ret=Usermanager->readMessage(h,&rxMess,&leng,maxWaitTime);
    if(ret)
        return ret;
    if(*readDataLen<rxMess.dataLeng)
        return ERR_NO_ENOUGH_SPACE;
    wb_uint8_t ff=0;
    ff=rxMess.option.CanOption.option;
    rxMess.isTx?SET_BIT(ff,0):ff;
    *flag=ff;
    * id=rxMess.m_Id.canId;
    memcpy(dataptr,rxMess.data,rxMess.dataLeng);
    * readDataLen=rxMess.dataLeng;
    memcpy(timeinfo,&rxMess.m_timestamp,sizeof(wb_uint64_t));
    *errcode=rxMess.m_errCode.moduleName<<8|rxMess.m_errCode.errCode;
    strncpy(portname,rxMess.PortName,MAX_PORTNAME_LEN);
    return SUCCESS;
}

int wbSetCanRecvFilterParamit(const wb_int8_t *chnName, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *filterPara1, wb_uint32_t filterPara2, wb_uint8_t protocol)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto prdotocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=prdotocol)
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

int wbSetFilterParaOfCanHandle(const WB_HANDLE handle, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *filterPara1, wb_uint32_t filterPara2, wb_uint8_t protocol)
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

int wbEnableRecvByCanChn(const wb_int8_t *chnName, wb_int8_t enable)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto prdotocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=prdotocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
   return Usermanager->setEnablePolling(port,enable);
}

int wbSetCanTxQueueType(const wb_int8_t *chnName, wb_uint8_t mode)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto prdotocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=prdotocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr={0x04};
    arr.emplace_back(0x00); //保留字节
    arr.emplace_back(mode);
    int ret=sendCanSetCommandCheckOk(port,arr,false);
    return ret;
}

int wbGetCanTxQueueType(const wb_int8_t *chnName, wb_uint8_t *mode)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto prdotocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=prdotocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray arr{0x04};
    wbByteArray response;
    int ret=sendCanSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *mode=response.at(1);
    }
    return ret;
}
