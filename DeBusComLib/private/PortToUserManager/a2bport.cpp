#include "a2bport.h"

A2Bport::~A2Bport()
{

}

bool A2Bport::protocolMatch(DeBusProtocol type)
{
    return type==Proto_A2B||type==Proto_GLOBAL;
}

bool A2Bport::ifMessageMatchFilter(const SPData &data)
{
    return true;
}

void A2Bport::recvDiagnoseMessage(const SPData &data)
{
    return;
}

void A2Bport::packDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    dest.emplace_back(Proto_A2B);//协议头
    packInstance(false, dest);
    /// @date: 2025.11.13 change by mahg
    /// @brief:如果用户错把bit0 置为1，下位机上传时不会修改，会当成负载率数据
    dest.emplace_back(message->option.IoOption.ioOption);
    uint32_t mid=0;
    dest.insert(dest.end(),(char*)&mid,(char*)&mid+sizeof(mid));
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

void A2Bport::packDiagnoseDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    return;
}

uByteArray A2Bport::packSendCommand(const uByteArray &command, bool isDiagnose, uByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    dest.emplace_back(Proto_A2B);
    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return uByteArray(dest.begin()+size,dest.begin()+size+3);
}

PortBasic::RecvResult A2Bport::recvDataMessage(const SPData &data, const std::string &portName)
{
    return RecvSuccess;
}
