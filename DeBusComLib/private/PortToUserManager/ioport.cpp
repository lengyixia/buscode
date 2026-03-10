#include "ioport.h"
#include "factoryglobal.h"

IOPort::~IOPort()
{

}

bool IOPort::protocolMatch(DeBusProtocol type)
{
    return type==Proto_IOControl||type==Proto_GLOBAL;
}

bool IOPort::ifMessageMatchFilter(const SPData &data)
{
    return true;
}

void IOPort::recvDiagnoseMessage(const SPData &data)
{
    return;
}

void IOPort::setIOVlaueCallback(IOValueCallbakerObj cb)
{
    iovalueCb=cb;
}

int IOPort::readIOValue(IOValue *value, int *number)
{

}


PortBasic::RecvResult IOPort::recvDataMessage(const SPData &data, const std::string &portName)
{

}

void IOPort::packDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    dest.emplace_back(Proto_IOControl);//协议头
    packInstance(false, dest);
    /// @date: 2025.11.13 change by mahg
    /// @brief:如果用户错把bit0 置为1，下位机上传时不会修改，会当成负载率数据
    dest.emplace_back(message->option.IoOption.ioOption);
    uint32_t mid=0;
    dest.insert(dest.end(),(char*)&mid,(char*)&mid+sizeof(mid));
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

void IOPort::packDiagnoseDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    return;
}

uByteArray IOPort::packSendCommand(const uByteArray &command, bool isDiagnose, uByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    dest.emplace_back(Proto_IOControl);
    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return uByteArray(dest.begin()+size,dest.begin()+size+3);
}
