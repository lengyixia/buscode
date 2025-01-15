#ifndef LINPORT_H
#define LINPORT_H

#include "listensendport.h"
#include "GlobalDefine.h"

struct ScheduleData{
    LINID id;
    std::vector<uint8_t>data;
    bool useUserChecksum;
    uint8_t checkSum;
    uint32_t delay;
};

typedef std::list<ScheduleData>ScheduleTable;


enum LIN_VERSION{
    LIN1_3 =0,
    LIN2_0
};

class LinPort : public ListenSendPort
{
public:
    LinPort(const std::string &portname,const PortOption& op,uint16_t maxbuffer);
    ~LinPort();
    virtual bool protocolMatch(WizbusProtocol type)override;
    void recvDiagnoseMessage(const SPData& data) override;
    void setDoLinRecvFunction(DOLINDATA_FUNCTION_OBJ obj);
    void clearDoLinRecvFunction();
    /// @date: 2024.09.12 change by mahg
    /// @brief:解决发3D时下位机不回复，提示超时问题
    virtual int sendDiagnoseData(TxDataMessage* message, uint32_t maxWaitTime);
private:
    virtual void packDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    virtual wbByteArray packSendCommand(const wbByteArray& command,bool isDiagnose,wbByteArray& dest)override;
    DOLINDATA_FUNCTION_OBJ doLinRecvCallBack;

    std::map<std::string,ScheduleTable> ScheduleMap;
};

#endif // LINPORT_H
