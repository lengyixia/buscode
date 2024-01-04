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

void FlexrayPort::packDataFrame(const TxDataMessage *message, bool isDiagnose, wbByteArray &dest)
{
    packDataHead(dest);
    dest.emplace_back(WizbusFLEXRAY);
    packInstance(false, dest);
    dest.emplace_back(char(0x0));
    wbByteArray id;
    changeEndian(message->m_Id.msgid,id);
    dest.insert(dest.end(),id.begin(),id.end());
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

wbByteArray FlexrayPort::packSendCommand(const wbByteArray &command, bool isDiagnose, wbByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose&0x1)
        dest.emplace_back(WizbusGLOBAL);
    else
        dest.emplace_back(WizbusFLEXRAY);
    packInstance(true, dest);
     //Flexray对于 0x10命令需特殊处理，需计算并插入index
    dest.emplace_back(command.at(0));
    if(command.at(0)==0x10)
    {
        if(command.size()<=3) //不是配置的数据
        {

        }
        //获取消息身份
        int id=((command.at(3)&0x03)<<8|command.at(4))<<16|command.at(6)|command.at(7);
        char index=0;
        if(IdToIndex.find(id)!=IdToIndex.end())
        {
            index=IdToIndex.at(id);
        }
        else
        {
            for(int i=0;i<MAXINDEX;i++)
            {
                if(!indexUsed[i])
                {
                    index=i;
                    break;
                }
            }
        }
        dest.emplace_back(0x01);
        dest.emplace_back(index);
    }
    dest.insert(dest.end(),command.begin()+1,command.end());
    return wbByteArray(dest.begin()+size,dest.begin()+size+3);
}
