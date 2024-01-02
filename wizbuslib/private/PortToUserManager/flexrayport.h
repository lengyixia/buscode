#ifndef FLEXRAYPORT_H
#define FLEXRAYPORT_H

#include "listensendport.h"
#include "GlobalDefine.h"

#define MAXINDEX 128
class FlexrayPort : public ListenSendPort
{
public:
    FlexrayPort(const std::string &portname,const PortOption&, wb_uint16_t maxbuffer);
    ~FlexrayPort();
    virtual bool protocolMatch(WizbusProtocol type)override;
    void recvDiagnoseMessage(const SPData& data)override;
private:
    virtual void packDataFrame(const TxDataMessage* message,bool isDiagnose,wbByteArray& dest)override;
    virtual wbByteArray packSendCommand(const wbByteArray& command,bool isDiagnose,wbByteArray& dest)override;

    //存储当前配置的index和id映射表
    bool indexUsed[MAXINDEX];
    std::map<int/*slotidoffsetrepe*/,int/*index*/> IdToIndex;

};

#endif // FLEXRAYPORT_H
