#include "ioport.h"
#include "factoryglobal.h"

IOPort::~IOPort()
{

}

bool IOPort::protocolMatch(DeBusProtocol type)
{
    return type==Proto_IOControl||type==Proto_GLOBAL;
}

bool IOPort::ifMessageMatchFilter(const SPData &data)
{
    return true;
}

void IOPort::recvDiagnoseMessage(const SPData &data)
{
    return;
}

void IOPort::setIOVlaueCallback(IOValueCallbakerObj cb)
{
    iovalueCb=cb;
}

int IOPort::readIOValue(IOValue *value, int *number)
{
    return SUCCESS;
}


PortBasic::RecvResult IOPort::recvDataMessage(const SPData &data, const std::string &portName)
{
    /*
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
            PRxMsgExt msg(new RxDataMessageExt);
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
            msg->dataLeng=dataleng;
            msg->dataptr=data->data()+sizeof(MessageID)+3;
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
    */
     return RecvSuccess;
}

void IOPort::packDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    dest.emplace_back(Proto_IOControl);//协议头
    packInstance(false, dest);
    /// @date: 2025.11.13 change by mahg
    /// @brief:如果用户错把bit0 置为1，下位机上传时不会修改，会当成负载率数据
    dest.emplace_back(message->option.IoOption.ioOption);
    uint32_t mid=0;
    dest.insert(dest.end(),(char*)&mid,(char*)&mid+sizeof(mid));
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

void IOPort::packDiagnoseDataFrame(const TxDataMessage *message, uByteArray &dest)
{
    return;
}

uByteArray IOPort::packSendCommand(const uByteArray &command, bool isDiagnose, uByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    dest.emplace_back(Proto_IOControl);
    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return uByteArray(dest.begin()+size,dest.begin()+size+3);
}
