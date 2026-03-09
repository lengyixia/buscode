#ifndef CANPORT_H
#define CANPORT_H
#include "listensendport.h"
#include "GlobalDefine.h"

class CanPort : public ListenSendPort
{
public:
    //使用继承构造函数
    using ListenSendPort::ListenSendPort;
   ~CanPort();
    virtual bool protocolMatch(DeBusProtocol type)override;
    bool ifMessageMatchFilter(const SPData& data)override;
    void setDoCanRecvFunc(DIAGDATA_FUNCTION_OBJ);
    void clearDoCanRecvFunc();
    void recvDiagnoseMessage(const SPData& data)override;
    RecvResult recvDataMessage(const SPData& data,const std::string& portName);
private:
    virtual void packDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    //option: bit0: 为是否是全局设置，bit1：指示是否为 canfd设置，bit2：指示是否为 ISO6765-2 设定
    virtual uByteArray packSendCommand(const uByteArray& command,bool isDiagnose,uByteArray& dest)override;
    DIAGDATA_FUNCTION_OBJ f_DiagnoseData=nullptr; //处理诊断数据的回调函数


};

#endif // CANPORT_H
