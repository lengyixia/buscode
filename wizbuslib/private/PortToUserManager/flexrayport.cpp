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
    packDataHead(dest);
    dest.emplace_back(WizbusFLEXRAY);
    packInstance(false, dest);
    wb_uint16_t slotid=message->m_Id.flexrayId.slotId;
    wbByteArray id;
    changeEndian(slotid,id);
    dest.insert(dest.end(),id.begin(),id.end());
    dest.emplace_back(message->option.FrOption.frOption);//flag
    dest.emplace_back(message->m_Id.flexrayId.offset);
    dest.emplace_back(message->m_Id.flexrayId.repetition);
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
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
