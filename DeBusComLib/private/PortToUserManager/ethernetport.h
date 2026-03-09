#ifndef ETHERNETPORT_H
#define ETHERNETPORT_H

#include "listensendport.h"
#include "GlobalDefine.h"

class EthernetPort : public ListenSendPort
{
public:
    using ListenSendPort::ListenSendPort;//使用继承构造函数
    ~EthernetPort();
     virtual bool protocolMatch(DeBusProtocol type)override;
    void recvDiagnoseMessage(const SPData& data)override;
    RecvResult recvDataMessage(const SPData& data,const std::string& portName);
private:
    virtual void packDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    virtual uByteArray packSendCommand(const uByteArray& command,bool isDiagnose,uByteArray& dest)override;

};

#endif // ETHERNETPORT_H
