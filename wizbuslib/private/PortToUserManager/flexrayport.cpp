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
