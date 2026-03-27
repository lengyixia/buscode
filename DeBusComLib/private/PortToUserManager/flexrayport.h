#ifndef FLEXRAYPORT_H
#define FLEXRAYPORT_H

#include "listensendport.h"
#include "GlobalDefine.h"

constexpr int MAXINDEX = 128;
constexpr int BEGINIDEX = 0x100;
constexpr int ENDIDEX = MAXINDEX+BEGINIDEX;

class FlexrayPort : public ListenSendPort
{
public:
    using ListenSendPort::ListenSendPort;

    ~FlexrayPort();
    virtual bool protocolMatch(DeBusProtocol type)override;
    bool ifMessageMatchFilter(const SPData& data)override;
    void recvDiagnoseMessage(const SPData& data)override;
    int requestMsgIndex(const MessageID& id); //申请一个 frmsg 的index,或者返回已有的index
    void removeMsgIndex(const MessageID& id); //删除一个 frmsg 的index,或者返回-1，如果没有此ID
    int getMsgIndex(const MessageID& id); //查询msg对应的index，没有时返回 -1]
    RecvResult recvDataMessage(const SPData& data,const std::string& portName);
private:
    virtual void packDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    virtual uByteArray packSendCommand(const uByteArray& command,bool isDiagnose,uByteArray& dest)override;

    //存储当前配置的index和id映射表，初始化为0
    std::vector<bool> indexUsedVec=std::vector<bool>(ENDIDEX,false);
    std::map<int/*slotidoffsetrepe*/,c_uint16_t/*index*/> IdToIndex;

};

#endif // FLEXRAYPORT_H
