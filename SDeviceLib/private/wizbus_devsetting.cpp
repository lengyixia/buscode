#include "wizbus_devsetting.h"
#include "wizbus_error.h"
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

int wbSendRawDataToDev(const wb_int8_t *denname, wb_uint8_t *command, wb_uint32_t commandlength)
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

int wbSendCommandWaitResponse(const wb_int8_t *devname, const wb_uint8_t *cmd, wb_uint32_t cmdlen, wb_uint8_t *answer, wb_uint32_t *realanswerlen, wb_uint32_t maxWaitTime)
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

int wbTriggerOut(const wb_int8_t *portname,wb_uint8_t index, wb_uint8_t open)
{
   std::string port(portname);
   if(!CommInstance->checkDeviceConnect(port))
       return NO_DEVICE_FOUND;
    wbByteArray txarr{0xaf,0x80,0xa8};
    txarr.emplace_back(index);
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

int wbGetDeviceFunction(const wb_int8_t *devName, wb_uint32_t *function)
{
   *function= CommInstance->getDevFunction(devName);
    return SUCCESS;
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

int wbSetTriggerOutMode(const wb_int8_t *devName,wb_uint8_t index, wb_uint8_t mode)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xac};
    arr.emplace_back(index);
    arr.emplace_back(mode);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int wbGetTriggerOutMode(const wb_int8_t *devName,wb_uint8_t index, wb_uint8_t *mode)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xac};
    arr.emplace_back(index);

    wbByteArray response;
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

int wbSetPwmFrequency(const wb_int8_t *devName,wb_uint8_t index, wb_uint16_t frequency)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xad};
    arr.emplace_back(index);
    wb_uint16_t fre=changeEndian(frequency);
    arr.insert(arr.end(),(wb_uint8_t*)&fre,(wb_uint8_t*)&fre+2);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int wbGetPwmFrequency(const wb_int8_t *devName,wb_uint8_t index, wb_uint16_t *frequency)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xad};
    arr.emplace_back(index);
    wbByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<16)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        *frequency=changeEndian(*(wb_uint16_t*)(response.data()+1));
    }
    return ret;
}

int wbSetPwmDutyRadio(const wb_int8_t *devName,wb_uint8_t index, wb_uint8_t duty)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xae};
    arr.emplace_back(index);
    arr.emplace_back(duty);
    int ret= sendSetCommandCheckResult(devName,arr);
    return ret;
}

int wbGetPwmDutyRadio(const wb_int8_t *devName,wb_uint8_t index, wb_uint8_t* duty)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xae};
    arr.emplace_back(index);

    wbByteArray response;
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

int wbSetIPV6Address(const wb_int8_t *devName, wb_int8_t *ipstr, wb_int8_t mask)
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

    // 将解析后的IPv6地址放入到wbByteArray数组中
    wbByteArray arr{0xaf, 0x80, 0xc9};
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    arr.emplace_back(mask);

    int ret = sendSetCommandCheckResult(devName, arr);
    return ret;
}

int wbGetIPV6Address(const wb_int8_t *devName, wb_int8_t *ip1, wb_uint16_t len, wb_int8_t *mask)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    wbByteArray arr{0xaf, 0x80, 0xc9};
    wbByteArray response;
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
        std::string simplifiedIp = wizbus::utils::simplifyIPv6(ipstr);
        if (simplifiedIp.size() >= len)
            return ERR_NO_ENOUGH_SPACE;

        strcpy(ip1, simplifiedIp.c_str());

        *mask = response[16];
        *mask = changeEndian(*mask);
    }
    return ret;
}

int wbReadTriggerInState(const wb_int8_t *devName, wb_uint32_t *state)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    *state=Usermanager->getDiinputData(ports);
    return SUCCESS;
}

int wbGetTriggerOutState(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t *state)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    wbByteArray arr{0xaf, 0x80, 0xa8};
    arr.emplace_back(index);
    wbByteArray response;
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

int wbSetTrggerInEnable(const wb_int8_t *devName, wb_uint8_t ifenable)
{
    if(!CommInstance->checkDeviceConnect(string(devName)))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xa9};
    arr.emplace_back(ifenable);
    return sendSetCommandCheckResult(devName,arr);
}

int wbGetTrggerInEnable(const wb_int8_t *devName, wb_uint8_t *state)
{
    if(!CommInstance->checkDeviceConnect(string(devName)))
        return NO_DEVICE_FOUND;
    wbByteArray txarr{0xaf,0x80,0xa9};
    wbByteArray response;
    std::string port(devName);
    wb_uint8_t leng=1;
    int ret= getDevOneParamiter(port,txarr,state,&leng);
    return ret;
}

int wbSetTriggerInStateChangeCallback(const wb_int8_t *devName, DIInputCallBack cb)
{
   string nm(devName);
   return Usermanager->setDiInputCallBack(devName,std::bind(cb,std::placeholders::_1));
}

int wbClearTriggerInStateChangeCallback(const wb_int8_t *devName)
{
   return Usermanager->clearDiInputCallBack(string(devName));
}

int wbClearAllTriggerInStateChangeCallback()
{
    return Usermanager->clearDiInputCallBack();
}

int wbSetPwmTrgCanMsg(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t option, wb_uint16_t delay, const TxDataMessage *canMsg)
{
    if(index>1)
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    wbByteArray data{0xaf,0x80,0xa7};
    data.emplace_back(index);
    data.emplace_back(option);
    if(option)
    {
        wb_uint16_t t=changeEndian(delay);
        data.insert(data.end(),(wb_uint8_t*)&t,(wb_uint8_t*)&t+2);
        Usermanager->packCanDataMsg(index,canMsg,data);
    }
    int ret=sendSetCommandCheckResult(devName,data);
    return ret;
}

int wbGetPwmTrgCanMsg(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t *option, wb_uint16_t *delay, RxDataMessage *canMsg)
{
    if(index>1)
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xa7};
    arr.emplace_back(index);

    wbByteArray response;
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
            *delay=changeEndian(*(wb_uint16_t*)(response.data()+2));
            canMsg->option.CanOption.option=response.at(6);
            canMsg->m_Id.msgid=changeEndian(*(wb_uint32_t*)(response.data()+7));
            response.erase(response.begin(),response.begin()+11);
            canMsg->dataLeng=response.size()>255?255:response.size();
            memcpy(canMsg->data,response.data(),canMsg->dataLeng);
        }
        return SUCCESS;

    }
    return ret;
}

int wbGetDeviceFunctionFromDevice(const wb_int8_t *devName, wb_uint32_t *function)
{
    std::string ports(devName);
    if(!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0xb8};

    wbByteArray response;
    int ret= Usermanager->sendDevSettingCommandWaitAnswer(ports,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<25)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        wbByteArray fucntion(response.begin()+4,response.begin()+6);
        fucntion.insert(fucntion.end(),response.begin()+10,response.end());


        wbByteArray entryData;
        wbByteArray entryCode(response.begin()+6,response.begin()+6+4);
        entryData.reserve(512);
        wbByteArray dyauto{'D','Y','A','U','T','O'};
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
            *function=*(wb_uint32_t*)fucntion.data();
            return SUCCESS;
        }

    }
    return ret;
}

int wbSetiEngineHighSpeedEnable(const wb_int8_t *devName, bool enable)
{
    string dev(devName);
    auto key=CommInstance->getDeviceKey(dev);
    int ret=CommInstance->setiEngineDeviceHighSpeedEnable(key,enable);
    return ret;
}



int wbSetEthDeviceWorkMode(const wb_int8_t *devName, char mode)
{
    std::string name(devName);
    if(!CommInstance->checkDeviceConnect(name))
        return NO_DEVICE_FOUND;
    // 将解析后的IPv6地址放入到wbByteArray数组中
    wbByteArray arr{0xaf, 0x80, 0xc4};
    arr.emplace_back(mode);

    int ret = sendSetCommandCheckResult(devName, arr);
    return ret;
}

int wbGetEthDeviceWorkMode(const wb_int8_t *devName, char* mode)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    wbByteArray arr{0xaf, 0x80, 0xc4};
    wbByteArray response;
    int ret = Usermanager->sendDevSettingCommandWaitAnswer(ports, arr, response, MAX_RESPONSE_TIME);
    if(!ret){
        if (response.size() < 4)
            return ERR_DEVICE_RESPONSE_INVALID;
        *mode=response.at(3);
        return SUCCESS;

    }
    return ret;
}



int wbSetEthCPortStatisticEnable(const wb_int8_t *devName, wb_int8_t enable)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    wbByteArray arr{0xaf, 0x80,0X05};
    arr.emplace_back(enable);
    int ret = sendSetCommandCheckResult(devName, arr);
    return ret;
}

int wbGetEthCPortStatisticEnable(const wb_int8_t *devName, wb_int8_t *enable)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;

    wbByteArray arr{0xaf, 0x80, 0x05};
    wbByteArray response;
    int ret = Usermanager->sendDevSettingCommandWaitAnswer(ports, arr, response, MAX_RESPONSE_TIME);
    if(!ret){
        if (response.size() < 4)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(3);
        return SUCCESS;

    }
    return ret;
}

int wbReadEthCPortStatistic(const wb_int8_t *devName, EthStaticsticData *staticticData,TIMESTAMP* time)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    return Usermanager->readEthStatisticData(ports,staticticData,time);
}

int wbGetVlanSettings(const wb_int8_t *devName, wb_uint16_t *vlanid)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0Xc7};
    wbByteArray response;
    int ret = Usermanager->sendDevSettingCommandWaitAnswer(ports, arr, response, MAX_RESPONSE_TIME);
    if(!ret){
        if (response.size() < 15)
            return ERR_DEVICE_RESPONSE_INVALID;
        *vlanid=(response[3]<<8|response[4]);
        return SUCCESS;
    }
    return ret;
}

int wbSetVlanSettings(const wb_int8_t *devName, wb_uint16_t vlanid)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf,0x80,0Xc7};
    arr.emplace_back((vlanid&0xff00)>>8);
    arr.emplace_back(vlanid&0xff);
    int ret = sendSetCommandCheckResult(devName, arr);
    return ret;
}
