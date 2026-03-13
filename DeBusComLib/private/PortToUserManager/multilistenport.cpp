#include "multilistenport.h"
#include "global/factoryglobal.h"
#include "icommunication.h"
#include "usermanager.h"
MultiListenPort::MultiListenPort(c_uint16_t maxBuffer):PortBasic(maxBuffer,true)
{

}

MultiListenPort::~MultiListenPort()
{
    for(auto& port : portListenList)
        CommInstance->removeListenPort(port);
}

void MultiListenPort::clearRxBuffer()
{
    std::vector<PPortNameData> throwaway;
    throwaway.resize(1000);
    while(DeviceRawData.try_dequeue_bulk(throwaway.begin(),1000)!=0);
}

void MultiListenPort::addListenPort(const std::string &str)
{
    portListenList.emplace_back(str);
    CommInstance->addListenPort(str);
}

void MultiListenPort::removeListenPort(const std::string &str)
{
    auto iter=std::find(portListenList.begin(),portListenList.end(),str);
    if(iter!=portListenList.end())
    {
        portListenList.erase(iter);
        CommInstance->removeListenPort(str);
    }
}

bool MultiListenPort::ifMessageMatchFilter(const SPData &data)
{
    std::unique_lock<std::mutex> lock(filterMutex);
    auto filter=msgFilterMap[(DeBusProtocol)data->at(0)];
    if(!filter)
        return true;
    bool istx=data->at(1)&0x40;
    switch (filter->directionFilter) {
    case OnlyRx:
        if(istx)
            return false;
        break;
    case OnlyTx:
        if(!istx)
            return false;
        break;
    default:
        break;
    }

   //当为CAN协议时区分CAN和CANFD
    if(data->at(0)==DeBusProtocol_T::Proto_CAN)
    {
        switch(filter->protocol)
        {
        case 1:
            if(data->at(2)&0x80) //canfd
                return false;
            break;
        case 2:
            if((data->at(2)&0x80)==0) //can
                return false;
            break;
        default:;
        }
    }

    c_uint32_t id;
    memcpy(&id,data->data()+3,sizeof(MessageID));
    id=changeEndian(id);
    switch (filter->filterType) {
    case NoIdFilter:
        return true;
    case IdSegment:
        if(filter->filterMode==0)
            return (id>=filter->idList[0])&&(id<=filter->idList[1]);
        else
            return !((id>=filter->idList[0])&&(id<=filter->idList[1]));
        break;
    case IdFilterType::IdMask:
    {
        uint32_t fil=  (filter->idList[0])&filter->idList[1];
        uint32_t recf=id&filter->idList[1];
        if(filter->filterMode==0)
            return fil==recf;
        else
            return fil!=recf;
    }
    break;
    case IdFilterType::IdList: //按用户定义列表过滤
    {
        if(filter->filterMode==0)
            return contains(filter->idList,id);
        else
            return !contains(filter->idList,id);

        break;
    }
    default:
        break;
    }
    return false;
}

bool MultiListenPort::ifPortListened(const std::string &str)
{
    return m_enablePolling&&contains(portListenList,str);
}

PortBasic::RecvResult MultiListenPort::recvDataMessage(const SPData &data, const std::string &portName)
{
    if(data->size()<17)
        return DataLengthError;
    //下位机上传值为时间戳的微秒值
    c_uint64_t time_Us;
    time_Us=changeEndian(*(c_uint64_t*)(data->data()+data->size()-sizeof(TIMESTAMP)));
    if(data->at(0)==Proto_FLEXRAY)
    {
        if(!ifMessageMatchFilter(data))
            return FilterNotMatch;
        {
            std::unique_lock<std::mutex> lock(cbFunctionMutex);
            if(callBackFunction!=nullptr)
            {
                PRxMsg msg(new RxDataMessage{});
                msg->m_timestamp.stamp.time_t=time_Us/1000000;
                msg->m_timestamp.stamp.millisecond=(time_Us/1000)%1000;
                msg->m_timestamp.stamp.microsecond=time_Us%1000;
                msg->protocol=BusFLEXRAY;
                /// @date: 2024.12.25 change by mahg
                /// @brief:Errcode改为一个联合体，提升效率
                // msg->m_errCode.moduleName=(emModuleName)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t));
                // msg->m_errCode.codeNumber=(emErrorCode)data->at(data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)+1);
                //改为
                /// @date: 2024.12.30 change by mahg
                /// @brief:高低字节序和过去反掉了,添加 changendian
                msg->m_errCode.errCodeRaw=changeEndian(*(c_uint16_t*)(data->data()+data->size()-sizeof(TIMESTAMP)-sizeof(uint16_t)));

                //---------------------------------------------------
                msg->isTx=data->at(1)&0x40;
                msg->m_Id.flexrayId.slotId=((data->at(2)&0x7)<<8)+data->at(3);
                if(msg->isTx)
                {
                    /// @date: 2026.01.22 change by mahg
                    /// @brief:添加解析FR AB通道功能
                    // msg->option.FrOption.frOption= data->at(4);
                    msg->option.FrOption.frOption= data->at(4)<<6;

                    msg->m_Id.flexrayId.offset=data->at(5);
                    msg->m_Id.flexrayId.repetition=data->at(6);
                    msg->option.FrOption.cycleCount=0;
                }
                else
                {
                    /// @date: 2026.01.22 change by mahg
                    /// @brief:添加解析FR AB通道功能
                    msg->option.FrOption.frOption=data->at(4)<<6;

                    msg->option.FrOption.cycleCount=data->at(5);
                    msg->m_Id.flexrayId.offset=0;
                    msg->m_Id.flexrayId.repetition=0;
                }
                auto&& IdCalcFunction=Usermanager->getCalIdFunc(portName);
                if(IdCalcFunction)
                {

                    std::string msgName;
                    IdCalcFunction(msg->option.FrOption.cycleCount,msg->m_Id,msgName);
                    strncpy(msg->frameName,msgName.c_str(),120);
                }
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

    //非flexray数据
    if(!ifMessageMatchFilter(data))
        return FilterNotMatch;
    {
        std::unique_lock<std::mutex> lock(cbFunctionMutex);
        if(callBackFunction!=nullptr)
        {
            PRxMsg msg(new RxDataMessage{});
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

            auto&& IdCalcFunction=Usermanager->getCalIdFunc(portName);
            if(IdCalcFunction)
            {

                std::string msgName;
                IdCalcFunction(msg->option.FrOption.cycleCount,msg->m_Id,msgName);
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
