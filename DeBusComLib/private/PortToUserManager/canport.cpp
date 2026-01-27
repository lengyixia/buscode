#include "canport.h"
#include "factoryglobal.h"

CanPort::CanPort(const std::string &portname, const PortOption &op, c_uint16_t maxbuffer):
    ListenSendPort(portname,op,maxbuffer)
{

}

CanPort::~CanPort()
{

}

void CanPort::packDataFrame(const TxDataMessage *message, uByteArray &dest)
{   
    dest.emplace_back(Proto_CAN);//协议头
    packInstance(false, dest);
    /// @date: 2025.11.13 change by mahg
    /// @brief:如果用户错把bit0 置为1，下位机上传时不会修改，会当成负载率数据
    dest.emplace_back(message->option.CanOption.option&0xc0);  //控制是否为canfd
    uint32_t mid=changeEndian(message->m_Id.canId);
    dest.insert(dest.end(),(char*)&mid,(char*)&mid+sizeof(mid));
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

void CanPort::packDiagnoseDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    uint32_t mid=0;
    dest.emplace_back(Proto_ISO15765);//协议头
    packInstance(false, dest);
    dest.emplace_back(message->option.CanOption.option&0xc0);  //控制是否为canfd
    dest.insert(dest.end(),(char*)&mid,(char*)&mid+sizeof(mid));
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

uByteArray CanPort::packSendCommand(const uByteArray &command, bool isDiagnose, uByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose)
         dest.emplace_back(Proto_ISO15765);
     else
         dest.emplace_back(Proto_CAN);

    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return uByteArray(dest.begin()+size,dest.begin()+size+3);
}

bool CanPort::protocolMatch(DeBusProtocol type)
{
    return type==Proto_CAN||type==Proto_ISO15765||type==Proto_GLOBAL;
}

bool CanPort::ifMessageMatchFilter(const SPData &data)
{
    std::unique_lock<std::mutex> lock(filterMutex);
    auto filter=msgFilterMap[(DeBusProtocol)data->at(0)];
    if(!filter)
            return true;
    bool istx=data->at(1)&0x40;
    switch (filter->directionFilter) {
    case OnlyRx:
            if(istx)
                return false;
            break;
    case OnlyTx:
            if(!istx)
                return false;
            break;
    default:
            break;
    }
    switch(filter->protocol)
    {
    case 1:
            if(data->at(2)&0x80) //canfd
                return false;
            break;
    case 2:
            if((data->at(2)&0x80)==0) //can
                return false;
            break;
    default:;
    }

    c_uint32_t id;
    memcpy(&id,data->data()+3,sizeof(MessageID));
    id=changeEndian(id);
    switch (filter->filterType) {
    case IdFilterType::NoIdFilter:
        return true;
    case IdFilterType::IdSegment:
        if(filter->filterMode==0)
            return (id>=filter->idList[0])&&(id<=filter->idList[1]);
        else
            return !((id>=filter->idList[0])&&(id<=filter->idList[1]));
        break;
    case IdFilterType::IdMask:
    {
            uint32_t fil=  (filter->idList[0])&filter->idList[1];
            uint32_t recf=id&filter->idList[1];
            if(filter->filterMode==0)
                return fil==recf;
            else
                return fil!=recf;
    }
    break;
    case IdFilterType::IdList: //按用户定义列表过滤
    {
            if(filter->filterMode==0)
                return contains(filter->idList,id);
            else
                return !contains(filter->idList,id);
            break;
    }
    default:
            break;
    }
    return false;

}

void CanPort::setDoCanRecvFunc(DIAGDATA_FUNCTION_OBJ obj)
{
    f_DiagnoseData=obj;
}

void CanPort::clearDoCanRecvFunc()
{
    f_DiagnoseData=nullptr;
}

void CanPort::recvDiagnoseMessage(const SPData &data)
{
    bool isReqReturn=data->at(1)&0x40; //发送请求下位机的反馈
    uByteArray arr(data->end()-8-2,data->end());
    if(isReqReturn) //
    {
        // std::string dbug=m_portName+" Rx CMD Resp:";
        // coutVectorData(*data,dbug);
            //处理下位机反馈        
        sendDiagnoseRet.store(arr.at(1),std::memory_order_release);
        diagnoseCv.notify_all();
        return;
    }
    /// @date: 2025.08.25 change by mahg
    /// @brief:添加发送直接读取接口功能

    {
      if(needDiagResp.load())
      {
          while(RespIsRecv.load()==RespIsRecieved)//上一次回复的数据，接收线程还没处理
          {
              std::this_thread::yield();
              continue;
          }
          diagRespDataThisTime=std::move(data);
          RespIsRecv.store(RespIsRecieved);
          diagnoseCv.notify_all();
          return;
      }

    }

    if(f_DiagnoseData)
    {
            uByteArray arr(data->begin()+7,data->end()-8-2);
            uByteArray errcode(data->end()-8-2,data->end()-8);
            f_DiagnoseData(arr.data(),arr.size(),errcode.at(1));
            return;
    }
    PPortNameData dt(std::make_shared<PortNameData>("",data));
    DeviceDiagnoseData.try_enqueue(dt);
}

