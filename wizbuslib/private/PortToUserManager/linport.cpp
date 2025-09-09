#include "linport.h"
#include "factoryglobal.h"
#include "wizbus_error.h"
#include "icommunication.h"
#include "log.h"
LinPort::LinPort(const std::string &portname, const PortOption &opt, uint16_t maxbuffer):
    ListenSendPort(portname,opt,maxbuffer)
{

}

LinPort::~LinPort()
{
    stopSchedule();
}

extern

bool LinPort::protocolMatch(WizbusProtocol type)
{
    return type==WizbusLIN||type==WizbusDOLIN||type==WizbusGLOBAL;
}

void LinPort::recvDiagnoseMessage(const SPData &data)
{
    bool isReqReturn=data->at(1)&0x40; //发送请求下位机的反馈
    wbByteArray arr(data->end()-8-2,data->end());
    if(isReqReturn) //
    {
        //处理发送完3C下位机反馈
        sendDiagnoseRet.store(arr.at(1),std::memory_order_release);
        diagnoseCv.notify_all();
        return;
    }

    {
        std::unique_lock lock(recvDiagnoseDataMutex);
        if(RespIsRecv.load()>DoNotWaitForResp)
        {
            while(RespIsRecv.load()==RespIsRecieved)
            {
                std::this_thread::yield();
                continue;
            }
            RespIsRecv.store(RespIsRecieved);
            diagRespDataThisTime=std::move(data);
            diagnoseCv.notify_all();
            return;
        }
    }


    if(doLinRecvCallBack)
    {
        wb_uint8_t nad=data->at(6);
        wb_uint8_t id=data->at(5);
        wbByteArray arr(data->begin()+7,data->end()-8-2);
        wbByteArray err(data->end()-8-2,data->end()-8);
        doLinRecvCallBack(id,nad,arr.data(),arr.size(),err.at(1));
        return;
    }
    PPortNameData dt(std::make_shared<PortNameData>("",data));
    DeviceDiagnoseData.try_enqueue(dt);
}

void LinPort::setDoLinRecvFunction(DOLINDATA_FUNCTION_OBJ obj)
{
    doLinRecvCallBack=obj;
}

void LinPort::clearDoLinRecvFunction()
{
    doLinRecvCallBack=nullptr;
}

int LinPort::sendDiagnoseData(TxDataMessage *message, uint32_t maxWaitTime)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<wbByteArray>(0);
    tx->reserve(1024);
    packSendDiagnoseData(message,*tx);

    SPDLOG_DEBUG("send do lin data,maxWaitTime={}", maxWaitTime);
    int ret=CommInstance->addDataToTxList(tx);
    /// @date: 2024.08.26 change by mahg
    /// @brief:每次发送时把接收区删除，防止数据错位
    std::vector<PPortNameData> throwaway;
    throwaway.resize(1000);
    clearDiagnoseDataBufer(throwaway);

    //长度为0时为只发3D,此时下位机没回复
    if(message->dataLen==0)
        return SUCCESS;
    //------------------
    if(ret==SUCCESS)
    {
        sendDiagnoseRet.store(ERR_DEVICE_RESPONSE_TIMEOUT,std::memory_order_release);
        std::unique_lock <std::mutex> lck(diagnoseMutex);
        diagnoseCv.wait_for(lck,std::chrono::milliseconds(maxWaitTime));
        SPDLOG_DEBUG("send do lin data ack={}",sendDiagnoseRet.load());
        return sendDiagnoseRet.load(std::memory_order_acquire);
    }

    return ret;
}

int LinPort::sendDiagnoseDataWaitResp(TxDataMessage *message,
                                      uint32_t maxSendReqTime,
                                      bool needResp,
                                      uint32_t usedForLin,
                                      wbByteArray &resp,
                                      uint8_t &recvNRC78,
                                      uint32_t maxRecvTime,
                                      uint32_t NRC78WaitTime)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<wbByteArray>(0);
    tx->reserve(1024);
    std::unique_lock <std::mutex> lock(diagnoseMutex);
    packSendDiagnoseData(message,*tx);   //3C
    int ret=CommInstance->addDataToTxList(tx);
    //长度为0时为只发3D,此时下位机没回复
    if(message->dataLen==0)
        return ret;
    //------------------
    if(ret==SUCCESS)
    {
        //3C下位机的回复
        sendDiagnoseRet.store(ERR_DEVICE_RESPONSE_TIMEOUT,std::memory_order_release);
        std::unique_lock <std::mutex> lck(recvDiagnoseDataMutex);
        diagnoseCv.wait_for(lck,std::chrono::milliseconds(maxSendReqTime));
        ret=sendDiagnoseRet.load();
        if(ret!=SUCCESS||!needResp)
        {
            recvNRC78=0;
            return ret;
        }
        //发送3D的延迟
        std::this_thread::sleep_for(std::chrono::milliseconds(usedForLin));
        //发3D
        TxDataMessage msg3D{MessageID{0},0,nullptr,OPTION{0}};
        TxDataArray tx2=std::make_shared<wbByteArray>(0);
        packSendDiagnoseData(&msg3D,*tx2);
        ret=CommInstance->addDataToTxList(tx2);
        if(ret)
            return ret;
        //接收回复
        RespIsRecv.store(IsWaitingForResp);
        int state=diagnoseCv.wait_for(lck,std::chrono::milliseconds(maxRecvTime),
                                        [this](){return RespIsRecv.load(std::memory_order_acquire)==RespIsRecieved;});
        if(!state)
        {
            RespIsRecv.store(DoNotWaitForResp);
            return  RECV_Diag_RESP_OVERTIME;
        }
        return dealDiagResp(msg3D,lck,resp,recvNRC78,NRC78WaitTime);
    }

    return ret;
}

void LinPort::creatSchedule(const std::string &name)
{
    if(ScheduleMap.find(name)!=ScheduleMap.end())
        return;
    ScheduleMap.insert(std::make_pair(name,std::make_unique<ScheduleTable>()));
}

void LinPort::destroySchedule(const std::string &name)
{
    if(name==currentRunningSchedule)
        stopSchedule();
    ScheduleMap.erase(name);
}

void LinPort::stopSchedule()
{
    ScheduleRunningState=false;
    runCondition.notify_all();
    if(ScheduleThread.joinable())
        ScheduleThread.join();
}

int LinPort::addScheduleData(const std::string &name, const ScheduleData &data)
{
    if(ScheduleMap.find(name)==ScheduleMap.end())
        return SCHEDULE_NOT_FOUND;
    ScheduleMap.at(name)->push_back(data);
    return SUCCESS;
}

int LinPort::removeScheduleData(const std::string &name, LINID id)
{
    if(ScheduleMap.find(name)==ScheduleMap.end())
        return SCHEDULE_NOT_FOUND;
    auto iter=ScheduleMap.at(name)->begin();
    auto end=ScheduleMap.at(name)->end();
    for(;iter!=end;iter++)
    {
        if(iter->id.linId==id.linId)
        {
            ScheduleMap.at(name)->erase(iter);
            break;
        }
    }
    return  SUCCESS;
}

int LinPort::startSchedule(const std::string &name)
{
    try{
        auto&& ptr=ScheduleMap.at(name);
        if(ptr->empty())
            return SCHEDULE_IS_EMPTY;
        stopSchedule();
        ScheduleRunningState=true;
        ScheduleThread=std::thread(&LinPort::runSchedule,this,*ptr);
        return SUCCESS;
    }
    catch(std::out_of_range&)
    {
        return SCHEDULE_NOT_FOUND;
    }
}

void LinPort::packDataFrame(const TxDataMessage *message, wbByteArray &dest)
{
    dest.emplace_back(WizbusLIN);
    packInstance(false, dest);
    if(message->option.LinOption.needAddChecksum&0x1) //需要计算校验
    {
        dest.emplace_back(message->option.LinOption.needAddChecksum<<7); //告诉下位机由上位机计算校验和
    }
    else
    {
        dest.emplace_back(char(0x0)); //告诉下位机不需要计算校验和
    }
    wb_uint32_t id=changeEndian(message->m_Id.msgid);
    dest.insert(dest.end(),(wb_uint8_t*)&id,(wb_uint8_t*)&id+4);
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

void LinPort::packDiagnoseDataFrame(const TxDataMessage *message, wbByteArray &dest)
{
    dest.emplace_back(WizbusDOLIN);
    packInstance(false, dest);
    if(message->option.LinOption.needAddChecksum&0x1) //需要计算校验
    {
        dest.emplace_back(message->option.LinOption.needAddChecksum<<7); //告诉下位机由上位机计算校验和
    }
    else
    {
        dest.emplace_back(char(0x0)); //告诉下位机不需要计算校验和
    }
    wb_uint32_t id=changeEndian(message->m_Id.msgid);
    dest.insert(dest.end(),(wb_uint8_t*)&id,(wb_uint8_t*)&id+4);
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

wbByteArray LinPort::packSendCommand(const wbByteArray &command, bool isDiagnose, wbByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose)
        dest.emplace_back(WizbusDOLIN);
    else
        dest.emplace_back(WizbusLIN);
    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return wbByteArray(dest.begin()+size,dest.begin()+size+3);
}

void LinPort::runSchedule(const ScheduleTable& table)
{
    auto iter=table.begin();
    while(true)
    {
        std::unique_lock<std::mutex> lock(ScheduleMutex);
        runCondition.wait_for(lock,std::chrono::milliseconds(iter->m_delay));
        if(!ScheduleRunningState)
            return;
        TxDataMessage msg;
        msg.m_Id.linId=iter->id;
        msg.data=iter->txdata.data();
        msg.dataLen=iter->txdata.size();
        msg.option.LinOption.needAddChecksum=iter->useUserChecksum?0:1;
        sendData(&msg);

        if(++iter==table.end())
            iter=table.begin();
    }
}

int LinPort::dealDiagResp(const TxDataMessage &msg3d,unique_lock<mutex>& lock, wbByteArray &respData, uint8_t &recv78Times, int nrc78tm)
{
    if(diagRespDataThisTime->at(7)==0x7f&&diagRespDataThisTime->at(9)==0x78)
    {
        if(++recv78Times>=5)
            return RECV_NRC78_OVER_TIMES;
        //再发一次3D
        TxDataArray tx3=std::make_shared<wbByteArray>(0);
        packSendDiagnoseData(&msg3d,*tx3);
        int ret=CommInstance->addDataToTxList(tx3);
        if(ret)
            return ret;

        RespIsRecv.store(IsWaitingForResp,std::memory_order_release);
        auto state=diagnoseCv.wait_for(lock,std::chrono::milliseconds(nrc78tm),
                                    [this](){return RespIsRecv.load(std::memory_order_acquire)==RespIsRecieved;});
        if(!state)
        {
            RespIsRecv.store(DoNotWaitForResp);
            return  RECV_Diag_RESP_OVERTIME;
        }
        return dealDiagResp(msg3d,lock,respData,recv78Times,nrc78tm);
    }
    else
    {
        respData.swap(*diagRespDataThisTime);
        RespIsRecv.store(DoNotWaitForResp);
        return SUCCESS;
    }
}


