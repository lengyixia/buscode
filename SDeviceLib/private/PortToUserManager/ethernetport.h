#ifndef ETHERNETPORT_H
#define ETHERNETPORT_H

#include "listensendport.h"
#include "GlobalDefine.h"

class EthernetPort : public ListenSendPort
{
public:
    EthernetPort(const std::string &portname,const PortOption& opt, c_uint16_t maxbuffer);
    ~EthernetPort();
     virtual bool protocolMatch(SDeviceProtocol type)override;
    void recvDiagnoseMessage(const SPData& data)override;
private:
    virtual void packDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    virtual uByteArray packSendCommand(const uByteArray& command,bool isDiagnose,uByteArray& dest)override;

};

#endif // ETHERNETPORT_H
