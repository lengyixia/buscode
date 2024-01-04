#include "icommunication.h"
#include "portbasic.h"
#include "wizbus_error.h"
#include "global/factoryglobal.h"

PortBasic::PortBasic(uint16_t maxbuffer, bool enablePolling):
    maxDataBufferLen(maxbuffer),m_enablePolling(enablePolling)
{

}

PortBasic::~PortBasic()
{

}

void PortBasic::addMessageFilter(const wbMessageFilter *filter)
{
    std::unique_lock<std::mutex> lock(filterMutex);
    messageFilter.reset(new Filter(filter));
}

bool PortBasic::getMessageFilter(wbMessageFilter * filter)
{
    if(!messageFilter)
        return false;
    filter->directionFilter=messageFilter->directionFilter;
    filter->filterMode=messageFilter->filterMode;

    filter->idLeng=messageFilter->idList.size();
    filter->filterType=messageFilter->filterType;
    filter->protocol=messageFilter->protocol;
    filter->idList=(MessageID*)messageFilter->idList.data();
    return true;
}

void PortBasic::clearFilter()
{
    std::unique_lock<std::mutex> lock(filterMutex);
    messageFilter.reset();
}


void PortBasic::recvDataMessage(const SPData &data, const std::string &portName)
{
    //下位机上传值为时间戳的微秒值
    wb_uint64_t time_Us;
    time_Us=changeEndian(*(wb_uint64_t*)(data->data()+data->size()-sizeof(TIMESTAMP)));

    if(data->at(2)&0x01)//负载率数据
    {
        wb_uint16_t busload=*(wb_uint16_t*)(data->data()+7);
        busload=changeEndian(busload);
        TIMESTAMP stamp;
        stamp.stamp.time_t=time_Us/1000000;
        stamp.stamp.millisecond=(time_Us/1000)%1000;
        stamp.stamp.microsecond=time_Us%1000;
        if(busLoadCallback)
        {            
            float rate=busload/100.0;
            busLoadCallback(rate,stamp,(char*)portName.c_str());
            return;
        }
        busLoad.first=stamp.alltime;
        busLoad.second=busload;
        return;
    }

    if(data->at(2)&0x02)//错误数据
    {
        TIMESTAMP stamp;
        stamp.stamp.time_t=time_Us/1000000;
        stamp.stamp.millisecond=(time_Us/1000)%1000;
        stamp.stamp.microsecond=time_Us%1000;
        wb_uint8_t rxErr=*(data->data()+7);
        wb_uint8_t txErr=*(data->data()+8);
        wb_uint32_t lostNum=*(wb_uint32_t*)(data->data()+9);
        lostNum=changeEndian(lostNum);
        if(effCallback)
        {
            effCallback(rxErr,txErr,lostNum,stamp,(char*)portName.c_str());
            return;
        }
        busError=std::make_tuple(stamp.alltime,rxErr,txErr,lostNum);
        return;
    }

    if(!ifPortListened(portName))
        return;
    if(!ifMessageMatchFilter(data))
        return;
    if(callBackFunction!=nullptr)
    {
        RxDataMessage msg;
        memcpy(&(msg.m_Id),data->data()+3,sizeof(MessageID));
        msg.m_Id.canId=changeEndian(msg.m_Id.canId);
        msg.m_timestamp.stamp.time_t=time_Us/1000000;
        msg.m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
        msg.m_timestamp.stamp.microsecond=time_Us%1000;

        msg.m_errCode.moduleName=(emModuleName)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
        msg.m_errCode.errCode=(emErrorCode)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
        msg.isTx=data->at(1)&0x40;
        msg.option.CanOption.option=data->at(2);
        int dataleng=data->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
        msg.dataLeng=dataleng;
        memcpy(msg.data,data->data()+sizeof(MessageID)+3,dataleng);
        strncpy((char*)msg.PortName,portName.c_str(),MAX_PORTNAME_LEN);
        callBackFunction(&msg);
        return;
    }
    PPortNameData dt(std::make_shared<PortNameData>(portName,data));
    DeviceRawData.enqueue(std::move(dt));
    checkRxBufferSize();
}


int PortBasic::readDataMessages(RxDataMessage *msg, wb_uint16_t *realnum, uint64_t waitTime)
{
    if(!msg||!realnum)
            return ERR_FUNCTION_WRONG_PARAMIT;
    if(*realnum==0)
            *realnum=1;
    std::vector<PPortNameData> data(*realnum);
    int num=0;
    if(waitTime==0)
    {
      int num= DeviceRawData.try_dequeue_bulk(data.begin(),*realnum);
            for(int i=0;i<num;i++)
      {
            //下位机上传值为时间戳的微秒值
            wb_uint64_t time_Us;
            time_Us=changeEndian(*(wb_uint64_t*)(data[i]->second->data()+data[i]->second->size()-sizeof(TIMESTAMP)));

            strncpy((char*)msg[i].PortName,data[i]->first.c_str(),MAX_PORTNAME_LEN);
            memcpy(&(msg[i].m_Id),data[i]->second->data()+3,sizeof(MessageID));
            msg[i].m_Id.canId=(wb_uint32_t)changeEndian(msg[i].m_Id.canId);
            msg[i].m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
            msg[i].m_timestamp.stamp.time_t=time_Us/1000000;
            msg[i].m_timestamp.stamp.microsecond=time_Us%1000;
            msg[i].m_errCode.moduleName=(emModuleName)data[i]->second->at(data[i]->second->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
            msg[i].m_errCode.errCode=(emErrorCode)data[i]->second->at(data[i]->second->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
            msg[i].isTx=data[i]->second->at(1)&0x40;
            msg[i].option.CanOption.option=data[i]->second->at(2);
            int dataleng=data[i]->second->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
            msg[i].dataLeng=dataleng;
            memcpy(msg[i].data,data[i]->second->data()+sizeof(MessageID)+3,dataleng);
      }
            *realnum=num;
            return SUCCESS;
    }
    else
    {
       if((num=DeviceRawData.wait_dequeue_bulk_timed(data.begin(),data.size(),waitTime))!=0)
       {
       for(int i=0;i<num;i++)
         {
             wb_uint64_t time_Us;
             time_Us=changeEndian(*(wb_uint64_t*)(data[i]->second->data()+data[i]->second->size()-sizeof(TIMESTAMP)));

             strncpy((char*)msg[i].PortName,data[i]->first.c_str(),MAX_PORTNAME_LEN);
             memcpy(&(msg[i].m_Id.canId),data[i]->second->data()+3,sizeof(MessageID));
             msg[i].m_Id.canId=changeEndian(msg[i].m_Id.canId);
             msg[i].m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
             msg[i].m_timestamp.stamp.time_t=time_Us/1000000;
             msg[i].m_timestamp.stamp.microsecond=time_Us%1000;
             msg[i].m_errCode.moduleName=(emModuleName)data[i]->second->at(data[i]->second->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
             msg[i].m_errCode.errCode=(emErrorCode)data[i]->second->at(data[i]->second->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
             msg[i].isTx=data[i]->second->at(1)&0x40;
             msg[i].option.CanOption.option=data[i]->second->at(2);
             int dataleng=data[i]->second->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
             msg[i].dataLeng=dataleng;
             memcpy(msg[i].data,data[i]->second->data()+sizeof(MessageID)+3,dataleng);

            }
            *realnum=num;
            return SUCCESS;
    }
    else
            return NO_MESSAGE_RECIEVED;
    }
}

int PortBasic::readDataMessages(PRxMsgVec &vec, wb_uint16_t *realnum, uint64_t waitTime)
{
    if(*realnum==0)
    *realnum=1;
    std::vector<PPortNameData> data(*realnum);
    int num=0;
    if(waitTime==0)
    {
    int num= DeviceRawData.try_dequeue_bulk(data.begin(),*realnum);
    vec.reserve(num);
    for(int i=0;i<num;i++)
    {
            PRxMsg msg;
            try{
             msg.reset(new RxDataMessage);
            }
            catch(std::bad_alloc){
             return  ERR_NO_ENOUGH_MEMORY;
            }
            wb_uint64_t time_Us;
            time_Us=changeEndian(*(wb_uint64_t*)(data[i]->second->data()+data[i]->second->size()-sizeof(TIMESTAMP)));

            strncpy((char*)msg->PortName,data[i]->first.c_str(),MAX_PORTNAME_LEN);
            memcpy(&(msg->m_Id),data[i]->second->data()+3,sizeof(MessageID));
            msg->m_Id.canId=(wb_uint32_t)changeEndian(msg->m_Id.canId);
            msg->m_timestamp.stamp.time_t=time_Us/1000000;
            msg->m_timestamp.stamp.microsecond=time_Us%1000;
            msg->m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
            msg->m_errCode.moduleName=(emModuleName)data[i]->second->at(data[i]->second->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
            msg->m_errCode.errCode=(emErrorCode)data[i]->second->at(data[i]->second->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
            msg->isTx=data[i]->second->at(1)&0x40;
            msg->option.CanOption.option=data[i]->second->at(2);
            int dataleng=data[i]->second->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
            msg->dataLeng=dataleng;
            memcpy(msg->data,data[i]->second->data()+sizeof(MessageID)+3,dataleng);
            vec.emplace_back(std::move(msg));
    }
    *realnum=num;
    return SUCCESS;
    }
    else
    {
    if((num=DeviceRawData.wait_dequeue_bulk_timed(data.begin(),*realnum,waitTime))!=0)
    {
            vec.reserve(num);

            for(int i=0;i<num;i++)
            {
             PRxMsg msg;
             try{
                 msg.reset(new RxDataMessage);
             }
             catch(std::bad_alloc){
                 return  ERR_NO_ENOUGH_MEMORY;
             }
             wb_uint64_t time_Us;
             time_Us=changeEndian(*(wb_uint64_t*)(data[i]->second->data()+data[i]->second->size()-sizeof(TIMESTAMP)));

             strncpy((char*)msg->PortName,data[i]->first.c_str(),MAX_PORTNAME_LEN);
             memcpy(&(msg->m_Id.canId),data[i]->second->data()+3,sizeof(MessageID));
             msg->m_Id.canId=changeEndian(msg->m_Id.canId);
             msg->m_timestamp.stamp.time_t=time_Us/1000000;
             msg->m_timestamp.stamp.microsecond=time_Us%1000;
             msg->m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
             msg->m_errCode.moduleName=(emModuleName)data[i]->second->at(data[i]->second->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
             msg->m_errCode.errCode=(emErrorCode)data[i]->second->at(data[i]->second->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
             msg->isTx=data[i]->second->at(1)&0x40;
             msg->option.CanOption.option=data[i]->second->at(2);
             int dataleng=data[i]->second->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
             msg->dataLeng=dataleng;
             memcpy(msg->data,data[i]->second->data()+sizeof(MessageID)+3,dataleng);
             vec.emplace_back(std::move(msg));
            }
            *realnum=num;
            return SUCCESS;
    }
    else
            return NO_MESSAGE_RECIEVED;
    }
}

void PortBasic::regesterRecvCallBack(RECV_FUNCITON_OBJECT obj)
{
    callBackFunction=obj;
}

void PortBasic::clearRecvCallBack()
{
    callBackFunction=nullptr;
}

void PortBasic::regestBusLoadCallBack(BUSLOAD_FUNCTION_OBJ func)
{
    busLoadCallback=func;
}

void PortBasic::clearBusLoadCallBack()
{
    busLoadCallback=nullptr;
}

void PortBasic::regestBusEffCallBack(BUS_ERROR_FUNCTION_OBJ obj)
{
    effCallback=obj;
}

void PortBasic::clearBusEffCallBack()
{
    effCallback=nullptr;
}

void PortBasic::readBusLoad(wb_uint64_t *time, wb_uint16_t *rate)
{
    * time=busLoad.first;
    * rate=busLoad.second;
}

void PortBasic::readBusError(wb_uint64_t * time, wb_uint8_t * rxeff,wb_uint8_t * txeff,wb_uint32_t* lost)
{
    *time=std::get<0>(busError);
    *rxeff=std::get<1>(busError);
    *txeff=std::get<2>(busError);
    *lost=std::get<3>(busError);
}

bool PortBasic::ifMessageMatchFilter(const SPData &data)
{
    std::unique_lock<std::mutex> lock(filterMutex);
    if(!messageFilter)
            return true;
    bool istx=data->at(1)&0x40;
    switch (messageFilter->directionFilter) {
    case 0:
            if(istx)
             return false;
       break;
    case 1:
       if(!istx)
             return false;
       break;
    default:
            break;
    }
    wb_uint32_t id;
    memcpy(&id,data->data()+3,sizeof(MessageID));
    id=changeEndian(id);
    switch (messageFilter->filterType) {
    case 0:
            if(messageFilter->filterMode==0)
             return (id>=messageFilter->idList[0])&&(id<=messageFilter->idList[1]);
            else
             return !((id>=messageFilter->idList[0])&&(id<=messageFilter->idList[1]));
            break;
    case 1:
    {
            uint32_t fil=  (messageFilter->idList[0])&messageFilter->idList[1];
            uint32_t recf=id&messageFilter->idList[1];
            if(messageFilter->filterMode==0)
             return fil==recf;
            else
             return fil!=recf;
    }
    break;
    case 2: //按用户定义列表过滤
    {
            if(messageFilter->filterMode==0)
                  return contains(messageFilter->idList,id);
            else
                  return !contains(messageFilter->idList,id);

            break;
    }
    default:
            break;
    }
    return false;
}

bool PortBasic::ifPortListened(const std::string &str)
{
    return m_enablePolling;
}

void PortBasic::addListenPort(const std::string &str)
{
    return;
}

void PortBasic::removeListenPort(const std::string &str)
{
    return;
}

void PortBasic::checkRxBufferSize()
{
    int size=DeviceRawData.size_approx()-maxDataBufferLen;
    if(size<=1000)  //一次清理掉1000个
            return;
    std::vector<PPortNameData> vectThowAway;
    vectThowAway.resize(size);
    int ret=DeviceRawData.try_dequeue_bulk(vectThowAway.begin(),size);

    std::cout<<"buffer is full,throw away: "<<ret<<" frames,all thow:"<<(allThrowAway+=ret)<<std::endl;
}









