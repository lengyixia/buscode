#include "wizbus_basic.h"
#include "app_version.h"
#include <process.h>
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include "wizbus_error.h"
#include "usermanager.h"
#include "icommunication.h"
#include "factoryglobal.h"

//#define API_DEBUG
using namespace wizbus;


int wbGetAvaliableChns(wb_int8_t *Chns, wb_uint16_t length)
{
    std::list<std::string> list;
    auto ret=CommInstance->getAllPorts(WizbusUNKNOWN,list);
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

int wbOpenChn(const wb_int8_t *portname, wb_uint16_t maxBuffer)
{
    std::string port(portname);
    if(Usermanager->isPortOpen(portname))
        return SUCCESS;
    return Usermanager->OpenPort(port,maxBuffer);
}

int wbCloseChn(const wb_int8_t *chnName)
{
    std::string port(chnName);
    return Usermanager->ClosePort(port);
}

int wbClearRecvFilter(const wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    return Usermanager->clearMessageFilter(port);
}

int wbSendMsg(const wb_int8_t *portname, TxDataMessage* mess)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    return Usermanager->sendMessage(port,mess,false);
}

static void dealMsgRecvCallBakc(FUNCTIONCALLBACK callback,PRxMsg&& msg){
    callback(msg.get());
}

int wbSetMsgRecvCallBack(const wb_int8_t *chnName, FUNCTIONCALLBACK callback)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    RECV_FUNCITON_OBJECT obj=std::bind(dealMsgRecvCallBakc,callback,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,obj);
}

int wbClearMsgRecvCallBack(const wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    return Usermanager->clearRxMessageCallBack(port);
}

int wbGetLibVersion(wb_int8_t *version, wb_uint16_t length)
{
    if(length<strlen(Core::Constants::APP_VERSION_LONG)+1)
        return ERR_NO_ENOUGH_SPACE;

    strncpy(version,Core::Constants::APP_VERSION_LONG,length);
    return SUCCESS;
}

int wbLibExit()
{
    if(CommInstance)
        CommInstance->closeIengineComm();
    Usermanager.reset();
    CommInstance.reset();
   return SUCCESS;
}

int wbClearRecvQueue(const wb_int8_t *portname)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    return Usermanager->clearRxMessageBuffer(port);
}

int wbLibInit()
{
  if(!Usermanager)
    Usermanager=std::make_shared<UserManager>();
  if(!CommInstance)
    CommInstance=std::make_shared<ICommunication>(Usermanager.get());
  return SUCCESS;
}

int wbRecvMsg(const wb_int8_t *portname, RxDataMessage *message, wb_uint16_t *realReadNum, wb_uint32_t maxWaitTime)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
  return Usermanager->readMessage(port,message,realReadNum,maxWaitTime);
}

int wbSetLogLevel(wb_uint8_t level)
{
  return  SUCCESS;
}

int wbSetRecvFilter(const wb_int8_t *portname, const wbMessageFilter *filter)
{
   std::string name(portname);
    if(!Usermanager->isPortOpen(name))
        return PORT_NOT_OPEN;
  return Usermanager->addmessageFilter(name,filter);

}

int wbGetRecvFilter(const wb_int8_t *portname, wbMessageFilter *filter)
{
   std::string name(portname);
    if(!Usermanager->isPortOpen(name))
        return PORT_NOT_OPEN;
   return Usermanager->getmessageFilter(name,filter);
}

int wbCreateRecvHandle(WB_HANDLE *h, wb_uint16_t maxBuffer)
{
   return  Usermanager->creatRecvHandel(h,maxBuffer);
}

int wbDestroyRecvHandle(const WB_HANDLE handle)
{
   Usermanager->removeRecvHandle(handle);
   return SUCCESS;
}

int wbBindChnToHandle(const WB_HANDLE handle, const wb_int8_t *portname)
{
   std::string name(portname);
   return Usermanager->addListenPort(handle,name);
}

int wbUnbindChnFromHandle(const WB_HANDLE handle, const wb_int8_t *portname)
{
   std::string name(portname);
   return Usermanager->removeListenPort(handle,name);

}

int wbBindFilterToHandle(const WB_HANDLE handle, PROTOCOL pt, const wbMessageFilter *filter)
{
   auto p=getBusProtocol(pt);
    if(p==WizbusUNKNOWN)
       return ERR_OPERATE_NOT_MATCH_PROTOCOL;
   return Usermanager->setHandleMessageFilter(handle,p,filter);
}

int wbUnbindFilterFromHandle(const WB_HANDLE handle)
{
   return Usermanager->clearHandleMessageFilter(handle);
}

int wbClearRecvQueueByHandle(const WB_HANDLE handle)
{
   return Usermanager->clearHandleRxBuffer(handle);
}

int wbSetRecvCallBackToHandle(const WB_HANDLE handle,
                            FUNCTIONCALLBACK callback)
{
    auto cb=std::bind(dealMsgRecvCallBakc,callback,std::placeholders::_1);
   return Usermanager->setHandleRxCallBack(handle,cb);
}

int wbClearRecvCallBackFromHandle(const WB_HANDLE handle)
{
   return Usermanager->clearHandleRxCallBack(handle);
}

int wbRecvMsgByHandle(const WB_HANDLE handle,
                        RxDataMessage* message, /*接收消息的数组*/
                        wb_uint16_t *bufferlen, /*接收数组长度*/
                        wb_uint32_t maxWaitTime /*最长等待时间，为0时读取10ms*/
                        )
{
  return Usermanager->readMessage(handle,message,bufferlen,maxWaitTime);
}



int wbGetProtocolByChnName(const wb_int8_t *chnName, wb_uint8_t *protocol)
{
 std::string port(chnName);
 auto porto=CommInstance->getPortProtocol(port);
 if(porto==WizbusProtocol::WizbusUNKNOWN)
        return NO_PORT_FOUND;
 else
 {
        *protocol=getBusFromProtocol(porto);

        return SUCCESS;
 }
}

int wbGetPortCommWithIengine(wb_uint16_t *port, wb_uint8_t *state)
{
 bool mstate=false;
 int ret=CommInstance->getConnectPortState(*port,mstate);
 *state=mstate;
 return ret;
}

int wbSetChnsChangeCallBack(PortInfoCallBack callback)
{
 auto func=std::bind(callback,std::placeholders::_1);
 return CommInstance->setPortInfoChangedCallback(func);
}

int wbClearChnsChangeCallBack()
{
 return CommInstance->clearPortInfoChangedCallback();
}

int setCommWithIengineStateCallBack(CommStateCallBack callback)
{
 auto func=std::bind(callback,std::placeholders::_1);
 return CommInstance->setCommStateCallBack(func);
}

int clearCommWithIengineStateCallBack()
{
 return CommInstance->clearCommStateCallBack();
}

int wbDestroyAllRecvHandle()
{
 Usermanager->clearRecvHandle();
 return SUCCESS;
}

int wbGetLastDeviceErrorCode(wb_uint8_t *errorH, wb_uint8_t *errorL)
{
 wbByteArray DeviceErrorExecCommandCode=Usermanager->getLastDeviceErrorCode();
 if(!DeviceErrorExecCommandCode.empty())
 {
         *errorH= DeviceErrorExecCommandCode.at(0);
         *errorL= DeviceErrorExecCommandCode.at(1);
 }
 return SUCCESS;
}


int wbSetRecvFilterPara(const wb_int8_t *chnName,
                      wb_uint8_t direction,
                      wb_uint8_t filterType,
                      wb_uint8_t filterMode,
                      MessageID *idList,
                      wb_uint32_t idLen,
                      wb_uint8_t protocol)
{
     std::string name(chnName);
    if(!Usermanager->isPortOpen(name))
        return PORT_NOT_OPEN;
     wbMessageFilter filter;
     filter.directionFilter=direction;
     filter.filterType=filterType;
     filter.filterMode=filterMode;
     filter.idList=idList;
     filter.idLeng=idLen;
     filter.protocol=protocol;
     return Usermanager->addmessageFilter(name,&filter);
}

int wbSetFilterParaOfHandle(const WB_HANDLE handle, PROTOCOL pt, wb_uint8_t direction, wb_uint8_t filterType, wb_uint8_t filterMode, MessageID *idList, wb_uint32_t idLen, wb_uint8_t protocol)
{
    auto p=getBusProtocol(pt);
    if(p==WizbusUNKNOWN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
     wbMessageFilter filter;
     filter.directionFilter=direction;
     filter.filterType=filterType;
     filter.filterMode=filterMode;
     filter.idList=idList;
     filter.idLeng=idLen;
     filter.protocol=protocol;
   return Usermanager->setHandleMessageFilter(handle,p,&filter);
}

int wbEnableRecvByChn(const wb_int8_t *chnName, wb_int8_t value)
{
   std::string port(chnName);
   if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
   return Usermanager->setEnablePolling(port,value);
}

int    wbEnableCycleMsgInHw(const wb_int8_t *portname,
                         wb_int16_t  index,
                         wb_uint8_t enable
                         )
{

    if(index>15)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!Usermanager->isPortOpen(portname))
        return PORT_NOT_OPEN;
    wbByteArray data{0xd1};

    if(index>=0)
        data.emplace_back(index);
    else
        data.emplace_back(0xff);
    data.emplace_back(enable);
    return Usermanager->sendChnSetCommand(portname,data,false);
}

int  wbSetCycleMsgInHw(const wb_int8_t *portname,
                         wb_int16_t  index,  //index
                         wb_uint16_t cycle,//消息周期，ms，flexray消息此参数无用
                         wb_uint16_t delay,//消息延迟，ms，flexray消息此参数无用
                         TxDataMessage* message//消息内容
                         )
{
    if(index>15||index<0)
        return ERR_FUNCTION_WRONG_PARAMIT;

    std::string name(portname);
    if(!Usermanager->isPortOpen(name))
        return PORT_NOT_OPEN;
    wbByteArray data{0xd2};
    data.emplace_back(index);
    wb_uint16_t t=changeEndian(cycle);
    data.insert(data.end(),(wb_uint8_t*)&t,(wb_uint8_t*)&t+2);
    t=changeEndian(delay);
    data.insert(data.end(),(wb_uint8_t*)&t,(wb_uint8_t*)&t+2);
    int ret=Usermanager->packDataMessage(name,message,false,data) ;
    if(ret)
        return ret;
    ret=Usermanager->sendChnSetCommand(portname,data,false);
    return ret;
}

int    wbDelCycleMsgInHw(const wb_int8_t *portname,
                         wb_int16_t  index
                         )
{
    if(index>15)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!Usermanager->isPortOpen(portname))
        return PORT_NOT_OPEN;
    wbByteArray data{0xd3};
    if(index>=0)
        data.emplace_back(index);
    else
        data.emplace_back(0xff);
    return Usermanager->sendChnSetCommand(portname,data,false);
}

int    wbGetCycleMsgInHw(const wb_int8_t *portname,
                      wb_int16_t  index,  
                      wb_uint8_t* enable,
                      wb_uint16_t *cycle,
                      wb_uint16_t *delay,
                      RxDataMessage* msg
                      )
{
    if(index>15||index<0)
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::string name(portname);
    if(!Usermanager->isPortOpen(name))
        return PORT_NOT_OPEN;
    wbByteArray data{0xd4};
    data.emplace_back(index);
    wbByteArray repsonse;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(name,data,false,repsonse,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        if(repsonse.size()<13)
            return ERR_DEVICE_RESPONSE_INVALID;
        repsonse.erase(repsonse.end()-8,repsonse.end());
        if(repsonse.at(repsonse.size()-1)!=0)
        {
            Usermanager->setLastErrorCode(wbByteArray(repsonse.end()-2,repsonse.end()));
            return ERR_DEVICE_EXEC_COMMAND_FAIL;
        }
        repsonse.erase(repsonse.end()-2,repsonse.end());
        repsonse.erase(repsonse.begin(),repsonse.begin()+3);
        if(repsonse.size()==1)
            return ERR_PARA_NOT_CONFIGURED;
        if(repsonse.size()<13)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=repsonse.at(1);
        *cycle=changeEndian(*(static_cast<wb_uint16_t*>((void*)(repsonse.data()+2))));
        *delay=changeEndian(*(static_cast<wb_uint16_t*>((void*)(repsonse.data()+4))));
        msg->option.CanOption.option=repsonse.at(8);
        msg->m_Id.msgid=changeEndian(*(static_cast<wb_uint32_t*>((void*)(repsonse.data()+9))));
        repsonse.erase(repsonse.begin(),repsonse.begin()+13);
        msg->dataLeng=repsonse.size();
        memcpy(msg->data,repsonse.data(),repsonse.size()>256?256:repsonse.size());
        return SUCCESS;
    }
    return ret;
}


int wbGetMsgNumInRecvQueue(const wb_int8_t *chnName, wb_uint32_t *number)
{
    if(!Usermanager->isPortOpen(chnName))
        return PORT_NOT_OPEN;
    return Usermanager->getRxMsgNum(chnName,number);
}

int wbGetMsgNumInRecvQueueByHandle(const WB_HANDLE handle, wb_uint32_t *num)
{
    return Usermanager->getHandleRxMsgNum(handle,num);
}



int wbSendChnSetCmdWaitResponse(const wb_int8_t *chnName, const wb_uint8_t *cmd, wb_uint16_t cmdLen, wb_uint8_t *resp, wb_uint16_t *respLen, wb_uint32_t maxWaitTime)
{
    std::string name(chnName);
    if(!Usermanager->isPortOpen(name))
        return PORT_NOT_OPEN;

    wbByteArray data(cmd,cmd+cmdLen);
    wbByteArray repsonse;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(name,data,false,repsonse,MAX_RESPONSE_TIME);
    if(ret==SUCCESS)
    {
        if(repsonse.size()<13)
            return ERR_DEVICE_RESPONSE_INVALID;
        repsonse.erase(repsonse.end()-8,repsonse.end());
        repsonse.erase(repsonse.begin(),repsonse.begin()+3);
        if(repsonse.at(repsonse.size()-1)!=0)
        {
            Usermanager->setLastErrorCode(wbByteArray(repsonse.end()-2,repsonse.end()));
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

int wbSendChnSetCmd(const wb_int8_t *chnName, const wb_uint8_t *cmd, wb_uint16_t cmdLen)
{
    std::string name(chnName);
    if(!Usermanager->isPortOpen(name))
        return PORT_NOT_OPEN;

    wbByteArray data(cmd,cmd+cmdLen);
    return Usermanager->sendChnSetCommand(name,data,false);
}
