#ifndef ETHERNETPORT_H
#define ETHERNETPORT_H

#include "listensendport.h"
#include "GlobalDefine.h"

class EthernetPort : public ListenSendPort
{
public:
    EthernetPort(const std::string &portname,const PortOption& opt, wb_uint16_t maxbuffer);
    ~EthernetPort();
     virtual bool protocolMatch(WizbusProtocol type)override;
    void recvDiagnoseMessage(const SPData& data)override;
private:
    virtual void packDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    virtual wbByteArray packSendCommand(const wbByteArray& command,bool isDiagnose,wbByteArray& dest)override;

};

#endif // ETHERNETPORT_H
