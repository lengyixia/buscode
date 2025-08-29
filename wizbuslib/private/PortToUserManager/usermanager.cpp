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

    IdCalFuncMap.clear();

    if(WizbusDbMngHandle)
    {
        gdl_Close(WizbusDbMngHandle);
    }

    if(binLogHandle)
    {
        gdl_Close(binLogHandle);
    }
}


void UserManager::init()
{  
    //do nothing;
}

UserManager::ProPortl UserManager::getOpendPort(const string &portName)
{
    try{
        return userPortMap.at(portName);
    }
    catch(std::out_of_range&)
    {
        return  std::make_pair(WizbusUNKNOWN,nullptr);
    }
}

int UserManager::sendMessage(const std::string &port,
                             WizbusProtocol_T prtc,
                             TxDataMessage *message,
                             bool isDiagnose,
                             uint32_t diagnoseWaitTime)
{
  if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;

  ListenAndSendPort p=nullptr;
  {
      try{
       std::shared_lock<std::shared_mutex> lock(portMutex);
       OpenedPort openedPort= userPortMap.at(port);
       if(prtc&&prtc!=openedPort.first)
           return ERR_OPERATE_NOT_MATCH_PROTOCOL;
       p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
        return PORT_NOT_OPEN;
      }
  }
  if(isDiagnose)
      return p->sendDiagnoseData(message,diagnoseWaitTime);
  else
      return p->sendData(message);
}

int UserManager::sendDiagnoseMessageWaitResp(const string &port,
                                             WizbusProtocol_T prtc,
                                             TxDataMessage *message,
                                             uint32_t sendRequestTime,
                                             bool needResp,
                                             uint32_t linSend3DDelay,
                                             wbByteArray &resp,
                                             wb_uint8_t & recvNRC78,
                                             uint32_t recvRespTime,
                                             uint32_t recvRespTimeIfNRC78)
{
    if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;

    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(port);
            if(prtc&&prtc!=openedPort.first)
                return ERR_OPERATE_NOT_MATCH_PROTOCOL;
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    return p->sendDiagnoseDataWaitResp(message,sendRequestTime,needResp,linSend3DDelay,resp,recvNRC78,recvRespTime,recvRespTimeIfNRC78);
}

int UserManager::readMessage(const std::string &port,WizbusProtocol_T prtc, RxDataMessage *message, wb_uint32_t *realread, int maxtime)
{
  if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          if(prtc&&prtc!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  return p->readDataMessages(message,realread,maxtime*1000);
}

int UserManager::readMessage(const std::string &port, WizbusProtocol_T prtc, PRxMsgVec &vec, wb_uint32_t *realread, int maxtime)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          if(prtc&&prtc!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  return p->readDataMessages(vec,realread,maxtime*1000);
}

int UserManager::readMessageBlocked(const string &port, WizbusProtocol_T prtc, RxDataMessage *message, wb_uint32_t *realread, int maxtime)
{
    if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;
    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(port);
            if(prtc&&prtc!=openedPort.first)
                return ERR_OPERATE_NOT_MATCH_PROTOCOL;
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    return p->readDataMessagesBlocked(message,realread,maxtime);
}

int UserManager::readMessageBlocked(const string &port, WizbusProtocol_T prtc, PRxMsgVec &vec, wb_uint32_t *realread, int maxtime)
{
    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(port);
            if(prtc&&prtc!=openedPort.first)
                return ERR_OPERATE_NOT_MATCH_PROTOCOL;
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    return p->readDataMessagesBlocked(vec,realread,maxtime);
}

int UserManager::readOneDiagnoseMessage(const std::string &port, wbByteArray &message, int maxtime)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  return p->readOneDiagnoseMessages(message,maxtime);
}

int UserManager::sendChnSetCommand(const std::string &port,WizbusProtocol_T prtc, const wbByteArray &command, bool isDiagnose)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          if(prtc&&prtc!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  return p->sendCommand(command,isDiagnose);
}

void UserManager::messageFromDev(SMessage mess)
{
    Function func=Function(mess->at(0));
    std::string name((char*)mess->data()+1);//名称
    int  sz=name.size()+1/*func*/+1/*空字符*/;
    mess->erase(mess->begin(),mess->begin()+sz);
    /// @date: 2024.07.09 change by mahg
    /// @brief:此处发现一个Bug，recvGlobalCommandResponse函数中使用swap，
    /// 导致注册的设备回调函数永远收不到数据，改为先判断消息回调函数
    if(!devRawDataCallBackMap.empty())
    {
        string devnm(name);
        if(func==ToPort)
        {
            //从端口找所属的设备
            PortOption option;
            if(!CommInstance->getPortOption(name,option))
                return;
            devnm=std::get<2>(option).first;
        }
        std::shared_lock<std::shared_mutex> lock(devDataCbMutex);
        auto func=devRawDataCallBackMap[devnm];
        if(func)
            func(mess->data(),mess->size());
    }
    //--------------------------------
    /// @date: 2024.10.23 change by mahg
    /// @brief:修改逻辑，解决使用设备名发送 端口配置或数据，接收不到回复问题
    if(func==ToDevice)
        recvDeviceResponse(name,mess,true);
    else
    {
        if(mess->empty())
            return;
        recvDeviceResponse(name,mess,false);
        switch ((uint8_t)mess->at(0)) {
        case WizbusProtocol::WizbusISO15765:
        case WizbusProtocol::WizbusDOLIN:
        {
            ListenAndSendPort p=nullptr;
            {
                std::shared_lock<std::shared_mutex> lock(portMutex);
                if(userPortMap.find(name)==userPortMap.end())
                    break;
                p=userPortMap[name].second;
            }
            if(mess->at(1)&0x80)  //端口配置数据
                p->recieveCommanAnswer(mess);
            else
                p->recvDiagnoseMessage(mess);
        }
            break;
            /// @date: 2025.04.07 change by mahg
            /// @brief:CAN 的option 字段和LIN、Flexray不一样，不能在一起判断
        case WizbusCAN:
            if(mess->at(1)&0x80)  //端口配置数据
            {
                ListenAndSendPort p=nullptr;
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    if(userPortMap.find(name)==userPortMap.end())
                        break;
                    p=userPortMap[name].second;
                }
                p->recieveCommanAnswer(mess);
            }
            else
            {
                if(mess->at(2)&0x01)//负载率数据
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    if(userPortMap.find(name)!=userPortMap.end())
                        userPortMap[name].second->recvBusLoadMessage(mess,name);
                }
                else  if(mess->at(2)&0x02)//CAN错误数据
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    if(userPortMap.find(name)!=userPortMap.end())
                        userPortMap[name].second->recvBusErrorMessage(mess,name);
                }
                else
                {
                    PortBasic::RecvResult result{PortBasic::RecvSuccess};
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    if(userPortMap.find(name)!=userPortMap.end())
                        result=userPortMap[name].second->recvDataMessage(mess,name);
                    //当端口设置了filter时，不符合filter的，handle也收不到
                    if(result==PortBasic::RecvSuccess||result==PortBasic::NotListend)
                    {
                        for(auto& handle:RecvHandleMap)
                            handle.first->recvDataMessage(mess,name);
                    }
                }
            }
            break;
        case WizbusLIN:
        case WizbusFLEXRAY:
        case WizbusETHERNET:
        {
            if(mess->at(1)&0x80)  //端口配置数据
            {
                ListenAndSendPort p=nullptr;
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    if(userPortMap.find(name)==userPortMap.end())
                        break;
                    p=userPortMap[name].second;
                }
                p->recieveCommanAnswer(mess);
            }
            else
            {
                PortBasic::RecvResult result{PortBasic::RecvSuccess};
                std::shared_lock<std::shared_mutex> lock(portMutex);
                if(userPortMap.find(name)!=userPortMap.end())
                    result=userPortMap[name].second->recvDataMessage(mess,name);
                //当端口设置了filter时，不符合filter的，handle也收不到
                if(result==PortBasic::RecvSuccess||result==PortBasic::NotListend)
                {
                    for(auto& handle:RecvHandleMap)
                        handle.first->recvDataMessage(mess,name);
                }
            }
        }
            break;

        default:
            cout<<"Unknown Protocol Type!"<<endl;
        }
    }

}

int UserManager::OpenPort(const std::string &port,uint16_t buffernum)
{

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
        userPortMap[port]=std::make_pair(std::get<0>(portinfo),ptr);
  }
  catch(std::bad_alloc&)
  {
    return ERR_NO_ENOUGH_MEMORY;
  }
  return SUCCESS;
}


int UserManager::setRecvBusLoadCallback(const std::string & port, BUSLOAD_FUNCTION_OBJ func)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  p->regestBusLoadCallBack(func);
  return SUCCESS;
}

int UserManager::clearRecvBusLoadCallback(const std::string & port)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  p->clearBusLoadCallBack();
  return SUCCESS;
}

int UserManager::readCurrentBusLoad(const std::string & port, wb_uint16_t *percent, wb_uint64_t *time)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  p->readBusLoad(time,percent);
  return SUCCESS;
}

int UserManager::getDiinputData(const string & name)
{
    std::shared_lock<std::shared_mutex>lock(DIInputMutex);
    return DIInputMap[name];
}

int UserManager::readCanErrors(const std::string& port,wb_uint8_t* rxnum,wb_uint8_t* txnum,wb_uint32_t* lost,wb_uint64_t* time)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          if(WizbusCAN!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  p->readBusError(time,rxnum,txnum,lost);
  return SUCCESS;
}

int UserManager::setRecvErrCallback(const std::string & port,WizbusProtocol_T prtc, BUS_ERROR_FUNCTION_OBJ obj)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          if(prtc&&prtc!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  p->regestBusEffCallBack(obj);
  return SUCCESS;
}

int UserManager::clearRecvErrCallback(const std::string & port)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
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

int UserManager::setHandleMessageFilter(WB_HANDLE hanle, WizbusProtocol p, const wbMessageFilter *filter)
{
  auto us=static_cast<PortBasic*>(hanle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->addMessageFilter(p,filter);
  return SUCCESS;
}

int UserManager::getHandleMessageFilter(WB_HANDLE handle, WizbusProtocol p, wbMessageFilter *filter)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->getMessageFilter(p,filter);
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

int UserManager::getHandleRxMsgNum(WB_HANDLE handle, wb_uint32_t * num)
{
    auto us=static_cast<PortBasic*>(handle);
    auto iter=RecvHandleMap.find(us);
    if(iter==RecvHandleMap.end())
        return ERR_INVALID_HANDLE;
    *num=us->getMsgNum();
    return SUCCESS;
}

int UserManager::readMessage(WB_HANDLE handle, RxDataMessage *message, wb_uint32_t *realread, int maxtime)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  return us->readDataMessages(message,realread,maxtime*1000);
}

int UserManager::readMessageBlocked(WB_HANDLE handle, RxDataMessage *message, wb_uint32_t *realread, int maxtime)
{
    auto us=static_cast<PortBasic*>(handle);
    auto iter=RecvHandleMap.find(us);
    if(iter==RecvHandleMap.end())
        return ERR_INVALID_HANDLE;
    return us->readDataMessagesBlocked(message,realread,maxtime*1000);
}

int UserManager::readMessage(WB_HANDLE handle, PRxMsgVec &vec, wb_uint32_t *realread, int maxtime)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  return us->readDataMessages(vec,realread,maxtime*1000);
}

int UserManager::readMessageBlocked(WB_HANDLE handle, PRxMsgVec &vec, wb_uint32_t *realread, int maxtime)
{
    auto us=static_cast<PortBasic*>(handle);
    auto iter=RecvHandleMap.find(us);
    if(iter==RecvHandleMap.end())
        return ERR_INVALID_HANDLE;
    return us->readDataMessagesBlocked(vec,realread,maxtime*1000);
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

int UserManager::setDiInputCallBack(const string & name, DIInputCallBackObj cbobj)
{
    std::unique_lock<std::shared_mutex> lock(DIInputCbMutex);
    DIInputCallBackMap[name]=cbobj;

    return SUCCESS;
}

int UserManager::clearDiInputCallBack(const string & nm)
{
    std::unique_lock<std::shared_mutex> lock(DIInputCbMutex);
    DIInputCallBackMap.erase(nm);
    return SUCCESS;
}

int UserManager::clearDiInputCallBack()
{
  std::unique_lock<std::shared_mutex> lock(DIInputCbMutex);
  DIInputCallBackMap.clear();
  return SUCCESS;
}

int UserManager::setDoCanRecvCallBack(const std::string & port, DOCANDATA_FUNCTION_OBJ func)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          if(WizbusCAN!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  auto can=static_pointer_cast<CanPort>(p);
  can->setDoCanRecvFunc(func);
  return SUCCESS;
}

int UserManager::clearDoCanRecvCallBack(const std::string & port)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          if(WizbusCAN!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  auto can=static_pointer_cast<CanPort>(p);
  can->clearDoCanRecvFunc();
  return SUCCESS;
}

int UserManager::setDoLinRecvCallBack(const std::string & port, DOLINDATA_FUNCTION_OBJ func)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          if(WizbusLIN!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  auto lin=static_pointer_cast<LinPort>(p);
  lin->setDoLinRecvFunction(func);
  return SUCCESS;
}

int UserManager::clearDoLinRecvCallBack(const string & port)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
          if(WizbusLIN!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  auto lin=static_pointer_cast<LinPort>(p);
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
    if(p.second.second)
        p.second.second->updatePortOption();
  }
}

int UserManager::packDataMessage(const std::string & port, TxDataMessage *msg, std::vector<wb_uint8_t> &ret)
{
    if(!msg)
        return ERR_FUNCTION_WRONG_PARAMIT;

    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(port);
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    p->packDataFrame(msg,ret);
    return SUCCESS;
}

void UserManager::packCanDataMsg(int chnNum, const TxDataMessage *msg, std::vector<wb_uint8_t> &ret)
{
  ret.push_back(0xa0);
  char instance=0x40+ chnNum;
  ret.emplace_back(instance);
  ret.emplace_back(msg->option.CanOption.option);
  wbByteArray id;
  changeEndian(msg->m_Id.canId,id);
  ret.insert(ret.end(),id.begin(),id.end());
  ret.insert(ret.end(),msg->data,msg->data+msg->dataLen);
}

void UserManager::registerIdCalcFunc(const std::string & port, const IdCalcFunc &func)
{
    std::unique_lock<std::shared_mutex> lock(CalcIdMutex);
    IdCalFuncMap[port]=func;
}

void UserManager::delIdCalcFunc(const std::string &name)
{
    std::unique_lock<std::shared_mutex> lock(CalcIdMutex);
    IdCalFuncMap[name]=nullptr;
}

int UserManager::requestFrMsgIndex(const std::string & port, const MessageID &id, int& index, bool willDel)
{
    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(port);
            if(WizbusFLEXRAY!=openedPort.first)
                return ERR_OPERATE_NOT_MATCH_PROTOCOL;
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    auto fr=static_pointer_cast<FlexrayPort>(p);
    index=fr->requestMsgIndex(id,willDel);
    return SUCCESS;
}

int UserManager::getFrMsgIndex(const std::string & port, const MessageID &id, int &index)
{
    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(port);
            if(WizbusFLEXRAY!=openedPort.first)
                return ERR_OPERATE_NOT_MATCH_PROTOCOL;
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    auto fr=static_pointer_cast<FlexrayPort>(p);
    index=fr->getMsgIndex(id);
    return SUCCESS;

}


void* UserManager::getDatabaseFuncAddr(const char *name)
{
    if(!WizbusDbMngHandle)
    {
        if(wizbusLibDllPath.empty())
        {
#ifdef _WIN32  // Windows平台
          wizbusLibDllPath=GetDynamicLibraryPathW();
#elif __linux__
          wizbusLibDllPath=GetDynamicLibraryPath();
#endif
        }
        //设置动态库搜索路径
#ifdef _WIN32  // Windows平台
        SetDllDirectoryW(wizbusLibDllPath.c_str());
        std::wstring LibPath=wizbusLibDllPath+L"\\wizbus_database_manager.dll";
#elif __linux__
        std::string LibPath=wizbusLibDllPath+"/libwizbus_database_manager.so";
        std::cout<<"so path:"<<LibPath<<std::endl;
#endif

        WizbusDbMngHandle=gdl_Open(LibPath);
        if(!WizbusDbMngHandle)
        {
#ifdef __linux__
           std::cout<<"load dl error:"<<dlerror()<<std::endl;
#endif
           return nullptr;
        }

        return gdl_GetProc(WizbusDbMngHandle,name);
    }

    return gdl_GetProc(WizbusDbMngHandle,name);
}

MODULE_HANDLE UserManager::getBinLogHandle()
{
    if(!binLogHandle)
    {
        if(wizbusLibDllPath.empty())
        {
#ifdef _WIN32  // Windows平台
            wizbusLibDllPath=GetDynamicLibraryPathW();
#elif __linux__
            wizbusLibDllPath=GetDynamicLibraryPath();
#endif
        }
        //设置动态库搜索路径
#ifdef _WIN32  // Windows平台
        SetDllDirectoryW(wizbusLibDllPath.c_str());
        std::wstring binLogFilepath=wizbusLibDllPath+L"\\binlog.dll";
        std::wcout<<"dll path:"<<binLogFilepath<<std::endl;
#elif __linux__
        std::string binLogFilepath=wizbusLibDllPath+"/libbinlog.so";
        std::cout<<"dll path:"<<binLogFilepath<<std::endl;
#endif

        binLogHandle=gdl_Open(binLogFilepath);
        if(!binLogHandle)
        {
            return nullptr;
        }
        return binLogHandle;
    }
    return binLogHandle;
}

IdCalcFunc UserManager::getCalIdFunc(const string &name)
{
    std::shared_lock<std::shared_mutex> lock(CalcIdMutex);
    return IdCalFuncMap[name];
}

void UserManager::setCalcCanE2eCallback(const string &name, CalcCanE2eCallbackFuncObj obj)
{
    std::unique_lock<std::shared_mutex> lock(CalcCanE2EFunctionMutex);
    CalcCanE2eFuncMap.emplace(std::make_pair(name,obj));
}

CalcCanE2eCallbackFuncObj UserManager::getCalcCanE2eCallback(const string &name)
{
    try{
        std::shared_lock<std::shared_mutex> lock(CalcCanE2EFunctionMutex);
        auto obj=CalcCanE2eFuncMap.at(name);
        return obj;
    }
    catch(std::out_of_range)
    {
        return nullptr;
    }
}

int UserManager::setAutoTesterPresent(const string &name, bool enable,
                                      wb_uint32_t cycle,FCallback sendTesterPresnent)
{
    if(!enable){
        try{
            auto& tm=AutoTesterPresentMap.at(name);
            tm->stop();
            AutoTesterPresentMap.erase(name);

        }
        catch(std::out_of_range){

        }
    }
    else
    {
        try{
            auto& tm=AutoTesterPresentMap.at(name);
            tm->start();
        }
        catch(std::out_of_range){
            Ptime tm=make_unique<TimerClock>(cycle,sendTesterPresnent);
            tm->start();
            AutoTesterPresentMap[name]=std::move(tm);
        }
    }
    return SUCCESS;
}

int UserManager::ClosePort(const std::string &port)
{
  {
    std::unique_lock<std::shared_mutex> lock(portMutex);
    userPortMap.erase(port);
  }
  return SUCCESS;
}

int UserManager::setEnablePolling(const std::string &port,WizbusProtocol_T prot ,bool enalbe)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(port);
           if(prot&&prot!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  p->setEnalbePolling(enalbe);
  return SUCCESS;
}

bool UserManager::portIsOpen(const std::string &port)const
{
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        return userPortMap.find(port)!=userPortMap.end();
    }
}

WizbusProtocol_T UserManager::getPortProtol(const string &port)
{
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(port);
            return openedPort.first;
        }
        catch(std::out_of_range&)
        {
            return WizbusUNKNOWN;
        }
    }
}

int UserManager::addmessageFilter(const std::string &port,WizbusProtocol_T prot, const wbMessageFilter * filter)
{
  OpenedPort openedPort;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          openedPort= userPortMap.at(port);
          if(prot&&prot!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  openedPort.second->addMessageFilter(openedPort.first,filter);
  return SUCCESS;
}

int UserManager::getmessageFilter(const std::string &port,WizbusProtocol_T prot, wbMessageFilter * filter)
{
    OpenedPort openedPort;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            openedPort= userPortMap.at(port);
            if(prot&&prot!=openedPort.first)
                return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
  bool ret=openedPort.second->getMessageFilter(openedPort.first,filter);
  return ret?SUCCESS:ERR_PARA_NOT_CONFIGURED;
}

int UserManager::clearMessageFilter(const std::string &name,WizbusProtocol_T prtc)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(name);
          if(prtc&&prtc!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  p->clearFilter();
  return SUCCESS;
}


int UserManager::setRxMessageCallBack(const std::string &name, WizbusProtocol_T prtc, RECV_FUNCITON_OBJECT obj)
{
    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(name);
            if(prtc&&prtc!=openedPort.first)
                return ERR_OPERATE_NOT_MATCH_PROTOCOL;
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    p->regesterRecvCallBack(obj);
    return SUCCESS;
}

int UserManager::clearRxMessageCallBack(const std::string &name,WizbusProtocol_T prtc)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(name);
          if(prtc&&prtc!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  p->clearRecvCallBack();
  return  SUCCESS;
}

int UserManager::clearRxMessageBuffer(const std::string &name,WizbusProtocol_T prtc)
{
  ListenAndSendPort p=nullptr;
  {
      try{
          std::shared_lock<std::shared_mutex> lock(portMutex);
          OpenedPort openedPort= userPortMap.at(name);
          if(prtc&&prtc!=openedPort.first)
              return ERR_OPERATE_NOT_MATCH_PROTOCOL;
          p=openedPort.second;
      }
      catch(std::out_of_range&)
      {
          return PORT_NOT_OPEN;
      }
  }
  p->clearRxBuffer();
  return SUCCESS;
}

int UserManager::clearDiagRespBuffer(const string &portname, WizbusProtocol_T prtc)
{
    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(portname);
            if(prtc&&prtc!=openedPort.first)
                return ERR_OPERATE_NOT_MATCH_PROTOCOL;
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    p->clearDiagRespBuffer();
    return SUCCESS;
}

int UserManager::getRxMsgNum(const std::string &portname, wb_uint32_t *number)
{
    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(portname);
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    *number=p->getMsgNum();
    return SUCCESS;
}

int UserManager::sendChnSetCommandWaitAnswer(const std::string &portname, WizbusProtocol_T prtc,const wbByteArray &command, bool isDiagnose, wbByteArray &answer, uint32_t maxwaittime)
{
    ListenAndSendPort p=nullptr;
    {
        try{
            std::shared_lock<std::shared_mutex> lock(portMutex);
            OpenedPort openedPort= userPortMap.at(portname);
            if(prtc&&prtc!=openedPort.first)
                return ERR_OPERATE_NOT_MATCH_PROTOCOL;
            p=openedPort.second;
        }
        catch(std::out_of_range&)
        {
            return PORT_NOT_OPEN;
        }
    }
    wbByteArray mans;
    int result=p->sendCommandWaitAnswer(command,isDiagnose,mans,maxwaittime);
    if(!result)
    {
        answer.swap(mans);
    }
    return result;
}

int UserManager::sendDevSettingCommand(const string &name, const wbByteArray &command)
{
  auto key=CommInstance->getDeviceKey(name);
  SPData data=std::make_shared<wbByteArray>(0);
  packSendDeviceCmd(key,command,*data);
  return CommInstance->addDataToTxList(data);
}

int UserManager::sendDevSettingCommandWaitAnswer(const string &nm, const wbByteArray &command, wbByteArray &answer, uint32_t maxwaittime)
{
  auto key=CommInstance->getDeviceKey(nm);
  SPData data=std::make_shared<wbByteArray>(0);
  packSendDeviceCmd(key,command,*data);
  int txret=CommInstance->addDataToTxList(data);
  if(txret)
        return txret;
  wbByteArray head(command.begin(),command.begin()+3);  //配置命令左边3字节发送和返回相同
  bool ret=false;
  std::condition_variable cv;
  std::mutex mutex;
  auto func=FactoryGlobal::makeResponseFunction(nm,answer,head,&ret,&cv);
  int myNum=++funcnumber;
  m_GlobalResponseFunc.emplace(std::make_pair(myNum,func)); //添加回调函数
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

void UserManager::recvDeviceResponse(const string &name, SPData &data, bool isdevname)
{
  if(isdevname)
  {
      std::shared_lock<std::shared_mutex> lock(funcmutex);
      for(auto& func :m_GlobalResponseFunc)
          if(func.second(name,data))
              /// @date: 2024.07.09 change by mahg
              /// @brief:添加IO数据读取功能，当为IO时返回false
              //break;
              //改为
              return;
      analysisUnexpectedData(name,data);
  }
  else
  {
    if(m_GlobalResponseFunc.empty())
        return;
        //从端口找所属的设备
    PortOption option;
    if(!CommInstance->getPortOption(name,option))
        return;
    string devnm=std::get<2>(option).first;
    std::shared_lock<std::shared_mutex> lock(funcmutex);
    for(auto& func :m_GlobalResponseFunc)
        if(func.second(devnm,data))
            return;

  }
}

void UserManager::packSendDeviceCmd(const string &key, const wbByteArray &data, wbByteArray &ret)
{
  ret.emplace_back(0);
  ret.insert(ret.end(),key.begin(),key.end());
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

#ifdef __WIN32__
MODULE_HANDLE UserManager::gdl_Open(const std::wstring &gdPath)
{
    return LoadLibraryW (gdPath.c_str());
}
#endif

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

LDERRCODE UserManager::gdl_GetLastError()
{

#if defined(WIN32)
    return ::GetLastError();
#endif

#if defined(__linux__)
    return dlerror();
#endif

}

void UserManager::analysisUnexpectedData(const std::string &name, SPData &data)
{
  if(data->size()<14)
      return;
  if(data->at(2)==0xab) //DI数据上传
     {

      {
        std::unique_lock<std::shared_mutex> lock(DIInputMutex);
        DIInputMap[name]=data->at(3);
      }
      {
          std::shared_lock<std::shared_mutex> lock(DIInputCbMutex);
          auto ptr=DIInputCallBackMap[name];
          if(ptr)
              ptr(data->at(3));
      }
  }

}


}//namespace wizbus



