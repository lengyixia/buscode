#include "flexrayport.h"
#include "global/factoryglobal.h"
#include "usermanager.h"

FlexrayPort::~FlexrayPort()
{

}

bool FlexrayPort::protocolMatch(DeBusProtocol type)
{
    return type==Proto_FLEXRAY||type==Proto_GLOBAL;
}

bool FlexrayPort::ifMessageMatchFilter(const SPData &data)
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

    MessageID id;
    id.msgid=0;
    id.flexrayId.slotId=((data->at(2)&0x7)<<8)+data->at(3);
    switch (filter->filterType) {
    case IdFilterType::NoIdFilter:
        return true;
    case IdFilterType::IdSegment:
        if(filter->filterMode==0)
            return (id.msgid>=filter->idListForRead[0])&&(id.msgid<=filter->idListForRead[1]);
        else
            return !((id.msgid>=filter->idListForRead[0])&&(id.msgid<=filter->idListForRead[1]));
        break;
    case IdFilterType::IdMask:
    {
        uint32_t fil=  (filter->idListForRead[0])&filter->idListForRead[1];
        uint32_t recf=id.msgid&filter->idListForRead[1];
        if(filter->filterMode==0)
            return fil==recf;
        else
            return fil!=recf;
    }
    break;
    case IdFilterType::IdList: //按用户定义列表过滤
    {
        if(filter->filterMode==0)
            return contains(filter->idListForFilterCalc,id.msgid);
        else
            return !contains(filter->idListForFilterCalc,id.msgid);
        break;
    }
    default:
        break;
    }
    return false;
}

void FlexrayPort::recvDiagnoseMessage(const SPData &data)
{

}

int FlexrayPort::requestMsgIndex(const MessageID &id)
{
    int msgid=id.flexrayId.slotId<<16|id.flexrayId.offset<<8|id.flexrayId.repetition;
    int index=-1;
    auto iter=IdToIndex.find(msgid);
    if(iter!=IdToIndex.end())
    {
        index=iter->second;
    }
    else
    {
        for(int i=BEGINIDEX;i<ENDIDEX;i++)
        {
            if(!indexUsedVec.test(i))
            {
                index=i;
                indexUsedVec.set(i);
                IdToIndex[msgid]=index;
                break;
            }
        }
    }
    return index;
}

void FlexrayPort::removeMsgIndex(const MessageID &id)
{
    int msgid=id.flexrayId.slotId<<16|id.flexrayId.offset<<8|id.flexrayId.repetition;
    auto iter=IdToIndex.find(msgid);
    if(iter!=IdToIndex.end())
    {
        indexUsedVec.reset(iter->second);;
        IdToIndex.erase(iter);       
    }
    return;
}

int FlexrayPort::getMsgIndex(const MessageID &id)
{
    int msgid=id.flexrayId.slotId<<16|id.flexrayId.offset<<8|id.flexrayId.repetition;
    int index=-1;
    auto iter=IdToIndex.find(msgid);
    if(iter!=IdToIndex.end())
    {
        index=iter->second;
    }
    return index;
}

PortBasic::RecvResult FlexrayPort::recvDataMessage(const SPData &data, const std::string &portName)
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
            std::string msgName;

            int calcRet=Usermanager->calcFrameName(portName,msg->option.FrOption.cycleCount,msg->m_Id,msgName);
            if(!calcRet)
            {
                strncpy(msg->frameName,msgName.c_str(),120);
            }

            int dataleng=data->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
            msg->dataLeng=dataleng;
            memcpy(msg->data.normalLenData,data->data()+sizeof(MessageID)+3,dataleng);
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

void FlexrayPort::packDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    dest.emplace_back(Proto_FLEXRAY);
    packInstance(false, dest);

    c_uint8_t op=message->option.FrOption.frOption;
    op=(op<<3)|(message->m_Id.flexrayId.slotId>>8&0x7);
    dest.emplace_back(op);
    dest.emplace_back(message->m_Id.flexrayId.slotId);

    //flag 字节含义
    // - [7..3]: Reserved
    // - bit2: Tx Flag: 0: Event Triggered, 1: Time Triggered
    // - bit1: Channel A
    // - bit0: Channel B

    /// @date: 2026.01.22 change by mahg
    /// @brief:option中bit6，7字段控制哪个通道发送
    c_uint8_t fg=0;
    //bit2为0：代表发送1次
    if(op&0x80)//A通道
        SET_BIT(fg,1);
    if(op&0x40)//B通道
        SET_BIT(fg,0);
    //为了兼容以前的程序:在老程序中bit6，7没用，都为0，默认使用A通道发送
    if((op&0xc0)==0)
        SET_BIT(fg,1);
    dest.emplace_back(fg);
    dest.emplace_back(message->m_Id.flexrayId.offset);
    dest.emplace_back(message->m_Id.flexrayId.repetition);
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

void FlexrayPort::packDiagnoseDataFrame(const TxDataMessage *message, uByteArray &dest)
{

}

uByteArray FlexrayPort::packSendCommand(const uByteArray &command, bool isDiagnose, uByteArray &dest)
{    
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose)
        dest.emplace_back(Proto_GLOBAL);
    else
        dest.emplace_back(Proto_FLEXRAY);

    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return uByteArray(dest.begin()+size,dest.begin()+size+3);
}
