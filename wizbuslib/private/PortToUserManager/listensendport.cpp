#include "listensendport.h"
#include "icommunication.h"
#include "wizbus_error.h"
#include "global/factoryglobal.h"


ListenSendPort::ListenSendPort(const std::string &portName, const PortOption & option, int maxbuffer):
    PortBasic(maxbuffer,false),m_portName(portName)
    ,portOption(option),DeviceDiagnoseData(maxbuffer)
{

}

ListenSendPort::~ListenSendPort()
{
    if(m_enablePolling)
        CommInstance->removeListenPort(m_portName);
}

int ListenSendPort::sendData(TxDataMessage *message)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<wbByteArray>(0);
    tx->reserve(1024);
    packSendData(message,*tx);
    return CommInstance->addDataToTxList(tx);
}

int ListenSendPort::sendDiagnoseData(TxDataMessage *message, uint32_t maxWaitTime)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<wbByteArray>(0);
    tx->reserve(1024);
    packSendDiagnoseData(message,*tx);
    std::unique_lock <std::mutex> lck(diagnoseMutex);
    int ret=CommInstance->addDataToTxList(tx);
    if(ret==SUCCESS)
    {
        sendDiagnoseRet.store(ERR_DEVICE_RESPONSE_TIMEOUT,std::memory_order_release);
        unique_lock lock(recvDiagnoseDataMutex);
        diagnoseCv.wait_for(lock,std::chrono::milliseconds(maxWaitTime));
        return sendDiagnoseRet.load(std::memory_order_acquire);
    }

    return ret;
}

int ListenSendPort::sendDiagnoseDataWaitResp(TxDataMessage *message, uint32_t maxSendReqTime,
                                             bool needResp, uint32_t usedForLin, wbByteArray &resp, uint8_t& recvNRC78,
                                             uint32_t maxRecvTime,
                                             uint32_t NRC78WaitTime
                                             )
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<wbByteArray>(0);
    tx->reserve(1024);
    packSendDiagnoseData(message,*tx);
    std::unique_lock <std::mutex> lck(diagnoseMutex);
    int ret=CommInstance->addDataToTxList(tx);

    //------------------
    if(ret==SUCCESS)
    {
        sendDiagnoseRet.store(ERR_DEVICE_RESPONSE_TIMEOUT,std::memory_order_release);
        unique_lock lock(recvDiagnoseDataMutex);
        diagnoseCv.wait_for(lock,std::chrono::milliseconds(maxSendReqTime));
        if(!needResp||sendDiagnoseRet.load(std::memory_order_acquire)!=SUCCESS)
        {
            recvNRC78=0;
            return sendDiagnoseRet.load();
        }

        //接收回复
        RespIsRecv.store(IsWaitingForResp);
        int state=diagnoseCv.wait_for(lock,std::chrono::milliseconds(maxRecvTime),
                                        [this](){return RespIsRecv.load(std::memory_order_acquire)==RespIsRecieved;});
        if(!state)
        {
            RespIsRecv.store(DoNotWaitForResp);
            return  RECV_Diag_RESP_OVERTIME;
        }

        return dealDiagResp(lock,resp,recvNRC78,NRC78WaitTime);
    }

    return ret;
}

int ListenSendPort::sendCommand(const wbByteArray &message,bool isDiagnose)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    SPData data=std::make_shared<wbByteArray>(0);
    packSendCommand(message,isDiagnose,*data);
    return CommInstance->addDataToTxList(data);
}

int ListenSendPort::sendCommandWaitAnswer(const wbByteArray &command, bool isDiagnose, wbByteArray &answer,
                                     uint32_t waittime)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    SPData data=std::make_shared<wbByteArray>(0);
    auto head= packSendCommand(command,isDiagnose,*data);
    int state=CommInstance->addDataToTxList(data);
    if(state)
        return state;
    bool ret=false;

    /// @date: 2023.09.25 change by mahg
    /// @brief:同一时间只能有一个线程请求配置数据
    std::unique_lock <std::mutex> lck(m_mutex);
    auto func=FactoryGlobal::makeResponseFunction(answer,head,&ret,&cv);
    portCommadRequestFunction=func; //添加回调函数

    cv.wait_for(lck,std::chrono::milliseconds(waittime));
    {
        std::unique_lock<std::mutex> funcLock(funcExecMutex);
        portCommadRequestFunction=nullptr;
    }
    return ret?SUCCESS:ERR_DEVICE_RESPONSE_TIMEOUT;
}


int ListenSendPort::readOneDiagnoseMessages(wbByteArray &msg, int waitTime)
{
    std::vector<PPortNameData> data;
    data.resize(1);
    if(DeviceDiagnoseData.wait_dequeue_bulk_timed(data.begin(),1,std::chrono::milliseconds(waitTime))!=0){
        data[0]->second->swap(msg);
        return SUCCESS;
    }
    return NO_MESSAGE_RECIEVED;
}

void ListenSendPort::recieveCommanAnswer(const SPData &answer)
{

        std::unique_lock<std::mutex> funcLock(funcExecMutex);
        if(portCommadRequestFunction)
            portCommadRequestFunction(answer);
}

void ListenSendPort::setEnalbePolling(bool v)
{
    if(v&&!m_enablePolling)
        CommInstance->addListenPort(m_portName);
    if(m_enablePolling&&!v)
        CommInstance->removeListenPort(m_portName);
    PortBasic::setEnalbePolling(v);
}

void ListenSendPort::clearRxBuffer()
{
    std::vector<PPortNameData> throwaway;
    throwaway.resize(1000);
    clearRawDataBufer(throwaway);
}

void ListenSendPort::clearDiagRespBuffer()
{
    std::vector<PPortNameData> throwaway;
    throwaway.resize(1000);
    clearDiagnoseDataBufer(throwaway);
}

void ListenSendPort::updatePortOption()
{
     portOptionChangFlag=true;
}

std::string ListenSendPort::getDeviceName()
{
    if(portOptionChangFlag)
    {
        if(CommInstance->getPortOption(m_portName,portOption))
        {
          portOptionChangFlag=false;
        }
    }
    return std::get<2>(portOption).first;
}

char ListenSendPort::getPortInstance()
{
    return std::get<1>(portOption);
}

void ListenSendPort::packSendData(const TxDataMessage *message, wbByteArray &dest)
{
    packDataHead(dest);
    packDataFrame(message,dest);
}

void ListenSendPort::packSendDiagnoseData(const TxDataMessage *message, wbByteArray &dest)
{
    packDataHead(dest);
    packDiagnoseDataFrame(message,dest);
}

void ListenSendPort::packDataHead(wbByteArray &dest)
{
    dest.emplace_back(ToDevice);//第一字节0，代表后边为设备名，1为端口名，2为iengine
    if(portOptionChangFlag)
    {
        if(CommInstance->getPortOption(m_portName,portOption))
            portOptionChangFlag=false;
    }
    string &key=std::get<2>(portOption).second.devKey;
    dest.insert(dest.end(),key.begin(),key.end());
    dest.emplace_back('\0');
}

void ListenSendPort::packInstance(bool isCommand, wbByteArray &dest)
{
    dest.emplace_back((isCommand?0x80:0x40)|std::get<1>(portOption)); //协议实例
}

void ListenSendPort::clearRawDataBufer(std::vector<PPortNameData> &throwAway)
{
    while(DeviceRawData.try_dequeue_bulk(throwAway.begin(),throwAway.size())!=0);
}

void ListenSendPort::clearDiagnoseDataBufer(std::vector<PPortNameData> &throwAway)
{
   while(DeviceDiagnoseData.try_dequeue_bulk(throwAway.begin(),throwAway.size())!=0);
}

int ListenSendPort::dealDiagResp(std::unique_lock<std::mutex> &lock, wbByteArray& respData, uint8_t &recv78Times, int NRC78WaitTime)
{
    if(diagRespDataThisTime->at(7)==0x7f&&diagRespDataThisTime->at(9)==0x78)
    {
        if(++recv78Times>=5)
            return RECV_NRC78_OVER_TIMES;
        RespIsRecv.store(IsWaitingForResp,std::memory_order_release);
        auto state=diagnoseCv.wait_for(lock,std::chrono::milliseconds(NRC78WaitTime),
                                    [this](){return RespIsRecv.load(std::memory_order_acquire)==RespIsRecieved;});
        if(!state)
        {
            RespIsRecv.store(DoNotWaitForResp);
            return  RECV_Diag_RESP_OVERTIME;
        }
        //递归调用处理多次收到NRC78的情形
       return dealDiagResp(lock,respData,recv78Times,NRC78WaitTime);
    }
    else
    {
        respData.swap(*diagRespDataThisTime);
        RespIsRecv.store(DoNotWaitForResp);
        return SUCCESS;
    }
}
