#ifndef IOPORT_H
#define IOPORT_H

#include "listensendport.h"

class IOPort : public ListenSendPort
{
public:
    IOPort(const std::string& portname,const PortOption& op ,c_uint16_t maxbuffer);
    ~IOPort();
    virtual bool protocolMatch(DeBusProtocol type)override;
    bool ifMessageMatchFilter(const SPData& data)override;
    void recvDiagnoseMessage(const SPData& data)override;
private:
    virtual void packDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    virtual uByteArray packSendCommand(const uByteArray& command,bool isDiagnose,uByteArray& dest)override;
};

#endif // IOPORT_H
