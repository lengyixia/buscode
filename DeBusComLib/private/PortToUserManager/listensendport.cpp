#include "listensendport.h"
#include "icommunication.h"
#include "Debus_Types.h"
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
    stopAutoTestPresent();
}

int ListenSendPort::sendData(const TxDataMessage *message)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<uByteArray>(0);
    tx->reserve(1024);
    packSendData(message,*tx);
    return CommInstance->addDataToTxList(tx);
}

int ListenSendPort::sendDiagnoseData(const TxDataMessage *message, uint32_t maxWaitTime)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<uByteArray>(0);
    tx->reserve(1024);
    packSendDiagnoseData(message,*tx);
    std::unique_lock <std::mutex> glolock(diagnoseMutex);
    int ret=CommInstance->addDataToTxList(tx);
    //更新时间
    lastSendReqTime=std::chrono::steady_clock::now();
    if(ret==SUCCESS)
    {
        sendDiagnoseRet.store(ERR_DEVICE_RESPONSE_TIMEOUT,std::memory_order_release);
        unique_lock lock(recvDiagnoseDataMutex);
        diagnoseCv.wait_for(lock,std::chrono::milliseconds(maxWaitTime));
        return sendDiagnoseRet.load(std::memory_order_acquire);
    }

    return ret;
}

int ListenSendPort::sendDiagnoseDataWaitResp(const TxDataMessage *message,
                                             uint32_t maxSendReqTime,
                                             bool needResp,
                                             uint32_t usedForLin,
                                             uByteArray &resp,
                                             uint8_t& recvNRC78,
                                             uint32_t maxRecvTime,
                                             uint32_t NRC78WaitTime
                                             )
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<uByteArray>(0);
    tx->reserve(1024);
    packSendDiagnoseData(message,*tx);
    std::unique_lock <std::mutex> glolock(diagnoseMutex);
    needDiagResp.store(needResp,std::memory_order_relaxed);

    // std::string nms=m_portName+" TX REQ:";
    // coutVectorData(*tx,nms);
    int ret=CommInstance->addDataToTxList(tx);
    reqSended.store(true,std::memory_order_relaxed);
    devRespRecved.store(false);

    //更新时间
    lastSendReqTime= std::chrono::steady_clock::now();
    //------------------
    if(ret==SUCCESS)
    {
        sendDiagnoseRet.store(ERR_DEVICE_RESPONSE_TIMEOUT,std::memory_order_release);
        RespIsRecv.store(IsWaitingForResp);
        unique_lock lock(recvDiagnoseDataMutex);      
        if(!needResp)
        {

            diagnoseCv.wait_for(lock,std::chrono::milliseconds(maxSendReqTime));
            // cout<<"!!!!!!!!!!!!wait over time!"<<endl;
            recvNRC78=0;
            RespIsRecv.store(DoNotWaitForResp);
            needDiagResp.store(false,std::memory_order_relaxed);
            reqSended.store(false,std::memory_order_relaxed);
            return sendDiagnoseRet.load();
        }
        //接收回复
        int state=diagnoseCv.wait_for(lock,std::chrono::milliseconds(maxRecvTime),
                                        [this]()
                                        {return RespIsRecv.load(std::memory_order_acquire)==RespIsRecieved;});
        if(!state)
        {
            RespIsRecv.store(DoNotWaitForResp);
            needDiagResp.store(false,std::memory_order_relaxed);
            reqSended.store(false,std::memory_order_relaxed);
            return  RECV_Diag_RESP_OVERTIME;
        }

        int md= dealDiagResp(lock,resp,recvNRC78,NRC78WaitTime);
        needDiagResp.store(false,std::memory_order_relaxed);
        if(!md)
        {
            reqSended.store(false,std::memory_order_relaxed);
            return md;
        }

        diagnoseCv.wait_for(lock,std::chrono::milliseconds(maxSendReqTime),[this](){return devRespRecved.load();});
        reqSended.store(false,std::memory_order_relaxed);
        return sendDiagnoseRet.load();

    }

    return ret;
}

int ListenSendPort::sendCommand(const uByteArray &message,bool isDiagnose)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    SPData data=std::make_shared<uByteArray>(0);
    packSendCommand(message,isDiagnose,*data);
    return CommInstance->addDataToTxList(data);
}

int ListenSendPort::sendCommandWaitAnswer(const uByteArray &command, bool isDiagnose, uByteArray &answer,
                                     uint32_t waittime)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    SPData data=std::make_shared<uByteArray>(0);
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


int ListenSendPort::readOneDiagnoseMessages(uByteArray &msg, int waitTime)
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


char ListenSendPort::getPortInstance()
{
    return portOption->index;
}

void ListenSendPort::packSendData(const TxDataMessage *message, uByteArray &dest)
{
    packDataHead(dest);
    packDataFrame(message,dest);
}

void ListenSendPort::packSendDiagnoseData(const TxDataMessage *message, uByteArray &dest)
{
    packDataHead(dest);
    packDiagnoseDataFrame(message,dest);
}

void ListenSendPort::packDataHead(uByteArray &dest)
{
    dest.emplace_back(ToDevice);//第一字节0，代表后边为设备名，1为端口名，2为iengine
    if(portOptionChangFlag)
    {
        if(CommInstance->getPortOption(m_portName,portOption)==SUCCESS)
            portOptionChangFlag=false;
    }
    string &key=portOption->portCommPara->devKey;
    dest.insert(dest.end(),key.begin(),key.end());
    dest.emplace_back('\0');
}

void ListenSendPort::packInstance(bool isCommand, uByteArray &dest)
{
    dest.emplace_back((isCommand?0x80:0x40)|portOption->index); //协议实例
}

void ListenSendPort::clearRawDataBufer(std::vector<PPortNameData> &throwAway)
{
    while(DeviceRawData.try_dequeue_bulk(throwAway.begin(),throwAway.size())!=0);
}

void ListenSendPort::clearDiagnoseDataBufer(std::vector<PPortNameData> &throwAway)
{
   while(DeviceDiagnoseData.try_dequeue_bulk(throwAway.begin(),throwAway.size())!=0);
}

int ListenSendPort::dealDiagResp(std::unique_lock<std::mutex> &lock, uByteArray& respData, uint8_t &recv78Times, int NRC78WaitTime)
{
    if(diagRespDataThisTime->at(7)==0x7f&&diagRespDataThisTime->at(9)==0x78)
    {
        if(++recv78Times>=5)
            return RECV_NRC78_OVER_TIMES;
        RespIsRecv.store(IsWaitingForResp,std::memory_order_release);
        auto state=diagnoseCv.wait_for(lock,std::chrono::milliseconds(NRC78WaitTime),
                                    [this]()
                                         {return RespIsRecv.load(std::memory_order_acquire)==RespIsRecieved;});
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

int ListenSendPort::startAutoTesterPresent(uint8_t option, uint32_t maxDelay, DEAL_UDS_RESP_FUNC respCallbakc)
{
    if(isAutoTesterRunning)
        return SUCCESS;
    static uByteArray data{0x3e,0x00};
    {
    std::unique_lock <std::mutex> glolock(diagnoseMutex);
    lastSendReqTime=std::chrono::steady_clock::now();
    }
    isAutoTesterRunning=true;
    TxDataMessage msg{};
    msg.data=data.data();
    msg.dataLen=data.size();
    msg.option.CanOption.option=option;
    auto f=[this,msg,maxDelay,respCallbakc](){
        for(;;)
        {
            if(!isAutoTesterRunning)
                break;
            uint32_t msNum=0;
            {
                std::unique_lock <std::mutex> glolock(diagnoseMutex);
                auto during=std::chrono::steady_clock::now()-lastSendReqTime;
                msNum=std::chrono::duration_cast<std::chrono::milliseconds>(during).count();
            }
            if(msNum<maxDelay)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }

            uByteArray resp;
            uint8_t NRC78=0;
            int ret=sendDiagnoseDataWaitResp(&msg,1000,true,200,resp,NRC78,2000,5000);
            if(respCallbakc)
            {
                respCallbakc(ret,resp);
            }
        }

    };

    sendAutoTesterPresentThread=std::thread(f);
    return SUCCESS;
}

int ListenSendPort::stopAutoTestPresent()
{
    isAutoTesterRunning=false;
    if(sendAutoTesterPresentThread.joinable())
        sendAutoTesterPresentThread.join();
    return SUCCESS;
}

