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
    return wbByteArray();
}

bool EthernetPort::protocolMatch(WizbusProtocol type)
{
    return type==WizbusETHERNET||type==WizbusGLOBAL;
}

void EthernetPort::recvDiagnoseMessage(const SPData &data)
{

}

