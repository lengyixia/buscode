#ifndef CANPORT_H
#define CANPORT_H
#include "listensendport.h"
#include "GlobalDefine.h"

class CanPort : public ListenSendPort
{
public:
    CanPort(const std::string& portname,const PortOption& op ,wb_uint16_t maxbuffer);
   ~CanPort();
    virtual bool protocolMatch(WizbusProtocol type)override;
    bool ifMessageMatchFilter(const SPData& data)override;
    void setDoCanRecvFunc(DOCANDATA_FUNCTION_OBJ);
    void clearDoCanRecvFunc();
    void recvDiagnoseMessage(const SPData& data)override;
private:
    virtual void packDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    //option: bit0: 为是否是全局设置，bit1：指示是否为 canfd设置，bit2：指示是否为 ISO6765-2 设定
    virtual wbByteArray packSendCommand(const wbByteArray& command,bool isDiagnose,wbByteArray& dest)override;
    DOCANDATA_FUNCTION_OBJ f_DiagnoseData=nullptr; //处理诊断数据的回调函数
};

#endif // CANPORT_H
