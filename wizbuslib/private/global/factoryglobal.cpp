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
#include <codecvt>
std::wstring GetDynamicLibraryPathW()
{
    HMODULE hModule = GetModuleHandle(L"wizbus_lib.dll");
    WCHAR path[MAX_PATH];
    GetModuleFileName(hModule, path, MAX_PATH);
    std::wstring fullPath(path);
    std::wcout<<"dll path:"<<fullPath<<std::endl;
    size_t pos = fullPath.find_last_of(L"\\/");
    return fullPath.substr(0, pos);
}

std::string GetDynamicLibraryPath()
{
   std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
   auto wstr=GetDynamicLibraryPathW();
   return converter.to_bytes(wstr);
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
