#include "portbasic.h"
#include "Debus_Types.h"
#include "global/factoryglobal.h"
#include <string.h>
#include "usermanager.h"
#include "DecodeDataToMyPdu.h"

#define MAX_OVER_BUFFER 1000
PortBasic::PortBasic(uint16_t maxbuffer, bool enablePolling):
    maxDataBufferLen(maxbuffer+MAX_OVER_BUFFER),m_enablePolling(enablePolling)
{

}

PortBasic::~PortBasic()
{

}

void PortBasic::addMessageFilter(DeBusProtocol p, const tagMessageFilter *filter)
{
    std::unique_lock<std::mutex> lock(filterMutex);
    msgFilterMap[p]=std::make_shared<Filter>(p,filter);
}

bool PortBasic::getMessageFilter(DeBusProtocol p, tagMessageFilter * filter)
{
    std::unique_lock<std::mutex> lock(filterMutex);
    auto mfilter=msgFilterMap[p];
    if(!mfilter)
        return false;
    filter->directionFilter=mfilter->directionFilter;
    filter->idFilterMode=mfilter->filterMode;

    filter->idLeng=mfilter->idList.size();
    filter->idFilterType=mfilter->filterType;
    filter->protocol=mfilter->protocol;
    filter->idList=(MessageID*)mfilter->idList.data();
    return true;
}

void PortBasic::clearFilter()
{
    std::unique_lock<std::mutex> lock(filterMutex);
    msgFilterMap.clear();
}


PortBasic::RecvResult PortBasic::recvDataMessage(const SPData &data, const std::string &portName)
{
    if(data->size()<17)
        return DataLengthError;
    //下位机上传值为时间戳的微秒值
    c_uint64_t time_Us;
    time_Us=changeEndian(*(c_uint64_t*)(data->data()+data->size()-sizeof(TIMESTAMP)));
    if(data->at(0)==Proto_FLEXRAY)
    {
        if(!ifMessageMatchFilter(data))
            return FilterNotMatch;
        {
            std::unique_lock<std::mutex> lock(cbFunctionMutex);
            if(callBackFunction!=nullptr)
            {
                PRxMsg msg(new RxDataMessage);
                msg->m_timestamp.stamp.time_t=time_Us/1000000;
                msg->m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
                msg->m_timestamp.stamp.microsecond=time_Us%1000;
                msg->protocol=BusFLEXRAY;
                /// @date: 2024.12.25 change by mahg
                /// @brief:Errcode改为一个联合体，提升效率
                // msg->m_errCode.moduleName=(emModuleName)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
                // msg->m_errCode.codeNumber=(emErrorCode)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
                //改为
                /// @date: 2024.12.30 change by mahg
                /// @brief:高低字节序和过去反掉了,添加 changendian
                msg->m_errCode.errCodeRaw=changeEndian(*(c_uint16_t*)(data->data()+data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)));

                //---------------------------------------------------
                msg->isTx=data->at(1)&0x40;
                msg->m_Id.flexrayId.slotId=((data->at(2)&0x7)<<8)+data->at(3);
                if(msg->isTx)
                {
                    /// @date: 2026.01.22 change by mahg
                    /// @brief:添加解析FR AB通道功能
                    // msg->option.FrOption.frOption= data->at(4);
                    msg->option.FrOption.frOption= data->at(4)<<6;

                    msg->m_Id.flexrayId.offset=data->at(5);
                    msg->m_Id.flexrayId.repetition=data->at(6);
                    msg->option.FrOption.cycleCount=0;
                }
                else
                {
                    /// @date: 2026.01.22 change by mahg
                    /// @brief:添加解析FR AB通道功能
                    msg->option.FrOption.frOption=data->at(4)<<6;

                    msg->option.FrOption.cycleCount=data->at(5);
                    msg->m_Id.flexrayId.offset=0;
                    msg->m_Id.flexrayId.repetition=0;
                }
                auto&& IdCalcFunction=Usermanager->getCalIdFunc(portName);
                if(IdCalcFunction)
                {

                    std::string msgName;
                    IdCalcFunction(msg->option.FrOption.cycleCount,msg->m_Id,msgName);
                    strncpy(msg->frameName,msgName.c_str(),120);
                }
                int dataleng=data->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
                msg->dataLeng=dataleng;
                memcpy(msg->data,data->data()+sizeof(MessageID)+3,dataleng);
                strncpy((char*)msg->chnName,portName.c_str(),MAX_PORTNAME_LEN);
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

    //非flexray数据
    if(!ifMessageMatchFilter(data))
        return FilterNotMatch;
    {
        std::unique_lock<std::mutex> lock(cbFunctionMutex);
        if(callBackFunction!=nullptr)
        {
            PRxMsg msg(new RxDataMessage);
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
            memcpy(msg->data,data->data()+sizeof(MessageID)+3,dataleng);
            strncpy((char*)msg->chnName,portName.c_str(),MAX_PORTNAME_LEN);

            auto&& IdCalcFunction=Usermanager->getCalIdFunc(portName);
            if(IdCalcFunction)
            {

                std::string msgName;
                IdCalcFunction(msg->option.FrOption.cycleCount,msg->m_Id,msgName);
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

void PortBasic::recvBusLoadMessage(const SPData &data, const std::string &portName)
{
    if(data->size()<17)
        return;
    if(busLoadCallback)
    {
        c_uint64_t time_Us;
        time_Us=changeEndian(*(c_uint64_t*)(data->data()+data->size()-sizeof(TIMESTAMP)));
        c_uint16_t busload=*(c_uint16_t*)(data->data()+7);
        busload=changeEndian(busload);
        TIMESTAMP stamp;
        stamp.stamp.time_t=time_Us/1000000;
        stamp.stamp.millisecond=(time_Us/1000)%1000;
        stamp.stamp.microsecond=time_Us%1000;
        float rate=busload/100.0;
        busLoadCallback(rate,stamp,(char*)portName.c_str());
        return;
    }
    busLoad=data;
    return;
}

void PortBasic::recvBusErrorMessage(const SPData &data, const std::string &portName)
{
      if(data->size()<17)
        return;
      if(effCallback)
        {
          c_uint64_t time_Us;
          time_Us=changeEndian(*(c_uint64_t*)(data->data()+data->size()-sizeof(TIMESTAMP)));
          TIMESTAMP stamp;
          stamp.stamp.time_t=time_Us/1000000;
          stamp.stamp.millisecond=(time_Us/1000)%1000;
          stamp.stamp.microsecond=time_Us%1000;
          c_uint8_t rxErr=*(data->data()+7);
          c_uint8_t txErr=*(data->data()+8);
          c_uint32_t lostNum=*(c_uint32_t*)(data->data()+9);
          lostNum=changeEndian(lostNum);
            effCallback(rxErr,txErr,lostNum,stamp,(char*)portName.c_str());
            return;
        }
        busError=data;
        return;
}

void PortBasic::recvBusStatisticMessage(const SPData &data, const std::string &portName)
{
    if(data->size()<17)
        return;
    if(busStatisticCallback)
    {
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
        busStatisticCallback(std::move(stdata));
        return;
    }
    auto dura=std::chrono::system_clock::now().time_since_epoch();
    uint64_t us=std::chrono::duration_cast<std::chrono::microseconds>(dura).count();
    busStaticticsData=std::make_shared<StaticsticData>(data,fromMicrosec(us));
    return;
}

int PortBasic::readDataMessages(RxDataMessage *msg, c_uint32_t *realnum, uint64_t waitTime)
{
    if(!msg||!realnum||*realnum==0)
            return ERR_FUNCTION_WRONG_PARAMIT;
    std::vector<PPortNameData> data(*realnum);
    int truenumber=0;
    int num=DeviceRawData.wait_dequeue_bulk_timed(data.begin(),data.size(),waitTime);
    if(num)
    {
        for(int i=0;i<num;i++)
        {
            auto& pdt=data[i]->second;
            if(pdt->size()<17) //数据不符合规则，丢弃
                continue;
            c_uint64_t time_Us;
            time_Us=changeEndian(*(c_uint64_t*)(pdt->data()+pdt->size()-sizeof(TIMESTAMP)));
            msg[i].isTx=pdt->at(1)&0x40;

            if(pdt->at(0)==Proto_FLEXRAY)
            {
                msg[i].protocol=getBusFromProtocol(Proto_FLEXRAY);
                msg[i].m_Id.flexrayId.slotId=((pdt->at(2)&0x7)<<8)+pdt->at(3);
                if(msg[i].isTx)
                {
                    msg[i].option.FrOption.frOption= pdt->at(4)<<6;
                    msg[i].m_Id.flexrayId.offset=pdt->at(5);
                    msg[i].m_Id.flexrayId.repetition=pdt->at(6);
                    msg[i].option.FrOption.cycleCount=msg[i].m_Id.flexrayId.offset;
                }
                else
                {
                    msg[i].option.FrOption.frOption= pdt->at(4)<<6;
                    msg[i].option.FrOption.cycleCount=pdt->at(5);
                    msg[i].m_Id.flexrayId.offset=0;
                    msg[i].m_Id.flexrayId.repetition=0;
                }

            }
            else
            {
             memcpy(&(msg[i].m_Id.canId),pdt->data()+3,sizeof(MessageID));
             msg[i].m_Id.canId=changeEndian(msg[i].m_Id.canId);
             msg[i].option.CanOption.option=pdt->at(2);
             msg[i].protocol=getBusFromProtocol((DeBusProtocol)pdt->at(0));
            }


            auto&& IdCalcFunction=Usermanager->getCalIdFunc(data[i]->first);
            if(IdCalcFunction)
            {

                std::string msgName;
                IdCalcFunction(msg[i].option.FrOption.cycleCount,msg[i].m_Id,msgName);
                strncpy(msg[i].frameName,msgName.c_str(),120);
            }

            strncpy((char*)msg[i].chnName,data[i]->first.c_str(),MAX_PORTNAME_LEN);
            msg[i].m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
            msg[i].m_timestamp.stamp.time_t=time_Us/1000000;
            msg[i].m_timestamp.stamp.microsecond=time_Us%1000;
            /// @date: 2024.12.25 change by mahg
            /// @brief:修改原因见67行
            // msg[i].m_errCode.errCodeRaw=(emModuleName)pdt->at(pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
            // msg[i].m_errCode.errCode=(emErrorCode)pdt->at(pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
            //改为
            /// @date: 2024.12.30 change by mahg
            /// @brief:高低字节序和过去反掉了,添加changeEndian
            msg[i].m_errCode.errCodeRaw=changeEndian(*(c_uint16_t*)(pdt->data()+pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)));


            int dataleng=pdt->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
            msg[i].dataLeng=dataleng;
            memcpy(msg[i].data,pdt->data()+sizeof(MessageID)+3,dataleng);
            truenumber++;
        }
        if(truenumber)
        {
            *realnum=truenumber;
            return SUCCESS;
        }
    }
    return NO_MESSAGE_RECIEVED;
}

int PortBasic::readDataMessages(PRxMsgVec &vec, c_uint32_t *realnum, uint64_t waitTime)
{
    if(*realnum==0)
    *realnum=1;
    std::vector<PPortNameData> data(*realnum);
    int num=0;
    num=DeviceRawData.wait_dequeue_bulk_timed(data.begin(),*realnum,waitTime);
    int truenumber=0;
    if(num)
    {
        vec.reserve(num);
        for(int i=0;i<num;i++)
        {
            auto& pdt=data[i]->second;
            if(pdt->size()<17) //数据不符合规则，丢弃
                continue;
            PRxMsg msg;
            try{
                msg.reset(new RxDataMessage{});
            }
            catch(std::bad_alloc&){
                return  ERR_NO_ENOUGH_MEMORY;
            }

            c_uint64_t time_Us;
            time_Us=changeEndian(*(c_uint64_t*)(pdt->data()+pdt->size()-sizeof(TIMESTAMP)));
            msg->isTx=pdt->at(1)&0x40;
            msg->protocol=getBusFromProtocol((DeBusProtocol)pdt->at(0));


            if(pdt->at(0)==Proto_FLEXRAY)
            {
                msg->m_Id.flexrayId.slotId=((pdt->at(2)&0x7)<<8)+pdt->at(3);

                if(msg->isTx)
                {
                    msg->option.FrOption.frOption= pdt->at(4)<<6;
                    msg->m_Id.flexrayId.offset=pdt->at(5);
                    msg->m_Id.flexrayId.repetition=pdt->at(6);
                    msg->option.FrOption.cycleCount=msg->m_Id.flexrayId.offset;
                }
                else
                {
                    msg->option.FrOption.frOption= pdt->at(4)<<6;
                    msg->option.FrOption.cycleCount=pdt->at(5);
                    msg->m_Id.flexrayId.offset=0;
                    msg->m_Id.flexrayId.repetition=0;
                }

            }
            else
            {
                memcpy(&(msg->m_Id.canId),pdt->data()+3,sizeof(MessageID));
                msg->m_Id.canId=changeEndian(msg->m_Id.canId);
                msg->option.CanOption.option=pdt->at(2);
            }

            auto&& IdCalcFunction=Usermanager->getCalIdFunc(data[i]->first);
            if(IdCalcFunction)
            {
                std::string msgName;
                IdCalcFunction(msg->option.FrOption.cycleCount,msg->m_Id,msgName);
                strncpy(msg->frameName,msgName.c_str(),120);
            }

            strncpy(msg->chnName,data[i]->first.c_str(),MAX_PORTNAME_LEN);

            msg->m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
            msg->m_timestamp.stamp.time_t=time_Us/1000000;
            msg->m_timestamp.stamp.microsecond=time_Us%1000;
            /// @date: 2024.12.25 change by mahg
            /// @brief:修改原因见67行
            // msg->m_errCode.errCodeRaw=(emModuleName)pdt->at(pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
            // msg->m_errCode.errCode=(emErrorCode)pdt->at(pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
            //改为
            /// @date: 2024.12.30 change by mahg
            /// @brief:高低字节序和过去反掉了
            msg->m_errCode.errCodeRaw=changeEndian(*(c_uint16_t*)(pdt->data()+pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)));

            int dataleng=pdt->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
            msg->dataLeng=dataleng;
            memcpy(msg->data,pdt->data()+sizeof(MessageID)+3,dataleng);
            vec.emplace_back(std::move(msg));
            truenumber++;
        }
        if(truenumber)
        {
            *realnum=truenumber;
            return SUCCESS;
        }
    }
    return NO_MESSAGE_RECIEVED;
}

int PortBasic::readDataMessagesBlocked(RxDataMessage *msg, c_uint32_t *realnum, uint64_t waitTime)
{
    if(!msg||!realnum||*realnum==0)
        return ERR_FUNCTION_WRONG_PARAMIT;
    std::vector<PPortNameData> databufer(*realnum);
    size_t truenumber=0;
    std::chrono::time_point<chrono::steady_clock> startTime=std::chrono::steady_clock::now();
    while(truenumber<*realnum)
    {
        int read=DeviceRawData.try_dequeue_bulk(databufer.begin(),databufer.size()-truenumber);
        if(read)
        {
            int thisread=0;
            for(int m=0;m<read;m++)
            {
                auto& pda=databufer[m];
                auto& pdt=pda->second;
                if(pdt->size()<17) //数据不符合规则，丢弃
                    continue;
                c_uint64_t time_Us;
                time_Us=changeEndian(*(c_uint64_t*)(pdt->data()+pdt->size()-sizeof(TIMESTAMP)));
                auto index=truenumber+m;
                msg[index].isTx=pdt->at(1)&0x40;

                if(pdt->at(0)==Proto_FLEXRAY)
                {
                    msg[index].protocol=getBusFromProtocol(Proto_FLEXRAY);
                    msg[index].m_Id.flexrayId.slotId=((pdt->at(2)&0x7)<<8)+pdt->at(3);
                    if(msg[index].isTx)
                    {
                        msg[index].option.FrOption.frOption= pdt->at(4)<<6;
                        msg[index].m_Id.flexrayId.offset=pdt->at(5);
                        msg[index].m_Id.flexrayId.repetition=pdt->at(6);
                        msg[index].option.FrOption.cycleCount=msg[index].m_Id.flexrayId.offset;
                    }
                    else
                    {
                        msg[index].option.FrOption.frOption= pdt->at(4)<<6;
                        msg[index].option.FrOption.cycleCount=pdt->at(5);
                        msg[index].m_Id.flexrayId.offset=0;
                        msg[index].m_Id.flexrayId.repetition=0;
                    }

                }
                else
                {
                    memcpy(&(msg[index].m_Id.canId),pdt->data()+3,sizeof(MessageID));
                    msg[index].m_Id.canId=changeEndian(msg[index].m_Id.canId);
                    msg[index].option.CanOption.option=pdt->at(2);
                    msg[index].protocol=getBusFromProtocol((DeBusProtocol)pdt->at(0));
                }


                auto&& IdCalcFunction=Usermanager->getCalIdFunc(pda->first);
                if(IdCalcFunction)
                {

                    std::string msgName;
                    IdCalcFunction(msg[index].option.FrOption.cycleCount,msg[index].m_Id,msgName);
                    strncpy(msg[index].frameName,msgName.c_str(),120);
                }

                strncpy((char*)msg[index].chnName,pda->first.c_str(),MAX_PORTNAME_LEN);
                msg[index].m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
                msg[index].m_timestamp.stamp.time_t=time_Us/1000000;
                msg[index].m_timestamp.stamp.microsecond=time_Us%1000;
                /// @date: 2024.12.25 change by mahg
                /// @brief:修改原因见67行
                // msg[i].m_errCode.errCodeRaw=(emModuleName)pdt->at(pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
                // msg[i].m_errCode.errCode=(emErrorCode)pdt->at(pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
                //改为
                /// @date: 2024.12.30 change by mahg
                /// @brief:高低字节序和过去反掉了,添加changeEndian
                msg[index].m_errCode.errCodeRaw=changeEndian(*(c_uint16_t*)(pdt->data()+pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)));


                int dataleng=pdt->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
                msg[index].dataLeng=dataleng;
                memcpy(msg[index].data,pdt->data()+sizeof(MessageID)+3,dataleng);
                thisread++;
            }
            truenumber += thisread;
        }
        if(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-startTime).count()>waitTime)
        {
            if(*realnum==truenumber)
                return SUCCESS;
            *realnum=truenumber;
            return  NOT_ENOUGH_MSG_RECV_IN_TIME;
        }
        if(!read)//没读到数据，休眠1ms
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return SUCCESS;
}

int PortBasic::readDataMessagesBlocked(PRxMsgVec &vec, c_uint32_t *realnum, uint64_t waitTime)
{
    if(*realnum==0)
        *realnum=1;
    std::vector<PPortNameData> data(*realnum);
    size_t truenumber=0;
    std::chrono::time_point<chrono::steady_clock> startTime=std::chrono::steady_clock::now();
    vec.reserve(vec.size()+*realnum);
    while(truenumber<*realnum)
    {
        int num=DeviceRawData.try_dequeue_bulk(data.begin(),data.size()-truenumber);
        if(num)
        {
            for(int i=0;i<num;i++)
            {
                auto& pdt=data[i]->second;
                if(pdt->size()<17) //数据不符合规则，丢弃
                    continue;
                PRxMsg msg;
                try{
                    msg.reset(new RxDataMessage{});
                }
                catch(std::bad_alloc&){
                    return  ERR_NO_ENOUGH_MEMORY;
                }

                c_uint64_t time_Us;
                time_Us=changeEndian(*(c_uint64_t*)(pdt->data()+pdt->size()-sizeof(TIMESTAMP)));
                msg->isTx=pdt->at(1)&0x40;
                msg->protocol=getBusFromProtocol((DeBusProtocol)pdt->at(0));


                if(pdt->at(0)==Proto_FLEXRAY)
                {
                    msg->m_Id.flexrayId.slotId=((pdt->at(2)&0x7)<<8)+pdt->at(3);

                    if(msg->isTx)
                    {
                        msg->option.FrOption.frOption= pdt->at(4)<<6;
                        msg->m_Id.flexrayId.offset=pdt->at(5);
                        msg->m_Id.flexrayId.repetition=pdt->at(6);
                        msg->option.FrOption.cycleCount=msg->m_Id.flexrayId.offset;
                    }
                    else
                    {                      
                        msg->option.FrOption.frOption= pdt->at(4)<<6;
                        msg->option.FrOption.cycleCount=pdt->at(5);
                        msg->m_Id.flexrayId.offset=0;
                        msg->m_Id.flexrayId.repetition=0;
                    }

                }
                else
                {
                    memcpy(&(msg->m_Id.canId),pdt->data()+3,sizeof(MessageID));
                    msg->m_Id.canId=changeEndian(msg->m_Id.canId);
                    msg->option.CanOption.option=pdt->at(2);
                }

                auto&& IdCalcFunction=Usermanager->getCalIdFunc(data[i]->first);
                if(IdCalcFunction)
                {
                    std::string msgName;
                    IdCalcFunction(msg->option.FrOption.cycleCount,msg->m_Id,msgName);
                    strncpy(msg->frameName,msgName.c_str(),120);
                }

                strncpy(msg->chnName,data[i]->first.c_str(),MAX_PORTNAME_LEN);

                msg->m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
                msg->m_timestamp.stamp.time_t=time_Us/1000000;
                msg->m_timestamp.stamp.microsecond=time_Us%1000;
                /// @date: 2024.12.25 change by mahg
                /// @brief:修改原因见67行
                // msg->m_errCode.errCodeRaw=(emModuleName)pdt->at(pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
                // msg->m_errCode.errCode=(emErrorCode)pdt->at(pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
                //改为
                /// @date: 2024.12.30 change by mahg
                /// @brief:高低字节序和过去反掉了
                msg->m_errCode.errCodeRaw=changeEndian(*(c_uint16_t*)(pdt->data()+pdt->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)));

                int dataleng=pdt->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
                msg->dataLeng=dataleng;
                memcpy(msg->data,pdt->data()+sizeof(MessageID)+3,dataleng);
                vec.emplace_back(std::move(msg));
                truenumber++;
            }

        }
        if(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-startTime).count()>waitTime)
        {
            if(*realnum==truenumber)
                return SUCCESS;
            *realnum=truenumber;
            return  NOT_ENOUGH_MSG_RECV_IN_TIME;
        }
        if(!num) //没读到数据，休眠1ms
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return SUCCESS;
}

int PortBasic::getMsgNum() const
{
    return DeviceRawData.size_approx();
}

void PortBasic::setRecvCallBack(RECV_FUNCITON_OBJECT obj)
{
    std::unique_lock<std::mutex> lock(cbFunctionMutex);
    callBackFunction=obj;
}

void PortBasic::setBusLoadCallBack(BUSLOAD_FUNCTION_OBJ func)
{
    busLoadCallback=func;
}

void PortBasic::setBusEffCallBack(BUS_ERROR_FUNCTION_OBJ obj)
{
    effCallback=obj;
}

void PortBasic::setBusStatisticCallBack(EthDataStatisticCbObj obj)
{
    busStatisticCallback=obj;
}

void PortBasic::readBusLoad(c_uint64_t *time, c_uint16_t *rate)
{
    if(!busLoad)
        return;
    c_uint64_t time_Us;
    time_Us=changeEndian(*(c_uint64_t*)(busLoad->data()+busLoad->size()-sizeof(TIMESTAMP)));
    c_uint16_t busload=*(c_uint16_t*)(busLoad->data()+7);
    *rate=changeEndian(busload);
    TIMESTAMP stamp;
    stamp.stamp.time_t=time_Us/1000000;
    stamp.stamp.millisecond=(time_Us/1000)%1000;
    stamp.stamp.microsecond=time_Us%1000;
    * time=stamp.alltime;
}

void PortBasic::readBusError(c_uint64_t * time, c_uint8_t * rxeff,c_uint8_t * txeff,c_uint32_t* lost)
{
    if(!busError)
        return;
    c_uint64_t time_Us;
    time_Us=changeEndian(*(c_uint64_t*)(busError->data()+busError->size()-sizeof(TIMESTAMP)));
    TIMESTAMP stamp;
    stamp.stamp.time_t=time_Us/1000000;
    stamp.stamp.millisecond=(time_Us/1000)%1000;
    stamp.stamp.microsecond=time_Us%1000;
    *rxeff=*(busError->data()+7);
    *txeff=*(busError->data()+8);
    c_uint32_t lostNum=*(c_uint32_t*)(busError->data()+9);
    *lost=changeEndian(lostNum);
    *time=stamp.alltime;
}

int PortBasic::readBusStatistic(TIMESTAMP *time, EthStaticsticData *stdata)
{
    if(!busStaticticsData)
        return NO_MESSAGE_RECIEVED;
    *time=busStaticticsData->time;
    parseDataToPara(*busStaticticsData->data,7,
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

void PortBasic::clearDiagRespBuffer()
{

}

bool PortBasic::ifMessageMatchFilter(const SPData &data)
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
    c_uint32_t id;
    memcpy(&id,data->data()+3,sizeof(MessageID));
    id=changeEndian(id);
    switch (filter->filterType) {
    case NoIdFilter:
        return true;
    case IdSegment:
            if(filter->filterMode==0)
             return (id>=filter->idList[0])&&(id<=filter->idList[1]);
            else
             return !((id>=filter->idList[0])&&(id<=filter->idList[1]));
            break;
    case IdMask:
    {
            uint32_t fil=  (filter->idList[0])&filter->idList[1];
            uint32_t recf=id&filter->idList[1];
            if(filter->filterMode==0)
             return fil==recf;
            else
             return fil!=recf;
    }
    break;
    case DeBusDevice::IdList: //按用户定义列表过滤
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
    if(DeviceRawData.size_approx()<=maxDataBufferLen)
            return;
    std::vector<PPortNameData> vectThowAway;
    vectThowAway.resize(MAX_OVER_BUFFER);
    int ret=DeviceRawData.try_dequeue_bulk(vectThowAway.begin(),MAX_OVER_BUFFER);

#if(0)

    std::cout<<"buffer is full,throw away: "<<ret<<" frames,all thow:"<<(allThrowAway+=ret)<<std::endl;
#endif
}









