#include "canport.h"
#include "factoryglobal.h"
#include "usermanager.h"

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
    std::shared_lock lock(filterMutex);
    auto& filter=msgFilterMap[(DeBusProtocol)data->at(0)];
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
            return (id>=filter->idListForRead[0])&&(id<=filter->idListForRead[1]);
        else
            return !((id>=filter->idListForRead[0])&&(id<=filter->idListForRead[1]));
        break;
    case IdFilterType::IdMask:
    {
            uint32_t fil=  (filter->idListForRead[0])&filter->idListForRead[1];
            uint32_t recf=id&filter->idListForRead[1];
            if(filter->filterMode==0)
                return fil==recf;
            else
                return fil!=recf;
    }
    break;
    case IdFilterType::IdList: //按用户定义列表过滤
    {
            if(filter->filterMode==0)
                return contains(filter->idListForFilterCalc,id);
            else
                return !contains(filter->idListForFilterCalc,id);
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
        if(!reqSended.load(std::memory_order_relaxed))
            return;
        // std::string dbug=m_portName+" Rx CMD Resp:";
        // coutVectorData(*data,dbug);
            //处理下位机反馈
        sendDiagnoseRet.store(arr.at(1),std::memory_order_release);
        devRespRecved.store(true);
        if(!needDiagResp.load())
            diagnoseCv.notify_all();
        return;
    }

    {
      if(needDiagResp.load())
      {
          while(RespIsRecv.load()==RespIsRecieved)//上一次回复的数据，接收线程还没处理
          {
              std::this_thread::yield();
              continue;
          }
          /// @date: 2026.04.27 change by mahg
          /// @brief:保证接收线程已经进入wait了（wait时会解锁），用于回复7f 和resp时间相差非常短的情形
          {
            std::unique_lock lock(recvDiagnoseDataMutex);
            diagRespDataThisTime=std::move(data);
            RespIsRecv.store(RespIsRecieved);
          }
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

PortBasic::RecvResult CanPort::recvDataMessage(const SPData &data, const std::string &portName)
{
    if(data->size()<17)
        return DataLengthError;
    if(!ifMessageMatchFilter(data))
        return FilterNotMatch;
    {
        std::unique_lock<std::mutex> lock(cbFunctionMutex);
        if(callBackFunction!=nullptr)
        {
            //下位机上传值为时间戳的微秒值
            c_uint64_t time_Us;
            time_Us=changeEndian(*(c_uint64_t*)(data->data()+data->size()-sizeof(TIMESTAMP)));
            PRxMsg msg(new RxDataMessage{});
            memcpy(&(msg->m_Id),data->data()+3,sizeof(MessageID));
            msg->m_Id.canId=changeEndian(msg->m_Id.canId);
            msg->m_timestamp.stamp.time_t=time_Us/1000000;
            msg->m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
            msg->m_timestamp.stamp.microsecond=time_Us%1000;
            msg->protocol=getBusFromProtocol((DeBusProtocol)data->at(0));

            /// @date: 2024.12.25 change by mahg
            /// @brief:Errcode改为一个联合体，提升效率
            // msg->m_errCode.moduleName=(emModuleName)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
            // msg->m_errCode.codeNumber=(emErrorCode)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
            /// @date: 2024.12.30 change by mahg
            /// @brief:高低字节序和过去反掉了
            msg->m_errCode.errCodeRaw=changeEndian(*(c_uint16_t*)(data->data()+data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)));
            msg->isTx=data->at(1)&0x40;
            msg->option.CanOption.option=data->at(2);
            int dataleng=data->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
            msg->dataLeng=dataleng;
            memcpy(msg->data.normalLenData,data->data()+sizeof(MessageID)+3,dataleng);
            strncpy((char*)msg->chnName,portName.c_str(),MAX_PORTNAME_LEN);

            std::string msgName;
            int calcRet=Usermanager->calcFrameName(portName,msg->option.FrOption.cycleCount,msg->m_Id,msgName);
            if(!calcRet)
            {
                strncpy(msg->frameName,msgName.c_str(),120);
            }

            callBackFunction(std::move(msg));
            return RecvSuccess;
        }
    }
    /// @date: 2024.08.28 change by mahg
    /// @brief:从函数指针前移动到后面，注册了接收函数，不需要启用enable，也能收到
    if(!ifPortListened(portName))
        return NotListend;
    PPortNameData dt(std::make_shared<PortNameData>(portName,data));
    DeviceRawData.enqueue(std::move(dt));
    checkRxBufferSize();
    return RecvSuccess;
}

