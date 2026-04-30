#include "linport.h"
#include "factoryglobal.h"
#include "Debus_Types.h"
#include "icommunication.h"
#include "log.h"
#include "usermanager.h"
LinPort::~LinPort()
{
    ScheduleRunningState=false;
    runCondition.notify_all();
    if(ScheduleThread.joinable())
        ScheduleThread.join();
}

bool LinPort::protocolMatch(DeBusProtocol type)
{
    return type==Proto_LIN||type==Proto_DOLIN||type==Proto_GLOBAL;
}

void LinPort::recvDiagnoseMessage(const SPData &data)
{
    bool isReqReturn=data->at(1)&0x40; //发送请求下位机的反馈
    uByteArray arr(data->end()-8-2,data->end());
    if(isReqReturn) //
    {
        //处理发送完3C下位机反馈
        sendDiagnoseRet.store(arr.at(1),std::memory_order_release);
        diagnoseCv.notify_all();
        return;
    }

    {
        if(needDiagResp.load())
        {
            while(RespIsRecv.load()==RespIsRecieved)//上一次回复的数据还没处理
            {
                std::this_thread::yield();
                continue;
            }
            {
             std::unique_lock lock(recvDiagnoseDataMutex);
             diagRespDataThisTime=std::move(data);
             RespIsRecv.store(RespIsRecieved);
            }
            diagnoseCv.notify_all();
            return;
        }
    }


    if(doLinRecvCallBack)
    {
        uByteArray arr(data->begin()+7,data->end()-8-2);
        uByteArray err(data->end()-8-2,data->end()-8);
        doLinRecvCallBack(arr.data(),arr.size(),err.at(1));
        return;
    }
    PPortNameData dt(std::make_shared<PortNameData>("",data));
    DeviceDiagnoseData.try_enqueue(dt);
}

void LinPort::setDoLinRecvFunction(DIAGDATA_FUNCTION_OBJ obj)
{
    doLinRecvCallBack=obj;
}

void LinPort::clearDoLinRecvFunction()
{
    doLinRecvCallBack=nullptr;
}

PortBasic::RecvResult LinPort::recvDataMessage(const SPData &data, const std::string &portName)
{
    if(data->size()<17)
        return DataLengthError;
    if(!ifMessageMatchFilter(data))
        return FilterNotMatch;
    {
        std::unique_lock<std::mutex> lock(cbFunctionMutex);
        if(callBackFunction!=nullptr)
        {
            //下位机上传值为时间戳的微秒值
            c_uint64_t time_Us;
            time_Us=changeEndian(*(c_uint64_t*)(data->data()+data->size()-sizeof(TIMESTAMP)));
            PRxMsg msg(new RxDataMessage);
            memcpy(&(msg->m_Id),data->data()+3,sizeof(MessageID));
            msg->m_Id.canId=changeEndian(msg->m_Id.canId);
            msg->m_timestamp.stamp.time_t=time_Us/1000000;
            msg->m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
            msg->m_timestamp.stamp.microsecond=time_Us%1000;
            msg->protocol=getBusFromProtocol((DeBusProtocol)data->at(0));

            /// @date: 2024.12.25 change by mahg
            /// @brief:Errcode改为一个联合体，提升效率
            // msg->m_errCode.moduleName=(emModuleName)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
            // msg->m_errCode.codeNumber=(emErrorCode)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
            /// @date: 2024.12.30 change by mahg
            /// @brief:高低字节序和过去反掉了
            msg->m_errCode.errCodeRaw=changeEndian(*(c_uint16_t*)(data->data()+data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)));


            msg->isTx=data->at(1)&0x40;
            msg->option.CanOption.option=data->at(2);
            int dataleng=data->size()-3-sizeof(MessageID)-sizeof(TIMESTAMP)-sizeof(uint16_t);
            if(dataleng<=256)
            {
                msg->dataLeng=dataleng;
                memcpy(msg->data.normalLenData,data->data()+sizeof(MessageID)+3,dataleng);
            }
            else
            {
                msg->dataLeng=-1;
                msg->data.overLenData.realDataLen=dataleng;
                msg->data.overLenData.dataptr=data->data()+sizeof(MessageID)+3;
            }
            strncpy((char*)msg->chnName,portName.c_str(),MAX_PORTNAME_LEN);

            std::string msgName;
            int calcRet=Usermanager->calcFrameName(portName,msg->option.FrOption.cycleCount,msg->m_Id,msgName);
            if(!calcRet)
            {
                strncpy(msg->frameName,msgName.c_str(),120);
            }

            callBackFunction(std::move(msg));
            return RecvSuccess;
        }
    }
    /// @date: 2024.08.28 change by mahg
    /// @brief:从函数指针前移动到后面，注册了接收函数，不需要启用enable，也能收到
    if(!ifPortListened(portName))
        return NotListend;
    PPortNameData dt(std::make_shared<PortNameData>(portName,data));
    DeviceRawData.enqueue(std::move(dt));
    checkRxBufferSize();
    return RecvSuccess;
}

int LinPort::sendDiagnoseData(const TxDataMessage *message, uint32_t maxWaitTime)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<uByteArray>(0);
    tx->reserve(1024);
    packSendDiagnoseData(message,*tx);
    std::unique_lock <std::mutex> glolock(diagnoseMutex);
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
    //更新时间
    lastSendReqTime=std::chrono::steady_clock::now();
    //------------------
    if(ret==SUCCESS)
    {
        sendDiagnoseRet.store(ERR_DEVICE_RESPONSE_TIMEOUT,std::memory_order_release);
        std::unique_lock <std::mutex> lck(recvDiagnoseDataMutex);
        diagnoseCv.wait_for(lck,std::chrono::milliseconds(maxWaitTime));
        SPDLOG_DEBUG("send do lin data ack={}",sendDiagnoseRet.load());
        return sendDiagnoseRet.load(std::memory_order_acquire);
    }

    return ret;
}

int LinPort::sendDiagnoseDataWaitResp(const TxDataMessage *message,
                                      uint32_t maxSendReqTime,
                                      bool needResp,
                                      uint32_t usedForLin,
                                      uByteArray &resp,
                                      uint8_t &recvNRC78,
                                      uint32_t maxRecvTime,
                                      uint32_t NRC78WaitTime)
{
    if(!CommInstance->isPortNameValid(m_portName))
        return NO_PORT_FOUND;
    TxDataArray tx=std::make_shared<uByteArray>(0);
    tx->reserve(1024);
    std::unique_lock <std::mutex> glolock(diagnoseMutex);
    needDiagResp.store(needResp,std::memory_order_relaxed);
    packSendDiagnoseData(message,*tx);   //3C
    int ret=CommInstance->addDataToTxList(tx);
    //长度为0时为只发3D,此时下位机没回复
    if(message->dataLen==0)
        return ret;
    //更新时间
    lastSendReqTime=std::chrono::steady_clock::now();
    //------------------
    if(ret==SUCCESS)
    {
        //3C下位机的回复
        sendDiagnoseRet.store(ERR_DEVICE_RESPONSE_TIMEOUT,std::memory_order_release);
        RespIsRecv.store(IsWaitingForResp);
        std::unique_lock <std::mutex> lck(recvDiagnoseDataMutex);
        diagnoseCv.wait_for(lck,std::chrono::milliseconds(maxSendReqTime));
        ret=sendDiagnoseRet.load();
        if(ret!=SUCCESS||!needResp)
        {
            recvNRC78=0;
            RespIsRecv.store(DoNotWaitForResp);
            needDiagResp.store(false,std::memory_order_relaxed);
            return ret;
        }
        //发送3D的延迟
        std::this_thread::sleep_for(std::chrono::milliseconds(usedForLin));
        //发3D
        TxDataMessage msg3D{MessageID{0},0,nullptr,OPTION{0}};
        TxDataArray tx2=std::make_shared<uByteArray>(0);
        packSendDiagnoseData(&msg3D,*tx2);
        ret=CommInstance->addDataToTxList(tx2);
        if(ret){
            RespIsRecv.store(DoNotWaitForResp);
            needDiagResp.store(false,std::memory_order_relaxed);
            return ret;
        }
        //接收回复
        int state=diagnoseCv.wait_for(lck,std::chrono::milliseconds(maxRecvTime),
                                        [this](){return RespIsRecv.load(std::memory_order_acquire)==RespIsRecieved;});
        if(!state)
        {
            RespIsRecv.store(DoNotWaitForResp);
            needDiagResp.store(false,std::memory_order_relaxed);
            return  RECV_Diag_RESP_OVERTIME;
        }
        int md= dealDiagResp(msg3D,lck,resp,recvNRC78,NRC78WaitTime);
        needDiagResp.store(false,std::memory_order_relaxed);
        return md;
    }

    return ret;
}

int LinPort::creatSchedule(const std::string &name)
{
    if(ScheduleRunningState)
        return SCHEDULE_IS_RUNNING;
    for(auto& sch:ScheduTableList)
        if(sch.tableName==name)
            return SCHEDULE_IS_EXIST;
    ScheduTableList.push_back({name,true,ScheduleTable()});
    return SUCCESS;
}

int LinPort::destroySchedule(const std::string &name)
{
    if(ScheduleRunningState)
        return SCHEDULE_IS_RUNNING;
    for(auto iter=ScheduTableList.begin();iter!=ScheduTableList.end();iter++){
        if(iter->tableName==name)
        {
            ScheduTableList.erase(iter);
            return SUCCESS;
        }
    }
    return SCHEDULE_NOT_FOUND;
}

void LinPort::stopSchedule()
{
    ScheduleRunningState=false;
}

int LinPort::addScheduleData(const std::string &name, PScheduleData &data)
{
    if(ScheduleRunningState)
        return SCHEDULE_IS_RUNNING;
    for(auto iter=ScheduTableList.begin();iter!=ScheduTableList.end();iter++){
        if(iter->tableName==name){
            iter->table.emplace_back(std::move(data));
            return SUCCESS;
        }
    }
    return SCHEDULE_NOT_FOUND;
}

int LinPort::changeScheduleData(const std::string &name, PScheduleData &data)
{
    for(auto iter=ScheduTableList.begin();iter!=ScheduTableList.end();iter++){
        if(iter->tableName==name){
            for(auto& msg:iter->table)
            {
                if(msg->dataType==data->dataType)
                {
                    if(msg->dataType==ScheduleDataType::NORMALLINDATA)
                    {
                        auto normal=std::static_pointer_cast<NormalScheduleData>(msg);
                        auto dt=std::static_pointer_cast<NormalScheduleData>(data);
                        if(normal->id.linId==dt->id.linId)
                        {
                            msg.swap(data);
                            return SUCCESS;
                        }
                    }
                    else
                    {
                        auto diag=std::static_pointer_cast<DiagScheduleData>(msg);
                        auto dt=std::static_pointer_cast<DiagScheduleData>(data);
                        if(diag->name==dt->name)
                        {
                            diag->reqData=std::move(dt->reqData);
                            return SUCCESS;
                        }
                    }
                }

            }
            return SCHEDULE_ITEM_NOT_FOUND;
        }
    }
    return SCHEDULE_NOT_FOUND;
}

int LinPort::removeScheduleData(const std::string &name, LINID id)
{
    if(ScheduleRunningState)
        return SCHEDULE_IS_RUNNING;
    for(auto iter=ScheduTableList.begin();iter!=ScheduTableList.end();iter++){
        if(iter->tableName==name){
            for(auto siter=iter->table.begin();siter!=iter->table.end();siter++){
                if(siter->get()->dataType==ScheduleDataType::NORMALLINDATA){
                    auto normal=std::static_pointer_cast<NormalScheduleData>(*siter);
                    if(normal->id.linId==id.linId)
                    {
                        iter->table.erase(siter);
                        return SUCCESS;
                    }
                }

            }
        }
    }
    return SCHEDULE_NOT_FOUND;
}

int LinPort::removeScheduleData(const std::string &name, const std::string &diagName)
{
    if(ScheduleRunningState)
        return SCHEDULE_IS_RUNNING;
    for(auto iter=ScheduTableList.begin();iter!=ScheduTableList.end();iter++){
        if(iter->tableName==name){
            for(auto siter=iter->table.begin();siter!=iter->table.end();siter++){
                if(siter->get()->dataType==ScheduleDataType::DIAGREQUEST){
                    auto normal=std::static_pointer_cast<DiagScheduleData>(*siter);
                    if(normal->name==diagName)
                        iter->table.erase(siter);
                    return SUCCESS;
                }
            }
            return SCHEDULE_ITEM_NOT_FOUND;
        }
    }
    return SCHEDULE_NOT_FOUND;
}

int LinPort::setSchetableEnabled(const std::string &name,bool enable)
{
    for(auto iter=ScheduTableList.begin();iter!=ScheduTableList.end();iter++){
        if(iter->tableName==name){
            iter->enable=enable;
            return SUCCESS;
        }
    }
    return SCHEDULE_NOT_FOUND;
}

int LinPort::startSchedule()
{
    if(ScheduTableList.empty())
        return SCHEDULE_TABLE_IS_EMPTY;
    if(ScheduleRunningState)
        return SUCCESS;
    if(ScheduleThread.joinable())
        ScheduleThread.join();
    ScheduleRunningState=true;
    ScheduleThread=std::thread(&LinPort::runSchedule,this);
    return SUCCESS;
}

void LinPort::packDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    dest.emplace_back(Proto_LIN);
    packInstance(false, dest);
    if(message->option.LinOption.needAddChecksum&0x1) //需要计算校验
    {
        dest.emplace_back(message->option.LinOption.needAddChecksum<<7); //告诉下位机由上位机计算校验和
    }
    else
    {
        dest.emplace_back(char(0x0)); //告诉下位机不需要计算校验和
    }
    c_uint32_t id=changeEndian(message->m_Id.msgid);
    dest.insert(dest.end(),(c_uint8_t*)&id,(c_uint8_t*)&id+4);
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

void LinPort::packDiagnoseDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    dest.emplace_back(Proto_DOLIN);
    packInstance(false, dest);
    if(message->option.LinOption.needAddChecksum&0x1) //需要计算校验
    {
        dest.emplace_back(message->option.LinOption.needAddChecksum<<7); //告诉下位机由上位机计算校验和
    }
    else
    {
        dest.emplace_back(char(0x0)); //告诉下位机不需要计算校验和
    }
    c_uint32_t id=changeEndian(message->m_Id.msgid);
    dest.insert(dest.end(),(c_uint8_t*)&id,(c_uint8_t*)&id+4);
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

uByteArray LinPort::packSendCommand(const uByteArray &command, bool isDiagnose, uByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose)
        dest.emplace_back(Proto_DOLIN);
    else
        dest.emplace_back(Proto_LIN);
    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return uByteArray(dest.begin()+size,dest.begin()+size+3);
}

void LinPort::runSchedule()
{
    std::mutex condiMutex; //给条件变量使用
    std::unique_lock<std::mutex> condiLock(condiMutex);
    for(;;)
    {
        bool allTableEmpty=false;
        std::unique_lock<std::mutex> lock(ScheduleMutex);
        for(auto& schtable:ScheduTableList)
        {
            allTableEmpty|=bool(!schtable.table.empty());
            if(!schtable.enable)
                continue;
            int num=schtable.table.size();
            for(int i=0;i<num;i++)
            {
                auto shc=schtable.table.at(i);
                if(shc->dataType==ScheduleDataType::NORMALLINDATA){
                    auto msglin=std::static_pointer_cast<NormalScheduleData>(shc);
                    TxDataMessage msg;
                    msg.m_Id.linId=msglin->id;
                    msg.data=msglin->txdata.data();
                    msg.dataLen=msglin->txdata.size();
                    msg.option.LinOption.needAddChecksum=msglin->useUserChecksum?0:1;
                    sendData(&msg);
                    runCondition.wait_for(condiLock,std::chrono::milliseconds(msglin->m_delay));
                    if(!ScheduleRunningState)
                        return;
                }
                if(shc->dataType==ScheduleDataType::DIAGREQUEST){
                    auto msgdiag=std::static_pointer_cast<DiagScheduleData>(shc);
                    TxDataMessage msg;
                    msg.data=msgdiag->reqData.data();
                    msg.dataLen=msgdiag->reqData.size();
                    msg.m_Id.msgid=0;
                    msg.option.LinOption.needAddChecksum=msgdiag->useNad7f;
                    uByteArray resp;
                    uint8_t recvNRC78=0;
                    int ret=sendDiagnoseDataWaitResp(&msg,msgdiag->maxSendReqTime,msgdiag->needResp,msgdiag->recvRespDelay,resp,recvNRC78,
                                                       msgdiag->maxRecvRespTime,msgdiag->maxTimeIfNRC78);
                    if(msgdiag->respCallBack){
                        LinDiagScheduleRespData respData;
                        memset(&respData,0,sizeof(LinDiagScheduleRespData));
                        respData.diagName=msgdiag->name.c_str();
                        respData.errorcode.errCodeRaw=ret;
                        respData.recvNRC78Times=recvNRC78;
                        if(ret==SUCCESS)
                        {
                            uByteArray last(resp.end()-8-2,resp.end());
                            if(last.at(1))
                            {
                                respData.respDataLen=0;
                                respData.errorcode.errCodeRaw=changeEndian(*(c_uint16_t*)(last.data()));
                            }
                            else
                            {
                                respData.errorcode.errCodeRaw=0;
                                respData.respNad=resp.at(6);
                                resp.erase(resp.begin(),
                                           resp.begin()+2/*协议头和实例*/+1/*控制字节*/+4/*id字段*/);
                                resp.erase(resp.end()-8/*时间戳*/-2/*故障码*/,resp.end());
                                respData.respDataLen=resp.size();
                                respData.respData=resp.data();
                            }
                            msgdiag->respCallBack(&respData);
                        }
                        else
                        {
                            msgdiag->respCallBack(&respData);
                        }

                    }
                    runCondition.wait_for(condiLock,std::chrono::milliseconds(msgdiag->m_delay));
                    if(!ScheduleRunningState)
                        return;
                }
            }
        }
        if(!ScheduleRunningState)
            return;
        if(allTableEmpty)
            runCondition.wait_for(condiLock,std::chrono::milliseconds(1000));
    }
}

int LinPort::dealDiagResp(const TxDataMessage &msg3d,unique_lock<mutex>& lock, uByteArray &respData, uint8_t &recv78Times, int nrc78tm)
{
    if(diagRespDataThisTime->at(7)==0x7f&&diagRespDataThisTime->at(9)==0x78)
    {
        if(++recv78Times>=5)
            return RECV_NRC78_OVER_TIMES;
        /// @date: 2025.11.21 change by mahg
        /// @brief:收到 7f 78时下位机自动重新发送3D了，不需要上位机触发了
        //再发一次3D
        // TxDataArray tx3=std::make_shared<uByteArray>(0);
        // packSendDiagnoseData(&msg3d,*tx3);
        // int ret=CommInstance->addDataToTxList(tx3);
        // if(ret)
        //     return ret;
        //---------------------------------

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


