#ifndef DECODEDATATOMYPDU_H
#define DECODEDATATOMYPDU_H
#include "Debus_Types.h"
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

template<typename... Args>
constexpr size_t total_size() {
    return (sizeof(Args) + ...); // C++17 折叠表达式
}

//作为可变参数模板递归终止条件
inline void parseData(uByteArray& srcData,int beginIndex)
{
    return;
}

inline void parseDataOutEndIndex(uByteArray& srcData,int beginIndex,int& endIndex)
{
    endIndex=beginIndex;
    return;
}



template<typename T,typename... Args>
void parseData(uByteArray& srcData,int beginIndex,T& p1,Args&...p2)
{
    p1 = *reinterpret_cast<T*>(srcData.data()+beginIndex);
    changeEndianSelf(p1);
    parseData(srcData,beginIndex+sizeof(T),p2...);
}


template<typename T,typename... Args>
bool parseDataToPara(uByteArray& srcData,int beginIndex,T& p1,Args&...p2)
{
    constexpr size_t totalSize=total_size<T,Args...>();
    if(totalSize+beginIndex>srcData.size())
        return false;
    parseData(srcData,beginIndex,p1,p2...);
    return true;
}

template<typename T,typename... Args>
void parseDataOutEndIndex(uByteArray& srcData,int beginIndex,int &endIndex,T& p1,Args&...p2)
{
    p1 = *reinterpret_cast<T*>(srcData.data()+beginIndex);
    changeEndianSelf(p1);
    parseDataOutEndIndex(srcData,beginIndex+sizeof(T),endIndex,p2...);
}

template<typename T,typename... Args>
bool parseDataToParaOutEndIndex(uByteArray& srcData,int beginIndex,int &endIndex,T& p1,Args&...p2)
{
    constexpr size_t totalSize=total_size<T,Args...>();
    if(totalSize+beginIndex>srcData.size())
    {
        return false;
    }
    parseDataOutEndIndex(srcData,beginIndex,endIndex,p1,p2...);
    return true;
}


template<typename T,typename... Args>
int getDeviceParamit(const c_int8_t *devName,int code,T& p1,Args&... args)
{
    std::string ports(devName);
    if (!CommInstance->checkDeviceConnect(ports))
        return NO_DEVICE_FOUND;
    uByteArray arr{0xaf, 0x80};
    arr.emplace_back(code);
    uByteArray response;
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
