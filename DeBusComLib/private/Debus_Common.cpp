#include "Debus_Common.h"
#include "app_version.h"
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include "Debus_Types.h"
#include "usermanager.h"
#include "icommunication.h"
#include "factoryglobal.h"

#if defined(__WIN32__)
#include "binlog_objects.h"
#include <process.h>
#include <shlobj.h>
#include <tchar.h>
#endif

#include "processmanager.h"

#include "std_dllapi.h"

#include "log.h"

//#define API_DEBUG
using namespace DeBusDevice;


#define LOG_FILE_SIZE       (64*1024*1024)
#define LOG_FILE_NUMBER     16
bool isSpdLogUsed=false;
namespace Constants {
const char CONFIG_FILESUBDIR[]          = "log";
const char APP_SETTINGSVARIANT_STR[]    = "DyProject";
const char LOG_FILE_NAME[]              = "wbliblog.txt";
}

int converMsgExtToMsg(RxDataMessage& dest,const RxDataMessageExt& src)
{
    dest.m_Id=src.m_Id;
    dest.dataLeng=src.dataLeng;
    dest.m_errCode=src.m_errCode;
    dest.m_timestamp=src.m_timestamp;
    dest.option=src.option;
    dest.isTx=src.isTx;
    strcpy(dest.chnName,src.chnName);
    strcpy(dest.frameName,src.frameName);
    dest.protocol=src.protocol;

    bool b= src.dataLeng>sizeof(RxDataMessage::data);
    memcpy(dest.data,src.dataptr,b?sizeof(RxDataMessage::data):src.dataLeng);
    return b?DATALEN_OVER_BUFFER_LEN:SUCCESS;
}

static std::string getLogFilePath()
{
#if defined(__WIN32__)
    int csidl = CSIDL_LOCAL_APPDATA;
    char path[MAX_PATH];
    if (!SHGetSpecialFolderPathA(0, path, csidl, false)) {
        return Constants::LOG_FILE_NAME;
    }

    std::stringstream ss;
    ss << path
       << "/"
       << Constants::APP_SETTINGSVARIANT_STR
       << "/"
       << Constants::CONFIG_FILESUBDIR;
    string pth=ss.str();
    for (size_t i = 0; i < pth.length(); ++i) {
        if (pth[i] == '\\') {
            pth[i] = '/';
        }
    }
    return pth;
#elif defined(__linux__)
    std::string path("/tmp");
    std::stringstream ss;
    ss << path
       << "/"
       << Constants::APP_SETTINGSVARIANT_STR
       << "/"
       << Constants::CONFIG_FILESUBDIR;
    return ss.str();
#endif
}

void createDir(const std::string& path)
{
    std::string _dir;
#ifdef _WIN32
    _dir = "md " + path;
#else
    _dir = "mkdir -p " + path;
#endif
    for (size_t i = 0; i < _dir.length(); ++i) {
        if (_dir[i] == '/') {
            _dir[i] = '\\';
        }
    }
    std::system(_dir.c_str());
}

static std::string getLogFilePath(const char* prifix)
{
    std::string path(prifix);
    if(path.empty())
        path= getLogFilePath();
#ifdef _WIN32
    int ret=_access(path.c_str(),6);
#else
    int ret=access(path.c_str(),6);
#endif
    if(ret<0)
        createDir(path);
    path.append("/");
    path.append(string(Constants::LOG_FILE_NAME));
    return path;
}

#ifdef __WIN32__
static std::wstring getLogFilePathW()
{
    TCHAR szFilePath[MAX_PATH + 1]={0};
    GetModuleFileName(NULL, szFilePath, MAX_PATH);
    (_tcsrchr(szFilePath, _T('\\')))[1] = 0; // 删除文件名，只获得路径字串

    std::wstring path(szFilePath);
    path.append(L"Log");
    int ret=_waccess(path.c_str(),6);
    if(ret<0)
        CreateDirectoryW(path.c_str(),nullptr);
    path.append(L"\\WizbusLibLog.log");
    std::wcout<<"path:"<<path<<std::endl;
    return path;
}
#endif

int  GetAvaliableChns(c_int8_t *Chns, c_uint16_t length)
{
    std::list<std::string> list;
    auto ret=CommInstance->getAllPorts(Proto_UNKNOWN,list);
    if(SUCCESS!=ret)
        return ret;
    std::string str;
    for(auto& s:list)
    {
        if(!str.empty())
            str.push_back(',');
        str.append(s);
    }
    if(length<str.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy((char*)Chns,str.data(),length);
    return SUCCESS;
}

int  OpenChn(const c_int8_t *portname, c_uint16_t maxBuffer)
{
    std::string port(portname);
    if(Usermanager->portIsOpen(portname))
        return SUCCESS;
    if(!CommInstance->getIsPortHasRequested())
        CommInstance->getAllPorts();
    return Usermanager->OpenPort(port,maxBuffer);
}

int  CloseChn(const c_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->ClosePort(port);
}

int  ClearRecvFilter(const c_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->clearMessageFilter(port,NOT_CERTAIN);
}

int  SendMsg(const c_int8_t *portname, TxDataMessage* mess)
{
    std::string port(portname);
    return Usermanager->sendMessage(port,NOT_CERTAIN,mess,false);
}

int  SetMsgRecvCallBack(const c_int8_t *chnName, FUNCTIONCALLBACK callback)
{
    std::string port(chnName);
    auto f = [=](PRxMsgExt&& rx){
        RxDataMessage msg;
        converMsgExtToMsg(msg,*rx);
        callback(&msg);
    };
    return Usermanager->setRxMessageCallBack(port,NOT_CERTAIN,f);
}

int  ClearMsgRecvCallBack(const c_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->clearRxMessageCallBack(port,NOT_CERTAIN);
}

int  GetLibVersion(c_int8_t *version, c_uint16_t length)
{
    if(length<strlen(Core::Constants::APP_VERSION_LONG)+1)
        return ERR_NO_ENOUGH_SPACE;

    strncpy(version,Core::Constants::APP_VERSION_LONG,length);
    return SUCCESS;
}

int  DebusLibExit()
{
    if(CommInstance)
        CommInstance->closeIengineComm();
    Usermanager.reset();
    CommInstance.reset();
    if(isSpdLogUsed)
    {
        spdlog::drop_all();
        spdlog::shutdown();
        isSpdLogUsed=false;
    }
   return SUCCESS;
}

int  ClearRecvQueue(const c_int8_t *portname)
{
    std::string port(portname);
    return Usermanager->clearRxMessageBuffer(port,NOT_CERTAIN);
}

#ifdef INIT_ON_LOAD_DLL
//测试:由于无法执行复杂操作，所以不能在此函数执行初始化和exit相关操作
//定义dll的入口和出口函数
#ifdef _WIN32
BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        // 当DLL被加载时执行
        break;
    case DLL_THREAD_ATTACH:
        // 当创建线程时执行
        break;
    case DLL_THREAD_DETACH:
        // 当线程结束时执行
        break;
    case DLL_PROCESS_DETACH:
        // 当DLL被卸载或进程终止时执行
        break;
    }
    return TRUE;
}
#else //linux
//动态库被加载时执行
__attribute__((constructor)) void lib_init() {
    //由用户调用init初始化
}

//动态库被卸载时执行
__attribute__((destructor)) void lib_cleanup() {
}

#endif
#endif

int  DebusLibInit()
{
  if(!Usermanager)
        Usermanager=std::make_shared<UserManager>();
  if(!CommInstance)
    CommInstance=std::make_shared<ICommunication>(Usermanager.get());
  return SUCCESS;
}

int  RecvMsg(const c_int8_t *portname, RxDataMessage *message, c_uint32_t *realReadNum, c_uint32_t maxWaitTime)
{
    std::string port(portname);
    PRxMsgVec msgVec;
    int ret= Usermanager->readMessage(port,NOT_CERTAIN,msgVec,realReadNum,maxWaitTime);
    if(!ret)
    {
        for(c_uint32_t i=0;i<*realReadNum;++i)
        {
            ret|=converMsgExtToMsg(message[i],*msgVec[i]);
        }
    }
    return ret;
}

int  SetLogLevel(c_uint8_t level,const char* logDir)
{
    if (isSpdLogUsed) {
        return SUCCESS;
    }
    try{
        auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(getLogFilePath(logDir), LOG_FILE_SIZE, LOG_FILE_NUMBER);
        file_sink->set_pattern("[%Y-%m-%d %H:%M:%S:%e] [%n] [%t] [%l] %v");
        auto logger = std::make_shared<spdlog::logger>("multi_sink",file_sink);
        logger->set_level(spdlog::level::level_enum(level));
        spdlog::register_logger(logger);
        spdlog::set_default_logger(logger);
        // spdlog::flush_on(spdlog::level::level_enum::debug);
        spdlog::flush_every(std::chrono::seconds(3));

        SPDLOG_INFO("wizbuslib Init log called");
        isSpdLogUsed=true;
        return SUCCESS;
    }
    catch (const spdlog::spdlog_ex& ex) {
        std::cerr << "wizbuslib Log initialization failed: " << ex.what() << std::endl;
        return INIT_SPDLOG_FAIL;
    }
}

int  SetRecvFilter(const c_int8_t *portname, const tagMessageFilter *filter)
{
  std::string name(portname);
  return Usermanager->addmessageFilter(name,NOT_CERTAIN,filter);

}

int  GetRecvFilter(const c_int8_t *portname, tagMessageFilter *filter)
{
   std::string name(portname);
   return Usermanager->getmessageFilter(name,NOT_CERTAIN,filter);
}

int  CreateRecvHandle(C_HANDLE *h, c_uint16_t maxBuffer)
{
   return  Usermanager->creatRecvHandel(h,maxBuffer);
}

int  DestroyRecvHandle(const C_HANDLE handle)
{
   Usermanager->removeRecvHandle(handle);
   return SUCCESS;
}

int  BindChnToHandle(const C_HANDLE handle, const c_int8_t *portname)
{
   std::string name(portname);
   return Usermanager->addListenPort(handle,name);
}

int  UnbindChnFromHandle(const C_HANDLE handle, const c_int8_t *portname)
{
   std::string name(portname);
   return Usermanager->removeListenPort(handle,name);

}

int  BindFilterToHandle(const C_HANDLE handle, BUSPROTOCOL pt, const tagMessageFilter *filter)
{
   auto p=getBusProtocol(pt);
    if(p==Proto_UNKNOWN)
       return ERR_OPERATE_NOT_MATCH_PROTOCOL;
   return Usermanager->setHandleMessageFilter(handle,p,filter);
}

int  UnbindFilterFromHandle(const C_HANDLE handle)
{
   return Usermanager->clearHandleMessageFilter(handle);
}

int  ClearRecvQueueByHandle(const C_HANDLE handle)
{
   return Usermanager->clearHandleRxBuffer(handle);
}

int  SetRecvCallBackToHandle(const C_HANDLE handle,
                            FUNCTIONCALLBACK callback)
{
    auto cb = [=](PRxMsgExt&& msg){
        RxDataMessage rx;
        converMsgExtToMsg(rx,*msg);
        callback(&rx);
    };
   return Usermanager->setHandleRxCallBack(handle,cb);
}

int  ClearRecvCallBackFromHandle(const C_HANDLE handle)
{
   return Usermanager->clearHandleRxCallBack(handle);
}

int  RecvMsgByHandle(const C_HANDLE handle,
                        RxDataMessage* message, /*接收消息的数组*/
                        c_uint32_t *bufferlen, /*接收数组长度*/
                        c_uint32_t maxWaitTime /*最长等待时间，为0时读取10ms*/
                        )
{
    PRxMsgVec msgVec;
    int ret= Usermanager->readMessage(handle,msgVec,bufferlen,maxWaitTime);
    if(!ret)
    {
        for(c_uint32_t i=0;i<*bufferlen;++i)
        {
            ret|=converMsgExtToMsg(message[i],*msgVec[i]);
        }
    }
    return ret;
}



int  GetProtocolByChnName(const c_int8_t *chnName, c_uint8_t *protocol)
{
 std::string port(chnName);
 auto porto=CommInstance->getPortProtocol(port);
 if(porto==DeBusProtocol::Proto_UNKNOWN)
        return NO_PORT_FOUND;
 else
 {
        *protocol=getBusFromProtocol(porto);

        return SUCCESS;
 }
}

int  GetPortCommWithDeBusManager(c_uint16_t *port, c_uint8_t *state)
{
 bool mstate=false;
 int ret=CommInstance->getConnectPortState(*port,mstate);
 *state=mstate;
 return ret;
}

int  SetChnsChangeCallBack(PortInfoCallBack callback)
{
 auto func=std::bind(callback,std::placeholders::_1);
 return CommInstance->setPortInfoChangedCallback(func);
}

int  ClearChnsChangeCallBack()
{
 return CommInstance->clearPortInfoChangedCallback();
}

int  SetCommWithDeBusManagerStateCallBack(CommStateCallBack callback)
{
 auto func=std::bind(callback,std::placeholders::_1);
 return CommInstance->setCommStateCallBack(func);
}

int  ClearCommWithDeBusManagerStateCallBack()
{
 return CommInstance->clearCommStateCallBack();
}

int  DestroyAllRecvHandle()
{
 Usermanager->clearRecvHandle();
 return SUCCESS;
}

int  GetLastDeviceErrorCode(c_uint8_t *errorH, c_uint8_t *errorL)
{
 uByteArray DeviceErrorExecCommandCode=Usermanager->getLastDeviceErrorCode();
 if(!DeviceErrorExecCommandCode.empty())
 {
         *errorH= DeviceErrorExecCommandCode.at(0);
         *errorL= DeviceErrorExecCommandCode.at(1);
 }
 return SUCCESS;
}


int  SetRecvFilterParamit(const c_int8_t *chnName,
                      c_uint8_t direction,
                      c_uint8_t filterType,
                      c_uint8_t filterMode,
                      MessageID *idList,
                      c_uint32_t idLen,
                      c_uint8_t protocol)
{
     std::string name(chnName);
     tagMessageFilter filter;
     filter.directionFilter=(FilterDirection)direction;
     filter.idFilterType=(IdFilterType)filterType;
     filter.idFilterMode=(IdFilterMode)filterMode;
     filter.idList=idList;
     filter.idLeng=idLen;
     filter.protocol=(FilterProtocol)protocol;
     return Usermanager->addmessageFilter(name,NOT_CERTAIN,&filter);
}

int SetFilterParaOfHandle(const C_HANDLE handle, BUSPROTOCOL pt, c_uint8_t direction, c_uint8_t filterType, c_uint8_t filterMode, MessageID *idList, c_uint32_t idLen, c_uint8_t protocol)
{
    auto p=getBusProtocol(pt);
    if(p==Proto_UNKNOWN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
     tagMessageFilter filter;
     filter.directionFilter=(FilterDirection)direction;
     filter.idFilterType=(IdFilterType)filterType;
     filter.idFilterMode=(IdFilterMode)filterMode;
     filter.idList=idList;
     filter.idLeng=idLen;
     filter.protocol=(FilterProtocol)protocol;
   return Usermanager->setHandleMessageFilter(handle,p,&filter);
}

int  EnableRecvByChn(const c_int8_t *chnName, c_int8_t value)
{
   std::string port(chnName);
   return Usermanager->setEnablePolling(port,NOT_CERTAIN,value);
}

int     EnableCycleMsgInHw(const c_int8_t *portname,
                         c_int16_t  index,
                         c_uint8_t enable
                         )
{
    if(index>15)
        return ERR_FUNCTION_WRONG_PARAMIT;
    uByteArray data{0xd1};

    if(index>=0)
        data.emplace_back(index);
    else
        data.emplace_back(0xff);
    data.emplace_back(enable);
    return Usermanager->sendChnSetCommand(portname,NOT_CERTAIN,data,false);
}

int   SetCycleMsgInHw(const c_int8_t *portname,
                         c_int16_t  index,  //index
                         c_uint16_t cycle,//消息周期，ms，flexray消息此参数无用
                         c_uint16_t delay,//消息延迟，ms，flexray消息此参数无用
                         TxDataMessage* message//消息内容
                         )
{
    if(index>15||index<0)
        return ERR_FUNCTION_WRONG_PARAMIT;

    std::string name(portname);
    uByteArray data{0xd2};
    data.emplace_back(index);
    c_uint16_t t=changeEndian(cycle);
    data.insert(data.end(),(c_uint8_t*)&t,(c_uint8_t*)&t+2);
    t=changeEndian(delay);
    data.insert(data.end(),(c_uint8_t*)&t,(c_uint8_t*)&t+2);
    int ret=Usermanager->packDataMessage(name,message,data) ;
    if(ret)
        return ret;
    ret=Usermanager->sendChnSetCommand(portname,NOT_CERTAIN,data,false);
    return ret;
}

int     DelCycleMsgInHw(const c_int8_t *portname,
                         c_int16_t  index
                         )
{
    if(index>15)
        return ERR_FUNCTION_WRONG_PARAMIT;
    uByteArray data{0xd3};
    if(index>=0)
        data.emplace_back(index);
    else
        data.emplace_back(0xff);
    return Usermanager->sendChnSetCommand(portname,NOT_CERTAIN,data,false);
}

int     GetCycleMsgInHw(const c_int8_t *portname,
                      c_int16_t  index,  
                      c_uint8_t* enable,
                      c_uint16_t *cycle,
                      c_uint16_t *delay,
                      RxDataMessage* msg
                      )
{
    if(index>15||index<0)
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string name(portname);
    uByteArray data{0xd4};
    data.emplace_back(index);
    uByteArray repsonse;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(name,NOT_CERTAIN,data,false,repsonse,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        if(repsonse.size()<13)
            return ERR_DEVICE_RESPONSE_INVALID;
        repsonse.erase(repsonse.end()-8,repsonse.end());
        if(repsonse.at(repsonse.size()-1)!=0)
        {
            Usermanager->setLastErrorCode(uByteArray(repsonse.end()-2,repsonse.end()));
            return ERR_DEVICE_EXEC_COMMAND_FAIL;
        }
        repsonse.erase(repsonse.end()-2,repsonse.end());
        repsonse.erase(repsonse.begin(),repsonse.begin()+3);
        if(repsonse.size()==1)
            return ERR_PARA_NOT_CONFIGURED;
        if(repsonse.size()<13)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=repsonse.at(1);
        *cycle=changeEndian(*(static_cast<c_uint16_t*>((void*)(repsonse.data()+2))));
        *delay=changeEndian(*(static_cast<c_uint16_t*>((void*)(repsonse.data()+4))));
        msg->option.CanOption.option=repsonse.at(8);
        msg->m_Id.msgid=changeEndian(*(static_cast<c_uint32_t*>((void*)(repsonse.data()+9))));
        repsonse.erase(repsonse.begin(),repsonse.begin()+13);
        msg->dataLeng=repsonse.size();
        memcpy(msg->data,repsonse.data(),repsonse.size()>256?256:repsonse.size());
        return SUCCESS;
    }
    return ret;
}


int  GetMsgNumInRecvQueue(const c_int8_t *chnName, c_uint32_t *number)
{
    return Usermanager->getRxMsgNum(chnName,number);
}

int  GetMsgNumInRecvQueueByHandle(const C_HANDLE handle, c_uint32_t *num)
{
    return Usermanager->getHandleRxMsgNum(handle,num);
}



int  SendChnSetCmdWaitResponse(const c_int8_t *chnName, const c_uint8_t *cmd, c_uint32_t cmdLen, c_uint8_t *resp, c_uint32_t *respLen, c_uint32_t maxWaitTime)
{
    std::string name(chnName);
    uByteArray data(cmd,cmd+cmdLen);
    uByteArray repsonse;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(name,NOT_CERTAIN,data,false,repsonse,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        if(repsonse.size()<13)
            return ERR_DEVICE_RESPONSE_INVALID;
        repsonse.erase(repsonse.end()-8,repsonse.end());
        repsonse.erase(repsonse.begin(),repsonse.begin()+3);
        if(repsonse.at(repsonse.size()-1)!=0)
        {
            Usermanager->setLastErrorCode(uByteArray(repsonse.end()-2,repsonse.end()));
            return ERR_DEVICE_EXEC_COMMAND_FAIL;
        }
        repsonse.erase(repsonse.end()-2,repsonse.end());
        if(*respLen<repsonse.size())
            return ERR_NO_ENOUGH_SPACE;
        memcpy(resp,repsonse.data(),repsonse.size());
        *respLen=repsonse.size();
        return SUCCESS;
    }
    return ret;
}

int  SendChnSetCmd(const c_int8_t *chnName, const c_uint8_t *cmd, c_uint32_t cmdLen)
{
    std::string name(chnName);
    uByteArray data(cmd,cmd+cmdLen);
    return Usermanager->sendChnSetCommand(name,NOT_CERTAIN,data,false);
}

int  SetCycleMsgInHw_2(const c_int8_t *chnName, c_int16_t index, c_uint16_t cycle, c_uint16_t delay, MessageID id, c_uint16_t dataLen, c_uint8_t *dataPtr, OPTION option)
{
    TxDataMessage msg;
    msg.m_Id=id;
    msg.dataLen=dataLen;
    msg.data=dataPtr;
    msg.option=option;
    return  SetCycleMsgInHw(chnName,index,cycle,delay,&msg);
}

int  GetCycleMsgInHw_2(const c_int8_t *portname, c_int16_t index, c_uint8_t *enable, c_uint16_t *cycle, c_uint16_t *delay, MessageID *id, c_uint8_t *data, c_uint16_t *dataLen, OPTION *option)
{
    RxDataMessage msg;
    int ret= GetCycleMsgInHw(portname,index,enable,cycle,delay,&msg);
    if(ret==SUCCESS)
    {
        *id=msg.m_Id;
        if(*dataLen<msg.dataLeng)
        {
            *dataLen=msg.dataLeng;
            return ERR_NO_ENOUGH_SPACE;
        }
        *dataLen=msg.dataLeng;
        memcpy(data,msg.data,msg.dataLeng);
        *option=msg.option;
    }
    return ret;
}

int  SetCycleMsgE2EOptionInHw(const c_int8_t *chnName, c_int16_t index, c_uint8_t enable, c_uint8_t *crcValue)
{
    if(index>15||index<0)
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string name(chnName);
    uByteArray data{0xd5};
    data.emplace_back(index);
    data.emplace_back(enable);
    if(enable)
    {
        data.insert(data.end(),crcValue,crcValue+512);
    }
    int ret= Usermanager->sendChnSetCommand(name,NOT_CERTAIN,data,false);
    return ret;
}

int  GetCycleMsgE2EOptionInHw(const c_int8_t *chnName, c_int16_t index, c_uint8_t *enable)
{
    if(index>15||index<0)
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string name(chnName);
    uByteArray data{0xd5};
    data.emplace_back(index);
    uByteArray repsonse;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(name,NOT_CERTAIN,data,false,repsonse,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        if(repsonse.size()<14)
            return ERR_DEVICE_RESPONSE_INVALID;
        repsonse.erase(repsonse.end()-8,repsonse.end());
        if(repsonse.at(repsonse.size()-1)!=0)
        {
            Usermanager->setLastErrorCode(uByteArray(repsonse.end()-2,repsonse.end()));
            return ERR_DEVICE_EXEC_COMMAND_FAIL;
        }
        repsonse.erase(repsonse.end()-2,repsonse.end());
        repsonse.erase(repsonse.begin(),repsonse.begin()+3);

        *enable=repsonse.at(1);
    }
    return ret;
}

#if defined(__WIN32__)
//................................
//write blf
//can
VBLCANMessage1 m_canFrm;
VBLCANFDMessage64_1 m_canFdFrm;
//lin
VBLLINMessage2 m_linFrm;
//fxr
VBLFLEXRAYVFrReceiveMsgEx m_fxrFrm;
//blf time;
bool isfirstTime = true;
long long firstTime = 0;

enum FR_ASC_FRAME_FLAG {
    FLAG_NULL_FRAME             = 0x000001,
    FLAG_DATA_VALID             = 0x000002,
    FLAG_SYNC_BIT               = 0x000004,
    FLAG_STARTUP                = 0x000008,
    FLAG_PAYLOAD_PREAMBLE       = 0x000010,
    FLAG_RESERVED_BIT           = 0x000020,
    FLAG_ASYNC_MONITORING       = 0x008000,
    FLAG_PDU_EVENT              = 0x010000,
    FLAG_PDU_VALID              = 0x020000,
    FLAG_RAW_FRAME              = 0x080000,
    FLAG_DYNAMIC_SEGMENT        = 0x100000,
    FLAG_SEPARATE_LOGGING       = 0x200000,
    FLAG_PDU_WITH_UPDATE_BIT    = 0x400000
};

typedef StlDllLoad::StlFunction<BLF_FILE_HANDLE,LPCSTR,DWORD > BLCreateFileObject;
typedef StlDllLoad::StlFunction<bool,HANDLE, BYTE, BYTE, BYTE, BYTE> BLSetApplicationObject;
typedef StlDllLoad::StlFunction<bool,HANDLE , DWORD , DWORD > BLSetWriteOptionsObject;
typedef StlDllLoad::StlFunction<bool,HANDLE> ClseBlHandleObject;
typedef StlDllLoad::StlFunction<bool,HANDLE , const LPSYSTEMTIME > BlSetMeasurementStartTimeObject;
typedef StlDllLoad::StlFunction<bool,HANDLE, VBLObjectHeaderBase* > BLWriteObjectObject;

int  CreatBlfLog(const c_int8_t *filePath, BLF_FILE_HANDLE *fileHandle)
{
    int m_bSuccess;
    isfirstTime = true;
    firstTime = 0;

    auto handle=Usermanager->getBinLogHandle();
    if(!handle)
        return LOAD_DLL_ERROR;

    BLCreateFileObject blCreatObj(handle,"BLCreateFile");
    blCreatObj.resolveFunction();
    if(!blCreatObj.adress())
        return GET_DLL_FUNC_ERROR;
    *fileHandle = blCreatObj(filePath, GENERIC_WRITE);
    if (INVALID_HANDLE_VALUE == fileHandle){
        return ERR_BLF_CREATE_FAIL;
    }

    BLSetApplicationObject setAppObj(handle,"BLSetApplication");
    setAppObj.resolveFunction();
    if(!setAppObj.adress())
        return GET_DLL_FUNC_ERROR;
    m_bSuccess = setAppObj(*fileHandle, BL_APPID_UNKNOWN, 1, 0, 0);

    BLSetWriteOptionsObject setWriteOptionObj(handle,"BLSetWriteOptions");
    setWriteOptionObj.resolveFunction();
    if(!setWriteOptionObj.adress())
        return GET_DLL_FUNC_ERROR;

    m_bSuccess = m_bSuccess && setWriteOptionObj(*fileHandle, 6, 0);

    if (m_bSuccess == 0) {       
         CloseBlfLog(*fileHandle);
        return ERR_BLF_CREATE_FAIL;
    }

    //can
    memset(&m_canFrm, 0, sizeof(VBLCANMessage1));
    m_canFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_canFrm.mHeader.mBase.mHeaderSize = sizeof(m_canFrm.mHeader);
    m_canFrm.mHeader.mBase.mHeaderVersion = 1;
    m_canFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_CAN_MESSAGE;
    m_canFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_canFrm.mHeader.mBase.mObjectSize = sizeof(VBLCANMessage1);
    memset(&m_canFdFrm, 0, sizeof(VBLCANFDMessage64_1));
    m_canFdFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_canFdFrm.mHeader.mBase.mHeaderSize = sizeof(m_canFrm.mHeader);
    m_canFdFrm.mHeader.mBase.mHeaderVersion = 1;
    m_canFdFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_CAN_FD_MESSAGE_64;
    m_canFdFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_canFdFrm.mHeader.mBase.mObjectSize = sizeof(VBLCANFDMessage64_1);

    //lin
    memset(&m_linFrm,0,sizeof(VBLLINMessage2));
    m_linFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_linFrm.mHeader.mBase.mHeaderSize = sizeof(m_linFrm.mHeader);
    m_linFrm.mHeader.mBase.mHeaderVersion = 1;
    m_linFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_LIN_MESSAGE2;
    m_linFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_linFrm.mHeader.mBase.mObjectSize = sizeof(VBLLINMessage2);

    //fxr
    memset(&m_fxrFrm,0,sizeof(VBLFLEXRAYVFrReceiveMsgEx));
    m_fxrFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_fxrFrm.mHeader.mBase.mHeaderSize = sizeof(m_fxrFrm.mHeader);
    m_fxrFrm.mHeader.mBase.mHeaderVersion = 1;
    m_fxrFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_FR_RCVMESSAGE_EX;
    m_fxrFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_fxrFrm.mHeader.mBase.mObjectSize = sizeof(VBLFLEXRAYVFrReceiveMsgEx);

    return SUCCESS;
}

unsigned char dataSize2Dlc(unsigned char dataSize)
{
    switch(dataSize)
    {
        case 0 ... 8: return dataSize;
        case 12: return 9;
        case 16: return 10;
        case 20: return 11;
        case 24: return 12;
        case 32: return 13;
        case 48: return 14;
        case 64: return 15;
        default: break;
    }
    return 0;
}
long long getTimestampFromTSP(TSP tsp)
{
    long long sec = tsp.time_t;
    long long ms = tsp.millisecond;
    long long us = tsp.microsecond;
    //qint64 timestamp =  sec * 1000000000 + ms * 1000000 + us * 1000;
    long long timestamp = sec * 1000000 + ms * 1000 + us;
    return timestamp;
}
bool setCurrentTime(BLF_FILE_HANDLE m_blfFile,long long startTime)
{
    std::time_t time_t_format = static_cast<std::time_t>(startTime / 1000);
    struct tm time_info;
    gmtime_s(&time_info, &time_t_format);

    SYSTEMTIME sysTime;
    sysTime.wYear = time_info.tm_year + 1900;
    sysTime.wMonth = time_info.tm_mon + 1;
    sysTime.wDayOfWeek = time_info.tm_wday;
    sysTime.wDay = time_info.tm_mday;
    sysTime.wHour = time_info.tm_hour + 8; //little question
    sysTime.wMinute = time_info.tm_min;
    sysTime.wSecond = time_info.tm_sec;
    sysTime.wMilliseconds = static_cast<WORD>(startTime % 1000);

    auto handle=Usermanager->getBinLogHandle();
    if(!handle)
        return false;
    BlSetMeasurementStartTimeObject obj(handle,"BLSetMeasurementStartTime");
    obj.resolveFunction();
    if(!obj.adress())
        return false;

    bool succ = obj(m_blfFile, &sysTime);

    return succ;
}

int writeCanFrame(BLF_FILE_HANDLE fileHandle,const RxDataMessage* frame,int chnIndex)
{
    if(isfirstTime)
    {
        firstTime = getTimestampFromTSP(frame->m_timestamp.stamp);
        setCurrentTime(fileHandle,firstTime/1000);
        isfirstTime = false;
    }
    auto handle=Usermanager->getBinLogHandle();
    if(!handle)
        return LOAD_DLL_ERROR;
    BLWriteObjectObject obj(handle,"BLWriteObject");
    obj.resolveFunction();
    if(!obj.adress())
        return GET_DLL_FUNC_ERROR;
    bool m_bSuccess = true;   
    if(frame->option.CanOption.option & 0x80)//canfd
    {
        //写入blf日志进行存储的时间单位为纳秒，BusDataFrame中存储的项目时间为微秒，需要转换
        m_canFdFrm.mHeader.mObjectTimeStamp = (getTimestampFromTSP(frame->m_timestamp.stamp)) >= firstTime ?  (getTimestampFromTSP(frame->m_timestamp.stamp) - firstTime)*1000 : 0;
        m_canFdFrm.mChannel = chnIndex;
        m_canFdFrm.mDLC = dataSize2Dlc(frame->dataLeng);
        m_canFdFrm.mID = frame->m_Id.canId;
        m_canFdFrm.mFlags = 0x1000;  //indicate the frame is CANFD
        memcpy(m_canFdFrm.mData, frame->data, frame->dataLeng);
        m_canFdFrm.mDir = frame->isTx ? 1 : 0;
        m_canFdFrm.mBtrCfgArb = (frame->option.CanOption.option & 0x40) ? 1 : 0;//是否启用brs


        m_bSuccess = m_bSuccess && obj(fileHandle, &m_canFdFrm.mHeader.mBase);
    }
    else//canstd
    {
        m_canFrm.mHeader.mObjectTimeStamp = (getTimestampFromTSP(frame->m_timestamp.stamp)) >= firstTime ?  (getTimestampFromTSP(frame->m_timestamp.stamp) - firstTime)*1000 : 0;
        m_canFrm.mChannel = chnIndex;
        m_canFrm.mDLC = frame->dataLeng;
        memcpy(m_canFrm.mData, frame->data, m_canFrm.mDLC);
        m_canFrm.mID = frame->m_Id.canId;
        unsigned char dir = frame->isTx ? 1 : 0;
        m_canFrm.mFlags = CAN_MSG_FLAGS(dir, 0);
        m_bSuccess = m_bSuccess && obj(fileHandle, &m_canFrm.mHeader.mBase);
    }

    if(!m_bSuccess)
    {
         CloseBlfLog(fileHandle);
        return ERR_BLF_WRITE_FRAME;
    }

    return SUCCESS;
}

int writeLinFrame(BLF_FILE_HANDLE fileHandle,const RxDataMessage* frame,int chnIndex)
{
    if(isfirstTime)
    {
        firstTime = getTimestampFromTSP(frame->m_timestamp.stamp);
        setCurrentTime(fileHandle,firstTime/1000);
        isfirstTime = false;
    }

    auto handle=Usermanager->getBinLogHandle();
    if(!handle)
        return LOAD_DLL_ERROR;
    BLWriteObjectObject obj(handle,"BLWriteObject");
    obj.resolveFunction();
    if(!obj.adress())
        return GET_DLL_FUNC_ERROR;

    bool m_bSuccess = true;
    m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mID = frame->m_Id.linId.linId;
    m_linFrm.mHeader.mObjectTimeStamp = (getTimestampFromTSP(frame->m_timestamp.stamp)) >= firstTime ?  (getTimestampFromTSP(frame->m_timestamp.stamp) - firstTime)*1000 : 0;
    //qInfo() << "lin time : "<< m_linFrm.mHeader.mObjectTimeStamp;
    m_linFrm.mDir = frame->isTx ? 1 : 0;
    m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mDLC = frame->dataLeng;
    memcpy(m_linFrm.mData,frame->data,frame->dataLeng);
    m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mLinSynchFieldEvent.mLinBusEvent.mChannel = chnIndex;
    m_bSuccess = m_bSuccess && obj(fileHandle, &m_linFrm.mHeader.mBase);

    if(! m_bSuccess)
    {
         CloseBlfLog(fileHandle);
        return ERR_BLF_WRITE_FRAME;
    }

    return SUCCESS;
}

int writeFxrFrame(BLF_FILE_HANDLE fileHandle,const RxDataMessage* frame,int chnIndex)
{
    if(isfirstTime)
    {
        firstTime = getTimestampFromTSP(frame->m_timestamp.stamp);
        setCurrentTime(fileHandle,firstTime/1000);
        isfirstTime = false;
    }

    auto handle=Usermanager->getBinLogHandle();
    if(!handle)
        return LOAD_DLL_ERROR;
    BLWriteObjectObject obj(handle,"BLWriteObject");
    obj.resolveFunction();
    if(!obj.adress())
        return GET_DLL_FUNC_ERROR;

    bool m_bSuccess = true;

    m_fxrFrm.mHeader.mObjectTimeStamp = (getTimestampFromTSP(frame->m_timestamp.stamp)) >= firstTime ?  (getTimestampFromTSP(frame->m_timestamp.stamp) - firstTime)*1000 : 0;
    m_fxrFrm.mChannelMask = chnIndex;
    m_fxrFrm.mChannel = m_fxrFrm.mChannelMask;
    m_fxrFrm.mClusterNo = 0;
    m_fxrFrm.mVersion = 2;
    m_fxrFrm.mFrameId = frame->m_Id.flexrayId.slotId;
    m_fxrFrm.mCycle = frame->option.FrOption.cycleCount;
    m_fxrFrm.mDir = frame->isTx ? 1 : 0;
    m_fxrFrm.mReservedW = 0;
    m_fxrFrm.mData = 5;
    m_fxrFrm.mHeaderCRC1 = 0;
    m_fxrFrm.mHeaderCRC2 = 0;
    m_fxrFrm.mByteCount = frame->dataLeng;
    m_fxrFrm.mDataCount = m_fxrFrm.mByteCount;
    memcpy(m_fxrFrm.mDataBytes,frame->data,frame->dataLeng);
    m_fxrFrm.mFrameCRC = 0;
    m_fxrFrm.mFrameLengthNS = 0;

    unsigned int flag = 0;
    flag |= FLAG_DATA_VALID;
    flag |= FLAG_SEPARATE_LOGGING;
    unsigned int pduFlag = flag;
    pduFlag |= FLAG_PDU_EVENT;
    pduFlag |= FLAG_PDU_VALID;
    pduFlag &= ~FLAG_SEPARATE_LOGGING;
    m_fxrFrm.mFrameFlags = pduFlag;
    m_fxrFrm.mFrameId1 = frame->m_Id.flexrayId.slotId;
    m_fxrFrm.mPDUOffset = 0;
    m_bSuccess = m_bSuccess && obj(fileHandle,&m_fxrFrm.mHeader.mBase);

    m_fxrFrm.mFrameFlags = flag;
    m_bSuccess = m_bSuccess && obj(fileHandle,&m_fxrFrm.mHeader.mBase);

    if(! m_bSuccess)
    {
         CloseBlfLog(fileHandle);
        return ERR_BLF_WRITE_FRAME;
    }

    return SUCCESS;
}

int  WriteBlfLog(BLF_FILE_HANDLE fileHandle, const RxDataMessage* msg, int chnIndex)
{
    if(INVALID_HANDLE_VALUE == fileHandle)
        return ERR_BLF_CREATE_FAIL;

    if(msg->protocol == BusCAN)
        return writeCanFrame(fileHandle,msg,chnIndex);
    else if(msg->protocol == BusLIN)
        return writeLinFrame(fileHandle,msg,chnIndex);
    else if(msg->protocol == BusFLEXRAY)
        return writeFxrFrame(fileHandle,msg,chnIndex);
    else return ERR_BLF_FRAME_TYPE;

    return SUCCESS;
}

int  CloseBlfLog(BLF_FILE_HANDLE fileHandle)
{
    if (INVALID_HANDLE_VALUE != fileHandle) {

        auto handle=Usermanager->getBinLogHandle();
        if(!handle)
            return LOAD_DLL_ERROR;
        ClseBlHandleObject closeBlHandleObj(handle,"BLCloseHandle");
        closeBlHandleObj.resolveFunction();
        if(!closeBlHandleObj.adress())
            return GET_DLL_FUNC_ERROR;

        closeBlHandleObj(fileHandle);
        isfirstTime = false;
        firstTime = SUCCESS;
    }
    return SUCCESS;
}

int  WriteBlfLogEx(BLF_FILE_HANDLE fileHandle, c_uint32_t id, c_uint8_t *data, c_uint16_t dataLen, c_uint64_t time, c_uint8_t isTx, c_uint16_t option, c_uint8_t protocol, int chnIndex)
{
    RxDataMessage msg;
    msg.m_Id.msgid = id;
    memcpy(msg.data, data, dataLen);
    msg.dataLeng = dataLen;
    msg.option.CanOption.option = option >> 8;
    msg.option.CanOption.frameType = option;
    msg.isTx = isTx;
    msg.protocol = (BUSPROTOCOL)protocol;
    msg.m_timestamp.alltime = time;

    return  WriteBlfLog(fileHandle,&msg,chnIndex);
}

#endif

int  GetDeviceNameByChn(const c_int8_t *ChnName, c_int8_t *DevName, c_uint8_t devNameLen)
{
    std::string port(ChnName);

    /// @date: 2024.03.05 change by mahg
    PortOption option;
    int su=CommInstance->getPortOption(port,option);
    if(su)
        return su;
    string& name=option->portCommPara->devName;
    if(devNameLen<name.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(DevName,name.c_str(),devNameLen);
    return SUCCESS;
}

int getDebusDllPath(char *path, c_uint16_t len)
{
    string apath=GetDynamicLibraryPath();
    if(apath.size()+1>=len)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(path,apath.c_str(),len);
    return SUCCESS;
}

bool  GetChnOpenState(const c_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->portIsOpen(port);
}

int  DebusLibInitExt(const char *ienginePath, bool asWindService)
{
    int reslut=SUCCESS;
    if(ienginePath)
    {
        bool ret=launch_DeBusManager(ienginePath,asWindService);
        if(!ret)
           reslut=LAUCH_DEBUSMANAGER_FAIL;
    }

    if(!Usermanager)
          Usermanager=std::make_shared<UserManager>();
    if(!CommInstance)
      CommInstance=std::make_shared<ICommunication>(Usermanager.get());
    return reslut;
}

int encodeDataByRaw(c_uint8_t *dest,
                    c_uint32_t startBit,
                    c_uint8_t bitSize,
                    c_uint8_t isBigEndian,
                    c_uint64_t rawValue)
{
    unsigned int size = bitSize;

    /* copy bits */
    if (isBigEndian) {
        /* start with MSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = size - 1;
        while(size > 0) {
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                dest[srcBit/8] |= (1<<(srcBit%8));
            } else {
                dest[srcBit/8] &= ~(1<<(srcBit%8));
            }

            /* calculate next position */
            if ((srcBit % 8) == 0) {
                srcBit += 15;
            } else {
                --srcBit;
            }
            --dstBit;
            --size;
        }
    } else {
        /* start with LSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = 0;
        while(size > 0) {
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                dest[srcBit/8] |= (1<<(srcBit%8));
            } else {
                dest[srcBit/8] &= ~(1<<(srcBit%8));
            }

            /* calculate next position */
            ++srcBit;
            ++dstBit;
            --size;
        }
    }

    return SUCCESS;
}

int encodeDataByPhy(c_uint8_t *dest, c_uint32_t startBit, c_uint8_t bitSize, c_uint8_t isBigEndian, double factor, double offset, double phy)
{
    if(factor<0.000000001&&factor>-0.000000001)
        return ERR_FUNCTION_WRONG_PARAMIT;
    c_uint64_t raw=(phy-offset)/factor;
    return encodeDataByRaw(dest,startBit,bitSize,isBigEndian,raw);

}

int  RecvMsgBlocked(const c_int8_t *chnName, RxDataMessage *msg, c_uint32_t *msgNum, c_uint32_t maxWaitTime)
{
    std::string port(chnName);
    PRxMsgVec msgVec;
    int ret= Usermanager->readMessageBlocked(port,NOT_CERTAIN,msgVec,msgNum,maxWaitTime);
    if(!ret)
    {
        for(c_uint32_t i=0;i<*msgNum;++i)
        {
            ret|=converMsgExtToMsg(msg[i],*msgVec[i]);
        }
    }
    return ret;
}

int  RecvMsgBlockedByHandle(const C_HANDLE handle, RxDataMessage *msg, c_uint32_t *msgNum, c_uint32_t maxWaitTime)
{
    PRxMsgVec msgVec;
    int ret= Usermanager->readMessageBlocked(handle,msgVec,msgNum,maxWaitTime);
    if(!ret)
    {
        for(c_uint32_t i=0;i<*msgNum;++i)
        {
            ret|=converMsgExtToMsg(msg[i],*msgVec[i]);
        }
    }
    return ret;
}

void parseReturnCodeToString(int ret, CodeString str)
{
    switch ((ReturnCode)ret) {
    case SUCCESS:
        sprintf(str, "SUCCESS");
        return;
    case NO_PORT_FOUND:
        sprintf(str, "NO_PORT_FOUND");
        return;
    case PORT_NOT_OPEN:
        sprintf(str, "PORT_NOT_OPEN");
         return;
    case NO_DEVICE_FOUND:
        sprintf(str, "NO_DEVICE_FOUND");
         return;
    case DRIVER_CONNECT_FAIL:
        sprintf(str, "IENGINE_CONNECT_FAIL");
         return;
    case NO_MESSAGE_RECIEVED:
        sprintf(str, "NO_MESSAGE_RECIEVED");
         return;
    case DEVICE_NOT_SUPORT:
        sprintf(str, "DEVICE_NOT_SUPORT");
         return;
    case LAUCH_DEBUSMANAGER_FAIL:
        sprintf(str, "LAUCH_IENGINE_FAIL");
         return;
    case INIT_SPDLOG_FAIL:
        sprintf(str, "INIT_SPDLOG_FAIL");
         return;
    case NOT_ENOUGH_MSG_RECV_IN_TIME:
        sprintf(str, "NOT_ENOUGH_MSG_RECV_IN_TIME");
         return;
    case ERR_OPERATE_NOT_MATCH_PROTOCOL:
        sprintf(str, "ERR_OPERATE_NOT_MATCH_PROTOCOL");
         return;
    case ERR_FUNCTION_WRONG_PARAMIT:
        sprintf(str, "ERR_FUNCTION_WRONG_PARAMIT");
         return;
    case ERR_NO_ENOUGH_SPACE:
        sprintf(str, "ERR_NO_ENOUGH_SPACE");
         return;
    case ERR_NO_ENOUGH_MEMORY:
        sprintf(str, "ERR_NO_ENOUGH_MEMORY");
         return;
    case ERR_DEVICE_RESPONSE_TIMEOUT:
        sprintf(str, "ERR_DEVICE_RESPONSE_TIMEOUT");
         return;
    case ERR_DEVICE_EXEC_COMMAND_FAIL:
        sprintf(str, "ERR_DEVICE_EXEC_COMMAND_FAIL");
         return;
    case ERR_DEVICE_RESPONSE_INVALID:
        sprintf(str, "ERR_DEVICE_RESPONSE_INVALID");
         return;
    case ERR_PARA_NOT_CONFIGURED:
        sprintf(str, "ERR_PARA_NOT_CONFIGURED");
         return;
    case ERR_INVALID_HANDLE:
        sprintf(str, "ERR_INVALID_HANDLE");
         return;
    case ERR_TOO_MANY_HANDLE_CREATED:
        sprintf(str, "ERR_TOO_MANY_HANDLE_CREATED");
         return;
    case ERR_TOO_MANY_FR_MSG:
        sprintf(str, "ERR_TOO_MANY_FR_MSG");
         return;
    case ERR_BLF_CREATE_FAIL:
        sprintf(str, "ERR_BLF_CREATE_FAIL");
         return;
    case ERR_BLF_FRAME_TYPE:
        sprintf(str, "ERR_BLF_FRAME_TYPE");
         return;
    case ERR_BLF_WRITE_FRAME:
        sprintf(str, "ERR_BLF_WRITE_FRAME");
         return;
    case ERR_COMPRESSION_FAILED:
        sprintf(str, "ERR_COMPRESSION_FAILED");
         return;
    case ERR_DATA_DETRYPT_ERROR:
        sprintf(str, "ERR_DATA_DETRYPT_ERROR");
         return;
    case ERR_INDEX_NOT_SUPPORT:
        sprintf(str, "ERR_INDEX_NOT_SUPPORT");
         return;
    case NAME_NOT_FOUND_IN_DATABASE:
        sprintf(str, "NAME_NOT_FOUND_IN_DATABASE");
         return;
    case LOAD_DLL_ERROR:
        sprintf(str, "LOAD_DLL_ERROR");
         return;
    case GET_DLL_FUNC_ERROR:
        sprintf(str, "GET_DLL_FUNC_ERROR");
         return;
    case OPEN_DATABASE_FILE_FAIL:
        sprintf(str, "OPEN_DATABASE_FILE_FAIL");
         return;
    case DATABASE_NOT_LOADED:
        sprintf(str, "DATABASE_NOT_LOADED");
        return;
    case WRITE_FILE_FAIL:
        sprintf(str, "WRITE_FILE_FAIL");
        return;
    case DATABASE_PARSE_FAIL:
        sprintf(str, "DATABASE_PARSE_FAIL");
        return;
    case VALUE_OVER_RANGE:
        sprintf(str, "VALUE_OVER_RANGE");
        return;
    case DATABASE_ALREADY_LOADED:
        sprintf(str, "DATABASE_ALREADY_LOADED");
        return;
    case SIGNAL_NAME_NOT_FOUND:
        sprintf(str, "SIGNAL_NAME_NOT_FOUND");
        return;
    case SCHEDULE_NOT_FOUND:
        sprintf(str, "SCHEDULE_NOT_FOUND");
        return;
    case FRAME_E2E_OPTION_NOT_CONFIG:
        sprintf(str, "FRAME_E2E_OPTION_NOT_CONFIG");
        return;
    case FRAME_E2ESIG_NAME_NOT_FOUND:
        sprintf(str, "FRAME_E2ESIG_NAME_NOT_FOUND");
        return;
    case FIND_SIGS_TO_CAL_FAIL:
        sprintf(str, "FIND_SIGS_TO_CAL_FAIL");
        return;
    case FRAME_ROLLSIG_NAME_NOT_FOUND:
        sprintf(str, "FRAME_ROLLSIG_NAME_NOT_FOUND");
        return;
    case RECV_NRC78_OVER_TIMES:
        sprintf(str, "RECV_NRC78_OVER_TIMES");
        return;
    case RECV_Diag_RESP_OVERTIME:
        sprintf(str, "RECV_Diag_RESP_OVERTIME");
        return;
    default:
        break;
    }

    switch ((ErrorCode)ret)
    {
    case EXEC_FAIL:
        sprintf(str, "WB_FAIL");
        return;
    case FRAME_LEN_TOO_LONG:
        sprintf(str, "WB_FRAME_LEN_TOO_LONG");
        return;
    case FRAME_LEN_TOO_SMALL:
        sprintf(str, "WB_FRAME_LEN_TOO_SMALL");
        return;
    case FRAME_WRONG_FORMAT:
        sprintf(str, "WB_FRAME_WRONG_FORMAT");
        return;
    case FRAME_WRONG_SEQ_NUM:
        sprintf(str, "WB_FRAME_WRONG_SEQ_NUM");
        return;
    case FRAME_WRONG_PRO_VER:
        sprintf(str, "WB_FRAME_WRONG_PRO_VER");
        return;
    case FRAME_WRONG_PRO_ID:
        sprintf(str, "WB_FRAME_WRONG_PRO_ID");
        return;
    case GET_MSG_128_NULL:
        sprintf(str, "GET_MSG_128_NULL");
        return;
    case GET_MSG_512_NULL:
        sprintf(str, "GET_MSG_512_NULL");
        return;
    case GET_MSG_4096_NULL:
        sprintf(str, "GET_MSG_4096_NULL");
        return;
    case GET_MSG_CFG_NULL:
        sprintf(str, "GET_MSG_CFG_NULL");
        return;
    case QUEUE_FULL:
        sprintf(str, "WB_QUEUE_FULL");
        return;
    case HOST_TX_QUEUE_FULL:
        sprintf(str, "HOST_TX_QUEUE_FULL");
        return;
    case HOST_RX_QUEUE_FULL:
        sprintf(str, "HOST_RX_QUEUE_FULL");
        return;
    case HOST_TX_SW_BUF_FULL:
        sprintf(str, "WB_HOST_TX_SW_BUF_FULL");
        return;
    case MSG_WRONG_BUF_TYPE:
        sprintf(str, "MSG_WRONG_BUF_TYPE");
        return;
    case MSG_WRONG_OFFSET:
        sprintf(str, "MSG_WRONG_OFFSET");
        return;
    case APP_MEM_PUT_PTR_NULL:
        sprintf(str, "APP_MEM_PUT_PTR_NULL");
        return;
    case APP_MEM_PUT_WRONG_SIZE:
        sprintf(str, "APP_MEM_PUT_WRONG_SIZE");
        return;
    case CHANNEL_USB_IS_DISABLE:
        sprintf(str, "CHANNEL_USB_IS_DISABLE");
        return;
    case CHANNEL_LWIP_IS_DISABLE:
        sprintf(str, "CHANNEL_LWIP_IS_DISABLE");
        return;
    case PARAM_PTR_NULL:
        sprintf(str, "PARAM_PTR_NULL");
        return;
    case USER_CONFIG_SIZE_TOO_BIG:
        sprintf(str, "USER_CONFIG_SIZE_TOO_BIG");
        return;
    case CAN_TX_FIFO_NO_ROOM:
        sprintf(str, "CAN_TX_FIFO_NO_ROOM");
        return;
    case CAN_TX_AFTER_QUEUE_FULL:
        sprintf(str, "CAN_TX_AFTER_QUEUE_FULL");
        return;
    case CAN_SEND_FIFO_FAIL:
        sprintf(str, "CAN_SEND_FIFO_FAIL");
        return;
    case CAN_WRONG_LEN:
        sprintf(str, "CAN_WRONG_LEN");
        return;
    case CAN_WRONG_CAN_ID:
        sprintf(str, "CAN_WRONG_CAN_ID");
        return;
    case CAN_TX_AFTER_QUEUE_GET_MSG_NULL:
        sprintf(str, "CAN_TX_AFTER_QUEUE_GET_MSG_NULL");
        return;
    case CAN_SEND_HOST_TX_DATA_QUEUE_ERR:
        sprintf(str, "CAN_SEND_HOST_TX_DATA_QUEUE_ERR");
        return;
    case CAN_WRONG_BAUDRATE_ERROR:
        sprintf(str, "CAN_WRONG_BAUDRATE_ERROR");
        return;
    case CAN_WRONG_SAMPLEPOINT_ERROR:
        sprintf(str, "CAN_WRONG_SAMPLEPOINT_ERROR");
        return;
    case CAN_ACK_ERR:
        sprintf(str, "CAN_ACK_ERR");
        return;
    case CAN_BIT0_ERR:
        sprintf(str, "CAN_BIT0_ERR");
        return;
    case CAN_STUFF_ERR:
        sprintf(str, "CAN_STUFF_ERR");
        return;
    case CAN_FORM_ERR:
        sprintf(str, "CAN_FORM_ERR");
        return;
    case CAN_CRC_ERR:
        sprintf(str, "CAN_CRC_ERR");
        return;
    case CAN_FD_IS_NOT_ENABLE:
        sprintf(str, "CAN_FD_IS_NOT_ENABLE");
        return;
    case ISO_QUEUE_FULL:
        sprintf(str, "ISO_QUEUE_FULL");
        return;
    case DOCAN_RECV_NOT_MATCH:
        sprintf(str, "DOCAN_RECV_NOT_MATCH");
        return;
    case DOCAN_RECV_ERR:
        sprintf(str, "DOCAN_RECV_ERR");
        return;
    case DOCAN_RECV_WRONG_LEN:
        sprintf(str, "DOCAN_RECV_WRONG_LEN");
        return;
    case DOCAN_RECV_OVERFLOW:
        sprintf(str, "DOCAN_RECV_OVERFLOW");
        return;
    case DOCAN_RECV_WRONG_SN:
        sprintf(str, "DOCAN_RECV_WRONG_SN");
        return;
    case DOCAN_RECV_PARA:
        sprintf(str, "DOCAN_RECV_PARA");
        return;
    case DOCAN_RECV_TIMEOUT:
        sprintf(str, "DOCAN_RECV_TIMEOUT");
        return;
    case DOCAN_RC_NO_FC:
        sprintf(str, "DOCAN_RC_NO_FC");
        return;
    case DOCAN_RC_NOT_SEND:
        sprintf(str, "DOCAN_RC_NOT_SEND");
        return;
    case DOCAN_RC_NOT_CONFIG:
        sprintf(str, "DOCAN_RC_NOT_CONFIG");
        return;
    case DOCAN_RC_FUN_BUSY:
        sprintf(str, "DOCAN_RC_FUN_BUSY");
        return;
    case DOCAN_RC_TIMEOUT_BS:
        sprintf(str, "DOCAN_RC_TIMEOUT_BS");
        return;
    case DOCAN_RC_TIMEOUT_AR:
        sprintf(str, "DOCAN_RC_TIMEOUT_AR");
        return;
    case DOCAN_RC_UNKNOW_PDU:
        sprintf(str, "DOCAN_RC_UNKNOW_PDU");
        return;
    case DOCAN_RC_OVERFLOW:
        sprintf(str, "DOCAN_RC_OVERFLOW");
        return;
    case CAN_SW_FIFO_IS_FULL:
        sprintf(str, "CAN_SW_FIFO_IS_FULL");
        return;
    case CAN_WRONG_TX_BUF_NUMBER:
        sprintf(str, "CAN_WRONG_TX_BUF_NUMBER");
        return;
    case CAN_LOST_MSG:
        sprintf(str, "CAN_LOST_MSG");
        return;
    case CAN_TX_SW_FIFO_FULL:
        sprintf(str, "CAN_TX_SW_FIFO_FULL");
        return;
    case CAN_OTHER_ERR:
        sprintf(str, "CAN_OTHER_ERR");
        return;
    case USB_IS_NOT_INIT:
        sprintf(str, "USB_IS_NOT_INIT");
        return;
    case CAN_LOST_INTERRUPT:
        sprintf(str, "CAN_LOST_INTERRUPT");
        return;
    case CAN_DATA_BIT0_ERR:
        sprintf(str, "CAN_DATA_BIT0_ERR");
        return;
    case CAN_DATA_STUFF_ERR:
        sprintf(str, "CAN_DATA_STUFF_ERR");
        return;
    case CAN_DATA_FORM_ERR:
        sprintf(str, "CAN_DATA_FORM_ERR");
        return;
    case CAN_DATA_CRC_ERR:
        sprintf(str, "CAN_DATA_CRC_ERR");
        return;
    case CAN_RX_FIFO_IS_NULL:
        sprintf(str, "CAN_RX_FIFO_IS_NULL");
        return;
    case CAN_BUS_OFF_ERR:
        sprintf(str, "CAN_BUS_OFF_ERR");
        return;
    case HOST_IS_NOT_CONNECT:
        sprintf(str, "HOST_IS_NOT_CONNECT");
        return;
    case UPGRADE_MODEL_CHECK_ERR:
        sprintf(str, "UPGRADE_MODEL_CHECK_ERR");
        return;
    case UPGRADE_CUSTOMER_CHECK_ERR:
        sprintf(str, "UPGRADE_CUSTOMER_CHECK_ERR");
        return;
    case UPGRADE_DATE_ERR:
        sprintf(str, "UPGRADE_DATE_ERR");
        return;
    case UPGRADE_HANDSHAKE_ERR:
        sprintf(str, "UPGRADE_HANDSHAKE_ERR");
        return;
    case HOST_TX_BUF_IS_FULL:
        sprintf(str, "HOST_TX_BUF_IS_FULL");
        return;
    case HOST_TX_TIMEOUT:
        sprintf(str, "HOST_TX_TIMEOUT");
        return;
    case HOST_TX_SEND_FAIL:
        sprintf(str, "HOST_TX_SEND_FAIL");
        return;
    case LWIP_IS_NOT_INIT:
        sprintf(str, "LWIP_IS_NOT_INIT");
        return;
    case ERROR_UNEXPECT:
        sprintf(str, "WB_ERROR_UNEXPECT");
        return;
    case PERIOD_MSG_INDEX_ERROR:
        sprintf(str, "PERIOD_MSG_INDEX_ERROR");
        return;
    case LIN_WORONG_VERSION:
        sprintf(str, "LIN_WORONG_VERSION");
        return;
    case LIN_WRONG_ID:
        sprintf(str, "LIN_WRONG_ID");
        return;
    case HOST_RX_PARAM_WRONG:
        sprintf(str, "HOST_RX_PARAM_WRONG");
        return;
    case LWIP_CLIENT_FROM_ERR:
        sprintf(str, "LWIP_CLIENT_FROM_ERR");
        return;
    case FRAME_LEN_IS_ZERO:
        sprintf(str, "WB_FRAME_LEN_IS_ZERO");
        return;
    case LIN_WRONG_BAUDRATE:
        sprintf(str, "LIN_WRONG_BAUDRATE");
        return;
    case LIN_WRONG_SYNC:
        sprintf(str, "LIN_WRONG_SYNC");
        return;
    case LIN_GET_HEADER_TIMEOUT:
        sprintf(str, "LIN_GET_HEADER_TIMEOUT");
        return;
    case LIN_GET_WRONG_PID:
        sprintf(str, "LIN_GET_WRONG_PID");
        return;
    case LIN_WRONG_FRAME_FORMAT:
        sprintf(str, "LIN_WRONG_FRAME_FORMAT");
        return;
    case LIN_WRONG_CHECKSUM:
        sprintf(str, "LIN_WRONG_CHECKSUM");
        return;
    case LIN_NO_RESPONSE:
        sprintf(str, "LIN_NO_RESPONSE");
        return;
    case LIN_ID_MSG_NOT_CONFIG:
        sprintf(str, "LIN_ID_MSG_NOT_CONFIG");
        return;
    case CAN_QUEUE_FULL:
        sprintf(str, "CAN_QUEUE_FULL");
        return;
    case LIN_QUEUE_FULL:
        sprintf(str, "LIN_QUEUE_FULL");
        return;
    case CAN_SEND_TIMEOUT:
        sprintf(str, "CAN_SEND_TIMEOUT");
        return;
    case CAN_TXE_FL_ERR:
        sprintf(str, "CAN_TXE_FL_ERR");
        return;
    case CAN_RECV_ERR:
        sprintf(str, "CAN_RECV_ERR");
        return;
    case LIN_SEND_RESPONSE_ERROR:
        sprintf(str, "LIN_SEND_RESPONSE_ERROR");
        return;
    case DOLIN_TX_TIMEOUT_AS:
        sprintf(str, "DOLIN_TX_TIMEOUT_AS");
        return;
    case DOLIN_TX_TIMEOUT_CS:
        sprintf(str, "DOLIN_TX_TIMEOUT_CS");
        return;
    case DOLIN_RX_UNKNOW_FRAME_TYPE:
        sprintf(str, "DOLIN_RX_UNKNOW_FRAME_TYPE");
        return;
    case DOLIN_RX_WRONG_LEN:
        sprintf(str, "DOLIN_RX_WRONG_LEN");
        return;
    case DOLIN_RX_UNEXPECT_PDU:
        sprintf(str, "DOLIN_RX_UNEXPECT_PDU");
        return;
    case DOLIN_RX_WRONG_SN:
        sprintf(str, "DOLIN_RX_WRONG_SN");
        return;
    case DOLIN_RX_TIMEOUT_CR:
        sprintf(str, "DOLIN_RX_TIMEOUT_CR");
        return;
    case CAN_BUSLOAD_ERR:
        sprintf(str, "CAN_BUSLOAD_ERR");
        return;
    case LIN_STATIC_TABLE_FULL:
        sprintf(str, "LIN_STATIC_TABLE_FULL");
        return;
    case GET_MSG_1500_NULL:
        sprintf(str, "GET_MSG_1500_NULL");
        return;
    default:
        sprintf(str, "UNKNOWN_ERROR_CODE");
        return;
    }
}

void parseErrorCodeToString(ErrorCode code, CodeString str)
{
    parseReturnCodeToString(int(code),str);
}

int calcUdsKeyFromSeed(const char *dllPath,
                       c_uint8_t *seed,
                       c_uint16_t seedLen,
                       c_uint32_t accType,
                       const char* variantData,
                       const char* iOptData, //扩展参数，可为字符串
                       c_int32_t *calRet,
                       c_uint8_t *keyBuffer,
                       c_uint16_t keyBufferLen,
                       c_uint16_t *keyLen)
{
    string var=variantData?string(variantData):string();
    string opt=iOptData?string(iOptData):string();
    uByteArray key(keyBuffer,keyBuffer+keyBufferLen);
    int ret= Usermanager->generateUDSkeyFromSeed(string(dllPath),uByteArray(seed,seed+seedLen)
                                               ,accType,var,opt,*calRet,key);
    *keyLen=key.size();
    memcpy(keyBuffer,key.data(),key.size());
    return ret;
}


int RecvMsgExt(const c_int8_t *chnName, RxDataMessageExt *msg, c_uint32_t *msgNum, c_uint32_t maxWaitTime)
{
    std::string port(chnName);
    return Usermanager->readMessage(port,NOT_CERTAIN,msg,msgNum,maxWaitTime);
}

int RecvMsgBlockedExt(const c_int8_t *chnName, RxDataMessageExt *msg, c_uint32_t *msgNum, c_uint32_t maxWaitTime)
{
    std::string port(chnName);
    return Usermanager->readMessageBlocked(port,NOT_CERTAIN,msg,msgNum,maxWaitTime);
}

int RecvMsgByHandleExt(const C_HANDLE handle, RxDataMessageExt *msg, c_uint32_t *msgNum, c_uint32_t maxWaitTime)
{
    return Usermanager->readMessage(handle,msg,msgNum,maxWaitTime);
}

int RecvMsgBlockedByHandleExt(const C_HANDLE handle, RxDataMessageExt *msg, c_uint32_t *msgNum, c_uint32_t maxWaitTime)
{
    return Usermanager->readMessageBlocked(handle,msg,msgNum,maxWaitTime);
}

int SetMsgRecvCallBackExt(const c_int8_t *chnName, FUNCTIONCALLBACKEXT callback)
{
    std::string port(chnName);
    RECV_FUNCITON_OBJECT obj = [=](PRxMsgExt&& msg)
    {
        callback(msg.get());
    };
    return Usermanager->setRxMessageCallBack(port,NOT_CERTAIN,obj);
}

int SetRecvCallBackToHandleExt(const C_HANDLE handle, FUNCTIONCALLBACKEXT callback)
{
    auto f = [=](PRxMsgExt&& msg){
        callback(msg.get());
    };
    return Usermanager->setHandleRxCallBack(handle,f);
}
