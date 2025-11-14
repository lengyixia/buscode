#include "SDev_DeviceSetting.h"
#include "SDev_Types.h"
#include "utils.h"
#include "factoryglobal.h"
#include "usermanager.h"
#include "icommunication.h"

//包含C文件
#ifdef __cplusplus
extern "C"{
#endif

#include "encrypt/md5/md5.h"

#ifdef __cplusplus
}
#endif


//发送命令并验证执行结果
static int sendSetCommandCheckResult(const c_int8_t *devname,const uByteArray& command)
{
    std::string dev(devname);
    uByteArray response;
    int ret=Usermanager->sendDevSettingCommandWaitAnswer(dev,command,response,MAX_RESPONSE_TIME);
    if(ret!=SUCCESS)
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

//获取设备一个参数信息
static int  getDevOneParamiter(const std::string& port,const uByteArray& arr,c_uint8_t *data, c_uint8_t *leng)
{
    uByteArray response;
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

int SDev_GetDevNames(c_int8_t *nameList, c_uint16_t len)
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

int SDev_SendRawDataToDev(const c_int8_t *denname, c_uint8_t *command, c_uint32_t commandlength)
{
    std::string dev(denname);
    if(!CommInstance->checkDeviceConnect(dev))
        return NO_DEVICE_FOUND;
    uByteArray commandarr((char*)command,(char*)command+commandlength);
    return Usermanager->sendDevSettingCommand(dev,commandarr);
}

int SDev_SendRawDataStrToDev(const c_int8_t *portname,
                          c_uint8_t* cmd
                          )
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    std::string str((char*)cmd);
    auto arr=utils::hexString2Vector(str);
    return SDev_SendRawDataToDev(portname,arr.data(),arr.size());
}

int SDev_SendCommandWaitResponse(const c_int8_t *devname, const c_uint8_t *cmd, c_uint32_t cmdlen, c_uint8_t *answer, c_uint32_t *realanswerlen, c_uint32_t maxWaitTime)
{
    std::string port(devname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
    uByteArray commandarr((char*)cmd,(char*)cmd+cmdlen);
    uByteArray answerarr;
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

int  SDev_SendCommandStrWaitResponse(const c_int8_t *portname,
                                 const c_int8_t* cmd,   //命令数据指针
                                 c_uint8_t* response, //接收answer的缓冲区
                                 c_uint32_t *reslen, //实际收到回复的长度
                                 c_uint32_t maxWaitTime /*最长等待时间 ms*/
                                 )
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    std::string str(cmd);
    auto arr=utils::hexString2Vector(str);
    return SDev_SendCommandWaitResponse(portname,arr.data(),arr.size(),response,reslen,maxWaitTime);
}

int SDev_EnableEmbeddedEmulation(const c_int8_t *portname, c_uint8_t enable)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0x50};
    arr.emplace_back(enable);
    return sendSetCommandCheckResult(portname,arr);
}

int SDev_GetSdCardCrc(const c_int8_t *portname, c_uint8_t *crc, c_uint8_t *leng)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0x50};
    std::string port(portname);
    return getDevOneParamiter(port,arr,crc,leng);
}

int SDev_GetEmbeddedEmulationState(const c_int8_t *portname, c_uint8_t *enable)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    uByteArray txarr{0xaf,0x80,0x50};
    uByteArray response;
    std::string port(portname);
    c_uint8_t leng=1;
    int ret= getDevOneParamiter(port,txarr,enable,&leng);
    return ret;
}

int SDev_RebootDevice(const c_int8_t *portname)
{
    std::string port(portname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
   uByteArray txarr{0xaf,0x80,0x80};

    return Usermanager->sendDevSettingCommand(port,txarr);
}


int SDev_GetDevChnState(const c_int8_t *portname, c_uint8_t *state, c_uint8_t *len)
{
    std::string port(portname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xa3};
    return getDevOneParamiter(port,arr,state,len);
}

int SDev_TriggerOut(const c_int8_t *portname,c_uint8_t index, c_uint8_t open)
{
   std::string port(portname);
   if(!CommInstance->checkDeviceConnect(port))
       return NO_DEVICE_FOUND;
    uByteArray txarr{0xaf,0x80,0xa8};
    txarr.emplace_back(index);
    txarr.emplace_back(open); 
    uByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(port,txarr,response,MAX_RESPONSE_TIME);
    return ret;
}

int SDev_GetMacAddr(const c_int8_t *portname, c_uint8_t *addr, c_uint8_t *len)
{
    std::string port(portname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xb0};

    return getDevOneParamiter(port,arr,addr,len);
}

int SDev_GetModelName(const c_int8_t *portname, c_uint8_t *model, c_uint8_t *len)
{
     std::string port(portname);
     if(!CommInstance->checkDeviceConnect(port))
         return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xb2};  
    return getDevOneParamiter(port,arr,model,len);
}

int SDev_GetCustomName(const c_int8_t *portname, c_uint8_t *custom, c_uint8_t *len)
{
    std::string port(portname);
    if(!CommInstance->checkDeviceConnect(port))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xb4};
    return getDevOneParamiter(port,arr,custom,len);
}

int SDev_SaveUserConfig(const c_int8_t *portname)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    uByteArray txarr{0xaf,0x80,0xc0};
    return sendSetCommandCheckResult(portname,txarr);
}

int SDev_RestoreToDefault(const c_int8_t *portname)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    uByteArray txarr{0xaf,0x80,0xc1};
    return sendSetCommandCheckResult(portname,txarr);
}


int SDev_GetIpSettings(const c_int8_t *portname, c_uint32_t *ip, c_uint32_t *mask, c_uint32_t *gateway)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    uByteArray txarr{0xaf,0x80,0xc5};
    uByteArray response;
    std::string port(portname);
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(portname,txarr,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        response.erase(response.begin(),response.begin()+3);
        if(response.size()<12)
            return ERR_DEVICE_RESPONSE_INVALID;
        *ip=*(c_uint32_t*)response.data();
        *ip=changeEndian(*ip);
        *mask=*(c_uint32_t*)(response.data()+4);
        *mask=changeEndian(*mask);
        *gateway=*(c_uint32_t*)(response.data()+8);
        *gateway=changeEndian(*gateway);
        return SUCCESS;
    }
    return ret;
}

int SDev_GetUdpPort(const c_int8_t *portname, c_uint16_t *port)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    uByteArray txarr{0xaf,0x80,0xc6};
    uByteArray response;
    std::string ports(portname);
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,txarr,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        response.erase(response.begin(),response.begin()+3);
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *port=*(c_uint16_t*)response.data();
        *port=changeEndian(*port);
        return SUCCESS;
    }
    return ret;
}

int SDev_SetIpAddress(const c_int8_t *devname, c_uint32_t ip, c_uint32_t mask, c_uint32_t gateway)
{
    if(!CommInstance->checkDeviceConnect(string(devname)))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xc5};
    c_uint32_t sc;
    sc=changeEndian(ip);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+4);
    sc=changeEndian(mask);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+4);
    sc=changeEndian(gateway);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+4);
    uByteArray response;
    int ret= sendSetCommandCheckResult(devname,arr);
    return ret;
}

int SDev_SetUdpPort(const c_int8_t *portname, c_uint16_t port)
{
    if(!CommInstance->checkDeviceConnect(string(portname)))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xc6};
    c_uint16_t sc;
    sc=changeEndian(port);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
    int ret= sendSetCommandCheckResult(portname,arr);
    return ret;
}

int SDev_GetDeviceTime(const c_int8_t *devName, c_uint8_t *time, c_uint8_t leng)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xfe};
    uByteArray response;

    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        response.erase(response.begin(),response.begin()+3);
        if(response.size()<8)
            return ERR_DEVICE_RESPONSE_INVALID;
        c_uint64_t time_Us;
        time_Us=changeEndian(*(c_uint64_t*)(response.data()));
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

int SDev_SetLocalTimeToDevice(const c_int8_t *devName)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xfe};
    uByteArray response;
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

int SDev_SetUserTimeToDevice(const c_int8_t *devName, c_int8_t *time)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xfe};
    uByteArray response;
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


int SDev_SetDevChangeCallBack(DevInfoCallBack cb)
{
    auto func=std::bind(cb,std::placeholders::_1);
    return CommInstance->setDevInfoChangedCallback(func);
}

int SDev_ClearDevChangeCallBack()
{
    return CommInstance->clearDevInfoChangedCallback();
}


int SDev_SetRecvDevRawDataCallBack(const c_int8_t *devName, DevRawDataCallBack cb)
{
    std::string name(devName);
    return Usermanager->setDevRawDataRecvCallBack(name,std::bind(cb,std::placeholders::_1,std::placeholders::_2));
}


int SDev_ClearRecvDevRawDataCallBack(const c_int8_t *devName)
{
    std::string name(devName);
    return Usermanager->clearDevRawDataRecvCallBack(name);
}

int SDev_GetDevFirmware(const c_int8_t *devname, c_int8_t *version, c_uint16_t len)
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

int SDev_GetChnsOfDev(const c_int8_t *devName, ChannelInfo *info, c_uint16_t *len)
{
    std::vector<ChannelInfo> infoList;
    CommInstance->getDevChnInfo(devName,infoList);
    if(*len<infoList.size())
        return ERR_NO_ENOUGH_SPACE;

    memcpy(info,infoList.data(),infoList.size()*sizeof(ChannelInfo));
    *len=infoList.size();
    return SUCCESS;
}

int SDev_GetDeviceFunction(const c_int8_t *devName, c_uint32_t *function)
{
   *function= CommInstance->getDevFunction(devName);
    return SUCCESS;
}


int SDev_GetDevType(const c_int8_t *devname, c_int8_t *type)
{
    std::string ports(devname);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    TagDeviceType tp= CommInstance->getDeviceType(ports);
    *type=tp;
    return SUCCESS;
}

int SDev_SetTriggerOutMode(const c_int8_t *devName,c_uint8_t index, c_uint8_t mode)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xac};
    arr.emplace_back(index);
    arr.emplace_back(mode);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int SDev_GetTriggerOutMode(const c_int8_t *devName,c_uint8_t index, c_uint8_t *mode)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xac};
    arr.emplace_back(index);

    uByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<15)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        *mode=response.at(1);
    }
    return ret;
}

int SDev_SetPwmFrequency(const c_int8_t *devName,c_uint8_t index, c_uint16_t frequency)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xad};
    arr.emplace_back(index);
    c_uint16_t fre=changeEndian(frequency);
    arr.insert(arr.end(),(c_uint8_t*)&fre,(c_uint8_t*)&fre+2);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int SDev_GetPwmFrequency(const c_int8_t *devName,c_uint8_t index, c_uint16_t *frequency)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xad};
    arr.emplace_back(index);
    uByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<16)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        *frequency=changeEndian(*(c_uint16_t*)(response.data()+1));
    }
    return ret;
}

int SDev_SetPwmDutyRadio(const c_int8_t *devName,c_uint8_t index, c_uint8_t duty)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xae};
    arr.emplace_back(index);
    arr.emplace_back(duty);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int SDev_GetPwmDutyRadio(const c_int8_t *devName,c_uint8_t index, c_uint8_t* duty)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xae};
    arr.emplace_back(index);

    uByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<15)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        *duty=response.at(1);
    }
    return ret;
}

int SDev_SetIPV6Address(const c_int8_t *devName, c_int8_t *ipstr, c_int8_t mask)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;

    // 定义一个数组来存储解析后的IPv6地址，每个元素为16位（2字节）
    std::vector<uint8_t> ipv6Addr(16);

    // 使用std::stringstream来解析IPv6地址
    std::stringstream ss(reinterpret_cast<const char*>(ipstr)); // 将ipstr转换为stringstream

    // 判断是否包含双冒号压缩表示
    bool compressed = false;
    size_t doubleColonPos = std::string(reinterpret_cast<const char*>(ipstr)).find("::");
    if (doubleColonPos != std::string::npos) {
        compressed = true;
    }

    std::string segment;
    int i = 0;

    if (compressed) {
        // 处理压缩表示的IPv6地址
        std::string leftSegment = ss.str().substr(0, doubleColonPos);
        std::string rightSegment = ss.str().substr(doubleColonPos + 2);

        // 处理左侧段
        std::stringstream leftSS(leftSegment);
        while (std::getline(leftSS, segment, ':')) {
            std::stringstream hexStr;
            hexStr << std::hex << segment;
            unsigned int value;
            hexStr >> value;

            ipv6Addr[i++] = (value >> 8) & 0xff;
            ipv6Addr[i++] = value & 0xff;
        }

        // 计算压缩段需要的空位数
        int leftSegments = i / 2;
        int rightSegments = 0;

        std::stringstream rightSS(rightSegment);
        while (std::getline(rightSS, segment, ':')) {
            rightSegments++;
        }

        int compressCount = 8 - (leftSegments + rightSegments);

        // 将0填充到压缩段中
        while (compressCount > 0) {
            ipv6Addr[i++] = 0;
            ipv6Addr[i++] = 0;
            compressCount--;
        }

        // 处理右侧段
        rightSS.clear();
        rightSS.str(rightSegment);
        while (std::getline(rightSS, segment, ':')) {
            std::stringstream hexStr;
            hexStr << std::hex << segment;
            unsigned int value;
            hexStr >> value;

            ipv6Addr[i++] = (value >> 8) & 0xff;
            ipv6Addr[i++] = value & 0xff;
        }
    } else {
        // 处理标准表示的IPv6地址
        while (std::getline(ss, segment, ':')) {
            std::stringstream hexStr;
            hexStr << std::hex << segment;
            unsigned int value;
            hexStr >> value;

            ipv6Addr[i++] = (value >> 8) & 0xff;
            ipv6Addr[i++] = value & 0xff;
        }
    }

    // 将解析后的IPv6地址放入到uByteArray数组中
    uByteArray arr{0xaf, 0x80, 0xc9};
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    arr.emplace_back(mask);

    int ret = sendSetCommandCheckResult(devName, arr);
    return ret;
}

int SDev_GetIPV6Address(const c_int8_t *devName, c_int8_t *ip1, c_uint16_t len, c_int8_t *mask)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    uByteArray arr{0xaf, 0x80, 0xc9};
    uByteArray response;
    int ret = Usermanager->sendDevSettingCommandWaitAnswer(ports, arr, response, MAX_RESPONSE_TIME);
    if (!ret)
    {
        if (response.size() < 19)
            return ERR_DEVICE_RESPONSE_INVALID;

        response.erase(response.begin(), response.begin() + 3);

        std::stringstream ipStream;
        for (size_t i = 0; i < 16; i += 2) {
            if (i > 0) ipStream << ":";
            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
        }

        std::string ipstr = ipStream.str();
        std::string simplifiedIp = SDevice::utils::simplifyIPv6(ipstr);
        if (simplifiedIp.size() >= len)
            return ERR_NO_ENOUGH_SPACE;

        strcpy(ip1, simplifiedIp.c_str());

        *mask = response[16];
        *mask = changeEndian(*mask);
    }
    return ret;
}

int SDev_ReadTriggerInState(const c_int8_t *devName, c_uint32_t *state)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    *state=Usermanager->getDiinputData(ports);
    return SUCCESS;
}

int SDev_GetTriggerOutState(const c_int8_t *devName, c_uint8_t index, c_uint8_t *state)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    uByteArray arr{0xaf, 0x80, 0xa8};
    arr.emplace_back(index);
    uByteArray response;
    int ret = Usermanager->sendDevSettingCommandWaitAnswer(ports, arr, response, MAX_RESPONSE_TIME);
    if (!ret)
    {
        if (response.size() < 15)
            return ERR_DEVICE_RESPONSE_INVALID;

        response.erase(response.begin(), response.begin() + 3);
        *state=response.at(1);
    }
    return ret;
}

int SDev_SetTrggerInEnable(const c_int8_t *devName, c_uint8_t ifenable)
{
    if(!CommInstance->checkDeviceConnect(string(devName)))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xa9};
    arr.emplace_back(ifenable);
    return sendSetCommandCheckResult(devName,arr);
}

int SDev_GetTrggerInEnable(const c_int8_t *devName, c_uint8_t *state)
{
    if(!CommInstance->checkDeviceConnect(string(devName)))
        return NO_DEVICE_FOUND;
    uByteArray txarr{0xaf,0x80,0xa9};
    uByteArray response;
    std::string port(devName);
    c_uint8_t leng=1;
    int ret= getDevOneParamiter(port,txarr,state,&leng);
    return ret;
}

int SDev_SetTriggerInStateChangeCallback(const c_int8_t *devName, DIInputCallBack cb)
{
   string nm(devName);
   return Usermanager->setDiInputCallBack(devName,std::bind(cb,std::placeholders::_1));
}

int SDev_ClearTriggerInStateChangeCallback(const c_int8_t *devName)
{
   return Usermanager->clearDiInputCallBack(string(devName));
}

int SDev_ClearAllTriggerInStateChangeCallback()
{
    return Usermanager->clearDiInputCallBack();
}

int SDev_SetPwmTrgCanMsg(const c_int8_t *devName, c_uint8_t index, c_uint8_t option, c_uint16_t delay, const TxDataMessage *canMsg)
{
    if(index>1)
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    uByteArray data{0xaf,0x80,0xa7};
    data.emplace_back(index);
    data.emplace_back(option);
    if(option)
    {
        c_uint16_t t=changeEndian(delay);
        data.insert(data.end(),(c_uint8_t*)&t,(c_uint8_t*)&t+2);
        Usermanager->packCanDataMsg(index,canMsg,data);
    }
    int ret=sendSetCommandCheckResult(devName,data);
    return ret;
}

int SDev_GetPwmTrgCanMsg(const c_int8_t *devName, c_uint8_t index, c_uint8_t *option, c_uint16_t *delay, RxDataMessage *canMsg)
{
    if(index>1)
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xa7};
    arr.emplace_back(index);

    uByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<15)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        *option=response.at(1);
        if(*option)
        {
            if(response.size()<11)
                return ERR_DEVICE_RESPONSE_INVALID;
            *delay=changeEndian(*(c_uint16_t*)(response.data()+2));
            canMsg->option.CanOption.option=response.at(6);
            canMsg->m_Id.msgid=changeEndian(*(c_uint32_t*)(response.data()+7));
            response.erase(response.begin(),response.begin()+11);
            canMsg->dataLeng=response.size()>255?255:response.size();
            memcpy(canMsg->data,response.data(),canMsg->dataLeng);
        }
        return SUCCESS;

    }
    return ret;
}

int SDev_GetDeviceFunctionFromDevice(const c_int8_t *devName, c_uint32_t *function)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0xb8};

    uByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<25)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        uByteArray fucntion(response.begin()+4,response.begin()+6);
        fucntion.insert(fucntion.end(),response.begin()+10,response.end());


        uByteArray entryData;
        uByteArray entryCode(response.begin()+6,response.begin()+6+4);
        entryData.reserve(512);
        uByteArray dyauto{'D','Y','A','U','T','O'};
        entryData.insert(entryData.end(),dyauto.begin(),dyauto.end());
        entryData.insert(entryData.end(),ports.c_str(),ports.c_str()+ports.size());
        entryData.insert(entryData.end(),fucntion.begin(),fucntion.end());
        entryData.insert(entryData.end(),response.begin(),response.begin()+4);
        std::reverse(ports.begin(),ports.end());
        entryData.insert(entryData.end(),ports.c_str(),ports.c_str()+ports.size());
        entryData.insert(entryData.end(),dyauto.begin(),dyauto.end());
        bool ok=md5_check_pos((uint8_t*)entryData.data(),entryData.size(),6,(uint8_t*)entryCode.data(),entryCode.size());

        if(!ok)
        {
            *function=0;
            return ERR_DATA_DETRYPT_ERROR;
        }
        else
        {
            *function=*(c_uint32_t*)fucntion.data();
            return SUCCESS;
        }

    }
    return ret;
}

int SDev_SetiEngineHighSpeedEnable(const c_int8_t *devName, bool enable)
{
    string dev(devName);
    auto key=CommInstance->getDeviceKey(dev);
    int ret=CommInstance->setiEngineDeviceHighSpeedEnable(key,enable);
    return ret;
}



int SDev_SetEthDeviceWorkMode(const c_int8_t *devName, char mode)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    // 将解析后的IPv6地址放入到uByteArray数组中
    uByteArray arr{0xaf, 0x80, 0xc4};
    arr.emplace_back(mode);

    int ret = sendSetCommandCheckResult(devName, arr);
    return ret;
}

int SDev_GetEthDeviceWorkMode(const c_int8_t *devName, char* mode)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    uByteArray arr{0xaf, 0x80, 0xc4};
    uByteArray response;
    int ret = Usermanager->sendDevSettingCommandWaitAnswer(ports, arr, response, MAX_RESPONSE_TIME);
    if(!ret){
        if (response.size() < 4)
            return ERR_DEVICE_RESPONSE_INVALID;
        *mode=response.at(3);
        return SUCCESS;

    }
    return ret;
}



int SDev_SetEthCPortStatisticEnable(const c_int8_t *devName, c_int8_t enable)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    uByteArray arr{0xaf, 0x80,0X05};
    arr.emplace_back(enable);
    int ret = sendSetCommandCheckResult(devName, arr);
    return ret;
}

int SDev_GetEthCPortStatisticEnable(const c_int8_t *devName, c_int8_t *enable)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    uByteArray arr{0xaf, 0x80, 0x05};
    uByteArray response;
    int ret = Usermanager->sendDevSettingCommandWaitAnswer(ports, arr, response, MAX_RESPONSE_TIME);
    if(!ret){
        if (response.size() < 4)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(3);
        return SUCCESS;

    }
    return ret;
}

int SDev_ReadEthCPortStatistic(const c_int8_t *devName, EthStaticsticData *staticticData,TIMESTAMP* time)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    return Usermanager->readEthStatisticData(ports,staticticData,time);
}

int SDev_GetVlanSettings(const c_int8_t *devName, c_uint16_t *vlanid)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0Xc7};
    uByteArray response;
    int ret = Usermanager->sendDevSettingCommandWaitAnswer(ports, arr, response, MAX_RESPONSE_TIME);
    if(!ret){
        if (response.size() < 15)
            return ERR_DEVICE_RESPONSE_INVALID;
        *vlanid=(response[3]<<8|response[4]);
        return SUCCESS;
    }
    return ret;
}

int SDev_SetVlanSettings(const c_int8_t *devName, c_uint16_t vlanid)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf,0x80,0Xc7};
    arr.emplace_back((vlanid&0xff00)>>8);
    arr.emplace_back(vlanid&0xff);
    int ret = sendSetCommandCheckResult(devName, arr);
    return ret;
}
