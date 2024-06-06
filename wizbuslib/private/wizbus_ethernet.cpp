#include <string>
#include "wizbus_error.h"
#include "factoryglobal.h"
#include "usermanager.h"
#include "icommunication.h"
#include "wizbus_ethernet.h"

static int sendEthSetCommandCheckOk(const std::string& portname,const wbByteArray& command,bool isDiagnose)
{
    wbByteArray response;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,WizbusETHERNET,command,isDiagnose,response,MAX_RESPONSE_TIME);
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

static int sendEthSetCommandWaitResponse(const std::string& portname,const wbByteArray& command,bool isDiagnose,wbByteArray& response,uint32_t maxwaittime)
{
    wbByteArray res;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,WizbusETHERNET,command,isDiagnose,res,MAX_RESPONSE_TIME);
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

int wbGetAvaliableEthChns(wb_int8_t *chns, wb_uint16_t len)
{
    std::list<std::string> list;
    auto ret=CommInstance->getAllPorts(WizbusETHERNET,list);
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
    strncpy(chns,str.c_str(),len);
    return SUCCESS;
}

int wbOpenEthChannel(const char *portname,wb_uint16_t bufferSize)
{
    if(Usermanager->portIsOpen(portname))
        return SUCCESS;
    if(!CommInstance->isPortNameValid(portname))
        return NO_PORT_FOUND;
    auto protocol=CommInstance->getPortProtocol(portname);
    if(WizbusETHERNET!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->OpenPort(portname,bufferSize);
}

int wbCloseEthChn(const wb_int8_t *portname)
{
    std::string port(portname);
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusETHERNET!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->ClosePort(port);
}



int wbSetEthChnLanIp(const wb_int8_t *chnName, char *ip)
{
    string port(chnName);
    wbByteArray arr={0x01};
    int ipArray[4];
    sscanf(ip,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);
    int ret=sendEthSetCommandCheckOk(port,arr,false);
    return ret;
}

int wbGetEthChnLanIp(const wb_int8_t *chnName, char *ip, wb_uint16_t len)
{
    std::string port(chnName);
    wbByteArray arr{0x1};
    wbByteArray response;
    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<4)
            return ERR_DEVICE_RESPONSE_INVALID;
        char ipray[128]={0};
        sprintf(ipray,"%d.%d.%d.%d",response.at(0),response.at(1),response.at(2),response.at(3));
        string ipstr(ipray);
        if(ipstr.size()>=len)
            return ERR_NO_ENOUGH_SPACE;
        strcpy(ip,ipstr.data());
    }
    return ret;
}

int wbSetEthChnLanMacAddr(const wb_int8_t *chnName, char *macStr)
{
    wbByteArray arr={0x02};
    int mac[6];
    sscanf(macStr,"%x.%x.%x.%x.%x.%x",&mac[0],&mac[1],&mac[2],&mac[3],&mac[4],&mac[5]);
    arr.emplace_back(mac[0]);
    arr.emplace_back(mac[1]);
    arr.emplace_back(mac[2]);
    arr.emplace_back(mac[3]);
    arr.emplace_back(mac[4]);
    arr.emplace_back(mac[5]);
    int ret=sendEthSetCommandCheckOk(chnName,arr,false);
    return ret;
}

int wbGetEthChnLanMacAddr(const wb_int8_t *chnName, char *mac, wb_uint16_t len)
{
    std::string port(chnName);
    wbByteArray arr{0x2};
    wbByteArray response;
    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<6)
            return ERR_DEVICE_RESPONSE_INVALID;
        char ipray[128]={0};
        sprintf(ipray,"%x.%x.%x.%x.%x.%x",response.at(0),response.at(1),response.at(2),response.at(3),response.at(4),response.at(5));
        string ipstr(ipray);
        if(ipstr.size()>=len)
            return ERR_NO_ENOUGH_SPACE;
        strcpy(mac,ipstr.data());
    }
    return ret;
}

int wbSetEthChnMode(const wb_int8_t *chnName, wb_int8_t selfNegotiating, wb_int8_t speed, wb_int8_t mode)
{
  wbByteArray arr={0x03};
  arr.emplace_back(selfNegotiating);
  arr.emplace_back(speed);
  arr.emplace_back(mode);
  int ret=sendEthSetCommandCheckOk(chnName,arr,false);
  return ret;
}

int wbGetEthChnMode(const wb_int8_t *chnName, wb_int8_t *selfNegotiating, wb_int8_t *speed, wb_int8_t *mode)
{
    std::string port(chnName);
    wbByteArray arr{0x3};
    wbByteArray response;
    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<3)
            return ERR_DEVICE_RESPONSE_INVALID;
        *selfNegotiating=response.at(0);
        *speed=response.at(1);
        *mode=response.at(2);
    }
    return ret;
}
