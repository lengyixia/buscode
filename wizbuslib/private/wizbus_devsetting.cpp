#include "wizbus_devsetting.h"
#include "wizbus_error.h"
#include "utils.h"
#include "factoryglobal.h"
#include "usermanager.h"
#include "icommunication.h"


//发送命令并验证执行结果
static int sendSetCommandCheckResult(const wb_int8_t *devname,const wbByteArray& command)
{
    std::string dev(devname);
    wbByteArray response;
    int ret=Usermanager->sendDevSettingCommandWaitAnswer(dev,command,response,MAX_RESPONSE_TIME);
    if(ret!=SUCCESS)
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

//获取设备一个参数信息
static int  getDevOneParamiter(const std::string& port,const wbByteArray& arr,wb_uint8_t *data, wb_uint8_t *leng)
{
    wbByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(port,arr,response,MAX_RESPONSE_TIME);
    if(ret)
        return ret;
    else
    {
        if(response.size()<13)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        if(response.size()>*leng)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(data,response.data(),response.size());
        *leng=response.size();
        return SUCCESS;
    }
}

int wbGetDevNames(wb_int8_t *nameList, wb_uint16_t len)
{
    std::list<std::string> list;
    int ret=CommInstance->getAllDevices(list);
    if(ret==SUCCESS)
    {
        std::string  names;
        for(auto& dev:list)
        {
            if(!names.empty())
                names.push_back(',');
            names.append(dev);
        }
        if(len<names.size()+1)
            return ERR_NO_ENOUGH_SPACE;
        strncpy(nameList,names.c_str(),len);
        return SUCCESS;
    }
    return ret;
}

int wbSendRawDataToDev(const wb_int8_t *denname, wb_uint8_t *command, wb_uint16_t commandlength)
{
    std::string dev(denname);
    if(!CommInstance->checkDeviceConnect(dev))
        return NO_DEVICE_FOUND;
    wbByteArray commandarr((char*)command,(char*)command+commandlength);
    return Usermanager->sendDevSettingCommand(dev,commandarr);
}

int wbSendRawDataStrToDev(const wb_int8_t *portname,
                          wb_uint8_t* cmd
                          )
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    std::string str((char*)cmd);
    auto arr=utils::hexString2Vector(str);
    return wbSendRawDataToDev(portname,arr.data(),arr.size());
}

int wbSendCommandWaitResponse(const wb_int8_t *devname, const wb_uint8_t *cmd, wb_uint16_t cmdlen, wb_uint8_t *answer, wb_uint32_t *realanswerlen, wb_uint32_t maxWaitTime)
{
    std::string port(devname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
    wbByteArray commandarr((char*)cmd,(char*)cmd+cmdlen);
    wbByteArray answerarr;
    int ret=Usermanager->sendDevSettingCommandWaitAnswer(port,commandarr,answerarr,maxWaitTime);
    if(ret==SUCCESS)
    {
        if(answerarr.size()>*realanswerlen)
            return ERR_NO_ENOUGH_SPACE;
        else
        {
            memcpy(answer,answerarr.data(),answerarr.size());
            *realanswerlen=answerarr.size();
            return ret;
        }
    }
    return ret;
}

int  wbSendCommandStrWaitResponse(const wb_int8_t *portname,
                                 const wb_int8_t* cmd,   //命令数据指针
                                 wb_uint8_t* response, //接收answer的缓冲区
                                 wb_uint32_t *reslen, //实际收到回复的长度
                                 wb_uint32_t maxWaitTime /*最长等待时间 ms*/
                                 )
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    std::string str(cmd);
    auto arr=utils::hexString2Vector(str);
    return wbSendCommandWaitResponse(portname,arr.data(),arr.size(),response,reslen,maxWaitTime);
}

int wbEnableEmbeddedEmulation(const wb_int8_t *portname, wb_uint8_t enable)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0x50};
    arr.emplace_back(enable);
    return sendSetCommandCheckResult(portname,arr);
}

int wbGetSdCardCrc(const wb_int8_t *portname, wb_uint8_t *crc, wb_uint8_t *leng)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0x50};
    std::string port(portname);
    return getDevOneParamiter(port,arr,crc,leng);
}

int wbGetEmbeddedEmulationState(const wb_int8_t *portname, wb_uint8_t *enable)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    wbByteArray txarr{0xaf,0x80,0x50};
    wbByteArray response;
    std::string port(portname);
    wb_uint8_t leng=1;
    int ret= getDevOneParamiter(port,txarr,enable,&leng);
    return ret;
}

int wbRebootDevice(const wb_int8_t *portname)
{
    std::string port(portname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
   wbByteArray txarr{0xaf,0x80,0x80};

    return Usermanager->sendDevSettingCommand(port,txarr);
}


int wbGetDevChnState(const wb_int8_t *portname, wb_uint8_t *state, wb_uint8_t *len)
{
    std::string port(portname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xa3};
    return getDevOneParamiter(port,arr,state,len);
}

int wbTriggerOut(const wb_int8_t *portname, wb_uint8_t open)
{
   std::string port(portname);
   if(!CommInstance->checkDeviceConnect(port))
       return NO_DEVICE_FOUND;
    wbByteArray txarr{0xaf,0x80,0xa8};
    txarr.emplace_back(open); 
    wbByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(port,txarr,response,MAX_RESPONSE_TIME);
    return ret;
}

int wbGetMacAddr(const wb_int8_t *portname, wb_uint8_t *addr, wb_uint8_t *len)
{
    std::string port(portname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xb0};

    return getDevOneParamiter(port,arr,addr,len);
}

int wbGetModelName(const wb_int8_t *portname, wb_uint8_t *model, wb_uint8_t *len)
{
     std::string port(portname);
     if(!CommInstance->checkDeviceConnect(port))
         return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xb2};  
    return getDevOneParamiter(port,arr,model,len);
}

int wbGetCustomName(const wb_int8_t *portname, wb_uint8_t *custom, wb_uint8_t *len)
{
    std::string port(portname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xb4};
    return getDevOneParamiter(port,arr,custom,len);
}

int wbSaveUserConfig(const wb_int8_t *portname)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    wbByteArray txarr{0xaf,0x80,0xc0};
    return sendSetCommandCheckResult(portname,txarr);
}

int wbRestoreToDefault(const wb_int8_t *portname)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    wbByteArray txarr{0xaf,0x80,0xc1};
    return sendSetCommandCheckResult(portname,txarr);
}


int wbGetIpSettings(const wb_int8_t *portname, wb_uint32_t *ip, wb_uint32_t *mask, wb_uint32_t *gateway)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    wbByteArray txarr{0xaf,0x80,0xc5};
    wbByteArray response;
    std::string port(portname);
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(portname,txarr,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        response.erase(response.begin(),response.begin()+3);
        if(response.size()<12)
            return ERR_DEVICE_RESPONSE_INVALID;
        *ip=*(wb_uint32_t*)response.data();
        *ip=changeEndian(*ip);
        *mask=*(wb_uint32_t*)(response.data()+4);
        *mask=changeEndian(*mask);
        *gateway=*(wb_uint32_t*)(response.data()+8);
        *gateway=changeEndian(*gateway);
        return SUCCESS;
    }
    return ret;
}

int wbGetUdpPort(const wb_int8_t *portname, wb_uint16_t *port)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    wbByteArray txarr{0xaf,0x80,0xc6};
    wbByteArray response;
    std::string ports(portname);
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,txarr,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        response.erase(response.begin(),response.begin()+3);
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *port=*(wb_uint16_t*)response.data();
        *port=changeEndian(*port);
        return SUCCESS;
    }
    return ret;
}

int wbSetIpAddress(const wb_int8_t *devname, wb_uint32_t ip, wb_uint32_t mask, wb_uint32_t gateway)
{
    if(!CommInstance->checkDeviceConnect(string(devname)))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xc5};
    wb_uint32_t sc;
    sc=changeEndian(ip);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+4);
    sc=changeEndian(mask);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+4);
    sc=changeEndian(gateway);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+4);
    wbByteArray response;
    int ret= sendSetCommandCheckResult(devname,arr);
    return ret;
}

int wbSetUdpPort(const wb_int8_t *portname, wb_uint16_t port)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xc6};
    wb_uint16_t sc;
    sc=changeEndian(port);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
    int ret= sendSetCommandCheckResult(portname,arr);
    return ret;
}

int wbGetDeviceTime(const wb_int8_t *devName, wb_uint8_t *time, wb_uint8_t leng)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xfe};
    wbByteArray response;

    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        response.erase(response.begin(),response.begin()+3);
        if(response.size()<8)
            return ERR_DEVICE_RESPONSE_INVALID;
        wb_uint64_t time_Us;
        time_Us=changeEndian(*(wb_uint64_t*)(response.data()));
        std::time_t temp=time_Us/1000000;
        std::tm* t = std::gmtime(&temp);
        std::stringstream ss; // or if you're going to print, just input directly into the output stream
        ss << std::put_time(t, "%Y.%m.%d %H:%M:%S");
        std::string timeStr = ss.str();
        if(leng<timeStr.size()+1)
            return ERR_NO_ENOUGH_SPACE;
        strncpy((char*)time,timeStr.c_str(),leng);
        return SUCCESS;
    }
    return ret;
}

int wbSetLocalTimeToDevice(const wb_int8_t *devName)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xfe};
    wbByteArray response;
    std::chrono::microseconds ss = std::chrono::duration_cast< std::chrono::microseconds >(
        std::chrono::system_clock::now().time_since_epoch()
        );
    uint64_t timet=ss.count();
    std::cout<<"set time t:"<<timet<<std::endl;
    timet=changeEndian(timet);

    arr.insert(arr.end(),(char*)(&timet),(char*)(&timet)+sizeof(timet));
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    return ret;
}

int wbSetUserTimeToDevice(const wb_int8_t *devName, wb_int8_t *time)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xfe};
    wbByteArray response;
    tm tm_;
    int year, month, day, hour, minute,second;
    sscanf(time,"%d.%d.%d %d:%d:%d", &year, &month, &day, &hour, &minute, &second);
    tm_.tm_year  = year-1900;
    tm_.tm_mon   = month-1;
    tm_.tm_mday  = day;
    tm_.tm_hour  = hour;
    tm_.tm_min   = minute;
    tm_.tm_sec   = second;
    tm_.tm_isdst = 0;
    uint64_t t_=mktime(&tm_);
    t_*=1000000;
    t_=changeEndian(t_);

    arr.insert(arr.end(),(char*)(&t_),(char*)(&t_)+sizeof(t_));
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    return ret;
}


int wbSetDevChangeCallBack(DevInfoCallBack cb)
{
    auto func=std::bind(cb,std::placeholders::_1);
    return CommInstance->setDevInfoChangedCallback(func);
}

int wbClearDevChangeCallBack()
{
    return CommInstance->clearDevInfoChangedCallback();
}


int wbSetRecvDevRawDataCallBack(const wb_int8_t *devName, DevRawDataCallBack cb)
{
    std::string name(devName);
    return Usermanager->setDevRawDataRecvCallBack(name,std::bind(cb,std::placeholders::_1,std::placeholders::_2));
}


int wbClearRecvDevRawDataCallBack(const wb_int8_t *devName)
{
    std::string name(devName);
    return Usermanager->clearDevRawDataRecvCallBack(name);
}

int wbGetDevFirmware(const wb_int8_t *devname, wb_int8_t *version, wb_uint16_t len)
{
    std::string name(devname);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;

    auto str=CommInstance->getDevFirmware(name);
    if(len<str.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(version,str.c_str(),len);
    return SUCCESS;
}

int wbGetChnsByDev(const wb_int8_t *devName, ChannelInfo *info, wb_uint16_t *len)
{
    std::vector<ChannelInfo> infoList;
    CommInstance->getDevChnInfo(devName,infoList);
    if(*len<infoList.size())
        return ERR_NO_ENOUGH_SPACE;

    memcpy(info,infoList.data(),infoList.size()*sizeof(ChannelInfo));
    *len=infoList.size();
    return SUCCESS;
}

int wbGetDeviceFunciton(const wb_int8_t *devName, wb_uint32_t *function)
{
   *function= CommInstance->getDevFunction(devName);
    return SUCCESS;
}

int wbSetTestedDeviceIpv4(const wb_int8_t *devName, wb_int8_t *ipstr,wb_int8_t* mask)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xc7};
    int ipArray[8];
    //"192.168.1.1"
    sscanf(ipstr,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    sscanf(mask,"%d.%d.%d.%d",
            &ipArray[4],&ipArray[5],&ipArray[6],&ipArray[7]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);
    arr.emplace_back(ipArray[4]);
    arr.emplace_back(ipArray[5]);
    arr.emplace_back(ipArray[6]);
    arr.emplace_back(ipArray[7]);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int wbGetTestedDeviceIpv4(const wb_int8_t *devName, wb_int32_t* ip,
                          wb_int32_t* mask)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xc7};

    wbByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<21)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        *ip=changeEndian(*(wb_int32_t*)response.data());
        *mask=changeEndian(*(wb_int32_t*)(response.data()+4));
    }
    return ret;

}

int wbGetDevType(const wb_int8_t *devname, wb_int8_t *type)
{
    std::string ports(devname);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    TagDeviceType tp= CommInstance->getDeviceType(ports);
    *type=tp;
    return SUCCESS;
}

int wbSetTriggerOutMode(const wb_int8_t *devName, wb_uint8_t mode)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xac};
    arr.emplace_back(mode);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int wbGetTriggerOutMode(const wb_int8_t *devName, wb_uint8_t *mode)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xac};

    wbByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<14)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        *mode=response.at(0);
    }
    return ret;
}

int wbSetPwmFrequency(const wb_int8_t *devName, wb_uint16_t frequency)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xad};

    wb_uint16_t fre=changeEndian(frequency);
    arr.insert(arr.end(),(wb_uint8_t*)&fre,(wb_uint8_t*)&fre+2);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int wbGetPwmFrequency(const wb_int8_t *devName, wb_uint16_t *frequency)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xad};

    wbByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<15)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        *frequency=changeEndian(*(wb_uint16_t*)response.data());
    }
    return ret;
}

int wbSetPwmDutyRadio(const wb_int8_t *devName, wb_uint8_t duty)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xae};
    arr.emplace_back(duty);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int wbGetPwmDutyRadio(const wb_int8_t *devName, wb_uint8_t* duty)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xae};

    wbByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<14)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        *duty=response.at(0);
    }
    return ret;
}
