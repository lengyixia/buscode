#ifndef FACTORYGLOBAL_H
#define FACTORYGLOBAL_H

#include <condition_variable>
#include "functional"
#include "GlobalDefine.h"
#include "listensendport.h"
#include <sstream>
#include <cstdlib>
#include <iomanip>
#include <iostream>

bool anlysRespFunction(const SPData& data,uByteArray& answer,const uByteArray& head,bool* ret,std::condition_variable* cv);
bool anlysDeviceRespFunction(const std::string& recvName,const SPData& data,uByteArray& answer,const std::string& willname,const uByteArray& head,bool* ret,std::condition_variable* cv);
bool anlysDiagnoseFunction(const SPData& data,uByteArray& answer,std::condition_variable* cv,bool *ret);
class FactoryGlobal
{
public:
    FactoryGlobal();

    static inline auto makeResponseFunction(uByteArray &answer,
                                   const uByteArray& head,
                                   bool* ret,
                                   std::condition_variable *cv
                                   )
        {
        return std::bind(anlysRespFunction,std::placeholders::_1,std::ref(answer),head,ret,cv);
    }

        static inline auto makeResponseFunction(uByteArray &answer,
                                            std::condition_variable *cv,
                                            bool* ret)
    {
        return std::bind(anlysDiagnoseFunction,std::placeholders::_1,std::ref(answer),cv,ret);
        }

    static inline auto makeResponseFunction(const std::string& name,
                                                uByteArray &answer,
                                                const uByteArray& head,
                                                bool* ret,
                                                std::condition_variable *cv)
        {
        return std::bind(anlysDeviceRespFunction,std::placeholders::_1,
                         std::placeholders::_2,
                         std::ref(answer),name,
                         head,ret,cv
                            );
    }
};

template <typename T>
T changeEndian(const T& t){
    static_assert(std::is_arithmetic_v<T>, "T必须为算数类型");
    if constexpr(sizeof(T)<2)
        return t;
    else
    {
        T t1(t);
        std::reverse((char*)&t1,(char*)&t1+sizeof(T));
        return t1;
    }
}

template <typename T>
void changeEndianSelf(T& t){
    static_assert(std::is_arithmetic_v<T>, "T必须为算数类型");
    if constexpr(sizeof(T)<2)
        return;
    else
        std::reverse((char*)&t,(char*)&t+sizeof(T));
}

template <typename T>
void changeEndian(const T& t,uByteArray& dest)
{
    static_assert(std::is_arithmetic_v<T>, "T必须为算数类型");
    if constexpr(sizeof(T)<2)
    {
        dest.emplace_back(t);
        return;
    }
    else
    {
        std::vector<uint8_t> vec((uint8_t*)&t,(uint8_t*)&t+sizeof(T));
        std::reverse(vec.begin(),vec.end());
        dest.swap(vec);
    }
}

template <typename T>
uByteArray changeEndianToBytes(const T& t)
{
    static_assert(std::is_arithmetic_v<T>, "T必须为算数类型");
    std::vector<uint8_t> vec((uint8_t*)&t,(uint8_t*)&t+sizeof(T));
    if constexpr(sizeof(T)>=2)
        std::reverse(vec.begin(),vec.end());
    return vec;
}

inline void pushback(uByteArray& dest,const uByteArray& data)
{
    dest.insert(dest.end(),data.begin(),data.end());
}

template <typename T>
void pushToVector(uByteArray& dest,const T& t)
{
    static_assert(std::is_arithmetic_v<T>, "T must be arithmetic");
    if constexpr(sizeof(T)<2) //编译期分支选择
    {
        dest.emplace_back(t);
        return;
    }
    else
    {
        std::vector<uint8_t> vec((uint8_t*)&t,(uint8_t*)&t+sizeof(T));
        std::reverse(vec.begin(),vec.end());
        pushback(dest,vec);
    }
}

template<>
inline void pushToVector<std::string>(uByteArray& dest,const std::string& t)
{
    dest.insert(dest.end(),t.begin(),t.end());
    dest.emplace_back('\0');
}

template <typename T>
bool beginWith(const T& t1,const T& t2)
{
    if(t1.empty())
        return false;
    if(t1.size()<t2.size())
        return false;
    T t3(t1.begin(),t1.begin()+t2.size());
    return t3==t2;
}

template <typename T>
bool endWith(const T& t1,const T& t2)
{
    if(t1.size()<t2.size())
        return false;
    T t3(t1.end()-t2.size(),t1.end());
    return t3==t2;
}

template <typename T>
bool contains(const T& t1,const T& t2)
{
    return std::find(t1.begin(),t1.end(),t2)!=t1.end();
}

template <typename T1,typename T2>
bool contains(const T1& t1,const T2& t2)
{
    return std::find(t1.begin(),t1.end(),t2)!=t1.end();
}

template<typename T>
void bytesToValue(const uByteArray& bytes,int startPos,int& endPosition,T& value)
{
    static_assert(std::is_arithmetic_v<T>, "T must be arithmetic");
    endPosition=startPos+sizeof(T);
    value= changeEndian(*reinterpret_cast<const T*>(bytes.data()+startPos));
}

template<>
inline void bytesToValue<std::string>(const uByteArray& bytes,int startPos,int& endPosition,std::string& value)
{
    endPosition=startPos+strlen((char*)bytes.data()+startPos)+1;
    value= std::string((char*)bytes.data()+startPos);
}

DeBusProtocol getBusProtocol(PROTOCOL_T t);

PROTOCOL_T getBusFromProtocol(DeBusProtocol p);

void Stringsplit(const std::string& str, const std::string& split, std::vector<std::string>& res);

void coutVectorData(const std::vector<uint8_t>& data,const std::string& head );

ListenSendPort* CreatPort(const std::string &portname, PortOption option, c_uint16_t maxbuffer);

//获取动态库模块的路径
#ifdef _WIN32  // Windows平台
#include <Windows.h>
std::wstring GetDynamicLibraryPathW();
std::string  GetDynamicLibraryPath();
#elif __linux__  // Linux平台

#include <dlfcn.h>
#include <unistd.h>

std::string GetDynamicLibraryPath();

#else

#error Unsupported platform

#endif

#endif // FACTORYGLOBAL_H
