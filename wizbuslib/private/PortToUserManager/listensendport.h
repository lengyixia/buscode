#ifndef LISTENSENDPORT_H
#define LISTENSENDPORT_H

#include "portbasic.h"
#include "GlobalDefine.h"

using namespace wizbus;
typedef std::function<bool(const SPData&)> RESPONSE_FUNCTION;
class ListenSendPort : public PortBasic
{
public:
    ListenSendPort(const std::string& portName,const PortOption&,int maxbuffer);
    virtual ~ListenSendPort();
    void setWizbusProtocol(WIZBUS_PROTOCOL_VERSION ver);
    int sendData(TxDataMessage* message);
    /// @date: 2024.09.12 change by mahg
    /// @brief:改为虚函数，在linport中重写此函数，解决LIN 诊断发 3D下位机不回复提示超时问题
    virtual int sendDiagnoseData(TxDataMessage* message, uint32_t maxWaitTime);
    virtual int sendDiagnoseDataWaitResp(TxDataMessage* message, uint32_t maxSendReqTime, bool needResp, uint32_t usedForLin , wbByteArray& resp, uint8_t &recvNRC78, uint32_t maxRecvTime, uint32_t NRC78WaitTime);
    //每一个端口都可以发送本端口的配置命令或设备配置命令
    int sendCommand(const wbByteArray &message, bool isDiagnose);//发送配置信息
    int sendCommandWaitAnswer(const wbByteArray &command,bool isDiagnose, wbByteArray& answer, uint32_t waittime);
    virtual void recvDiagnoseMessage(const SPData& data)=0;
    int readOneDiagnoseMessages(wbByteArray& msg, int waitTime);//读取数据
    virtual bool protocolMatch(WizbusProtocol type)=0;
    virtual void recieveCommanAnswer(const SPData&);
    void setEnalbePolling(bool v) override;
    void clearRxBuffer()override;
    void clearDiagRespBuffer()override;
    void updatePortOption();
    std::string getDeviceName();
    //获取端口属于第几路
    char getPortInstance();
    virtual void packDataFrame(const TxDataMessage* message,wbByteArray& dest)=0;
    virtual void packDiagnoseDataFrame(const TxDataMessage* message,wbByteArray& dest)=0;
protected:    
    //发送端口配置相关命令
    virtual wbByteArray packSendCommand(const wbByteArray& command,bool isDiagnose,wbByteArray& dest)=0;
    void packSendData(const TxDataMessage* message ,wbByteArray& dest);
    void packSendDiagnoseData(const TxDataMessage* message,wbByteArray& dest);
    void packDataHead(wbByteArray& dest);//组装数据头部
    void packInstance(bool isComannd,wbByteArray& dest);//组装协议实例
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
    DevData DeviceDiagnoseData;//诊断数据
    SPData diagRespDataThisTime;
    enum RespState{
        DoNotWaitForResp=0,
        IsWaitingForResp,
        RespIsRecieved
    };
    std::atomic<RespState> RespIsRecv=DoNotWaitForResp;
    int dealDiagResp(std::unique_lock<std::mutex>& lock, wbByteArray& respData, uint8_t &recv78Times, int);
private:


};


#endif // LISTENSENDPORT_H
