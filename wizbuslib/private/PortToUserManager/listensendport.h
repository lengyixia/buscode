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
    /// @date: 2023.09.25 change by mahg
    /// @brief:发送诊断消息时，也不等返回
//    int sendData(TxDataMessage* message, bool isDiagnose, wbByteArray *resp);
    int sendData(TxDataMessage* message, bool isDiagnose);
    //每一个端口都可以发送本端口的配置命令或设备配置命令
    int sendCommand(const wbByteArray &message, bool isDiagnose);//发送配置信息
    int sendCommandWaitAnswer(const wbByteArray &command,bool isDiagnose, wbByteArray& answer, uint32_t waittime);
    virtual void recvDiagnoseMessage(const SPData& data)=0;
    int readOneDiagnoseMessages(wbByteArray& msg, int waitTime);//读取数据
    virtual bool protocolMatch(WizbusProtocol type)=0;
    virtual void recieveCommanAnswer(const SPData&);
    void setEnalbePolling(bool v) override;
    void clearRxBuffer()override;
    void updatePortOption();
    std::string getDeviceName()const;
    //获取端口属于第几路
    char getPortInstance();
    virtual void packDataFrame(const TxDataMessage* message,bool/*是否为诊断消息*/ ,wbByteArray& dest)=0;
protected:    
    //发送端口配置相关命令
    virtual wbByteArray packSendCommand(const wbByteArray& command,bool isDiagnose,wbByteArray& dest)=0;
    void packSendData(const TxDataMessage* message,bool/*是否为诊断消息*/ ,wbByteArray& dest);
    void packDataHead(wbByteArray& dest);//组装数据头部
    void packInstance(bool isComannd,wbByteArray& dest);//组装协议实例
    std::string m_portName;
    DevData DeviceDiagnoseData;//诊断数据
    RESPONSE_FUNCTION portCommadRequestFunction;

    std::condition_variable cv;
    std::mutex m_mutex;
    std::mutex funcExecMutex;
    //存储该端口的详细信息，在端口变化时会更新,为防止多线程访问问题，此处定义一个portOptionChangFlag变量作为该值变化的指示
    PortOption portOption,nowUsedPortOption;
    std::atomic_int8_t portOptionChangFlag=true;

    void clearRawDataBufer(std::vector<PPortNameData>& throwAway);
    void clearDiagnoseDataBufer(std::vector<PPortNameData>& throwAway);
private:


};


#endif // LISTENSENDPORT_H
