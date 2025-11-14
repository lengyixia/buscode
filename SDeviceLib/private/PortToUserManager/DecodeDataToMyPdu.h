#ifndef DECODEDATATOMYPDU_H
#define DECODEDATATOMYPDU_H
#include "wizbus_message.h"
#include <string>
#include "icommunication.h"
#include "usermanager.h"
#include "factoryglobal.h"
constexpr size_t total_size() {
    return 0;
}

template <typename T, typename... Args>
constexpr size_t total_size(const T& first, const Args&... rest) {
    return sizeof(first) + total_size(rest...);
}

//作为可变参数模板递归终止条件
void parseDataToPara(wbByteArray& srcData,int beginIndex);

template<typename T,typename... Args>
void parseDataToPara(wbByteArray& srcData,int beginIndex,T& p1,Args&...p2)
{
    p1 = *reinterpret_cast<T*>(srcData.data()+beginIndex);
    changeEndianSelf(p1);
    beginIndex+=sizeof(T);
    parseDataToPara(srcData,beginIndex,p2...);
}

template<typename T,typename... Args>
int getDeviceParamit(const wb_int8_t *devName,int code,T& p1,Args&... args)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    wbByteArray arr{0xaf, 0x80};
    arr.emplace_back(code);
    wbByteArray response;
    int ret = Usermanager->sendDevSettingCommandWaitAnswer(ports, arr, response, MAX_RESPONSE_TIME);
    if(!ret){
        constexpr int totalSize=3+total_size(p1,args...);
        if (response.size() < totalSize)
            return ERR_DEVICE_RESPONSE_INVALID;
        parseDataToPara(response,3,p1,args...);
        return SUCCESS;
    }
    return ret;
}
#endif // DECODEDATATOMYPDU_H
