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
    bool ifMessageMatchFilter(const SPData& data)override;
    void recvDiagnoseMessage(const SPData& data)override;
    int requestMsgIndex(const MessageID& id,bool willDelete); //申请一个 frmsg 的index,或者返回已有的index
    int getMsgIndex(const MessageID& id); //查询msg对应的index，没有时返回 -1]


private:
    virtual void packDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    virtual wbByteArray packSendCommand(const wbByteArray& command,bool isDiagnose,wbByteArray& dest)override;

    //存储当前配置的index和id映射表
    bool indexUsed[MAXINDEX];
    std::map<int/*slotidoffsetrepe*/,int/*index*/> IdToIndex;


};

#endif // FLEXRAYPORT_H
