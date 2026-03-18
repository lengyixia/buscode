#ifndef A2BPORT_H
#define A2BPORT_H

#include "listensendport.h"

class A2Bport : public ListenSendPort
{
public:
    using ListenSendPort::ListenSendPort;
    ~A2Bport();
    virtual bool protocolMatch(DeBusProtocol type)override;
    bool ifMessageMatchFilter(const SPData& data)override;
    void recvDiagnoseMessage(const SPData& data)override;
    RecvResult recvDataMessage(const SPData& data,const std::string& portName);

private:
    virtual void packDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    virtual uByteArray packSendCommand(const uByteArray& command,bool isDiagnose,uByteArray& dest)override;
};

#endif // A2BPORT_H
