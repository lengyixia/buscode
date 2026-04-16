#ifndef LINPORT_H
#define LINPORT_H

#include "listensendport.h"
#include "GlobalDefine.h"
#include <memory>
#include <condition_variable>
#include <thread>

enum class ScheduleDataType{
    NORMALLINDATA,
    DIAGREQUEST
};
class ScheduleDataBase
{
protected:
    ScheduleDataBase(ScheduleDataType tp):dataType(tp){}
public:
    const ScheduleDataType dataType;
};

class NormalScheduleData:public ScheduleDataBase{
public:
    LINID id;
    std::vector<uint8_t> txdata;
    bool useUserChecksum;
    uint32_t m_delay;
    NormalScheduleData(LINID lid,uint8_t* data,uint8_t len,bool UserChecksum,uint8_t sum,uint32_t delay):
        ScheduleDataBase(ScheduleDataType::NORMALLINDATA),id(lid),txdata(data,data+len),useUserChecksum(UserChecksum),m_delay(delay){
        if(useUserChecksum)
          txdata.push_back(sum);
    }
};
class DiagScheduleData:public ScheduleDataBase{
public:
    std::string name;
    std::vector<uint8_t> reqData;
    bool useNad7f;
    c_uint32_t  maxSendReqTime; //ms，发送3C和数据最长等待时间
    bool   needResp;      //是否需要接收回复
    c_uint16_t  recvRespDelay; //ms，发送万3C数据到发送3D等待的时间
    c_uint32_t  maxRecvRespTime; //ms，第一次接收到回复最长等待时间
    c_uint32_t  maxTimeIfNRC78;//ms，回复78时继续等待的时间
    uint32_t m_delay;
    LinDiagScheduleRespCb respCallBack;
    DiagScheduleData(const char* diagName,const uint8_t* data,int dataLen):ScheduleDataBase(ScheduleDataType::DIAGREQUEST),
        name(diagName),reqData(data,data+dataLen)
    {

    }
    DiagScheduleData(const char* diagName,const LinDiagScheduleTableMsg* msg):
        ScheduleDataBase(ScheduleDataType::DIAGREQUEST),reqData(msg->reqData,msg->reqData+msg->reqDataLen),
        useNad7f(msg->useNad7f),maxSendReqTime(msg->maxSendReqTime),needResp(msg->needResp),
        recvRespDelay(msg->recvRespDelay),maxRecvRespTime(msg->maxRecvRespTime),
        maxTimeIfNRC78(msg->maxTimeIfNRC78),m_delay(msg->delay),respCallBack(msg->respCallBack){
        if(diagName)
            name=std::string(diagName);
        }
};
using PScheduleData=std::shared_ptr<ScheduleDataBase>;
typedef std::vector<PScheduleData>ScheduleTable;

struct Pst{
    std::string tableName;
    bool enable=true;
    ScheduleTable table;
};

enum LIN_VERSION{
    LIN1_3 = 0,
    LIN2_0
};

class LinPort : public ListenSendPort
{
public:
    using ListenSendPort::ListenSendPort;
    ~LinPort();
    virtual bool protocolMatch(DeBusProtocol type)override;
    void recvDiagnoseMessage(const SPData& data) override;
    void setDoLinRecvFunction(DIAGDATA_FUNCTION_OBJ obj);
    void clearDoLinRecvFunction();
    RecvResult recvDataMessage(const SPData& data,const std::string& portName);
    /// @date: 2024.09.12 change by mahg
    /// @brief:解决发3D时下位机不回复，提示超时问题
    virtual int sendDiagnoseData(const TxDataMessage* message, uint32_t maxWaitTime)override;
    virtual int sendDiagnoseDataWaitResp(const TxDataMessage* message,
                                         uint32_t maxSendReqTime,
                                         bool needResp,
                                         uint32_t usedForLin,
                                         uByteArray& resp,
                                         uint8_t &recvNRC78,
                                         uint32_t maxRecvTime,
                                         uint32_t NRC78WaitTime)override;


    int creatSchedule(const std::string& name);
    int destroySchedule(const std::string& name);
    int addScheduleData(const std::string& name,PScheduleData& data);
    int changeScheduleData(const std::string& name,PScheduleData& data);
    int removeScheduleData(const std::string& name ,LINID id);
    int removeScheduleData(const std::string& name ,const std::string& diagName);
    int setSchetableEnabled(const std::string& name, bool enable);
    int startSchedule();
    void stopSchedule();
private:
    virtual void packDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    void packDiagnoseDataFrame(const TxDataMessage* message,uByteArray& dest)override;
    virtual uByteArray packSendCommand(const uByteArray& command,bool isDiagnose,uByteArray& dest)override;
    DIAGDATA_FUNCTION_OBJ doLinRecvCallBack;

    std::vector<Pst> ScheduTableList;
    std::condition_variable runCondition;
    std::thread ScheduleThread;
    bool ScheduleRunningState=false;
    std::mutex ScheduleMutex;

    void runSchedule();
    int dealDiagResp(const TxDataMessage& msg3d,std::unique_lock<std::mutex>& lock,uByteArray& respData,uint8_t& recv78Times,int nrc78waitime);
};

#endif // LINPORT_H
