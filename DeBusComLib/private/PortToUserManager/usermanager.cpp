#include "usermanager.h"
#include "Debus_Types.h"
#include "factoryglobal.h"
#include "multilistenport.h"
#include "canport.h"
#include "linport.h"
#include "flexrayport.h"
#include "icommunication.h"
#include "DecodeDataToMyPdu.h"
#include "std_dllapi.h"
#include "utils.h"
#include "ethernetport.h"
#include "ioport.h"

using namespace  std ;

namespace DeBusDevice{

std::shared_ptr<UserManager> Usermanager=nullptr;

UserManager::~UserManager()
{
    RecvHandleMap.clear();
    userPortMap.clear();
    devRawDataCallBackMap.clear();
    lastDeviceErrorCode.clear();
    ChnDatabaseHandleMap.clear();
    if(WizbusDbMngHandle)
    {
        /// @date: 2026.04.21 change by mahg
        /// @brief:在程序退出的时候清理加载的数据库
        typedef int(*FUNC)();
        FUNC func=(FUNC)getDatabaseFuncAddr("closeAllOpenedDb");
        if(func)
            func();
        memset(&dbMngInterface,0,sizeof(DbMngInterface));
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
    auto iter=userPortMap.find(portName);
    if(iter==userPortMap.end())
        return  std::make_pair(Proto_UNKNOWN,nullptr);
    return iter->second;
}

int UserManager::sendMessage(const std::string &port,
                             DeBusProtocol_T prtc,
                             TxDataMessage *message,
                             bool isDiagnose,
                             uint32_t diagnoseWaitTime)
{
  if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;
//这里智能指针有没有优化的空间？
  ListenAndSendPort p=nullptr;
  {
     std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
       OpenedPort& openedPort= iter->second;
       if(prtc&&prtc!=openedPort.first)
           return ERR_OPERATE_NOT_MATCH_PROTOCOL;
       p=openedPort.second;
  }
  if(isDiagnose)
      return p->sendDiagnoseData(message,diagnoseWaitTime);
  else
      return p->sendData(message);
}

int UserManager::sendDiagnoseMessageWaitResp(const string &port,
                                             DeBusProtocol_T prtc,
                                             TxDataMessage *message,
                                             uint32_t sendRequestTime,
                                             bool needResp,
                                             uint32_t linSend3DDelay,
                                             uByteArray &resp,
                                             c_uint8_t & recvNRC78,
                                             uint32_t recvRespTime,
                                             uint32_t recvRespTimeIfNRC78)
{
    if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;

    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(port);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        if(prtc&&prtc!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        p=openedPort.second;
    }
    return p->sendDiagnoseDataWaitResp(message,sendRequestTime,needResp,linSend3DDelay,resp,recvNRC78,recvRespTime,recvRespTimeIfNRC78);
}

int UserManager::readMessage(const std::string &port, DeBusProtocol_T prtc, RxDataMessage *message, c_uint32_t *realread, int maxtime)
{
  if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(prtc&&prtc!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  return p->readDataMessages(message,realread,std::chrono::milliseconds(maxtime));
}

int UserManager::readMessage(const std::string &port, DeBusProtocol_T prtc, PRxMsgVec &vec, c_uint32_t *realread, int maxtime)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(prtc&&prtc!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  return p->readDataMessages(vec,realread,std::chrono::milliseconds(maxtime));
}

int UserManager::readMessageBlocked(const string &port, DeBusProtocol_T prtc, RxDataMessage *message, c_uint32_t *realread, int maxtime)
{
    if(!message)
        return ERR_FUNCTION_WRONG_PARAMIT;
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(port);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        if(prtc&&prtc!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        p=openedPort.second;
    }
    return p->readDataMessagesBlocked(message,realread,std::chrono::milliseconds(maxtime));
}

int UserManager::readMessageBlocked(const string &port, DeBusProtocol_T prtc, PRxMsgVec &vec, c_uint32_t *realread, int maxtime)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(port);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        if(prtc&&prtc!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        p=openedPort.second;
    }
    return p->readDataMessagesBlocked(vec,realread,std::chrono::milliseconds(maxtime));
}

int UserManager::readOneDiagnoseMessage(const std::string &port, uByteArray &message, int maxtime)
{
  ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(port);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        p=openedPort.second;
    }
  return p->readOneDiagnoseMessages(message,maxtime);
}

int UserManager::sendChnSetCommand(const std::string &port,DeBusProtocol_T prtc, const uByteArray &command, bool isDiagnose)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(prtc&&prtc!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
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
            if(CommInstance->getPortOption(name,option))
                return;
            devnm=option->portCommPara->devName;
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
        bool isLin=false;
        switch ((uint8_t)mess->at(0)) {
        case DeBusProtocol::Proto_ISO15765:
        case DeBusProtocol::Proto_DOLIN:
        {
            ListenAndSendPort p=nullptr;
            {
                std::shared_lock<std::shared_mutex> lock(portMutex);
                auto iter=userPortMap.find(name);
                if(iter==userPortMap.end())
                    break;
                p=iter->second.second;
            }
            if(mess->at(1)&0x80)  //端口配置数据
                p->recieveCommanAnswer(mess);
            else
                p->recvDiagnoseMessage(mess);
        }
            break;
            /// @date: 2025.04.07 change by mahg
            /// @brief:CAN 的option 字段和LIN、Flexray不一样，不能在一起判断
        case Proto_CAN:
            if(mess->at(1)&0x80)  //端口配置数据
            {
                ListenAndSendPort p=nullptr;
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter==userPortMap.end())
                        break;
                    p=iter->second.second;
                }
                p->recieveCommanAnswer(mess);
            }
            else
            {
                if(mess->at(2)&0x01)//负载率数据
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter==userPortMap.end())
                        break;
                    iter->second.second->recvBusLoadMessage(mess,name);
                }
                else  if(mess->at(2)&0x02)//CAN错误数据
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter==userPortMap.end())
                        break;
                    iter->second.second->recvBusErrorMessage(mess,name);
                }
                else
                {
                    PortBasic::RecvResult result{PortBasic::RecvSuccess};
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter!=userPortMap.end())
                    {
                        auto ptr=std::static_pointer_cast<CanPort>(iter->second.second);
                        result=ptr->recvDataMessage(mess,name);
                    }
                    //当端口设置了filter时，不符合filter的，handle也收不到
                    if(result==PortBasic::RecvSuccess||result==PortBasic::NotListend)
                    {
                        for(auto& handle:RecvHandleMap)
                        {
                            auto ptr=static_cast<MultiListenPort*>(handle.first);
                            ptr->recvDataMessage(mess,name);
                        }
                    }
                }
            }
            break;
        case Proto_LIN:
            isLin=true;
        case Proto_FLEXRAY:
        {
            if(mess->at(1)&0x80)  //端口配置数据
            {
                ListenAndSendPort p=nullptr;
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter==userPortMap.end())
                        break;
                    p=iter->second.second;
                }
                p->recieveCommanAnswer(mess);
            }
            else
            {
                PortBasic::RecvResult result{PortBasic::RecvSuccess};
                std::shared_lock<std::shared_mutex> lock(portMutex);
                auto iter=userPortMap.find(name);
                if(iter!=userPortMap.end())
                {
                    if(isLin)
                    {
                        auto ptr=std::static_pointer_cast<LinPort>(iter->second.second);
                        result=ptr->recvDataMessage(mess,name);
                    }
                    else
                    {
                        auto ptr=std::static_pointer_cast<FlexrayPort>(iter->second.second);
                        result=ptr->recvDataMessage(mess,name);
                    }
                }
                //当端口设置了filter时，不符合filter的，handle也收不到
                if(result==PortBasic::RecvSuccess||result==PortBasic::NotListend)
                {
                    for(auto& handle:RecvHandleMap)
                    {
                        auto ptr=static_cast<MultiListenPort*>(handle.first);
                        ptr->recvDataMessage(mess,name);
                    }
                }
            }
        }
        break;
        case Proto_ETHERNET:
        {
            if(mess->at(1)&0x80)  //端口配置数据
            {
                ListenAndSendPort p=nullptr;
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter==userPortMap.end())
                        break;
                    p=iter->second.second;
                }
                p->recieveCommanAnswer(mess);
            }
            else
            {
                if(mess->at(2)&0x01)//以太网VPort统计数据
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter==userPortMap.end())
                        break;
                    iter->second.second->recvBusStatisticMessage(mess,name);
                }
                else
                {
                    PortBasic::RecvResult result{PortBasic::RecvSuccess};
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter!=userPortMap.end())
                    {
                        auto ptr=std::static_pointer_cast<EthernetPort>(iter->second.second);
                        result=ptr->recvDataMessage(mess,name);
                    }
                    //当端口设置了filter时，不符合filter的，handle也收不到
                    if(result==PortBasic::RecvSuccess||result==PortBasic::NotListend)
                    {
                        for(auto& handle:RecvHandleMap)
                        {
                            auto ptr=static_cast<MultiListenPort*>(handle.first);
                            ptr->recvDataMessage(mess,name);
                        }
                    }
                }
            }
        }
            break;

        case Proto_IOControl: //IO模块数据
            if(mess->at(1)&0x80)  //端口配置数据
            {
                ListenAndSendPort p=nullptr;
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter==userPortMap.end())
                        break;
                    p=iter->second.second;
                }
                p->recieveCommanAnswer(mess);
            }
            else
            {
                PortBasic::RecvResult result{PortBasic::RecvSuccess};
                std::shared_lock<std::shared_mutex> lock(portMutex);
                auto iter=userPortMap.find(name);
                if(iter!=userPortMap.end())
                {
                    auto ptr=std::static_pointer_cast<IOPort>(iter->second.second);
                    result=ptr->recvDataMessage(mess,name);
                }
                //当端口设置了filter时，不符合filter的，handle也收不到
                if(result==PortBasic::RecvSuccess||result==PortBasic::NotListend)
                {
                    for(auto& handle:RecvHandleMap)
                    {
                        auto ptr=static_cast<MultiListenPort*>(handle.first);
                        ptr->recvDataMessage(mess,name);
                    }
                }

            }

            break;
        case Proto_A2B:
            if(mess->at(1)&0x80)  //端口配置数据
            {
                ListenAndSendPort p=nullptr;
                {
                    std::shared_lock<std::shared_mutex> lock(portMutex);
                    auto iter=userPortMap.find(name);
                    if(iter==userPortMap.end())
                        break;
                    p=iter->second.second;
                }
                p->recieveCommanAnswer(mess);
            }
            else
            {
                PortBasic::RecvResult result{PortBasic::RecvSuccess};
                std::shared_lock<std::shared_mutex> lock(portMutex);
                auto iter=userPortMap.find(name);
                if(iter!=userPortMap.end())
                {
                    auto ptr=std::static_pointer_cast<IOPort>(iter->second.second);
                    result=ptr->recvDataMessage(mess,name);
                }
                //当端口设置了filter时，不符合filter的，handle也收不到
                if(result==PortBasic::RecvSuccess||result==PortBasic::NotListend)
                {
                    for(auto& handle:RecvHandleMap)
                    {
                        auto ptr=static_cast<MultiListenPort*>(handle.first);
                        ptr->recvDataMessage(mess,name);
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
  auto ret=CommInstance->getPortOption(port,portinfo);
  if(ret)
      return ret;
  if(buffernum>5000)
        buffernum=5000;
  else
        if(buffernum<1)
            buffernum=1;
  try{
        ListenAndSendPort ptr(CreatPort(port,portinfo,buffernum));
        std::unique_lock<std::shared_mutex> lock(portMutex);
        userPortMap[port]=std::make_pair(portinfo->protocol,ptr);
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
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      p=openedPort.second;
  }
  p->setBusLoadCallBack(func);
  return SUCCESS;
}

int UserManager::readCurrentBusLoad(const std::string & port, c_uint16_t *percent, c_uint64_t *time)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      p=openedPort.second;
  }
  p->readBusLoad(time,percent);
  return SUCCESS;
}

int UserManager::getDiinputData(const string & name)
{
    std::shared_lock<std::shared_mutex>lock(DIInputMutex);
    return DIInputMap[name];
}

int UserManager::readCanErrors(const std::string& port,c_uint8_t* rxnum,c_uint8_t* txnum,c_uint32_t* lost,c_uint64_t* time)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(Proto_CAN!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  p->readBusError(time,rxnum,txnum,lost);
  return SUCCESS;
}

int UserManager::setRecvErrCallback(const std::string & port,DeBusProtocol_T prtc, BUS_ERROR_FUNCTION_OBJ obj)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(prtc&&prtc!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  p->setBusEffCallBack(obj);
  return SUCCESS;
}

int UserManager::clearRecvErrCallback(const std::string & port)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      p=openedPort.second;
  }
  p->setBusEffCallBack(nullptr);
  return SUCCESS;
}

int UserManager::creatRecvHandel(C_HANDLE *h, uint16_t maxbuffer)
{
  if(RecvHandleMap.size()>MAX_HANDLE_NUM)
    return ERR_TOO_MANY_HANDLE_CREATED;

  PortBasic* handle=new MultiListenPort(maxbuffer);
  {
    RecvHandleMap.insert(std::make_pair(handle,ShPortBasic(handle)));
  }
  *h=handle;
  return SUCCESS;
}

void UserManager::removeRecvHandle(C_HANDLE handle)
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

int UserManager::addListenPort(C_HANDLE handel, const std::string &portname)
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
  auto ret=CommInstance->getPortOption(portname, portinfo);
  if(ret)
        return ret;
  us->addListenPort(portname);
  return SUCCESS;
}

int UserManager::removeListenPort(C_HANDLE handle, const std::string &portname)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->removeListenPort(portname);
  return SUCCESS;
}

int UserManager::setHandleMessageFilter(C_HANDLE hanle, DeBusProtocol p, const tagMessageFilter *filter)
{
  auto us=static_cast<PortBasic*>(hanle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->addMessageFilter(p,filter);
  return SUCCESS;
}

int UserManager::getHandleMessageFilter(C_HANDLE handle, DeBusProtocol p, tagMessageFilter *filter)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->getMessageFilter(p,filter);
  return SUCCESS;
}

int UserManager::clearHandleMessageFilter(C_HANDLE handel)
{
  auto us=static_cast<PortBasic*>(handel);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->clearFilter();
  return SUCCESS;
}

int UserManager::clearHandleRxBuffer(C_HANDLE handel)
{
  auto us=static_cast<PortBasic*>(handel);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->clearRxBuffer();
  return SUCCESS;
}

int UserManager::setHandleRxCallBack(C_HANDLE handle, RECV_FUNCITON_OBJECT fobj)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->setRecvCallBack(fobj);
  return SUCCESS;
}

int UserManager::clearHandleRxCallBack(C_HANDLE handle)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->setRecvCallBack(nullptr);
  return SUCCESS;
}

int UserManager::getHandleRxMsgNum(C_HANDLE handle, c_uint32_t * num)
{
    auto us=static_cast<PortBasic*>(handle);
    auto iter=RecvHandleMap.find(us);
    if(iter==RecvHandleMap.end())
        return ERR_INVALID_HANDLE;
    *num=us->getMsgNum();
    return SUCCESS;
}

int UserManager::readMessage(C_HANDLE handle, RxDataMessage *message, c_uint32_t *realread, int maxtime)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  return us->readDataMessages(message,realread,std::chrono::milliseconds(maxtime));
}

int UserManager::readMessageBlocked(C_HANDLE handle, RxDataMessage *message, c_uint32_t *realread, int maxtime)
{
    auto us=static_cast<PortBasic*>(handle);
    auto iter=RecvHandleMap.find(us);
    if(iter==RecvHandleMap.end())
        return ERR_INVALID_HANDLE;
    return us->readDataMessagesBlocked(message,realread,std::chrono::milliseconds(maxtime));
}

int UserManager::readMessage(C_HANDLE handle, PRxMsgVec &vec, c_uint32_t *realread, int maxtime)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  return us->readDataMessages(vec,realread,std::chrono::milliseconds(maxtime));
}

int UserManager::readMessageBlocked(C_HANDLE handle, PRxMsgVec &vec, c_uint32_t *realread, int maxtime)
{
    auto us=static_cast<PortBasic*>(handle);
    auto iter=RecvHandleMap.find(us);
    if(iter==RecvHandleMap.end())
        return ERR_INVALID_HANDLE;
    return us->readDataMessagesBlocked(vec,realread,std::chrono::milliseconds(maxtime));
}

int UserManager::setHandleRecvBusLoadCallback(C_HANDLE handle, BUSLOAD_FUNCTION_OBJ obj)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->setBusLoadCallBack(obj);
  return SUCCESS;
}

int UserManager::clearHandleRecvBusLoadCallback(C_HANDLE handle)
{
  auto us=static_cast<PortBasic*>(handle);
  auto iter=RecvHandleMap.find(us);
  if(iter==RecvHandleMap.end())
      return ERR_INVALID_HANDLE;
  us->setBusLoadCallBack(nullptr);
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

int UserManager::setDoCanRecvCallBack(const std::string & port, DIAGDATA_FUNCTION_OBJ func)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(Proto_CAN!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  auto can=static_pointer_cast<CanPort>(p);
  can->setDoCanRecvFunc(func);
  return SUCCESS;
}

int UserManager::clearDoCanRecvCallBack(const std::string & port)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(Proto_CAN!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  auto can=static_pointer_cast<CanPort>(p);
  can->clearDoCanRecvFunc();
  return SUCCESS;
}

int UserManager::setDoLinRecvCallBack(const std::string & port, DIAGDATA_FUNCTION_OBJ func)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(Proto_LIN!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  auto lin=static_pointer_cast<LinPort>(p);
  lin->setDoLinRecvFunction(func);
  return SUCCESS;
}

int UserManager::clearDoLinRecvCallBack(const string & port)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(Proto_LIN!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  auto lin=static_pointer_cast<LinPort>(p);
  lin->clearDoLinRecvFunction();
  return SUCCESS;
}

void UserManager::setLastErrorCode(const uByteArray &code)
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

int UserManager::packDataMessage(const std::string & port, TxDataMessage *msg, std::vector<c_uint8_t> &ret)
{
    if(!msg)
        return ERR_FUNCTION_WRONG_PARAMIT;

    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(port);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        p=openedPort.second;
    }
    p->packDataFrame(msg,ret);
    return SUCCESS;
}

void UserManager::packCanDataMsg(int chnNum, const TxDataMessage *msg, std::vector<c_uint8_t> &ret)
{
  ret.push_back(0xa0);
  char instance=0x40+ chnNum;
  ret.emplace_back(instance);
  ret.emplace_back(msg->option.CanOption.option);
  uByteArray id;
  changeEndian(msg->m_Id.canId,id);
  ret.insert(ret.end(),id.begin(),id.end());
  ret.insert(ret.end(),msg->data,msg->data+msg->dataLen);
}

int UserManager::loadDatabase(const string &chn, const string &path)
{
    if(ChnDatabaseHandleMap.find(chn)!=ChnDatabaseHandleMap.end())
        return DATABASE_ALREADY_LOADED;
    auto& func=dbMngInterface.dbLoadDatabase;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    auto proto=CommInstance->getPortProtocol(chn);

    DatabaseFileHandle h;
    int ret=func(path.c_str(),proto,&h);
    if(ret)
        return ret;
    std::unique_lock lock(DatabaseMapMutex);
    ChnDatabaseHandleMap.insert(std::make_pair(chn,h));
    return ret;
}

int UserManager::loadDatabase(const string &path, c_uint8_t protocl, DatabaseFileHandle *h)
{
    auto& func=dbMngInterface.dbLoadDatabase;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(path.c_str(),protocl,h);
    return ret;
}

int UserManager::unloadDatabase(const string &chn)
{
   std::unique_lock lock(DatabaseMapMutex);
   auto iter= ChnDatabaseHandleMap.find(chn);
   if(iter!=ChnDatabaseHandleMap.end())
   {
       auto handle=iter->second;
       ChnDatabaseHandleMap.erase(iter);
       auto& func=dbMngInterface.dbUnloadDatabase;
       if(!func)
           return GET_DLL_FUNC_ERROR;
       return func(handle);
   }
   return SUCCESS;
}

DatabaseFileHandle UserManager::getDatabaseHandle(const string &chn)
{
    std::shared_lock lock(DatabaseMapMutex);
    auto iter=ChnDatabaseHandleMap.find(chn);
    return iter==ChnDatabaseHandleMap.end()?nullptr:iter->second;
}

int UserManager::GetEcuListInDb(const char *chnName, char *ecuName, c_uint16_t length)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbGetDatabaseEcuList;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,ecuName,length);
    return ret;
}

int UserManager::GetDbHandle(const char *chnName, PDatabase *handle, int *handleType)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbGetFilePtr;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,handle,handleType);
    return ret;
}

int UserManager::setSigRawValueToDb(const char *chnName, const char *frameName, const char *signalName, c_int64_t rawValue)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbSetSignalRawValueInDb;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,frameName,signalName,rawValue);
    return ret;
}

int UserManager::dbSetSignalPhyValueInDb(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbSetSignalPhyValueInDb;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,frameName,signalName,phyNalue);
    return ret;
}

int UserManager::dbGetSignalRawValueInDb(const char *chnName, const char *frameName, const char *signalName, c_uint64_t *rawValue)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbGetSignalRawValueInDb;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,frameName,signalName,rawValue);
    return ret;
}

int UserManager::dbGetSignalPhyValueInDb(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbGetSignalPhyValueInDb;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,frameName,signalName,phyValue);
    return ret;
}

int UserManager::dbCalcSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, double *phyValue)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbCalcSignalPhyValueFromRaw;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,frameName,signalName,rawData,dataLen,phyValue);
    return ret;
}

int UserManager::dbCalcSignalRawValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, c_uint64_t *rawValue)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbCalcSignalRawValueFromRaw;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,frameName,signalName,rawData,dataLen,rawValue);
    return ret;
}

int UserManager::dbSetSignalPhyValueToFrameRaw(const char *chnName, c_uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbSetSignalPhyValueToFrameRaw;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,rawData,dataLen,frameName,signalName,phyValue);
    return ret;
}

int UserManager::dbSetSignalRawValueToFrameRaw(const char *chnName, c_uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t rawValue)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbSetSignalRawValueToFrameRaw;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,rawData,dataLen,frameName,signalName,rawValue);
    return ret;
}

int UserManager::dbGetAllSignalNames(const char *chnName, char msgsName[][120], int *number)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbGetAllSignalNames;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,msgsName,number);
    return ret;
}

int UserManager::dbGetAllFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number, bool isOutput)
{
    auto h=getDatabaseHandle(chnName);
    typedef int(*FUNC)(DatabaseFileHandle, const char *ecuName, char msgsName[][120], int *number,bool);
    auto& func=dbMngInterface.dbGetAllFrameNamesInEcu;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,ecuName,msgsName,number,isOutput);
    return ret;
}

int UserManager::dbGetAllFrameNamesInDb(const char *chnName, char msgsName[][120], int *number)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbGetAllFrameNamesInDb;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,msgsName,number);
    return ret;
}

int UserManager::dbGetSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbGetSignalsInFrame;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,frameName,signalNames,length);
    return ret;
}

int UserManager::dbMakeMsgByName(const char *chnName, const char *frameName, MessageID &id, uByteArray &data)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.dbMakeMsgByName;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,frameName,id,data);
    return ret;
}

int UserManager::calcMsgNameById(const char *chnName,int cyclecount ,MessageID &id, string &msgName)
{
    auto h=getDatabaseHandle(chnName);
    auto& func=dbMngInterface.calcMsgNameById;
    if(!func)
        return GET_DLL_FUNC_ERROR;
    int ret=func(h,cyclecount,id,msgName);
    return ret;
}




int UserManager::requestFrMsgIndex(const std::string & port, const MessageID &id, int& index)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(port);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        if(Proto_FLEXRAY!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        p=openedPort.second;
    }
    auto fr=static_pointer_cast<FlexrayPort>(p);
    index=fr->requestMsgIndex(id);
    return SUCCESS;
}

int UserManager::getFrMsgIndex(const std::string & port, const MessageID &id, int &index)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(port);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        if(Proto_FLEXRAY!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        p=openedPort.second;
    }
    auto fr=static_pointer_cast<FlexrayPort>(p);
    index=fr->getMsgIndex(id);
    return SUCCESS;

}

int UserManager::removeFrMsgIndex(const string & port, const MessageID &id)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(port);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        if(Proto_FLEXRAY!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        p=openedPort.second;
    }
    auto fr=static_pointer_cast<FlexrayPort>(p);
    fr->removeMsgIndex(id);
    return SUCCESS;
}


void* UserManager::getDatabaseFuncAddr(const char *name)
{
    if(!WizbusDbMngHandle)
    {
        return nullptr;
    }
    return gdl_GetProc(WizbusDbMngHandle,name);
}

MODULE_HANDLE UserManager::getBinLogHandle()
{
    if(!binLogHandle)
    {
        if(thisDllRunPath.empty())
        {
#ifdef _WIN32  // Windows平台
            thisDllRunPath=GetDynamicLibraryPathW();
#elif __linux__
            thisDllRunPath=GetDynamicLibraryPath();
#endif
        }
        //设置动态库搜索路径
#ifdef _WIN32  // Windows平台
        SetDllDirectoryW(thisDllRunPath.c_str());
        std::wstring binLogFilepath=thisDllRunPath+L"\\binlog.dll";
        std::wcout<<"dll path:"<<binLogFilepath<<std::endl;
#elif __linux__
        std::string binLogFilepath=thisDllRunPath+"/libbinlog.so";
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

bool UserManager::calcFrameName(const string &chnName, int op, MessageID & id, string &msgName)
{
    return calcMsgNameById(chnName.c_str(),op,id,msgName);
}

void UserManager::setCalcCanE2eCallback(const string &name, CalcCanE2eCallbackFuncObj obj)
{
    std::unique_lock<std::shared_mutex> lock(CalcCanE2EFunctionMutex);
    CalcCanE2eFuncMap.emplace(std::make_pair(name,obj));
}

CalcCanE2eCallbackFuncObj UserManager::getCalcCanE2eCallback(const string &name)
{
    std::shared_lock<std::shared_mutex> lock(CalcCanE2EFunctionMutex);
    auto iter=CalcCanE2eFuncMap.find(name);
    if(iter==CalcCanE2eFuncMap.end())
        return nullptr;
    return iter->second;
}

int UserManager::startAutoTesterPresent(const string &name, c_uint8_t option, c_uint32_t cycle, DIAGRESPCALLBack respCallback)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(name);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        p=openedPort.second;
    }
    DEAL_UDS_RESP_FUNC f=nullptr;
    if(respCallback)
    {
        f=[respCallback](int ret,const uByteArray& rest){
            respCallback(rest.data(),rest.size(),ret);
        };
    }
    return p->startAutoTesterPresent(option,cycle,f);
}

int UserManager::stopAutoTesterPresent(const string &name)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(name);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        p=openedPort.second;
    }
    return p->stopAutoTestPresent();
}


void UserManager::setEthStatisticDataCb(const string &devName, EthDataStatisticCbObj obj)
{
    std::shared_lock<std::shared_mutex> lock(CPortStatisticMutex);
    if(!obj)
        EthCPortStatisticCbMap.erase(devName);
    else
        EthCPortStatisticCbMap[devName]=obj;
}

int UserManager::readEthStatisticData(const string &devName, EthStaticsticData *stdata,TIMESTAMP* time)
{
    std::shared_lock<std::shared_mutex> lock(CPortStatisticMutex);
    auto iter=EthDevCPortStatisticData.find(devName);
    if(iter==EthDevCPortStatisticData.end())
        return NO_MESSAGE_RECIEVED;
    auto& staticdata=iter->second;
    *time=staticdata->time;
    parseDataToPara(*staticdata->data,3,
                    stdata->Recieved.totalRecievePacket,
                    stdata->Recieved.ArpPackets.totalArpPacket,
                    stdata->Recieved.ArpPackets.totalArpReqThisIp,
                    stdata->Recieved.ArpPackets.totalArpReqOtherIp,
                    stdata->Recieved.ArpPackets.totalArpReply,
                    stdata->Recieved.Ipv4Packets.totalIpv4Packet,
                    stdata->Recieved.Ipv4Packets.totalIpv4UnicastPacket,
                    stdata->Recieved.Ipv4Packets.totalIpv4MulticastPacket,
                    stdata->Recieved.Ipv4Packets.totalIpv4BroadcastPacket,
                    stdata->Recieved.Ipv6Packets.totalIpv6Packet,
                    stdata->Recieved.Ipv6Packets.totalNeighborAdvertisment,
                    stdata->Recieved.Ipv6Packets.totalNeighborSolisitation,
                    stdata->Recieved.Ipv6Packets.totalIpv6UnicastPacket,
                    stdata->Recieved.Ipv6Packets.totalIpv6MulticastPacket,
                    stdata->Sended.totalSendPacket,
                    stdata->Sended.ArpPackets.totalSendArpPacket,
                    stdata->Sended.ArpPackets.totalSendArpReqPacket,
                    stdata->Sended.ArpPackets.totalSendArpReplyPacket,
                    stdata->Sended.Ipv4Packets.totalIpv4Packet,
                    stdata->Sended.Ipv4Packets.totalIpv4UnicastPacket,
                    stdata->Sended.Ipv4Packets.totalIpv4MulticastPacket,
                    stdata->Sended.Ipv4Packets.totalIpv4BroadcastPacket,
                    stdata->Sended.Ipv6Packets.totalIpv6Packet,
                    stdata->Sended.Ipv6Packets.totalNeighborAdvertisment,
                    stdata->Sended.Ipv6Packets.totalNeighborSolisitation,
                    stdata->Sended.Ipv6Packets.totalIpv6UnicastPacket,
                    stdata->Sended.Ipv6Packets.totalIpv6MulticastPacket,

                    //新增
                    stdata->Other.totalUnknownProtocolPacket,
                    stdata->Other.registerValue,
                    stdata->Other.registerCode,
                    stdata->Other.ethErrorPacket,
                    stdata->Other.ethErrorCode,
                    stdata->Other.arpErrorPacket,
                    stdata->Other.arpErrorCode,
                    stdata->Other.ipv4ErrorPacket,
                    stdata->Other.ipv4ErrorCode,
                    stdata->Other.ipv6ErrorPacket,
                    stdata->Other.ipv6ErrorCode
                    );
    return SUCCESS;
}

int UserManager::setEthVPortStatisticDataCb(const string &portname, EthDataStatisticCbObj obj)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(portname);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        p=openedPort.second;
    }
    p->setBusStatisticCallBack(obj);
    return SUCCESS;
}

int UserManager::readEthVPortStatisticData(const string &portname, EthStaticsticData *data,TIMESTAMP* tm)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(portname);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        p=openedPort.second;
    }
    return p->readBusStatistic(tm,data);
}


enum VKeyGenResultEx
{
    KGRE_Ok = 0,
    KGRE_BufferToSmall = 1,
    KGRE_SecurityLevelInvalid = 2,
    KGRE_VariantInvalid = 3,
    KGRE_UnspecifiedError = 4,


    KGRE_GET_SEED_FROM_MAP_FAIL = 5,
    KGRE_FUNCTION_NOTFOUND = 6,
    KGRE_FUNCTION_NOTFOUND_AND_EXEC32_FAIL = 7
};

struct tagCalSeedInfo
{
    uint32_t iSeedArrSize;
    uint8_t seed[64];
    uint32_t iSecurityLevel;
    char ipVariant[128];
    char iOpt[128];  //mahg新增加的
    char dllPath[512];
    char reserved[1024]; //mahg新增加的，以防以后有新函数的新参数需增加
};

struct tagCalKeyResult
{
    VKeyGenResultEx calRet;
    uint32_t realkeySize;
    uint8_t key[64];
};

typedef DebusLibFuncExec::StlFunction<VKeyGenResultEx,const uint8_t*,unsigned int,const unsigned int,
                 const char*,uint8_t*,unsigned int,unsigned int&> dllFuncEx;

typedef DebusLibFuncExec::StlFunction<int,const uint8_t*,unsigned int,const unsigned int,
                                      const char*,const char*,uint8_t*,unsigned int,unsigned int&> dllFuncExOpt;

typedef DebusLibFuncExec::StlFunction<uint8_t/*返回值：生成的密钥字节数*/,const uint8_t*,int/*种子长度*/,
                 uint8_t*,int/*密钥缓存区长度*/> dllFunc;

#ifdef _WIN32  // Windows平台
#define pclose _pclose
int exec(const WCHAR* cmd,std::string& result) {
    /// @date: 2026.01.27 change by mahg
    /// @brief:通过_wpopen会弹出一个命令行窗口，改为API创建
    // FILE* pipe = _wpopen(cmd, L"r");
    // if (!pipe)
    //     return -1;
    // char buffer[128];
    // while (fgets(buffer, sizeof(buffer), pipe)) {
    //     result += buffer;
    // }
    // pclose(pipe);
    // return 0;
    // 1. 创建匿名管道（用于读取外部程序的输出）
    HANDLE hReadPipe, hWritePipe;
    SECURITY_ATTRIBUTES sa = {0};
    sa.nLength = sizeof(SECURITY_ATTRIBUTES);
    sa.bInheritHandle = TRUE; // 允许子进程继承句柄
    sa.lpSecurityDescriptor = NULL;

    //管道是单向通信
    if (!CreatePipe(&hReadPipe, &hWritePipe, &sa, 0)) {
        return -1;
    }

    // 2. 设置进程启动参数（核心：隐藏窗口）
    STARTUPINFOW si = {0};
    si.cb = sizeof(STARTUPINFOW);
    si.dwFlags = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES;
    si.wShowWindow = SW_HIDE; // 隐藏窗口（关键参数）

    //把写管道的句柄给子程序
    si.hStdOutput = hWritePipe; // 重定向标准输出到管道
    si.hStdError = hWritePipe;  // 重定向标准错误到管道

    PROCESS_INFORMATION pi = {0};


    // 4. 创建进程（无窗口）
    BOOL ret = CreateProcessW(
        NULL,               // 程序路径（已包含在cmdLine中）
        const_cast<LPWSTR>(cmd),         // 命令行
        NULL,               // 进程安全属性
        NULL,               // 线程安全属性
        TRUE,               // 继承句柄
        CREATE_NO_WINDOW,   // 额外标志：不创建控制台窗口
        NULL,               // 环境变量
        NULL,               // 当前目录
        &si,                // 启动信息
        &pi                 // 进程信息
        );

    if (!ret) {
        CloseHandle(hReadPipe);
        CloseHandle(hWritePipe);
        return -2;
        }

    // 5. 关闭写管道（子进程结束后读取才会终止）
    //我方要关闭写管道的句柄，管道是单向的
    CloseHandle(hWritePipe);

    // 6. 读取外部程序的输出
    char buffer[256] = {0};
    DWORD bytesRead = 0;
    while (ReadFile(hReadPipe, buffer, sizeof(buffer)-1, &bytesRead, NULL) && bytesRead > 0) {
        buffer[bytesRead] = '\0';
        result+=buffer;
        ZeroMemory(buffer, sizeof(buffer));
    }
    // 7. 等待进程结束，释放资源
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    CloseHandle(hReadPipe);

    return 0;
}
#elif __linux__
int exec(const char* cmd,std::string& result) {
    FILE* pipe = popen(cmd, "r");
    if (!pipe) return -1;
    char buffer[128];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }
    pclose(pipe);
    return 0;
}

#endif

std::string vectorToHexString(const std::vector<c_uint8_t>& data) {
    std::stringstream ss;
    // 设置 16 进制输出、填充字符为 '0'、每个字节输出两位
    ss << std::hex << std::setfill('0');
    for (unsigned char c : data) { // 用 unsigned char 避免符号位问题
        ss << std::setw(2) << static_cast<int>(c);
    }
    return ss.str();
}

bool UserManager::sendSeedCakKey32(const tagCalSeedInfo &seed, tagCalKeyResult &key)
{
        if(thisDllRunPath.empty())
        {
#ifdef _WIN32  // Windows平台
            thisDllRunPath=GetDynamicLibraryPathW();
#elif __linux__
            thisDllRunPath=GetDynamicLibraryPath();
#endif
        }
        //设置动态库搜索路径
#ifdef _WIN32  // Windows平台
        SetDllDirectoryW(thisDllRunPath.c_str());
        std::wstring exe32path=thisDllRunPath+L"\\exe32\\CalKeyFromSeed32.exe";
        std::wcout<<"exe32path:"<<exe32path<<std::endl;
#elif __linux__
        std::string exe32path=thisDllRunPath+"/exe32/CalKeyFromSeed32";
        std::cout<<"dll path:"<<exe32path<<std::endl;
#endif

    //参数通过运行参数传入
    uByteArray paramit=uByteArray((c_uint8_t*)&seed,(c_uint8_t*)&seed+sizeof(tagCalSeedInfo));
    auto hexArr=vectorToHexString(paramit);
#ifdef _WIN32
    wstring whexarr(hexArr.begin(),hexArr.end());
    exe32path += L" ";
    exe32path+=whexarr;
#else
    string whexarr(hexArr.begin(),hexArr.end());
    exe32path += " ";
    exe32path+=whexarr;
#endif
    string exeCout;
    bool ret=false;
    if(exec(exe32path.c_str(),exeCout)==0)
    {
        uByteArray arr=DeBusDevice::utils::hexString2Vector(exeCout);
        memcpy(&key,arr.data(),sizeof(tagCalKeyResult));
        ret=true;
    }
    return ret;
}

void UserManager::loadDbMngDll()
{
#ifdef _WIN32  // Windows平台
    thisDllRunPath=GetDynamicLibraryPathW();
#elif __linux__
    thisDllRunPath=GetDynamicLibraryPath();
#endif

//设置动态库搜索路径
#ifdef _WIN32  // Windows平台
    SetDllDirectoryW(thisDllRunPath.c_str());
    std::wstring LibPath=thisDllRunPath+L"\\DeBusDbManager.dll";
#elif __linux__
    std::string LibPath=thisDllRunPath+"/DeBusDbManager.so";
    std::cout<<"so path:"<<LibPath<<std::endl;
#endif

    WizbusDbMngHandle=gdl_Open(LibPath);
    if(!WizbusDbMngHandle)
    {
#ifdef __linux__
        std::cerr<<"load dl error:"<<dlerror()<<std::endl;
#endif
        return;
    }
    dbMngInterface.dbLoadDatabase=(DbMngInterface::DBLoadDatabase)getDatabaseFuncAddr("dbLoadDatabase");
    dbMngInterface.dbUnloadDatabase=(DbMngInterface::DBUnLoadDatabase)getDatabaseFuncAddr("dbUnloadDatabase");
    dbMngInterface.dbGetDatabaseEcuList=(DbMngInterface::DBGetDatabaseEcuList)getDatabaseFuncAddr("dbGetDatabaseEcuList");
    dbMngInterface.dbGetFilePtr=(DbMngInterface::DBGetFilePtr)getDatabaseFuncAddr("dbGetFilePtr");
    dbMngInterface.dbSetSignalRawValueInDb=(DbMngInterface::DBSetSignalRawValueInDb)getDatabaseFuncAddr("dbSetSignalRawValueInDb");
    dbMngInterface.dbSetSignalPhyValueInDb=(DbMngInterface::DBSetSignalPhyValueInDb)getDatabaseFuncAddr("dbSetSignalPhyValueInDb");
    dbMngInterface.dbGetSignalRawValueInDb=(DbMngInterface::DBGetSignalRawValueInDb)getDatabaseFuncAddr("dbGetSignalRawValueInDb");
    dbMngInterface.dbGetSignalPhyValueInDb=(DbMngInterface::DBGetSignalPhyValueInDb)getDatabaseFuncAddr("dbGetSignalPhyValueInDb");
    dbMngInterface.dbCalcSignalPhyValueFromRaw=(DbMngInterface::DBCalcSignalPhyValueFromRaw)getDatabaseFuncAddr("dbCalcSignalPhyValueFromRaw");
    dbMngInterface.dbCalcSignalRawValueFromRaw=(DbMngInterface::DBCalcSignalRawValueFromRaw)getDatabaseFuncAddr("dbCalcSignalRawValueFromRaw");
    dbMngInterface.dbSetSignalPhyValueToFrameRaw=(DbMngInterface::DBSetSignalPhyValueToFrameRaw)getDatabaseFuncAddr("dbSetSignalPhyValueToFrameRaw");
    dbMngInterface.dbSetSignalRawValueToFrameRaw=(DbMngInterface::DBSetSignalRawValueToFrameRaw)getDatabaseFuncAddr("dbSetSignalRawValueToFrameRaw");
    dbMngInterface.dbGetAllSignalNames=(DbMngInterface::DBGetAllSignalNames)getDatabaseFuncAddr("dbGetAllSignalNames");
    dbMngInterface.dbGetAllFrameNamesInEcu=(DbMngInterface::DBGetAllFrameNamesInEcu)getDatabaseFuncAddr("dbGetAllFrameNamesInEcu");
    dbMngInterface.dbGetAllFrameNamesInDb=(DbMngInterface::DBGetAllFrameNamesInDb)getDatabaseFuncAddr("dbGetAllFrameNamesInDb");
    dbMngInterface.dbGetSignalsInFrame=(DbMngInterface::DBGetSignalsInFrame)getDatabaseFuncAddr("dbGetSignalsInFrame");
    dbMngInterface.dbMakeMsgByName=(DbMngInterface::DBMakeMsgByName)getDatabaseFuncAddr("dbMakeMsgByName");
    dbMngInterface.calcMsgNameById=(DbMngInterface::DBcalcMsgNameById)getDatabaseFuncAddr("calcMsgNameById");
}

int UserManager::generateUDSkeyFromSeed(const string &dllPath, const uByteArray &seed, uint32_t acctype, const string& variant, const string &optData, int& dllRret, uByteArray &retKey)
{

    DebusLibFuncExec::LibraryLoader libloader(dllPath);
    if(libloader.isLibAvaliable())
    {
        const char*  funName="GenerateKeyEx";
        dllFuncEx funcex(funName,libloader);
        if(funcex.adress())
        {
            uByteArray keyData(64, 0); //assume the size of the key equals size of seed
            unsigned int oActualKeyArraySize = 0;
            VKeyGenResultEx ret = funcex(reinterpret_cast<const unsigned char*>(seed.data()),seed.size(),acctype,variant.c_str(), (unsigned char*)keyData.data(), keyData.size(), oActualKeyArraySize);
            dllRret=ret;
            keyData.resize(oActualKeyArraySize);
            retKey.swap(keyData);
            return SUCCESS;
        }

        const char* funcName="GenerateKey";
        dllFunc func(funcName,libloader);
        if(func.adress())
        {
            uByteArray key(64,0);
            int calret=func(seed.data(),seed.size(),
                              key.data(),key.size());
            if(calret>0)
            {
                key.resize(calret);
                retKey.swap(key);

            }
            else
            {
                retKey.clear();
                return   CAL_UDSKey_FAIL;
            }
        }
        const char*  funNameExOpt="GenerateKeyExOpt";
        dllFuncExOpt funcExOpt(funNameExOpt,libloader);
        if(funcExOpt.adress())
        {
            uByteArray keyData(64, 0); //assume the size of the key equals size of seed
            unsigned int oActualKeyArraySize = 0;
            auto start = high_resolution_clock::now();
            int ret = funcExOpt(reinterpret_cast<const unsigned char*>(seed.data()),seed.size(),acctype,variant.c_str(),optData.c_str(), (unsigned char*)keyData.data(), keyData.size(), oActualKeyArraySize);
            dllRret=ret;
            keyData.resize(oActualKeyArraySize);
            retKey.swap(keyData);
            auto end = high_resolution_clock::now();
            auto dur = duration_cast<microseconds>(end - start);

            auto sec = duration_cast<seconds>(dur);
            auto ms = duration_cast<milliseconds>(dur - sec);

            cout << sec.count() << "S "
                 << setw(3) << setfill('0') << ms.count() << "MS" << endl;
            return SUCCESS;
            return SUCCESS;
        }
        return GET_DLL_FUNC_ERROR;
    }
    else //2个函数都没找到，可能是和当前架构不同的动态库
    {
        tagCalSeedInfo info;
        memset(&info,0,sizeof(tagCalSeedInfo));
        info.iSeedArrSize=seed.size();
        memcpy(info.seed,seed.data(),seed.size());
        strncpy(info.ipVariant,variant.c_str(),128);
        strncpy(info.iOpt,optData.c_str(),128);
        info.iSecurityLevel=acctype;
        strncpy(info.dllPath,dllPath.c_str(),512);
        tagCalKeyResult key;
        if(sendSeedCakKey32(info,key))
        {
            dllRret=key.calRet;
            if(key.calRet==KGRE_Ok)
            {
                retKey.clear();
                retKey.insert(retKey.end(),(uint8_t*)key.key,(uint8_t*)key.key+key.realkeySize);
                return SUCCESS;
            }
            else
                return CAL_UDSKey_Exe32_FAIL;
        }
        dllRret=KGRE_FUNCTION_NOTFOUND_AND_EXEC32_FAIL;
        return OPEN_UDSKey_Exe32_FAIL;
    }
}

int UserManager::getOpenedPort(const string &portname, DeBusProtocol_T prtc, ListenAndSendPort &result)
{
    std::shared_lock<std::shared_mutex> lock(portMutex);
    auto iter=userPortMap.find(portname);
    if(iter==userPortMap.end())
        return PORT_NOT_OPEN;
    OpenedPort& openedPort= iter->second;
    if(prtc&&prtc!=openedPort.first)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    result=openedPort.second;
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

int UserManager::setEnablePolling(const std::string &port,DeBusProtocol_T prot ,bool enalbe)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(prot&&prot!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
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

DeBusProtocol_T UserManager::getPortProtol(const string &port)
{
    return CommInstance->getPortProtocol(port);
}

int UserManager::addmessageFilter(const std::string &port,DeBusProtocol_T prot, const tagMessageFilter * filter)
{
  OpenedPort openedPort;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(port);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      openedPort=iter->second;
      if(prot&&prot!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
  }
  openedPort.second->addMessageFilter(openedPort.first,filter);
  return SUCCESS;
}

int UserManager::getmessageFilter(const std::string &port,DeBusProtocol_T prot, tagMessageFilter * filter)
{
    OpenedPort openedPort;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(port);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        openedPort=iter->second;
        if(prot&&prot!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    }
  bool ret=openedPort.second->getMessageFilter(openedPort.first,filter);
  return ret?SUCCESS:ERR_PARA_NOT_CONFIGURED;
}

int UserManager::clearMessageFilter(const std::string &name,DeBusProtocol_T prtc)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(name);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(prtc&&prtc!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  p->clearFilter();
  return SUCCESS;
}


int UserManager::setRxMessageCallBack(const std::string &name, DeBusProtocol_T prtc, RECV_FUNCITON_OBJECT obj)
{
    ListenAndSendPort p=nullptr;
    {

        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(name);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        if(prtc&&prtc!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        p=openedPort.second;
    }
    p->setRecvCallBack(obj);
    return SUCCESS;
}

int UserManager::clearRxMessageCallBack(const std::string &name,DeBusProtocol_T prtc)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(name);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(prtc&&prtc!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  p->setRecvCallBack(nullptr);
  return  SUCCESS;
}

int UserManager::clearRxMessageBuffer(const std::string &name,DeBusProtocol_T prtc)
{
  ListenAndSendPort p=nullptr;
  {
      std::shared_lock<std::shared_mutex> lock(portMutex);
      auto iter=userPortMap.find(name);
      if(iter==userPortMap.end())
          return PORT_NOT_OPEN;
      OpenedPort& openedPort= iter->second;
      if(prtc&&prtc!=openedPort.first)
          return ERR_OPERATE_NOT_MATCH_PROTOCOL;
      p=openedPort.second;
  }
  p->clearRxBuffer();
  return SUCCESS;
}

int UserManager::clearDiagRespBuffer(const string &portname, DeBusProtocol_T prtc)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(portname);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        if(prtc&&prtc!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        p=openedPort.second;
    }
    p->clearDiagRespBuffer();
    return SUCCESS;
}

int UserManager::getRxMsgNum(const std::string &portname, c_uint32_t *number)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(portname);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        p=openedPort.second;
    }
    *number=p->getMsgNum();
    return SUCCESS;
}

int UserManager::sendChnSetCommandWaitAnswer(const std::string &portname, DeBusProtocol_T prtc,const uByteArray &command, bool isDiagnose, uByteArray &answer, uint32_t maxwaittime)
{
    ListenAndSendPort p=nullptr;
    {
        std::shared_lock<std::shared_mutex> lock(portMutex);
        auto iter=userPortMap.find(portname);
        if(iter==userPortMap.end())
            return PORT_NOT_OPEN;
        OpenedPort& openedPort= iter->second;
        if(prtc&&prtc!=openedPort.first)
            return ERR_OPERATE_NOT_MATCH_PROTOCOL;
        p=openedPort.second;
    }
    uByteArray mans;
    int result=p->sendCommandWaitAnswer(command,isDiagnose,mans,maxwaittime);
    if(!result)
    {
        answer.swap(mans);
    }
    return result;
}

int UserManager::sendDevSettingCommand(const string &name, const uByteArray &command)
{
  auto key=CommInstance->getDeviceKey(name);
  SPData data=std::make_shared<uByteArray>(0);
  packSendDeviceCmd(key,command,*data);
  return CommInstance->addDataToTxList(data);
}

int UserManager::sendDevSettingCommandWaitAnswer(const string &nm, const uByteArray &command, uByteArray &answer, uint32_t maxwaittime)
{
  auto key=CommInstance->getDeviceKey(nm);
  SPData data=std::make_shared<uByteArray>(0);
  packSendDeviceCmd(key,command,*data);
  int txret=CommInstance->addDataToTxList(data);
  if(txret)
        return txret;
  uByteArray head(command.begin(),command.begin()+3);  //配置命令左边3字节发送和返回相同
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
  loadDbMngDll();
}

void UserManager::recvDeviceResponse(const string &name, SPData &data, bool isdevname)
{
  if(isdevname)
  {
      std::shared_lock<std::shared_mutex> lock(funcmutex);
      for(auto& func :m_GlobalResponseFunc)
          if(func.second(name,data))
              return;
      /// @date: 2025.10.21 change by mahg
      /// @brief:处理下位机主动上报的一些数据：如IO状态，以太网统计
      analysisUnexpectedData(name,data);
  }
  else
  {
    if(m_GlobalResponseFunc.empty())
        return;
        //从端口找所属的设备
    PortOption option;
    if(CommInstance->getPortOption(name,option))
        return;
    string& devnm=option->portCommPara->devName;
    std::shared_lock<std::shared_mutex> lock(funcmutex);
    for(auto& func :m_GlobalResponseFunc)
        if(func.second(devnm,data))
            return;
  }
}

void UserManager::packSendDeviceCmd(const string &key, const uByteArray &data, uByteArray &ret)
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
          std::shared_lock<std::shared_mutex> lock(DIInputCbMutex);
          auto ptr=DIInputCallBackMap.find(name);
          if(ptr!=DIInputCallBackMap.end())
          {
              ptr->second(data->at(3));
              return;
          }
      }
      {
          std::unique_lock<std::shared_mutex> lock(DIInputMutex);
          DIInputMap[name]=data->at(3);
      }
  }

  //以太网C口统计数据上报
  if(data->at(2)==0x06){
      {
        std::shared_lock<std::shared_mutex> lock(CPortStatisticMutex);
          auto iter=EthCPortStatisticCbMap.find(name);
        if(iter!=EthCPortStatisticCbMap.end()){
            auto stdata=std::make_shared<EthStaticsticData>();
            parseDataToPara(*data,3,
                            stdata->Recieved.totalRecievePacket,
                            stdata->Recieved.ArpPackets.totalArpPacket,
                            stdata->Recieved.ArpPackets.totalArpReqThisIp,
                            stdata->Recieved.ArpPackets.totalArpReqOtherIp,
                            stdata->Recieved.ArpPackets.totalArpReply,
                            stdata->Recieved.Ipv4Packets.totalIpv4Packet,
                            stdata->Recieved.Ipv4Packets.totalIpv4UnicastPacket,
                            stdata->Recieved.Ipv4Packets.totalIpv4MulticastPacket,
                            stdata->Recieved.Ipv4Packets.totalIpv4BroadcastPacket,
                            stdata->Recieved.Ipv6Packets.totalIpv6Packet,
                            stdata->Recieved.Ipv6Packets.totalNeighborAdvertisment,
                            stdata->Recieved.Ipv6Packets.totalNeighborSolisitation,
                            stdata->Recieved.Ipv6Packets.totalIpv6UnicastPacket,
                            stdata->Recieved.Ipv6Packets.totalIpv6MulticastPacket,
                            stdata->Sended.totalSendPacket,
                            stdata->Sended.ArpPackets.totalSendArpPacket,
                            stdata->Sended.ArpPackets.totalSendArpReqPacket,
                            stdata->Sended.ArpPackets.totalSendArpReplyPacket,
                            stdata->Sended.Ipv4Packets.totalIpv4Packet,
                            stdata->Sended.Ipv4Packets.totalIpv4UnicastPacket,
                            stdata->Sended.Ipv4Packets.totalIpv4MulticastPacket,
                            stdata->Sended.Ipv4Packets.totalIpv4BroadcastPacket,
                            stdata->Sended.Ipv6Packets.totalIpv6Packet,
                            stdata->Sended.Ipv6Packets.totalNeighborAdvertisment,
                            stdata->Sended.Ipv6Packets.totalNeighborSolisitation,
                            stdata->Sended.Ipv6Packets.totalIpv6UnicastPacket,
                            stdata->Sended.Ipv6Packets.totalIpv6MulticastPacket,

                            //新增
                            stdata->Other.totalUnknownProtocolPacket,
                            stdata->Other.registerValue,
                            stdata->Other.registerCode,
                            stdata->Other.ethErrorPacket,
                            stdata->Other.ethErrorCode,
                            stdata->Other.arpErrorPacket,
                            stdata->Other.arpErrorCode,
                            stdata->Other.ipv4ErrorPacket,
                            stdata->Other.ipv4ErrorCode,
                            stdata->Other.ipv6ErrorPacket,
                            stdata->Other.ipv6ErrorCode
            );
            iter->second(std::move(stdata));
            return;
        }
      }
      {
        auto dura=std::chrono::system_clock::now().time_since_epoch();
        uint64_t us=std::chrono::duration_cast<std::chrono::microseconds>(dura).count();
        std::unique_lock<std::shared_mutex> lock(CPortStatisticMutex);
        EthDevCPortStatisticData[name]=std::make_shared<StaticsticData>(data,fromMicrosec(us));
      }
  }
}


}//namespace wizbus



