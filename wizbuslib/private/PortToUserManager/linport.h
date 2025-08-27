#ifndef LINPORT_H
#define LINPORT_H

#include "listensendport.h"
#include "GlobalDefine.h"
#include <memory>
#include <condition_variable>
#include <thread>

struct ScheduleData{
    LINID id;
    std::vector<uint8_t> txdata;
    bool useUserChecksum;
    uint32_t m_delay;
    ScheduleData(LINID lid,uint8_t* data,uint8_t len,bool UserChecksum,uint8_t sum,uint32_t delay):
        id(lid),txdata(data,data+len),useUserChecksum(UserChecksum),m_delay(delay){
        if(useUserChecksum)
          txdata.push_back(sum);
    }
};

typedef std::list<ScheduleData>ScheduleTable;

typedef std::unique_ptr<ScheduleTable> Pst;

enum LIN_VERSION{
    LIN1_3 = 0,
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
    virtual int sendDiagnoseData(TxDataMessage* message, uint32_t maxWaitTime)override;
    virtual int sendDiagnoseDataWaitResp(TxDataMessage* message,
                                         uint32_t maxSendReqTime,
                                         bool needResp,
                                         uint32_t usedForLin,
                                         wbByteArray& resp,
                                         uint8_t &recvNRC78,
                                         uint32_t maxRecvTime,
                                         uint32_t NRC78WaitTime)override;


    void creatSchedule(const std::string& name);
    void destroySchedule(const std::string& name);
    int addScheduleData(const std::string& name,const ScheduleData& data);
    int removeScheduleData(const std::string& name ,LINID id);

    int startSchedule(const std::string& name);
    void stopSchedule();
private:
    virtual void packDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,wbByteArray& dest)override;
    virtual wbByteArray packSendCommand(const wbByteArray& command,bool isDiagnose,wbByteArray& dest)override;
    DOLINDATA_FUNCTION_OBJ doLinRecvCallBack;

    std::map<std::string,Pst> ScheduleMap;
    std::string currentRunningSchedule;
    std::condition_variable runCondition;
    std::thread ScheduleThread;
    bool ScheduleRunningState=false;
    std::mutex ScheduleMutex;

    void runSchedule(const ScheduleTable& table);
    int dealDiagResp(const TxDataMessage& msg3d,std::unique_lock<std::mutex>& lock,wbByteArray& respData,uint8_t& recv78Times,int nrc78waitime);

};

#endif // LINPORT_H
