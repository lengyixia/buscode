#include <string>
#include "wizbus_error.h"
#include "factoryglobal.h"
#include "usermanager.h"
#include "icommunication.h"
#include "wizbus_ethernet.h"
#include "utils.h"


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



int wbSetEthChnLanIpv4(const wb_int8_t *chnName, char *ip1,char* ip2)
{
    string port(chnName);
    wbByteArray arr={0x01};
    int ipArray[4];
    sscanf(ip1,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);

    sscanf(ip2,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);

    int ret=sendEthSetCommandCheckOk(port,arr,false);
    return ret;
}

int wbGetEthChnLanIpv4(const wb_int8_t *chnName, char *ip, wb_uint16_t len)
{
    std::string port(chnName);
    wbByteArray arr{0x1};
    wbByteArray response;
    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<4)
            return ERR_DEVICE_RESPONSE_INVALID;
        char ipray[256]={0};
        sprintf(ipray,"%d.%d.%d.%d;%d.%d.%d.%d",
                response.at(0),response.at(1),response.at(2),response.at(3),
                response.at(4),response.at(5),response.at(6),response.at(7)
                );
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


int wbSetTargetEcuIpv4(const wb_int8_t *devName, wb_int8_t *ipstr,wb_int8_t* mask,
                       wb_int8_t *ipstr2,wb_int8_t* mask2)
{
    std::string name(devName);
    wbByteArray arr{0x05};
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

    sscanf(ipstr2,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    sscanf(mask2,"%d.%d.%d.%d",
           &ipArray[4],&ipArray[5],&ipArray[6],&ipArray[7]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);
    arr.emplace_back(ipArray[4]);
    arr.emplace_back(ipArray[5]);
    arr.emplace_back(ipArray[6]);
    arr.emplace_back(ipArray[7]);
    int ret= sendEthSetCommandCheckOk(devName,arr,false);
    return ret;
}

int wbGetTargetEcuIpv4(const wb_int8_t *devName, wb_int32_t* ip,
                          wb_int32_t* mask,
                          wb_int32_t* ip2,
                          wb_int32_t* mask2)
{
    std::string ports(devName);
    wbByteArray arr{0x05};

    wbByteArray response;
    int ret= Usermanager->sendChnSetCommandWaitAnswer(ports,WizbusETHERNET,arr,false,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<29)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        *ip=*(wb_int32_t*)response.data();
        *mask=*(wb_int32_t*)(response.data()+4);
        *ip2=*(wb_int32_t*)(response.data()+8);
        *mask2=*(wb_int32_t*)(response.data()+12);
    }
    return ret;
}

int wbSetEthChnLanIpv6(const wb_int8_t *chnName, char *ipstr)
{
    string port(chnName);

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
    wbByteArray arr={0x04};
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());

    int ret=sendEthSetCommandCheckOk(port,arr,false);
    return ret;
}

int wbGetEthChnLanIpv6(const wb_int8_t *chnName, char *ip, wb_uint16_t len)
{
    std::string port(chnName);
    wbByteArray arr{0x04};
    wbByteArray response;
    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);

    if (!ret)
    {
        if (response.size() < 16)
            return ERR_DEVICE_RESPONSE_INVALID;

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

        strcpy(ip, simplifiedIp.c_str());
    }

    return ret;
}
wbByteArray unCompressIpv6(wb_int8_t *ipstr)
{
    wbByteArray ipv6Addr;
    ipv6Addr.resize(16);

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

    return ipv6Addr;
}
int wbSetTargetEcuIpv6(const wb_int8_t *devName, wb_int8_t *ipstr,wb_int8_t mask)
{
    std::string name(devName);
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
    wbByteArray arr{0x06};
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    arr.emplace_back(mask);

    int ret = sendEthSetCommandCheckOk(devName, arr,false);
    return ret;
}

int wbGetTargetEcuIpv6(const wb_int8_t *devName,wb_int8_t* ip1,wb_uint16_t len, wb_int8_t* mask)
{
    std::string ports(devName);
    wbByteArray arr{0x06};
    wbByteArray response;
    int ret = sendEthSetCommandWaitResponse(ports, arr,false, response, MAX_RESPONSE_TIME);
    if (!ret)
    {
        if (response.size() < 17)
            return ERR_DEVICE_RESPONSE_INVALID;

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

    }
    return ret;
}

int wbSetIPV6Address(const wb_int8_t *devName, wb_int8_t *ipstr, wb_int8_t mask)
{
    std::string name(devName);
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
    wbByteArray arr{0X04};
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    arr.emplace_back(mask);

    int ret = sendEthSetCommandCheckOk(devName, arr,false);
    return ret;
}

int wbGetIPV6Address(const wb_int8_t *devName, wb_int8_t *ip1, wb_uint16_t len, wb_int8_t *mask)
{
    std::string ports(devName);
    wbByteArray arr{0X04};
    wbByteArray response;
    int ret = sendEthSetCommandWaitResponse(ports, arr, false,response, MAX_RESPONSE_TIME);
    if (!ret)
    {
        if (response.size() < 17)
            return ERR_DEVICE_RESPONSE_INVALID;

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

int wbSetEcuVlanId(const wb_int8_t *devName, wb_uint16_t id1,wb_uint16_t id2)
{
    std::string name(devName);
    wbByteArray arr{0x07};
    wb_uint16_t sc;
    sc=changeEndian(id1);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
    sc=changeEndian(id2);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
    int ret= sendEthSetCommandCheckOk(devName,arr,false);
    return ret;
}

int wbGetEcuVlanId(const wb_int8_t *devName, wb_uint16_t *id,wb_uint16_t* id2)
{
    std::string ports(devName);
    wbByteArray arr{0x07};

    wbByteArray response;
    int ret= sendEthSetCommandWaitResponse(ports,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        if(response.size()<4)
            return ERR_DEVICE_RESPONSE_INVALID;
        *id=*(wb_uint16_t*)response.data();
        *id=changeEndian(*id);
        *id2=*(wb_uint16_t*)(response.data()+2);
        *id2=changeEndian(*id2);
        return SUCCESS;
    }
    return ret;
}




int wbSetTesterIpToDevice(const wb_int8_t *chnName, wb_int8_t *ipstr)
{
    std::string name(chnName);
    wbByteArray arr{0x08};
    int ipArray[4];
    //"192.168.1.1"
    sscanf(ipstr,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);
    int ret= sendEthSetCommandCheckOk(name,arr,false);
    return ret;
}

int wbSetTesterIpv4(const wb_int8_t *chnName, wb_int8_t *ip)
{
    std::string name(chnName);
    wbByteArray arr{0x0a};
    int ipArray[4];
    //"192.168.1.1"
    sscanf(ip,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);
    int ret= sendEthSetCommandCheckOk(name,arr,false);
    return ret;
}

int wbSetTesterIpv6(const wb_int8_t *chnName, wb_int8_t *ip)
{
  auto ipv6=unCompressIpv6(ip);
  // 将解析后的IPv6地址放入到wbByteArray数组中
  wbByteArray arr{0x0b};
  arr.insert(arr.end(), ipv6.begin(), ipv6.end());

  string nm(chnName);
  int ret = sendEthSetCommandCheckOk(nm, arr,false);
  return ret;
}

int wbGetTesterIpv4(const wb_int8_t *chnName, wb_int32_t *ip)
{
    std::string ports(chnName);
    wbByteArray arr{0x0a};

    wbByteArray response;
    int ret= Usermanager->sendChnSetCommandWaitAnswer(ports,WizbusETHERNET,arr,false,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<17)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        wb_int32_t raw_ip=*(wb_int32_t*)response.data();
        *ip = ntohl(raw_ip);  // 使用 ntohl 来转换字节序
    }
    return ret;
}

int wbGetTesterIpv6(const wb_int8_t *chnName, wb_int8_t *ip,wb_uint16_t len)
{
    std::string ports(chnName);
    wbByteArray arr{0x0b};
    wbByteArray response;
    int ret = sendEthSetCommandWaitResponse(ports, arr,false, response, MAX_RESPONSE_TIME);
    if (!ret)
    {
        if (response.size() < 16)
            return ERR_DEVICE_RESPONSE_INVALID;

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

        strcpy(ip, simplifiedIp.c_str());

    }
    return ret;
}
