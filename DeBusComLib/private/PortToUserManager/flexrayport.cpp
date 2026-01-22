#include "flexrayport.h"
#include "global/factoryglobal.h"
FlexrayPort::FlexrayPort(const std::string &portname, const PortOption & opti, c_uint16_t maxbuffer):
ListenSendPort(portname,opti,maxbuffer)
{
    for(int i=0;i<MAXINDEX;i++)
        indexUsed[i]=false;
}

FlexrayPort::~FlexrayPort()
{

}

bool FlexrayPort::protocolMatch(DeBusProtocol type)
{
    return type==Proto_FLEXRAY||type==Proto_GLOBAL;
}

bool FlexrayPort::ifMessageMatchFilter(const SPData &data)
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

    MessageID id;
    id.msgid=0;
    id.flexrayId.slotId=((data->at(2)&0x7)<<8)+data->at(3);
    switch (filter->filterType) {
    case IdFilterType::NoIdFilter:
        return true;
    case IdFilterType::IdSegment:
        if(filter->filterMode==0)
            return (id.msgid>=filter->idList[0])&&(id.msgid<=filter->idList[1]);
        else
            return !((id.msgid>=filter->idList[0])&&(id.msgid<=filter->idList[1]));
        break;
    case IdFilterType::IdMask:
    {
        uint32_t fil=  (filter->idList[0])&filter->idList[1];
        uint32_t recf=id.msgid&filter->idList[1];
        if(filter->filterMode==0)
            return fil==recf;
        else
            return fil!=recf;
    }
    break;
    case IdFilterType::IdList: //按用户定义列表过滤
    {
        if(filter->filterMode==0)
            return contains(filter->idList,id.msgid);
        else
            return !contains(filter->idList,id.msgid);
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
        for(int i=0;i<MAXINDEX;i++)
        {
            if(!indexUsed[i])
            {
                index=i;
                indexUsed[i]=true;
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
        indexUsed[iter->second]=false;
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
    if(op&0x80)
        SET_BIT(fg,1);
    if(op&0x40)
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
