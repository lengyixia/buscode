#ifndef LISTENSENDPORT_H
#define LISTENSENDPORT_H

#include "portbasic.h"
#include "GlobalDefine.h"

using namespace DeBusDevice;
typedef std::function<bool(const SPData&)> RESPONSE_FUNCTION;
typedef std::function<void(int/*diag ret*/,const uByteArray& respData)> DEAL_UDS_RESP_FUNC;
class ListenSendPort : public PortBasic
{
public:
    ListenSendPort(const std::string& portName,const PortOption&,int maxbuffer);
    virtual ~ListenSendPort();
    int sendData(const TxDataMessage* message);
    /// @date: 2024.09.12 change by mahg
    /// @brief:改为虚函数，在linport中重写此函数，解决LIN 诊断发 3D下位机不回复提示超时问题
    virtual int sendDiagnoseData(const TxDataMessage* message, uint32_t maxWaitTime);
    virtual int sendDiagnoseDataWaitResp(const TxDataMessage* message, uint32_t maxSendReqTime, bool needResp, uint32_t usedForLin , uByteArray& resp, uint8_t &recvNRC78, uint32_t maxRecvTime, uint32_t NRC78WaitTime);
    //每一个端口都可以发送本端口的配置命令或设备配置命令
    int sendCommand(const uByteArray &message, bool isDiagnose);//发送配置信息
    int sendCommandWaitAnswer(const uByteArray &command,bool isDiagnose, uByteArray& answer, uint32_t waittime);
    virtual void recvDiagnoseMessage(const SPData& data)=0;
    int readOneDiagnoseMessages(uByteArray& msg, int waitTime);//读取数据
    virtual bool protocolMatch(DeBusProtocol type)=0;
    virtual void recieveCommanAnswer(const SPData&);
    void setEnalbePolling(bool v) override;
    void clearRxBuffer()override;
    void clearDiagRespBuffer()override;
    void updatePortOption();
    //获取端口属于第几路
    char getPortInstance();
    virtual void packDataFrame(const TxDataMessage* message,uByteArray& dest)=0;
    virtual void packDiagnoseDataFrame(const TxDataMessage* message,uByteArray& dest)=0;
    int startAutoTesterPresent(uint8_t option,uint32_t maxDelay,DEAL_UDS_RESP_FUNC respCallbakc);
    int stopAutoTestPresent();

    void setCalcFrameNameFunc(IdCalcFunc func);
protected:    
    //发送端口配置相关命令
    virtual uByteArray packSendCommand(const uByteArray& command,bool isDiagnose,uByteArray& dest)=0;
    void packSendData(const TxDataMessage* message ,uByteArray& dest);
    void packSendDiagnoseData(const TxDataMessage* message,uByteArray& dest);
    void packDataHead(uByteArray& dest);//组装数据头部
    void packInstance(bool isComannd,uByteArray& dest);//组装协议实例
    std::string m_portName;

    RESPONSE_FUNCTION portCommadRequestFunction;

    std::condition_variable cv;
    std::mutex m_mutex;
    std::mutex funcExecMutex;
    //存储该端口的详细信息，在端口变化时会更新,为防止多线程访问问题，此处定义一个portOptionChangFlag变量作为该值变化的指示
    PortOption portOption;
    std::atomic_int8_t portOptionChangFlag=true;


    void clearRawDataBufer(std::vector<PPortNameData>& throwAway);
    void clearDiagnoseDataBufer(std::vector<PPortNameData>& throwAway);
    /// @date: 2024.08.16 change by mahg
    /// @brief:mahg添加发送诊断数据后需要接收下位机返回再返回
    std::mutex diagnoseMutex;
    std::mutex recvDiagnoseDataMutex;
    /// @date: 2024.08.16 change by mahg
    /// @brief:mahg添加发送诊断数据后需要接收下位机返回再返回
    std::condition_variable diagnoseCv;
    std::atomic<int32_t> sendDiagnoseRet;
    std::atomic<bool> devRespRecved=false;
    std::atomic<bool> reqSended=false;
    DevData DeviceDiagnoseData;//诊断数据
    SPData diagRespDataThisTime;
    enum RespState{
        DoNotWaitForResp=0,
        IsWaitingForResp,
        RespIsRecieved
    };
    std::atomic<RespState> RespIsRecv=DoNotWaitForResp;
    int dealDiagResp(std::unique_lock<std::mutex>& lock, uByteArray& respData, uint8_t &recv78Times, int);

    std::chrono::steady_clock::time_point lastSendReqTime;
    std::atomic_bool needDiagResp=false;

private:
    bool isAutoTesterRunning=false;
    std::thread sendAutoTesterPresentThread;



};


#endif // LISTENSENDPORT_H
