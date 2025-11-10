#include <string>
#include "wizbus_error.h"
#include "factoryglobal.h"
#include "usermanager.h"
#include "icommunication.h"
#include "wizbus_ethernet.h"
#include "utils.h"


#define DEVICE_DOUBLE_IPV6

wbByteArray unCompressIpv6(const wb_int8_t *ipstr)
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
    if(!CommInstance->getIsPortHasRequested())
        CommInstance->getAllPorts();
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



//int wbSetEthChnLanIpv4(const wb_int8_t *chnName, char *ip1,char* ip2,char* ip3)
//{
//    string port(chnName);
//    wbByteArray arr={0x01};
//    int ipArray[4];
//    sscanf(ip1,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
//    arr.emplace_back(ipArray[0]);
//    arr.emplace_back(ipArray[1]);
//    arr.emplace_back(ipArray[2]);
//    arr.emplace_back(ipArray[3]);

//    sscanf(ip2,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
//    arr.emplace_back(ipArray[0]);
//    arr.emplace_back(ipArray[1]);
//    arr.emplace_back(ipArray[2]);
//    arr.emplace_back(ipArray[3]);

//    sscanf(ip3,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
//    arr.emplace_back(ipArray[0]);
//    arr.emplace_back(ipArray[1]);
//    arr.emplace_back(ipArray[2]);
//    arr.emplace_back(ipArray[3]);

//    int ret=sendEthSetCommandCheckOk(port,arr,false);
//    return ret;
//}

//int wbGetEthChnLanIpv4(const wb_int8_t *chnName, char *ip, wb_uint16_t len)
//{
//    std::string port(chnName);
//    wbByteArray arr{0x1};
//    wbByteArray response;
//    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
//    if(ret==0)
//    {
//        if(response.size()<12)
//            return ERR_DEVICE_RESPONSE_INVALID;
//        char ipray[256]={0};
//        sprintf(ipray,"%d.%d.%d.%d;%d.%d.%d.%d;%d.%d.%d.%d",
//                response.at(0),response.at(1),response.at(2),response.at(3),
//                response.at(4),response.at(5),response.at(6),response.at(7),
//                response.at(8),response.at(9),response.at(10),response.at(11)
//                );
//        string ipstr(ipray);
//        if(ipstr.size()>=len)
//            return ERR_NO_ENOUGH_SPACE;
//        strcpy(ip,ipstr.data());
//    }
//    return ret;
//}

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

int wbSetEthChnMode(const wb_int8_t *chnName, wb_int8_t selfNegotiating, wb_int8_t speed, wb_int8_t mode, wb_int8_t settingMode)
{
  wbByteArray arr={0x03};
  selfNegotiating|=(settingMode<<6);
  arr.emplace_back(selfNegotiating);
  arr.emplace_back(speed);
  arr.emplace_back(mode);
  int ret=sendEthSetCommandCheckOk(chnName,arr,false);
  return ret;
}

int wbGetEthChnMode(const wb_int8_t *chnName, wb_int8_t *selfNegotiating, wb_int8_t *speed, wb_int8_t *mode, wb_int8_t *workMode, wb_int8_t *enableSetMd ,wb_int8_t *settingMode)
{
    std::string port(chnName);
    wbByteArray arr{0x3};
    wbByteArray response;
    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<4)
            return ERR_DEVICE_RESPONSE_INVALID;
        *selfNegotiating=response.at(0)&0x01;
        *speed=response.at(1);
        *mode=response.at(2);
        *workMode=response.at(3);
        *enableSetMd=response.at(0)&0x80?1:0;
        *settingMode=response.at(0)&0x40?1:0;
    }
    return ret;
}


//int wbSetTargetEcuIpv4(const wb_int8_t *devName, wb_int8_t *ipstr,wb_int8_t* mask,
//                       wb_int8_t *ipstr2,wb_int8_t* mask2,wb_int8_t *ipstr3,
//                       wb_int8_t *mask3)
//{
//    std::string name(devName);
//    wbByteArray arr{0x05};
//    int ipArray[8];
//    //"192.168.1.1"
//    sscanf(ipstr,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
//    sscanf(mask,"%d.%d.%d.%d",
//            &ipArray[4],&ipArray[5],&ipArray[6],&ipArray[7]);
//    arr.emplace_back(ipArray[0]);
//    arr.emplace_back(ipArray[1]);
//    arr.emplace_back(ipArray[2]);
//    arr.emplace_back(ipArray[3]);
//    arr.emplace_back(ipArray[4]);
//    arr.emplace_back(ipArray[5]);
//    arr.emplace_back(ipArray[6]);
//    arr.emplace_back(ipArray[7]);

//    sscanf(ipstr2,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
//    sscanf(mask2,"%d.%d.%d.%d",
//           &ipArray[4],&ipArray[5],&ipArray[6],&ipArray[7]);
//    arr.emplace_back(ipArray[0]);
//    arr.emplace_back(ipArray[1]);
//    arr.emplace_back(ipArray[2]);
//    arr.emplace_back(ipArray[3]);
//    arr.emplace_back(ipArray[4]);
//    arr.emplace_back(ipArray[5]);
//    arr.emplace_back(ipArray[6]);
//    arr.emplace_back(ipArray[7]);

//    sscanf(ipstr3,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
//    sscanf(mask3,"%d.%d.%d.%d",
//           &ipArray[4],&ipArray[5],&ipArray[6],&ipArray[7]);
//    arr.emplace_back(ipArray[0]);
//    arr.emplace_back(ipArray[1]);
//    arr.emplace_back(ipArray[2]);
//    arr.emplace_back(ipArray[3]);
//    arr.emplace_back(ipArray[4]);
//    arr.emplace_back(ipArray[5]);
//    arr.emplace_back(ipArray[6]);
//    arr.emplace_back(ipArray[7]);
//    int ret= sendEthSetCommandCheckOk(devName,arr,false);
//    return ret;
//}

int wbSetTargetEcuIpv4(const wb_int8_t *devName, wb_int8_t index, wb_int8_t *ip, wb_int8_t *mask)
{
    std::string name(devName);
    wbByteArray arr{0x05};
    arr.emplace_back(index);
    int ipArray[8];
    //"192.168.1.1"
    sscanf(ip,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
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
    int ret= sendEthSetCommandCheckOk(devName,arr,false);
    return ret;
}

//int wbGetTargetEcuIpv4(const wb_int8_t *devName, wb_int32_t* ip,
//                          wb_int32_t* mask,
//                          wb_int32_t* ip2,
//                          wb_int32_t* mask2,
//                          wb_int32_t *ip3,
//                          wb_int32_t *mask3)
//{
//    std::string ports(devName);
//    wbByteArray arr{0x05};

//    wbByteArray response;
//    int ret= Usermanager->sendChnSetCommandWaitAnswer(ports,WizbusETHERNET,arr,false,response,MAX_RESPONSE_TIME);
//    if(!ret)
//    {
//        if(response.size()<37)
//            return ERR_DEVICE_RESPONSE_INVALID;
//        response.erase(response.begin(),response.begin()+3);
//        response.erase(response.end()-10,response.end());
//        *ip=*(wb_int32_t*)response.data();
//        *mask=*(wb_int32_t*)(response.data()+4);
//        *ip2=*(wb_int32_t*)(response.data()+8);
//        *mask2=*(wb_int32_t*)(response.data()+12);
//        *ip3=*(wb_int32_t*)(response.data()+16);
//        *mask3=*(wb_int32_t*)(response.data()+20);
//    }
//    return ret;
//}
int wbGetTargetEcuIpv4(const wb_int8_t *devName, wb_int8_t index, IpString *ipStr, IpString *mask)
{
    std::string ports(devName);
    wbByteArray arr{0x11};

    wbByteArray response;
    int ret= Usermanager->sendChnSetCommandWaitAnswer(ports,WizbusETHERNET,arr,false,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        if(((index + 1) * 8) > int(response.size()))
        {
            return ERR_INDEX_NOT_SUPPORT;
        }
        sprintf((*ipStr).ip,"%d.%d.%d.%d",
                response.at((index * 8)),response.at((index * 8) + 1),response.at((index * 8) + 2),response.at((index * 8) + 3));
        sprintf((*mask).ip,"%d.%d.%d.%d",
                response.at((index * 8) + 4),response.at((index * 8) + 5),response.at((index * 8) + 6),response.at((index * 8) + 7));
    }
    return ret;
}

//int wbSetEthChnLanIpv6(const wb_int8_t *chnName, char *ipstr,char *ipstr2)
//{
//    string port(chnName);

//    // 定义一个数组来存储解析后的IPv6地址，每个元素为16位（2字节）
//    std::vector<uint8_t> ipv6Addr=unCompressIpv6(ipstr);

////    // 使用std::stringstream来解析IPv6地址
////    std::stringstream ss(reinterpret_cast<const char*>(ipstr)); // 将ipstr转换为stringstream

////    // 判断是否包含双冒号压缩表示
////    bool compressed = false;
////    size_t doubleColonPos = std::string(reinterpret_cast<const char*>(ipstr)).find("::");
////    if (doubleColonPos != std::string::npos) {
////        compressed = true;
////    }

////    std::string segment;
////    int i = 0;

////    if (compressed) {
////        // 处理压缩表示的IPv6地址
////        std::string leftSegment = ss.str().substr(0, doubleColonPos);
////        std::string rightSegment = ss.str().substr(doubleColonPos + 2);

////        // 处理左侧段
////        std::stringstream leftSS(leftSegment);
////        while (std::getline(leftSS, segment, ':')) {
////            std::stringstream hexStr;
////            hexStr << std::hex << segment;
////            unsigned int value;
////            hexStr >> value;

////            ipv6Addr[i++] = (value >> 8) & 0xff;
////            ipv6Addr[i++] = value & 0xff;
////        }

////        // 计算压缩段需要的空位数
////        int leftSegments = i / 2;
////        int rightSegments = 0;

////        std::stringstream rightSS(rightSegment);
////        while (std::getline(rightSS, segment, ':')) {
////            rightSegments++;
////        }

////        int compressCount = 8 - (leftSegments + rightSegments);

////        // 将0填充到压缩段中
////        while (compressCount > 0) {
////            ipv6Addr[i++] = 0;
////            ipv6Addr[i++] = 0;
////            compressCount--;
////        }

////        // 处理右侧段
////        rightSS.clear();
////        rightSS.str(rightSegment);
////        while (std::getline(rightSS, segment, ':')) {
////            std::stringstream hexStr;
////            hexStr << std::hex << segment;
////            unsigned int value;
////            hexStr >> value;

////            ipv6Addr[i++] = (value >> 8) & 0xff;
////            ipv6Addr[i++] = value & 0xff;
////        }
////    } else {
////        // 处理标准表示的IPv6地址
////        while (std::getline(ss, segment, ':')) {
////            std::stringstream hexStr;
////            hexStr << std::hex << segment;
////            unsigned int value;
////            hexStr >> value;

////            ipv6Addr[i++] = (value >> 8) & 0xff;
////            ipv6Addr[i++] = value & 0xff;
////        }
////    }

//    // 将解析后的IPv6地址放入到wbByteArray数组中
//    wbByteArray arr={0x04};
//    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());

//#ifdef DEVICE_DOUBLE_IPV6
//    ipv6Addr=unCompressIpv6(ipstr2);
//    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
//#endif

//    int ret=sendEthSetCommandCheckOk(port,arr,false);
//    return ret;
//}

int wbSetEthChnLanIpv6(const wb_int8_t *chnName, wb_int8_t index, char* ip)
{
    string port(chnName);

    // 定义一个数组来存储解析后的IPv6地址，每个元素为16位（2字节）
    std::vector<uint8_t> ipv6Addr=unCompressIpv6(ip);
    // 将解析后的IPv6地址放入到wbByteArray数组中
    wbByteArray arr={0x04};
    arr.emplace_back(index);
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    int ret=sendEthSetCommandCheckOk(port,arr,false);
    return ret;
}

//int wbGetEthChnLanIpv6(const wb_int8_t *chnName, char *ip, wb_uint16_t len)
//{
//    std::string port(chnName);
//    wbByteArray arr{0x04};
//    wbByteArray response;
//    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);

//    if (!ret)
//    {
//#ifdef DEVICE_DOUBLE_IPV6
//        if (response.size() < 32)
//#else
//        if (response.size() < 16)
//#endif
//            return ERR_DEVICE_RESPONSE_INVALID;

//        std::stringstream ipStream;
//        for (size_t i = 0; i < 16; i += 2) {
//            if (i > 0) ipStream << ":";
//            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
//            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
//        }

//#ifdef DEVICE_DOUBLE_IPV6
//        ipStream<<";";
//        response.erase(response.begin(),response.begin()+16);
//        for (size_t i = 0; i < 16; i += 2) {
//            if (i > 0) ipStream << ":";
//            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
//            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
//        }

//#endif

//        std::string ipstr = ipStream.str();
//        std::string simplifiedIp = wizbus::utils::simplifyIPv6(ipstr);
//        if (simplifiedIp.size() >= len)
//            return ERR_NO_ENOUGH_SPACE;

//        strcpy(ip, simplifiedIp.c_str());
//    }

//    return ret;
//}

int wbGetEthChnLanIpv6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr)
{
    std::string port(chnName);
    wbByteArray arr{0x13};
    wbByteArray response;
    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);

    if (!ret)
    {
        if (int(response.size()) < ((index + 1) * 16))
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+index*16);
        std::stringstream ipStream;
        for (size_t i = 0; i < 16; i += 2) {
            if (i > 0) ipStream << ":";
            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
        }
        std::string ipstr = ipStream.str();
        std::string simplifiedIp = wizbus::utils::simplifyIPv6(ipstr);
        if (simplifiedIp.size() >= 128)
            return ERR_NO_ENOUGH_SPACE;

        strcpy((*ipStr).ip, simplifiedIp.c_str());
    }

    return ret;
}

//int wbSetTargetEcuIpv6(const wb_int8_t *devName, wb_int8_t *ipstr,wb_int8_t mask,wb_int8_t *ipstr2,wb_int8_t mask2)
//{
//    std::string name(devName);
//    // 定义一个数组来存储解析后的IPv6地址，每个元素为16位（2字节）
//    std::vector<uint8_t> ipv6Addr=unCompressIpv6(ipstr);

////    // 使用std::stringstream来解析IPv6地址
////    std::stringstream ss(reinterpret_cast<const char*>(ipstr)); // 将ipstr转换为stringstream

////    // 判断是否包含双冒号压缩表示
////    bool compressed = false;
////    size_t doubleColonPos = std::string(reinterpret_cast<const char*>(ipstr)).find("::");
////    if (doubleColonPos != std::string::npos) {
////        compressed = true;
////    }

////    std::string segment;
////    int i = 0;

////    if (compressed) {
////        // 处理压缩表示的IPv6地址
////        std::string leftSegment = ss.str().substr(0, doubleColonPos);
////        std::string rightSegment = ss.str().substr(doubleColonPos + 2);

////        // 处理左侧段
////        std::stringstream leftSS(leftSegment);
////        while (std::getline(leftSS, segment, ':')) {
////            std::stringstream hexStr;
////            hexStr << std::hex << segment;
////            unsigned int value;
////            hexStr >> value;

////            ipv6Addr[i++] = (value >> 8) & 0xff;
////            ipv6Addr[i++] = value & 0xff;
////        }

////        // 计算压缩段需要的空位数
////        int leftSegments = i / 2;
////        int rightSegments = 0;

////        std::stringstream rightSS(rightSegment);
////        while (std::getline(rightSS, segment, ':')) {
////            rightSegments++;
////        }

////        int compressCount = 8 - (leftSegments + rightSegments);

////        // 将0填充到压缩段中
////        while (compressCount > 0) {
////            ipv6Addr[i++] = 0;
////            ipv6Addr[i++] = 0;
////            compressCount--;
////        }

////        // 处理右侧段
////        rightSS.clear();
////        rightSS.str(rightSegment);
////        while (std::getline(rightSS, segment, ':')) {
////            std::stringstream hexStr;
////            hexStr << std::hex << segment;
////            unsigned int value;
////            hexStr >> value;

////            ipv6Addr[i++] = (value >> 8) & 0xff;
////            ipv6Addr[i++] = value & 0xff;
////        }
////    } else {
////        // 处理标准表示的IPv6地址
////        while (std::getline(ss, segment, ':')) {
////            std::stringstream hexStr;
////            hexStr << std::hex << segment;
////            unsigned int value;
////            hexStr >> value;

////            ipv6Addr[i++] = (value >> 8) & 0xff;
////            ipv6Addr[i++] = value & 0xff;
////        }
////    }

//    // 将解析后的IPv6地址放入到wbByteArray数组中
//    wbByteArray arr{0x06};
//    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
//    arr.emplace_back(mask);

//#ifdef DEVICE_DOUBLE_IPV6
//    ipv6Addr=unCompressIpv6(ipstr2);
//    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
//    arr.emplace_back(mask2);
//#endif

//    int ret = sendEthSetCommandCheckOk(name, arr,false);
//    return ret;
//}

int wbSetTargetEcuIpv6(const wb_int8_t *devName, wb_int8_t index, wb_int8_t* ip, wb_int8_t mask)
{
    std::string name(devName);
    // 定义一个数组来存储解析后的IPv6地址，每个元素为16位（2字节）
    std::vector<uint8_t> ipv6Addr=unCompressIpv6(ip);
    // 将解析后的IPv6地址放入到wbByteArray数组中
    wbByteArray arr{0x06};
    arr.emplace_back(index);
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    arr.emplace_back(mask);
    int ret = sendEthSetCommandCheckOk(name, arr,false);
    return ret;
}


//int wbGetTargetEcuIpv6(const wb_int8_t *devName,wb_int8_t* ip1,wb_uint16_t len, wb_int8_t* mask,
//                       wb_int8_t* ip2,
//                       wb_uint16_t len2,
//                       wb_int8_t* mask2)
//{
//    std::string ports(devName);
//    wbByteArray arr{0x06};
//    wbByteArray response;
//    int ret = sendEthSetCommandWaitResponse(ports, arr,false, response, MAX_RESPONSE_TIME);
//    if (!ret)
//    {
//#ifdef DEVICE_DOUBLE_IPV6
//        if (response.size() < 34)
//#else
//        if (response.size() < 17)
//#endif
//            return ERR_DEVICE_RESPONSE_INVALID;

//        std::stringstream ipStream;
//        for (size_t i = 0; i < 16; i += 2) {
//            if (i > 0) ipStream << ":";
//            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
//            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
//        }

//        std::string ipstr = ipStream.str();
//        std::string simplifiedIp = wizbus::utils::simplifyIPv6(ipstr);
//        if (simplifiedIp.size() >= len)
//            return ERR_NO_ENOUGH_SPACE;

//        strcpy(ip1, simplifiedIp.c_str());
//        *mask = response[16];

//#ifdef DEVICE_DOUBLE_IPV6
//        response.erase(response.begin(),response.begin()+17);
//        std::stringstream ipStream2;
//        for (size_t i = 0; i < 16; i += 2) {
//            if (i > 0) ipStream2 << ":";
//            ipStream2 << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
//            ipStream2 << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
//        }

//        std::string ipstr2 = ipStream2.str();
//        std::string simplifiedIp2 = wizbus::utils::simplifyIPv6(ipstr2);
//        if (simplifiedIp2.size() >= len2)
//            return ERR_NO_ENOUGH_SPACE;

//        strcpy(ip2, simplifiedIp2.c_str());
//        *mask2 = response[16];

//#endif

//    }
//    return ret;
//}

int wbGetTargetEcuIpv6(const wb_int8_t *devName, wb_int8_t index, IpString *ipStr, wb_int8_t *mask)
{
    std::string ports(devName);
    wbByteArray arr{0x14};
    wbByteArray response;
    int ret = sendEthSetCommandWaitResponse(ports, arr,false, response, MAX_RESPONSE_TIME);
    if (!ret)
    {
        if (int(response.size()) < ((index + 1) * 17))
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin() + 17 * index);
        std::stringstream ipStream;
        for (size_t i = 0; i < 16; i += 2) {
            if (i > 0) ipStream << ":";
            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
        }

        std::string ipstr = ipStream.str();
        std::string simplifiedIp = wizbus::utils::simplifyIPv6(ipstr);
        if (simplifiedIp.size() >= 128)
            return ERR_NO_ENOUGH_SPACE;

        strcpy((*ipStr).ip, simplifiedIp.c_str());
        *mask = response[16];
    }
    return ret;
}

//int wbSetEcuVlanId(const wb_int8_t *devName, wb_uint16_t id1,wb_uint16_t id2,wb_uint16_t id3)
//{
//    std::string name(devName);
//    wbByteArray arr{0x07};
//    wb_uint16_t sc;
//    sc=changeEndian(id1);
//    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
//    sc=changeEndian(id2);
//    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
//    sc=changeEndian(id3);
//    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
//    int ret= sendEthSetCommandCheckOk(devName,arr,false);
//    return ret;
//}

int wbSetEcuVlanId(const wb_int8_t *devName, wb_int8_t index, wb_uint16_t id)
{
    std::string name(devName);
    wbByteArray arr{0x07};
    arr.emplace_back(index);
    wb_uint16_t sc;
    sc=changeEndian(id);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
    int ret= sendEthSetCommandCheckOk(devName,arr,false);
    return ret;
}

//int wbGetEcuVlanId(const wb_int8_t *devName, wb_uint16_t *id,wb_uint16_t* id2,wb_uint16_t *id3)
//{
//    std::string ports(devName);
//    wbByteArray arr{0x07};

//    wbByteArray response;
//    int ret= sendEthSetCommandWaitResponse(ports,arr,false,response,MAX_RESPONSE_TIME);
//    if(ret==SUCCESS)
//    {
//        if(response.size()<6)
//            return ERR_DEVICE_RESPONSE_INVALID;
//        *id=*(wb_uint16_t*)response.data();
//        *id=changeEndian(*id);
//        *id2=*(wb_uint16_t*)(response.data()+2);
//        *id2=changeEndian(*id2);
//        *id3=*(wb_uint16_t*)(response.data()+4);
//        *id3=changeEndian(*id3);
//        return SUCCESS;
//    }
//    return ret;
//}

int wbGetEcuVlanId(const wb_int8_t *devName, wb_int8_t index, wb_uint16_t *id)
{
    std::string ports(devName);
    wbByteArray arr{0x12};

    wbByteArray response;
    int ret= sendEthSetCommandWaitResponse(ports,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        if(int(response.size())<((index+1)*2))
            return ERR_DEVICE_RESPONSE_INVALID;
        *id=*(wb_uint16_t*)(response.data()+index*2);
        *id=changeEndian(*id);
        return SUCCESS;
    }
    return ret;
}




//int wbSetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t *ipstr1,wb_int8_t* ipstr2,wb_int8_t* ipstr3)
//{
//    std::string name(chnName);
//    wbByteArray arr{0x08};
//    int ipArray[4];
//    //"192.168.1.1"
//    sscanf(ipstr1,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
//    arr.emplace_back(ipArray[0]);
//    arr.emplace_back(ipArray[1]);
//    arr.emplace_back(ipArray[2]);
//    arr.emplace_back(ipArray[3]);

//    sscanf(ipstr2,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
//    arr.emplace_back(ipArray[0]);
//    arr.emplace_back(ipArray[1]);
//    arr.emplace_back(ipArray[2]);
//    arr.emplace_back(ipArray[3]);


//    sscanf(ipstr3,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
//    arr.emplace_back(ipArray[0]);
//    arr.emplace_back(ipArray[1]);
//    arr.emplace_back(ipArray[2]);
//    arr.emplace_back(ipArray[3]);
//    int ret= sendEthSetCommandCheckOk(name,arr,false);
//    return ret;
//}

int wbSetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t *ip)
{
    std::string name(chnName);
    wbByteArray arr{0x08};
    arr.emplace_back(index);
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

//int wbSetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t *ipstr1, wb_int8_t *ipstr2)
//{
//    std::string devName(chnName);
//    // 定义一个数组来存储解析后的IPv6地址，每个元素为16位（2字节）
//    std::vector<uint8_t> ipv6Addr=unCompressIpv6(ipstr1);
//    // 将解析后的IPv6地址放入到wbByteArray数组中
//    wbByteArray arr{0x09};
//    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());

//    ipv6Addr=unCompressIpv6(ipstr2);
//    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());

//    int ret = sendEthSetCommandCheckOk(devName, arr,false);
//    return ret;
//}

int wbSetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t* ip)
{
    std::string devName(chnName);
    // 定义一个数组来存储解析后的IPv6地址，每个元素为16位（2字节）
    std::vector<uint8_t> ipv6Addr=unCompressIpv6(ip);
    // 将解析后的IPv6地址放入到wbByteArray数组中
    wbByteArray arr{0x09};
    arr.emplace_back(index);
    arr.insert(arr.end(), ipv6Addr.begin(), ipv6Addr.end());
    int ret = sendEthSetCommandCheckOk(devName, arr,false);
    return ret;
}

//int wbGetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t *ipstr1, wb_uint16_t ip1Len,
//                           wb_int8_t *ipstr2, wb_uint16_t ip2Len)
//{
//    std::string ports(chnName);
//    wbByteArray arr{0x09};
//    wbByteArray response;
//    int ret = sendEthSetCommandWaitResponse(ports, arr,false, response, MAX_RESPONSE_TIME);
//    if (!ret)
//    {
//#ifdef DEVICE_DOUBLE_IPV6
//        if (response.size() < 32)
//#else
//        if (response.size() < 16)
//#endif
//            return ERR_DEVICE_RESPONSE_INVALID;

//        std::stringstream ipStream;
//        for (size_t i = 0; i < 16; i += 2) {
//            if (i > 0) ipStream << ":";
//            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
//            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
//        }

//        std::string ipstr = ipStream.str();
//        std::string simplifiedIp = wizbus::utils::simplifyIPv6(ipstr);
//        if (simplifiedIp.size() >= ip1Len)
//            return ERR_NO_ENOUGH_SPACE;

//        strcpy(ipstr1, simplifiedIp.c_str());

//#ifdef DEVICE_DOUBLE_IPV6
//        response.erase(response.begin(),response.begin()+16);
//        std::stringstream ipStream2;
//        for (size_t i = 0; i < 16; i += 2) {
//            if (i > 0) ipStream2 << ":";
//            ipStream2 << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
//            ipStream2 << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
//        }

//        std::string ip2 = ipStream2.str();
//        std::string simplifiedIp2 = wizbus::utils::simplifyIPv6(ip2);
//        if (simplifiedIp2.size() >= ip2Len)
//            return ERR_NO_ENOUGH_SPACE;

//        strcpy(ipstr2, simplifiedIp2.c_str());
//#endif

//    }
//    return ret;
//}

int wbGetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr)
{
    std::string ports(chnName);
    wbByteArray arr{0x16};
    wbByteArray response;
    int ret = sendEthSetCommandWaitResponse(ports, arr,false, response, MAX_RESPONSE_TIME);
    if (!ret)
    {
        if (int(response.size()) < ((index + 1) * 16))
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+index*16);
        std::stringstream ipStream;
        for (size_t i = 0; i < 16; i += 2) {
            if (i > 0) ipStream << ":";
            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i];
            ipStream << std::setfill('0') << std::setw(2) << std::hex << (int)response[i + 1];
        }
        std::string ipstr = ipStream.str();
        std::string simplifiedIp = wizbus::utils::simplifyIPv6(ipstr);
        if (simplifiedIp.size() >= 128)
            return ERR_NO_ENOUGH_SPACE;
        strcpy((*ipStr).ip, simplifiedIp.c_str());
    }
    return ret;
}

//int wbGetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int32_t *ip1, wb_int32_t *ip2, wb_int32_t *ip3)
//{
//    std::string ports(chnName);
//    wbByteArray arr{0x08};

//    wbByteArray response;
//    int ret= Usermanager->sendChnSetCommandWaitAnswer(ports,WizbusETHERNET,arr,false,response,MAX_RESPONSE_TIME);
//    if(!ret)
//    {
//        if(response.size()<25)
//            return ERR_DEVICE_RESPONSE_INVALID;
//        response.erase(response.begin(),response.begin()+3);
//        response.erase(response.end()-10,response.end());
//        *ip1=*(wb_int32_t*)response.data();
//        *ip2=*(wb_int32_t*)(response.data()+4);
//        *ip3=*(wb_int32_t*)(response.data()+8);
//    }
//    return ret;
//}

int wbGetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr)
{
    std::string ports(chnName);
    wbByteArray arr{0x15};

    wbByteArray response;
    int ret= Usermanager->sendChnSetCommandWaitAnswer(ports,WizbusETHERNET,arr,false,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(int(response.size())<((index+1)*4+13))
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        response.erase(response.end()-10,response.end());
        sprintf((*ipStr).ip,"%d.%d.%d.%d",
                response.at((index * 4)),response.at((index * 4) + 1),response.at((index * 4) + 2),response.at((index * 4) + 3));
    }
    return ret;
}

int wbSetRoutingIpv4(const wb_int8_t *chnName, const wb_int8_t *ip, const wb_int8_t *mask, wb_int16_t vlanid)
{
    std::string name(chnName);
    wbByteArray arr{0x0C};
    int ipArray[4];
    //"192.168.1.1"
    sscanf(ip,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);

    int maskArray[4];
    //"192.168.1.1"
    sscanf(mask,"%d.%d.%d.%d",&maskArray[0],&maskArray[1],&maskArray[2],&maskArray[3]);
    arr.emplace_back(maskArray[0]);
    arr.emplace_back(maskArray[1]);
    arr.emplace_back(maskArray[2]);
    arr.emplace_back(maskArray[3]);
    wb_uint16_t sc;
    sc=changeEndian(vlanid);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
    int ret= sendEthSetCommandCheckOk(name,arr,false);
    return ret;
}

int wbGetRoutingIpv4(const wb_int8_t *chnName, wb_int32_t *ip, wb_int32_t *mask, wb_int16_t *vlanid)
{
    std::string ports(chnName);
    wbByteArray arr{0x0c};

    wbByteArray response;
    int ret= Usermanager->sendChnSetCommandWaitAnswer(ports,WizbusETHERNET,arr,false,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<23)
            return ERR_DEVICE_RESPONSE_INVALID;
        response.erase(response.begin(),response.begin()+3);
        *ip=*(wb_int32_t*)response.data();
        *mask=*(wb_int32_t*)(response.data()+4);
        *vlanid=*(wb_uint16_t*)(response.data()+8);
        *vlanid=changeEndian(*vlanid);
    }
    return ret;
}

int wbSetRoutingIpv6(const wb_int8_t *chnName, const wb_int8_t *ip, wb_int8_t maskLen)
{
    auto ipv6=unCompressIpv6(ip);
    // 将解析后的IPv6地址放入到wbByteArray数组中
    wbByteArray arr{0x0e};
    arr.insert(arr.end(), ipv6.begin(), ipv6.end());
    arr.push_back(maskLen);
    string nm(chnName);
    int ret = sendEthSetCommandCheckOk(nm, arr,false);
    return ret;
}

int wbGetRoutingIpv6(const wb_int8_t *chnName, wb_int8_t *ip, const wb_int16_t len, wb_int8_t *maskLen)
{
    std::string ports(chnName);
    wbByteArray arr{0x0e};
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

        strcpy(ip, simplifiedIp.c_str());

        *maskLen=response.at(16);
    }
    return ret;
}

int wbSetMirrorOption(const wb_int8_t *chnName, wb_int8_t txMirrorEnable, wb_int8_t rxMirrorEnable)
{
    char dt=0;
    if(txMirrorEnable)
        SET_BIT(dt,0);
    if(rxMirrorEnable)
        SET_BIT(dt,1);
    wbByteArray arr{0x0d};
    arr.push_back(dt);
    string nm(chnName);
    int ret = sendEthSetCommandCheckOk(nm, arr,false);
    return ret;
}

int wbGetMirrorOption(const wb_int8_t *chnName, wb_int8_t *txMirrorEnable, wb_int8_t *rxMirrorEnable)
{
    std::string ports(chnName);
    wbByteArray arr{0x0d};
    wbByteArray response;
    int ret = sendEthSetCommandWaitResponse(ports, arr,false, response, MAX_RESPONSE_TIME);
    if (!ret)
    {
        if (response.size() < 1)
            return ERR_DEVICE_RESPONSE_INVALID;
        char dt=response.at(0);
        *txMirrorEnable=IS_BIT_SET(dt,0);
        *rxMirrorEnable=IS_BIT_SET(dt,1);
        return SUCCESS;

    }
    return ret;
}

int wbSetEthChnLanIpv4(const wb_int8_t *chnName, wb_uint8_t index, char *ip)
{
    string port(chnName);
    wbByteArray arr={0x01};
    arr.emplace_back(index);
    int ipArray[4];
    sscanf(ip,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
    arr.emplace_back(ipArray[0]);
    arr.emplace_back(ipArray[1]);
    arr.emplace_back(ipArray[2]);
    arr.emplace_back(ipArray[3]);
    int ret=sendEthSetCommandCheckOk(port,arr,false);
    return ret;

}

int wbGetEthChnLanIpv4(const wb_int8_t *chnName, wb_uint8_t index, IpString *ipStr)
{
    string port(chnName);
    wbByteArray arr={0x10};
    wbByteArray response;
    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(int(response.size())<((index + 1) * 4))
            return ERR_DEVICE_RESPONSE_INVALID;
        sprintf((*ipStr).ip,"%d.%d.%d.%d",
                response.at((index * 4)),response.at((index * 4) + 1),response.at((index * 4) + 2),response.at((index * 4) + 3));
        string ipstr((*ipStr).ip);
        if(ipstr.size()>=128)
            return ERR_NO_ENOUGH_SPACE;
    }
    return ret;
}

int wbSetStaticARP(const wb_int8_t *chnName, StaticARP *sarp, wb_uint16_t num)
{
    string port(chnName);
    wbByteArray arr={0x0f};
    for(int i = 0; i < num; i++)
    {
        int ipArray[4];
        int macArray[6];
        wbByteArray ipAddr, macAddr;
        sscanf(sarp[i].ip,"%d.%d.%d.%d",&ipArray[0],&ipArray[1],&ipArray[2],&ipArray[3]);
        arr.emplace_back(ipArray[0]);
        arr.emplace_back(ipArray[1]);
        arr.emplace_back(ipArray[2]);
        arr.emplace_back(ipArray[3]);
        sscanf(sarp[i].mac,"%x-%x-%x-%x-%x-%x",&macArray[0],&macArray[1],&macArray[2],&macArray[3],&macArray[4],&macArray[5]);
        arr.emplace_back(macArray[0]);
        arr.emplace_back(macArray[1]);
        arr.emplace_back(macArray[2]);
        arr.emplace_back(macArray[3]);
        arr.emplace_back(macArray[4]);
        arr.emplace_back(macArray[5]);
    }
    int ret=sendEthSetCommandCheckOk(port,arr,false);
    return ret;
}

int wbGetStaticARP(const wb_int8_t *chnName, StaticARP *sarp, wb_uint16_t length, wb_uint16_t *realSize)
{
    string port(chnName);
    wbByteArray arr={0x0e};
    wbByteArray response;
    int ret=sendEthSetCommandWaitResponse(port,arr,false,response,MAX_RESPONSE_TIME);
    if(ret == 0)
    {
        if(response.size() < 10)
            return ERR_DEVICE_RESPONSE_INVALID;
        if(response.size() > length * 10)
            return ERR_NO_ENOUGH_SPACE;
        int num = response.size() / 10;
        for(int i = 0; i < num; i++)
        {
            sprintf(sarp[i].ip,"%d.%d.%d.%d",
                    response.at(0),response.at(1),response.at(2),response.at(3));
            sprintf(sarp[i].mac,"%x-%x-%x-%x-%x-%x",
                    response.at(4),response.at(5),response.at(6),response.at(7),response.at(8),response.at(9));
            response.erase(response.begin(),response.begin()+10);
        }
        *realSize = num;
    }
    return ret;
}

int wbSetEcuVlanIdIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t id)
{
    wbByteArray arr{0x17};
    arr.emplace_back(index);
    wb_uint16_t sc;
    sc=changeEndian(id);
    arr.insert(arr.end(),(char*)(&sc),(char*)(&sc)+2);
    int ret= sendEthSetCommandCheckOk(chnName,arr,false);
    return ret;
}

int wbGetEcuVlanIdIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t *id)
{
    std::string ports(chnName);
    wbByteArray arr{0x18};
    wbByteArray response;
    int ret= sendEthSetCommandWaitResponse(ports,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        if(int(response.size())<((index+1)*2))
            return ERR_DEVICE_RESPONSE_INVALID;
        *id=*(wb_uint16_t*)(response.data()+index*2);
        *id=changeEndian(*id);
        return SUCCESS;
    }
    return ret;
}

int wbSetEthRawDataCallBack(EthRawDataCallback cb)
{
    if(!cb)
    {
        CommInstance->setEthRawDataCallback(nullptr);
        return SUCCESS;
    }
    auto f = [=](const PEthRawData&& data)
    {
        cb(data.get());
    };
    CommInstance->setEthRawDataCallback(f);
    return SUCCESS;
}

int wbSetEthVPortStatisticEnable(const wb_int8_t *chnName, wb_int8_t enable)
{
    wbByteArray arr{0x20};
    arr.emplace_back(enable);
    int ret= sendEthSetCommandCheckOk(chnName,arr,false);
    return ret;
}

int wbGetEthVPortStatisticEnable(const wb_int8_t *chnName, wb_int8_t *enable)
{
    std::string ports(chnName);
    wbByteArray arr{0x20};
    wbByteArray response;
    int ret= sendEthSetCommandWaitResponse(ports,arr,false,response,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        if(int(response.size())<1)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(0);
        return SUCCESS;
    }
    return ret;
}

int wbReadEthVPortStatistic(const wb_int8_t *chnName, EthStaticsticData *statistic,TIMESTAMP* time)
{
    std::string ports(chnName);
    return Usermanager->readEthVPortStatisticData(ports,statistic,time);
}
