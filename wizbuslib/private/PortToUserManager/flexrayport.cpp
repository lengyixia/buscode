#include "flexrayport.h"
#include "global/factoryglobal.h"
FlexrayPort::FlexrayPort(const std::string &portname, const PortOption & opti, wb_uint16_t maxbuffer):
ListenSendPort(portname,opti,maxbuffer)
{
    for(int i=0;i<MAXINDEX;i++)
        indexUsed[i]=false;
}

FlexrayPort::~FlexrayPort()
{

}

bool FlexrayPort::protocolMatch(WizbusProtocol type)
{
    return type==WizbusFLEXRAY||type==WizbusGLOBAL;
}

bool FlexrayPort::ifMessageMatchFilter(const SPData &data)
{
    std::unique_lock<std::mutex> lock(filterMutex);
    auto filter=msgFilterMap[(WizbusProtocol)data->at(0)];
    if(!filter)
        return true;
    bool istx=data->at(1)&0x40;
    switch (filter->directionFilter) {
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

    MessageID id;
    id.msgid=0;
    id.flexrayId.slotId=((data->at(2)&0x7)<<8)+data->at(3);
    switch (filter->filterType) {
    case 0:
        if(filter->filterMode==0)
            return (id.msgid>=filter->idList[0])&&(id.msgid<=filter->idList[1]);
        else
            return !((id.msgid>=filter->idList[0])&&(id.msgid<=filter->idList[1]));
        break;
    case 1:
    {
        uint32_t fil=  (filter->idList[0])&filter->idList[1];
        uint32_t recf=id.msgid&filter->idList[1];
        if(filter->filterMode==0)
            return fil==recf;
        else
            return fil!=recf;
    }
    break;
    case 2: //按用户定义列表过滤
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

int FlexrayPort::requestMsgIndex(const MessageID &id, bool willDelete)
{
    int msgid=id.flexrayId.slotId<<16|id.flexrayId.offset<<8|id.flexrayId.repetition;
    int index=-1;
    if(IdToIndex.find(msgid)!=IdToIndex.end())
    {
        index=IdToIndex.at(msgid);
        if(willDelete)
        {
            IdToIndex.erase(msgid);
            indexUsed[index]=false;
        }
    }
    else
    {
        for(int i=0;i<MAXINDEX;i++)
        {
            if(!indexUsed[i])
            {
                index=i;
                if(!willDelete)
                {
                    indexUsed[i]=true;
                    IdToIndex[msgid]=index;
                }
                break;
            }
        }
    }
    return index;
}

int FlexrayPort::getMsgIndex(const MessageID &id)
{
    int msgid=id.flexrayId.slotId<<16|id.flexrayId.offset<<8|id.flexrayId.repetition;
    int index=-1;
    if(IdToIndex.find(msgid)!=IdToIndex.end())
    {
        index=IdToIndex.at(msgid);
    }
    return index;
}

void FlexrayPort::packDataFrame(const TxDataMessage *message, bool isDiagnose, wbByteArray &dest)
{
    dest.emplace_back(WizbusFLEXRAY);
    packInstance(false, dest);

    wb_uint8_t op=message->option.FrOption.frOption;
    op=(op<<3)|(message->m_Id.flexrayId.slotId>>8&0x7);
    dest.emplace_back(op);
    dest.emplace_back(message->m_Id.flexrayId.slotId);

    //flag 字节含义
    // - [7..3]: Reserved
    // - bit2: Tx Flag: 0: Event Triggered, 1: Time Triggered
    // - bit1: Channel A
    // - bit0: Channel B

    wb_uint8_t flag=0x02;
    dest.emplace_back(flag);
    dest.emplace_back(message->m_Id.flexrayId.offset);
    dest.emplace_back(message->m_Id.flexrayId.repetition);
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
    /// @date: 2024.03.27 change by mahg
    /// @brief:添加对 flexray长帧的处理，添加长帧标识
    if(message->dataLen>64)
    {
        dest.push_back(0xf8);
        dest.push_back(0xcc);
        dest.push_back(0x80);
        dest.push_back(0x10);
    }
}

wbByteArray FlexrayPort::packSendCommand(const wbByteArray &command, bool isDiagnose, wbByteArray &dest)
{    
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose)
        dest.emplace_back(WizbusGLOBAL);
    else
        dest.emplace_back(WizbusFLEXRAY);

    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return wbByteArray(dest.begin()+size,dest.begin()+size+3);
}
