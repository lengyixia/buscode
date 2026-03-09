#include "ethernetport.h"

EthernetPort::~EthernetPort()
{

}

void EthernetPort::packDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    //ETHERNET 待补充
}

void EthernetPort::packDiagnoseDataFrame(const TxDataMessage *message, uByteArray &dest)
{

}


uByteArray EthernetPort::packSendCommand(const uByteArray &command, bool isDiagnose, uByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose)
         dest.emplace_back(Proto_GLOBAL);
     else
         dest.emplace_back(Proto_ETHERNET);

    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return uByteArray(dest.begin()+size,dest.begin()+size+3);
}

bool EthernetPort::protocolMatch(DeBusProtocol type)
{
    return type==Proto_ETHERNET||type==Proto_GLOBAL;
}

void EthernetPort::recvDiagnoseMessage(const SPData &data)
{

}

PortBasic::RecvResult EthernetPort::recvDataMessage(const SPData &data, const std::string &portName)
{
    return NotListend;
}

