#include "factoryglobal.h"
#include "canport.h"
#include "linport.h"
#include "flexrayport.h"
#include "ethernetport.h"

FactoryGlobal::FactoryGlobal()
{

}
bool anlysDeviceRespFunction(const std::string& recvName, const SPData &data, wbByteArray &answer, const std::string& willname, const wbByteArray &head, bool* ret, std::condition_variable* cv)
{
    if(recvName!=willname)
        return false;
    if(!beginWith(*data,head))
        return false;
    /// @date: 2024.10.23 change by mahg
    /// @brief:不再交换，因为可能收到端口数据
//    answer.swap(const_cast<wbByteArray&>(*data));
    //改为
    answer=*data;
    //---------------
    *ret=true;
    cv->notify_all();
    return true;
}

bool anlysDiagnoseFunction(const SPData &data, wbByteArray &answer, std::condition_variable *cv, bool *ret)
{
  *ret=!data->empty();
  answer.swap(const_cast<wbByteArray&>(*data));   
  cv->notify_all();
  return false;
}

void coutVectorData(const std::vector<uint8_t> &data, const std::string &head)
{
  std::stringstream ss;
  for(size_t i=0;i<data.size();i++)
        ss<<' '<<std::hex<<std::setfill('0')<<std::setw(2)<<(unsigned int)(unsigned char)data.at(i);
  std::cout<<head<<ss.str()<<std::endl;
}

bool anlysRespFunction(const SPData& data,wbByteArray& answer,const wbByteArray& head,bool* ret,std::condition_variable* cv)
{
  if(!beginWith(*data,head))
        return false;
  answer.swap(const_cast<wbByteArray&>(*data));
  *ret=true;
  cv->notify_all();
  return true;
}

void Stringsplit(const std::string& str, const std::string& split, std::vector<std::string>& res)
{
  size_t curpos=0;
  size_t pos=str.find(split,curpos);
  int step = split.size();
  while(pos!=str.npos)
  {
     auto mid=str.substr(curpos,pos-curpos);
     curpos=(pos+step);
     pos=str.find(split,curpos);
     if(mid.empty())
         continue;
     res.emplace_back(mid);
  }
  if(curpos==str.size()) //以分隔符结尾
     return;

  std::string last=str.substr(curpos,str.size()-curpos);
  if(!last.empty())
     res.emplace_back(last);
}

WizbusProtocol getBusProtocol(PROTOCOL_T t)
{
  switch (t) {
  case BusCAN:return WizbusCAN;
  case BusLIN:return WizbusLIN;
  case BusFLEXRAY:return WizbusFLEXRAY;
  case BusETHERNET:return WizbusETHERNET;
     break;
  default:
     return WizbusUNKNOWN;
     break;
  }
}

PROTOCOL_T getBusFromProtocol(WizbusProtocol p)
{
  switch (p) {
  case WizbusCAN:
  case WizbusISO15765:
     return
         BusCAN;
     break;
  case WizbusLIN:
  case WizbusDOLIN:
     return
         BusLIN;
     break;
  case WizbusFLEXRAY:
     return
         BusFLEXRAY;
     break;
  case WizbusETHERNET:
     return
         BusETHERNET;
     break;
  default:
     return BusOTHER;
     break;
  }
}

ListenSendPort *CreatPort(const std::string &portname, PortOption option, wb_uint16_t maxbuffer)
{
    ListenSendPort * basic=nullptr;
    switch (std::get<0>(option)) {
    case WizbusCAN:
        basic=new CanPort(portname,option,maxbuffer);
        break;
    case WizbusLIN:
        basic=new LinPort(portname,option,maxbuffer);
        break;
    case WizbusFLEXRAY:
        basic=new FlexrayPort(portname,option,maxbuffer);
        break;
    case WizbusETHERNET:
        basic=new EthernetPort(portname,option,maxbuffer);
        break;
    default:
        break;
    }
    return basic;
}

#ifdef _WIN32  // Windows平台
std::wstring GetDynamicLibraryPathW()
{
    HMODULE hModule = GetModuleHandle(L"wizbus_lib.dll");
    WCHAR path[MAX_PATH];
    GetModuleFileName(hModule, path, MAX_PATH);
    std::wstring fullPath(path);
    size_t pos = fullPath.find_last_of(L"\\/");
    return fullPath.substr(0, pos);
}

std::string lpwstr_to_utf8(LPWSTR wstr) {
    if (wstr == nullptr) {
        return "";
    }

    // 第一步：获取转换所需的UTF-8字节数（包含终止符）
    int utf8_len = WideCharToMultiByte(
        CP_UTF8,               // 目标编码：UTF-8
        0,                     // 转换选项：默认
        wstr,                  // 源宽字符串
        -1,                    // 自动计算源字符串长度（包含终止符）
        nullptr,               // 目标缓冲区：先不分配
        0,                     // 目标缓冲区大小：0（仅获取所需长度）
        nullptr, nullptr       // 不使用默认字符
        );

    if (utf8_len == 0) {
        return ""; // 转换失败
    }

    // 第二步：分配缓冲区并执行转换
    std::string utf8_str(utf8_len, '\0');
    WideCharToMultiByte(
        CP_UTF8,
        0,
        wstr,
        -1,
        &utf8_str[0],          // 目标缓冲区
        utf8_len,              // 目标缓冲区大小
        nullptr, nullptr
        );

    // 移除多余的终止符（因为WideCharToMultiByte会添加\0，而std::string已包含空间）
    utf8_str.pop_back();
    return utf8_str;
}

std::string GetDynamicLibraryPath()
{
   auto wstr=GetDynamicLibraryPathW();
   return lpwstr_to_utf8(wstr.data());
}

#elif __linux__  // Linux平台

std::string GetDynamicLibraryPath()
{
    Dl_info dlInfo;
    dladdr((void*)GetDynamicLibraryPath, &dlInfo);
    char* path = realpath(dlInfo.dli_fname, NULL);
    std::string fullPath(path);
    free(path);
    size_t pos = fullPath.find_last_of("/");
    return fullPath.substr(0, pos);
}
#endif
