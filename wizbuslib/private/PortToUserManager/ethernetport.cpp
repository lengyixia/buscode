#include "ethernetport.h"

EthernetPort::EthernetPort(const std::string &portname, const PortOption &opt, wb_uint16_t maxbuffer):
ListenSendPort(portname,opt,maxbuffer)
{

}

EthernetPort::~EthernetPort()
{

}

void EthernetPort::packDataFrame(const TxDataMessage *message, bool isDiagnose, wbByteArray &dest)
{
    //ETHERNET 待补充
}

wbByteArray EthernetPort::packSendCommand(const wbByteArray &command, bool isDiagnose, wbByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose)
         dest.emplace_back(WizbusGLOBAL);
     else
         dest.emplace_back(WizbusETHERNET);

    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return wbByteArray(dest.begin()+size,dest.begin()+size+3);
}

bool EthernetPort::protocolMatch(WizbusProtocol type)
{
    return type==WizbusETHERNET||type==WizbusGLOBAL;
}

void EthernetPort::recvDiagnoseMessage(const SPData &data)
{

}

