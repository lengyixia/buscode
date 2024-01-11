#include "usermanager.h"
#include "wizbus_error.h"
#include "factoryglobal.h"
#include "multilistenport.h"
#include "canport.h"
#include "linport.h"
#include "flexrayport.h"
#include "icommunication.h"

using namespace  std ;

namespace wizbus{

std::shared_ptr<UserManager> Usermanager=nullptr;

UserManager::~UserManager()
{
    RecvHandleMap.clear();
    userPortMap.clear();
    devRawDataCallBackMap.clear();
    lastDeviceErrorCode.clear();


    if(WizbusFibexHandle)
    {
        gdl_Close(WizbusFibexHandle);
    }
    std::cout<<"user manager end!"<<std::endl;
}


void UserManager::init()
{  
    //do nothing;
}

int UserManager::sendMessage(const std::string &port, TxDataMessage *message, bool isDiagnose)
{
  if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;

  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      p=userPortMap[port];
  }
  if(!p)
        return PORT_NOT_OPEN;
  int ret= p->sendData(message,isDiagnose);
  return ret;
}

int UserManager::readMessage(const std::string &port, RxDataMessage *message, wb_uint16_t *realread, int maxtime)
{
  if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;
  ListenAndSendPort p=nullptr;
  {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[port];
  }
  if(!p)
        return PORT_NOT_OPEN;
  return p->readDataMessages(message,realread,maxtime*1000);
}

int UserManager::readMessage(const std::string &port, PRxMsgVec &vec, wb_uint16_t *realread, int maxtime)
{
  ListenAndSendPort p=nullptr;
  {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[port];
  }
  if(!p)
        return PORT_NOT_OPEN;
  return p->readDataMessages(vec,realread,maxtime*1000);
}

int UserManager::readOneDiagnoseMessage(const std::string &port, wbByteArray &message, int maxtime)
{
  ListenAndSendPort p=nullptr;
  {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[port];
  }
  if(!p)
        return PORT_NOT_OPEN;
  return p->readOneDiagnoseMessages(message,maxtime);
}

int UserManager::sendChnSetCommand(const std::string &port, const wbByteArray &command, bool isDiagnose)
{
  ListenAndSendPort p=nullptr;
  {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[port];
  }
  if(!p)
        return PORT_NOT_OPEN;
  return p->sendCommand(command,isDiagnose);
}

void UserManager::messageFromDev(SMessage mess)
{
    /*
  Function func=Function(mess->at(0));
  mess->erase(mess->begin());
  std::string name((char*)mess->data());//名称
  int  sz=name.size();
  mess->erase(mess->begin(),mess->begin()+sz+1);
*/
    //改为：
    Function func=Function(mess->at(0));
    std::string name((char*)mess->data()+1);//名称
    int  sz=name.size()+1/*func*/+1/*空字符*/;
    mess->erase(mess->begin(),mess->begin()+sz);
    switch (func)
    {
        case ToDevice:
        {
            recvGlobalCommandResponse(name,mess);
        }
        break;
        case ToPort:
        {
            /// @date: 2023.12.06 change by mahg
            /// @brief:handle 添加接收端口可以不先打开端口了
            // ListenAndSendPort p=nullptr;
            // {
            //     std::shared_lock<std::shared_mutex> lock(portMutex);
            //     p=userPortMap[name];
            // }
            // if(!p||mess->empty())
            //     break;
            //改为
            if(mess->empty())
                break;

            switch ((uint8_t)mess->at(0)) {
            case WizbusProtocol::WizbusISO15765:
            case WizbusProtocol::WizbusDOLIN:
            {
                ListenAndSendPort p=nullptr;
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    p=userPortMap[name];
                    if(!p)
                        break;
                }
                if(mess->at(1)&0x80)  //端口配置数据
                    p->recieveCommanAnswer(mess);
                else
                    p->recvDiagnoseMessage(mess);
            }
                break;
            default:
                if(mess->at(1)&0x80)  //端口配置数据
                {
                    ListenAndSendPort p=nullptr;
                    {
                        std::shared_lock<std::shared_mutex> lock(portMutex);
                        p=userPortMap[name];
                        if(!p)
                            break;
                    }
                    p->recieveCommanAnswer(mess);
                }
                else
                {
                    ListenAndSendPort p=nullptr;
                    {
                        std::shared_lock<std::shared_mutex> lock(portMutex);
                        p=userPortMap[name];
                    }
                    if(p)
                        p->recvDataMessage(mess,name);
                    for(auto& handle:RecvHandleMap)
                        handle.first->recvDataMessage(mess,name);
                }
                break;
            }

        }

        break;
        default:
            break;
    }
        //注册了设备消息回调函数
     if(!devRawDataCallBackMap.empty())
    {
        if(func==ToPort)
         {
            PortOption option;
            if(!CommInstance->getPortOption(name,option))
                return;
            name=std::get<2>(option);
        }
        std::shared_lock<std::shared_mutex> lock(devDataCbMutex);
        auto func=devRawDataCallBackMap[name];
        if(func)
            func(mess->data(),mess->size());
    }
}

int UserManager::OpenPort(const std::string &port,uint16_t buffernum)
{
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        if(userPortMap[port])//端口已经打开，直接返回
            return SUCCESS;
    }

  PortOption portinfo;
  if(!CommInstance->getPortOption(port,portinfo))
      return NO_PORT_FOUND;

  if(buffernum>5000)
        buffernum=5000;
  else
        if(buffernum<1)
            buffernum=1;
  try{
        ListenAndSendPort ptr(CreatPort(port,portinfo,buffernum));
        std::unique_lock<std::shared_mutex> lock(portMutex);
        userPortMap[port]=ptr;
  }
  catch(std::bad_alloc)
  {
    return ERR_NO_ENOUGH_MEMORY;
  }
  return SUCCESS;
}


int UserManager::setRecvBusLoadCallback(const std::string & port, BUSLOAD_FUNCTION_OBJ func)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  if(!p)
    return PORT_NOT_OPEN;
  p->regestBusLoadCallBack(func);
  return SUCCESS;
}

int UserManager::clearRecvBusLoadCallback(const std::string & port)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  if(!p)
    return PORT_NOT_OPEN;
  p->clearBusLoadCallBack();
  return SUCCESS;
}

int UserManager::readCurrentBusLoad(const std::string & port, wb_uint16_t *percent, wb_uint64_t *time)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  if(!p)
    return PORT_NOT_OPEN;
  p->readBusLoad(time,percent);
  return SUCCESS;
}

int UserManager::readCanErrors(const std::string& port,wb_uint8_t* rxnum,wb_uint8_t* txnum,wb_uint32_t* lost,wb_uint64_t* time)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  if(!p)
    return PORT_NOT_OPEN;
  p->readBusError(time,rxnum,txnum,lost);
  return SUCCESS;
}

int UserManager::setRecvErrCallback(const std::string & port, BUS_ERROR_FUNCTION_OBJ obj)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  if(!p)
    return PORT_NOT_OPEN;
  p->regestBusEffCallBack(obj);
  return SUCCESS;
}

int UserManager::clearRecvErrCallback(const std::string & port)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  if(!p)
    return PORT_NOT_OPEN;
  p->clearBusEffCallBack();
  return SUCCESS;
}

int UserManager::creatRecvHandel(WB_HANDLE *h, uint16_t maxbuffer)
{
  if(RecvHandleMap.size()>MAX_HANDLE_NUM)
    return ERR_TOO_MANY_HANDLE_CREATED;

  PortBasic* handle=new MultiListenPort(maxbuffer);
  RecvHandleMap.insert(std::make_pair(handle,ShPortBasic(handle)));
  *h=handle;
  return SUCCESS;
}

void UserManager::removeRecvHandle(WB_HANDLE handle)
{
  auto us=static_cast<PortBasic*>(handle);
  auto index=RecvHandleMap.find(us);
  if(index!=RecvHandleMap.end())
  {
    RecvHandleMap.erase(index);
  }
}

void UserManager::clearRecvHandle()
{
  RecvHandleMap.clear();
}

int UserManager::addListenPort(WB_HANDLE handel, const std::string &portname)
{
    auto us=static_cast<PortBasic*>(handel);
    auto iter=RecvHandleMap.find(us);
    if(iter==RecvHandleMap.end())
        return ERR_INVALID_HANDLE;
    if(us->ifPortListened(portname))
        return SUCCESS;
    /// @date: 2023.12.06 change by mahg
    /// @brief:使用handle接收消息不需要再首先打开端口
  PortOption portinfo;
  if(!CommInstance->getPortOption(portname, portinfo))
        return NO_PORT_FOUND;
  us->addListenPort(portname);
  return SUCCESS;
}

int UserManager::removeListenPort(WB_HANDLE handle, const std::string &portname)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->removeListenPort(portname);
  return SUCCESS;
}

int UserManager::setHandleMessageFilter(WB_HANDLE hanle, const wbMessageFilter *filter)
{
  auto us=static_cast<PortBasic*>(hanle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->addMessageFilter(filter);
  return SUCCESS;
}

int UserManager::getHandleMessageFilter(WB_HANDLE handle, wbMessageFilter *filter)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->getMessageFilter(filter);
  return SUCCESS;
}

int UserManager::clearHandleMessageFilter(WB_HANDLE handel)
{
  auto us=static_cast<PortBasic*>(handel);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->clearFilter();
  return SUCCESS;
}

int UserManager::clearHandleRxBuffer(WB_HANDLE handel)
{
  auto us=static_cast<PortBasic*>(handel);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->clearRxBuffer();
  return SUCCESS;
}

int UserManager::setHandleRxCallBack(WB_HANDLE handle, RECV_FUNCITON_OBJECT fobj)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->regesterRecvCallBack(fobj);
  return SUCCESS;
}

int UserManager::clearHandleRxCallBack(WB_HANDLE handle)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->clearRecvCallBack();
  return SUCCESS;
}

int UserManager::readMessage(WB_HANDLE handle, RxDataMessage *message, wb_uint16_t *realread, int maxtime)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  return us->readDataMessages(message,realread,maxtime*1000);
}

int UserManager::readMessage(WB_HANDLE handle, PRxMsgVec &vec, wb_uint16_t *realread, int maxtime)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  return us->readDataMessages(vec,realread,maxtime*1000);
}

int UserManager::setHandleRecvBusLoadCallback(WB_HANDLE handle, BUSLOAD_FUNCTION_OBJ obj)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->regestBusLoadCallBack(obj);
  return SUCCESS;
}

int UserManager::clearHandleRecvBusLoadCallback(WB_HANDLE handle)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->clearBusLoadCallBack();
  return SUCCESS;
}

int UserManager::setDevRawDataRecvCallBack(const std::string & devName, DevRawDataRecvCallBackObj callboj)
{
  {
    std::unique_lock<std::shared_mutex> lock(devDataCbMutex);
    devRawDataCallBackMap[devName]=callboj;
  }
  return SUCCESS;
}

int UserManager::clearDevRawDataRecvCallBack(const std::string &devname)
{
  {
    std::unique_lock<std::shared_mutex> lock(devDataCbMutex);
    devRawDataCallBackMap.erase(devname);
  }
  return SUCCESS;
}

int UserManager::setDoCanRecvCallBack(const std::string & port, DOCANDATA_FUNCTION_OBJ func)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  auto can=dynamic_pointer_cast<CanPort>(p);
  if(!can)
    return PORT_NOT_OPEN;
  can->setDoCanRecvFunc(func);
  return SUCCESS;
}

int UserManager::clearDoCanRecvCallBack(const std::string & port)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  auto can=dynamic_pointer_cast<CanPort>(p);
  if(!can)
    return PORT_NOT_OPEN;
  can->clearDoCanRecvFunc();
  return SUCCESS;
}

int UserManager::setDoLinRecvCallBack(const std::string & port, DOLINDATA_FUNCTION_OBJ func)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  auto lin=dynamic_pointer_cast<LinPort>(p);
  if(!lin)
    return PORT_NOT_OPEN;
  lin->setDoLinRecvFunction(func);
  return SUCCESS;
}

int UserManager::clearDoLinRecvCallBack(const string & port)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  auto lin=dynamic_pointer_cast<LinPort>(p);
  if(!lin)
    return PORT_NOT_OPEN;
  lin->clearDoLinRecvFunction();
  return SUCCESS;
}

void UserManager::setLastErrorCode(const wbByteArray &code)
{
  lastDeviceErrorCode=code;
}

void UserManager::updatePortsInfo()
{
  std::shared_lock<std::shared_mutex> lock(portMutex);
  for(auto& p:userPortMap)
  {
    if(p.second)
        p.second->updatePortOption();
  }
}

int UserManager::packDataMessage(const std::string & port, TxDataMessage *msg, bool isDiagnose, std::vector<wb_uint8_t> &ret)
{
    if(!msg)
        return ERR_FUNCTION_WRONG_PARAMIT;

    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[port];
    }
    if(!p)
        return PORT_NOT_OPEN;
    p->packDataFrame(msg,isDiagnose,ret);
    return SUCCESS;
}

void UserManager::registerFrIdCalcFunc(const std::string & name, const FrIdCalcFunc & func)
{
    PortBasic::registerFrIdCalcFunc(name,func);
}

void UserManager::delFrIdCalcFunc(const std::string &name)
{
    PortBasic::delFrIdCalcFunc(name);
}

int UserManager::requestFrMsgIndex(const std::string & port, const MessageID &id, int& index, bool willDel)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[port];
    }
    auto fr=dynamic_pointer_cast<FlexrayPort>(p);
    if(!fr)
        return PORT_NOT_OPEN;
    index=fr->requestMsgIndex(id,willDel);
    return SUCCESS;
}

int UserManager::getFrMsgIndex(const std::string & port, const MessageID &id, int &index)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[port];
    }
    auto fr=dynamic_pointer_cast<FlexrayPort>(p);
    if(!fr)
        return PORT_NOT_OPEN;
    index=fr->getMsgIndex(id);
    return SUCCESS;

}


void *UserManager::getFibexFuncAddr(const char *name)
{
    if(!WizbusFibexHandle)
    {
        WizbusFibexHandle=gdl_Open("wizbus_frfibex_lib.dll");
        if(!WizbusFibexHandle)
        {
            return nullptr;
        }

        return gdl_GetProc(WizbusFibexHandle,name);
    }

    return gdl_GetProc(WizbusFibexHandle,name);

}

int UserManager::ClosePort(const std::string &port)
{
  {
    std::unique_lock<std::shared_mutex> lock(portMutex);
    userPortMap.erase(port);
  }
  return SUCCESS;
}

int UserManager::setEnablePolling(const std::string &port, bool enalbe)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  if(!p)
    return PORT_NOT_OPEN;
  p->setEnalbePolling(enalbe);
  return SUCCESS;
}

int UserManager::addmessageFilter(const std::string &port, const wbMessageFilter * filter)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  if(!p)
    return PORT_NOT_OPEN;
  p->addMessageFilter(filter);
  return SUCCESS;
}

int UserManager::getmessageFilter(const std::string &port, wbMessageFilter * filter)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[port];
  }
  if(!p)
    return PORT_NOT_OPEN;
  bool ret=p->getMessageFilter(filter);
  return ret?SUCCESS:ERR_PARA_NOT_CONFIGURED;
}

int UserManager::clearMessageFilter(const std::string &name)
{
  ListenAndSendPort p=nullptr;
  {
    std::shared_lock<std::shared_mutex> lock(portMutex);
    p=userPortMap[name];
  }
  if(!p)
        return PORT_NOT_OPEN;
  p->clearFilter();
  return SUCCESS;
}


int UserManager::setRxMessageCallBack(const std::string &name, RECV_FUNCITON_OBJECT obj)
{
  ListenAndSendPort p=nullptr;
  {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[name];
  }
  if(!p)
        return PORT_NOT_OPEN;
  p->regesterRecvCallBack(obj);
  return SUCCESS;
}

int UserManager::clearRxMessageCallBack(const std::string &name)
{
  ListenAndSendPort p=nullptr;
  {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[name];
  }
  if(!p)
        return PORT_NOT_OPEN;
  p->clearRecvCallBack();
  return  SUCCESS;
}

int UserManager::clearRxMessageBuffer(const std::string &portname)
{
  ListenAndSendPort p=nullptr;
  {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        p=userPortMap[portname];
  }
  if(!p)
        return PORT_NOT_OPEN;
  p->clearRxBuffer();
  return SUCCESS;
}

int UserManager::sendChnSetCommandWaitAnswer(const std::string &portname, const wbByteArray &command, bool isDiagnose, wbByteArray &answer, uint32_t maxwaittime)
{
  ListenAndSendPort p=nullptr;
  {
  std::shared_lock<std::shared_mutex> lock(portMutex);
  p=userPortMap[portname];
  }
  if(!p)
        return PORT_NOT_OPEN;
  wbByteArray mans;
  int result=p->sendCommandWaitAnswer(command,isDiagnose,mans,maxwaittime);
  if(!result)
  {
        answer.swap(mans);
  }
  return result;
}

int UserManager::sendDevSettingCommand(const std::string &devName, const wbByteArray &command)
{
  SPData data(new wbByteArray);
  packSendDeviceCmd(devName,command,*data);
  return CommInstance->addDataToTxList(data);
}

int UserManager::sendDevSettingCommandWaitAnswer(const std::string &devName, const wbByteArray &command, wbByteArray &answer, uint32_t maxwaittime)
{
  SPData data(new wbByteArray);
  packSendDeviceCmd(devName,command,*data);
  int txret=CommInstance->addDataToTxList(data);
  if(txret)
        return txret;
  wbByteArray head(command.begin(),command.begin()+3);  //配置命令左边3字节发送和返回相同
  bool ret=false;
  std::condition_variable cv;
  std::mutex mutex;
  auto func=FactoryGlobal::makeResponseFunction(devName,answer,head,&ret,&cv);
  int myNum=++funcnumber;
  m_GlobalResponseFunc.emplace(myNum,func); //添加回调函数
  std::unique_lock <std::mutex> lck(mutex);
  cv.wait_for(lck,std::chrono::milliseconds(maxwaittime));
  std::unique_lock<std::shared_mutex> lock(funcmutex);
  m_GlobalResponseFunc.erase(myNum);
  return ret?SUCCESS:ERR_DEVICE_RESPONSE_TIMEOUT;
}


UserManager::UserManager()
{
  std::cout<<"user manager started!"<<std::endl;
}

void UserManager::recvGlobalCommandResponse(const string &name, SPData &data)
{
  std::shared_lock<std::shared_mutex> lock(funcmutex);
  for(auto& func :m_GlobalResponseFunc)
        if(func.second(name,data))
        break;
}

void UserManager::packSendDeviceCmd(const std::string &devNmae, const wbByteArray &data, wbByteArray &ret)
{
  ret.emplace_back(0);
  ret.insert(ret.end(),devNmae.begin(),devNmae.end());
  ret.emplace_back('\0');
  ret.insert(ret.end(),data.begin(),data.end());
}

MODULE_HANDLE UserManager::gdl_Open(const string &dllName)
{
#if defined(WIN32)
    return LoadLibraryA (dllName.c_str());
#endif

#if defined(__linux__)
    return dlopen( dllName.c_str(), RTLD_NOW|RTLD_GLOBAL);
#endif

}

MODULE_HANDLE UserManager::gdl_Open(const std::wstring &gdPath)
{
#if defined(WIN32)
    return LoadLibraryW (gdPath.c_str());
#endif

#if defined(__linux__)
    return dlopen( dllName.c_str(), RTLD_NOW|RTLD_GLOBAL);
#endif
}

void UserManager::gdl_Close(MODULE_HANDLE h)
{
    if(h)
    {
#if defined(WIN32)
        FreeLibrary(h);
#endif
#if defined(__linux__)
        dlclose (h);
#endif
    }
}

void *UserManager::gdl_GetProc(MODULE_HANDLE h, const string &funcName)
{
    if(h)
    {
#if defined(WIN32)
        return (void *)GetProcAddress(h, funcName.c_str());
#endif

#if defined(__linux__)
        return dlsym(h,funcName.c_str());
#endif
    }
    return nullptr;
}

char *UserManager::gdl_GetLastError()
{

#if defined(WIN32)
    return (char*)::GetLastError();
#endif

#if defined(__linux__)
    return dlerror();
#endif

}



}//namespace wizbus



