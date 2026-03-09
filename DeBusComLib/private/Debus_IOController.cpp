#include "Debus_IOController.h"
#include "icommunication.h"
#include "usermanager.h"
#include "factoryglobal.h"

#include <list>

enum IO_CONFIG_COMMAND{
    DI_DO_MODE=0x1,
    ENABLE_DI_ACC,
    DO_OUTPUT_PARA,
    ENABLE_AI_ACC=0x10,
    AI_ACC_VOLTAGE_RANGE, //AI采集电压范围
    AI_ACC_FREQUENCY, //AI采集频率
    AI_AUTO_ACC_PARA, //AI批量采集参数
    START_STOP_AI_AUTO_ACC,
    AI_K_B,  //AI通道的KB值
    AO_OUTPUT_MODE=0x20,  //AO输出模式
    ENABLE_AO_OUTPUT,  //AO输出模式
    CALC_AO_OUTPUT,  //AO输出校准
    DRV_AO_OUTPUT,  //通过设置寄存器值驱动AO输出
    ADD_ISIGNAL=0x30, //添加信号配置
    DELETE_ISIGNAL,
    SET_SIGNAL_IO_MAPPING,
    ADD_IMESSAGE=0x41, //添加消息配置
    DELETE_IMESSAGE, //
    SET_IMESSAGE_CYCLE,
    ENABLE_SEND_IMESSAGE,
    SET_SIGNAL_IN_MSG,
    GET_IO_PORT_NUM=0x50, //获取各个类型IO通道数量

};

int openIO(const char *ioname)
{
    if(Usermanager->portIsOpen(ioname))
        return SUCCESS;
    if(!CommInstance->getIsPortHasRequested())
        CommInstance->getAllPorts();
    auto protocol=CommInstance->getPortProtocol(ioname);
    if(Proto_IOControl!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->OpenPort(ioname,1000);
    return 0;
}

static int sendIOSetCommandCheckOk(const std::string& portname,const uByteArray& command)
{
    uByteArray response;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,Proto_IOControl,command,false,response,MAX_RESPONSE_TIME);
    if(ret)
        return ret;
    if(response.size()<13)
        return ERR_DEVICE_RESPONSE_INVALID;
    uByteArray errcode(response.end()-10,response.end()-8);
    if(errcode.at(1)!=0)//命令执行错误
    {
        Usermanager->setLastErrorCode(errcode);
        return ERR_DEVICE_EXEC_COMMAND_FAIL;
    }
    return SUCCESS;
}

static int sendIOSetCommandWaitResponse(const std::string& portname,const uByteArray& command,uByteArray& response,uint32_t maxwaittime)
{
    uByteArray res;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,Proto_IOControl,command,false,res,MAX_RESPONSE_TIME);
    if(ret)
        return ret;
    if(res.size()<13)
        return ERR_DEVICE_RESPONSE_INVALID;
    uByteArray errcode(res.end()-10,res.end()-8);
    if(errcode.at(1)!=0)//命令执行错误
    {
        Usermanager->setLastErrorCode(errcode);
        return ERR_DEVICE_EXEC_COMMAND_FAIL;
    }
    res.erase(res.begin()+res.size()-10,res.end());
    res.erase(res.begin(),res.begin()+3);

    response.swap(res);
    return SUCCESS;
}

int getIOPortNumber(const char *ioname, c_uint16_t *DIONumber, c_uint16_t *AINumber, c_uint16_t *AONumber)
{
    std::string port(ioname);
    uByteArray arr{GET_IO_PORT_NUM};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(ret==0)
    {
        if(response.size()<6)
            return ERR_DEVICE_RESPONSE_INVALID;
        *DIONumber=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()));
        *AINumber=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+2));
        *AONumber=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+4));
        return ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;
}


int setDIOMode(const char *ioname, const tagDIOMode *mode, c_uint16_t number)
{
    std::string port(ioname);
    uByteArray arr={DI_DO_MODE};

    for(int i=0;i<number;++i)
    {
        arr.emplace_back(mode[i].index);
        arr.emplace_back(mode[i].mode);
    }
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getDIOMode(const char *ioname, c_uint8_t *mode, c_uint16_t *number)
{
    std::string port(ioname);
    uByteArray arr={DI_DO_MODE};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        *number=std::min(*number,(c_uint16_t)response.size());
        memcpy(mode,response.data(),*number);
        return SUCCESS;
    }
    return ret;
}

int getDIOModeByIndex(const char *ioname, c_uint8_t *mode, c_uint16_t index)
{
    std::string port(ioname);
    uByteArray arr={DI_DO_MODE};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(index>=response.size())
            return INDEX_OVER_RANGE;
        *mode=response.at(index);
        return SUCCESS;
    }
    return ret;
}


int setEnableDIAutoAcquisition(const char *ioname, c_uint8_t enable, c_uint16_t frequency)
{
    std::string port(ioname);
    uByteArray arr={ENABLE_DI_ACC};
    arr.emplace_back(enable);
    auto&& bytes=changeEndianToBytes(frequency);
    arr.insert(arr.end(),bytes.begin(),bytes.end());

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getEnableDIAutoAcquisition(const char *ioname, c_uint8_t *enable, c_uint16_t *frequency)
{
    std::string port(ioname);
    uByteArray arr={ENABLE_DI_ACC};
    uByteArray resp;
    int ret=sendIOSetCommandWaitResponse(port,arr,resp,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(resp.size()<3)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=resp.at(0);
        *frequency=changeEndian(*reinterpret_cast<c_uint16_t*>(resp.data()+1));
        return SUCCESS;
    }
    return ret;
}

int setDODrvPara(const char *ioname, const tagSDoDrivePara *para, c_uint16_t number)
{
    std::string port(ioname);
    uByteArray arr={DO_OUTPUT_PARA};
    for(int i=0;i<number;++i)
    {
        auto& p=para[i];
        arr.emplace_back(p.index);
        auto&& fb=changeEndianToBytes(p.para.frequency);
        arr.insert(arr.end(),fb.begin(),fb.end());
        auto&& bytes=changeEndianToBytes(p.para.duty);
        arr.insert(arr.end(),bytes.begin(),bytes.end());
    }

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getDODrvPara(const char *ioname, DoDrivePara *para, c_uint16_t *number)
{
    std::string port(ioname);
    uByteArray arr={DO_OUTPUT_PARA};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        *number=std::min(*number,(c_uint16_t)(response.size()/4));
        for(int i=0;i<*number;++i){
            para[i].frequency=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*4));
            para[i].duty=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*4+2));
        }
        return SUCCESS;
    }
    return ret;
}

int setAIVoltageRange(const char *ioname, const tagSAIVolRange *range, c_uint16_t number)
{
    std::string port(ioname);
    uByteArray arr={AI_ACC_VOLTAGE_RANGE};
    for(int i=0;i<number;++i)
    {
        auto& p=range[i];
        arr.emplace_back(p.index);
        arr.emplace_back(p.range);
    }

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getAIVoltageRange(const char *ioname, AIVolRange *range, c_uint16_t *number)
{
    std::string port(ioname);
    uByteArray arr={AI_ACC_VOLTAGE_RANGE};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        *number=std::min(*number,(c_uint16_t)(response.size()));
        for(int i=0;i<*number;++i){
            range[i]=AIVolRange(response.at(i));
        }
        return SUCCESS;
    }
    return ret;
}

int setAIEnable(const char *ioname, const tagAIEnable *enable, c_uint16_t number)
{
    std::string port(ioname);
    uByteArray arr={ENABLE_AI_ACC};
    for(int i=0;i<number;++i)
    {
        auto& p=enable[i];
        arr.emplace_back(p.index);
        arr.emplace_back(p.enable);
    }

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getAIEnable(const char *ioname, c_uint8_t *enable, c_uint16_t *number)
{
    std::string port(ioname);
    uByteArray arr={ENABLE_AI_ACC};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        *number=std::min(*number,(c_uint16_t)(response.size()));
        for(int i=0;i<*number;++i){
            enable[i]=response.at(i);
        }
        return SUCCESS;
    }
    return ret;
}

int setAIAcquisitionFrq(const char *ioname, c_uint16_t frequency)
{
    std::string port(ioname);
    uByteArray arr={AI_ACC_FREQUENCY};
    auto&& bytes=changeEndianToBytes(frequency);
    arr.insert(arr.end(),bytes.begin(),bytes.end());
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getAIAcquisitionFrq(const char *ioname, c_uint16_t *frequency)
{
    std::string port(ioname);
    uByteArray arr={AI_ACC_FREQUENCY};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *frequency=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()));
        return SUCCESS;
    }
    return ret;
}

int setAIAutoAcquisitionPara(const char *ioname, c_uint16_t segNumber, c_uint16_t segLen)
{
    std::string port(ioname);
    uByteArray arr={AI_AUTO_ACC_PARA};
    auto&& bytes=changeEndianToBytes(segNumber);
    arr.insert(arr.end(),bytes.begin(),bytes.end());
    auto&& segbytes=changeEndianToBytes(segLen);
    arr.insert(arr.end(),segbytes.begin(),segbytes.end());
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getAIAutoAcquisitionPara(const char *ioname, c_uint16_t *segNumber, c_uint16_t *segLen)
{
    std::string port(ioname);
    uByteArray arr={AI_AUTO_ACC_PARA};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<4)
            return ERR_DEVICE_RESPONSE_INVALID;
        *segNumber=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()));
        *segLen=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+2));
        return SUCCESS;
    }
    return ret;
}

int setEnableAIAutoAcquisition(const char *ioname, const tagAIEnable *enable, c_uint16_t number)
{
    std::string port(ioname);
    uByteArray arr={START_STOP_AI_AUTO_ACC};
    for(int i=0;i<number;++i)
    {
        auto& p=enable[i];
        arr.emplace_back(p.index);
        arr.emplace_back(p.enable);
    }

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getEnableAIAutoAcquisition(const char *ioname, c_uint8_t *enable, c_uint16_t *paraLen)
{
    std::string port(ioname);
    uByteArray arr={START_STOP_AI_AUTO_ACC};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        *paraLen=std::min(*paraLen,(c_uint16_t)(response.size()));
        for(int i=0;i<*paraLen;++i){
            enable[i]=response.at(i);
        }
        return SUCCESS;
    }
    return ret;
}

int setAICalcCoeff(const char *ioname, c_uint8_t index, AIVolRange range, float K, float B)
{
    std::string port(ioname);
    uByteArray arr={AI_K_B};
    arr.push_back(index);
    arr.push_back(range);
    auto&& kb=changeEndianToBytes(K);
    arr.insert(arr.end(),kb.begin(),kb.end());
    auto&& bb=changeEndianToBytes(B);
    arr.insert(arr.end(),bb.begin(),bb.end());

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getAICalcCoeff(const char *ioname, c_uint8_t index, AIVolRange range, float *K, float *B)
{
    std::string port(ioname);
    uByteArray arr={AI_K_B};
    arr.push_back(index);
    arr.push_back(range);
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<10)
            return ERR_DEVICE_RESPONSE_INVALID;
        *K=changeEndian(*reinterpret_cast<float*>(response.data()+2));
        *B=changeEndian(*reinterpret_cast<float*>(response.data()+6));
        return SUCCESS;
    }
    return ret;
}

int setAoOutPutPara(const char *ioname, const tagSAOOutputPara *para, c_uint16_t number)
{
    std::string port(ioname);
    uByteArray arr={AO_OUTPUT_MODE};
    for(int i=0;i<number;++i)
    {
        auto& p=para[i];
        arr.emplace_back(p.index);
        arr.emplace_back(p.para.mode);
        auto&& barr=changeEndianToBytes(p.para.baseVoltage);
        arr.insert(arr.end(),barr.begin(),barr.end());
        auto&& rarr=changeEndianToBytes(p.para.rangeVoltage);
        arr.insert(arr.end(),rarr.begin(),rarr.end());
        auto&& farr=changeEndianToBytes(p.para.frequency);
        arr.insert(arr.end(),farr.begin(),farr.end());
        auto&& darr=changeEndianToBytes(p.para.duty);
        arr.insert(arr.end(),darr.begin(),darr.end());
    }

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getAoOutPutPara(const char *ioname, AOOutputPara *para, c_uint16_t *number)
{
    std::string port(ioname);
    uByteArray arr={AO_OUTPUT_MODE};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        *number=std::min(*number,(c_uint16_t)(response.size()/9));
        for(int i=0;i<*number;++i){
            para[i].mode=(AOOutputMode)response.at(i*9);
            para[i].baseVoltage=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*9+1));
            para[i].rangeVoltage=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*9+3));
            para[i].frequency=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*9+5));
            para[i].duty=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*9+7));
        }
        return SUCCESS;
    }
    return ret;
}

int setAoOutPutState(const char *ioname, const tagAOEnable *enable, c_uint16_t number)
{
    std::string port(ioname);
    uByteArray arr={ENABLE_AO_OUTPUT};
    for(int i=0;i<number;++i)
    {
        auto& p=enable[i];
        arr.emplace_back(p.index);
        arr.emplace_back(p.enable);
    }

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getAoOutPutState(const char *ioname, c_uint8_t *enable, c_uint16_t *number)
{
    std::string port(ioname);
    uByteArray arr={ENABLE_AO_OUTPUT};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        *number=std::min(*number,(c_uint16_t)(response.size()));
        for(int i=0;i<*number;++i){
            enable[i]=response.at(i);
        }
        return SUCCESS;
    }
    return ret;
}

int setAoCalcPara(const char *ioname, c_uint8_t index, c_uint8_t range, c_uint32_t fullRangeOffset, c_uint32_t zeroOffset)
{
    std::string port(ioname);
    uByteArray arr={CALC_AO_OUTPUT};
    arr.push_back(index);
    arr.push_back(range);
    auto&& kb=changeEndianToBytes(fullRangeOffset);
    arr.insert(arr.end(),kb.begin(),kb.end());
    auto&& bb=changeEndianToBytes(zeroOffset);
    arr.insert(arr.end(),bb.begin(),bb.end());

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getAoCalcPara(const char *ioname, c_uint8_t index, c_uint8_t range, c_uint32_t *fullRangeOffset, c_uint32_t *zeroOffset)
{
    std::string port(ioname);
    uByteArray arr={CALC_AO_OUTPUT};
    arr.push_back(index);
    arr.push_back(range);
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<10)
            return ERR_DEVICE_RESPONSE_INVALID;
        *fullRangeOffset=changeEndian(*reinterpret_cast<c_uint32_t*>(response.data()+2));
        *zeroOffset=changeEndian(*reinterpret_cast<c_uint32_t*>(response.data()+6));
        return SUCCESS;
    }
    return ret;
}

int writeAoOutputValue(const char *ioname, c_uint8_t index, c_uint16_t value)
{
    std::string port(ioname);
    uByteArray arr={DRV_AO_OUTPUT};
    arr.push_back(index);
    auto&& v=changeEndianToBytes(value);
    arr.insert(arr.end(),v.begin(),v.end());

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int readAoOutputValue(const char *ioname, c_uint8_t index, c_uint16_t *value)
{
    std::string port(ioname);
    uByteArray arr={DRV_AO_OUTPUT};
    arr.push_back(index);
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<3)
            return ERR_DEVICE_RESPONSE_INVALID;
        *value=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+1));
        return SUCCESS;
    }
    return ret;
}

int setSignalToSigTable(const char *ioname, const IOSigConfig *config, c_uint8_t number)
{
    std::string port(ioname);
    uByteArray arr={ADD_ISIGNAL};
    for(int i=0;i<number;++i)
    {
        auto& p=config[i];
        arr.emplace_back(p.index);
        arr.emplace_back(p.sigInfo.byteOrder);
        arr.emplace_back(p.sigInfo.valueType);
        auto&& f=changeEndianToBytes(p.sigInfo.factor);
        arr.insert(arr.end(),f.begin(),f.end());
        auto&& o=changeEndianToBytes(p.sigInfo.offset);
        arr.insert(arr.end(),o.begin(),o.end());
        auto&& sl=changeEndianToBytes(p.sigInfo.sigLen);
        arr.insert(arr.end(),sl.begin(),sl.end());
        auto&& sb=changeEndianToBytes(p.sigInfo.startBit);
        arr.insert(arr.end(),sb.begin(),sb.end());
        auto&& in=changeEndianToBytes(p.sigInfo.initValue);
        arr.insert(arr.end(),in.begin(),in.end());
        arr.insert(arr.end(),p.sigInfo.signalName,p.sigInfo.signalName+64);
    }

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getSignalInSigTable(const char *ioname, IOSigConfig *config, c_uint8_t *number)
{
    std::string port(ioname);
    uByteArray arr={ADD_ISIGNAL};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        //信号信息90字节，index:1字节
        constexpr int sizePerSig=90+1;
        *number=std::min(*number,(c_uint8_t)(response.size()/sizePerSig));
        for(int i=0;i<*number;++i){
            config[i].index=response.at(i*sizePerSig);
            auto& sigInfo= config[i].sigInfo;
            sigInfo.byteOrder=response.at(i*sizePerSig+1);
            sigInfo.valueType=response.at(i*sizePerSig+2);
            sigInfo.factor=changeEndian(*reinterpret_cast<double*>(response.data()+i*sizePerSig+3));
            sigInfo.offset=changeEndian(*reinterpret_cast<double*>(response.data()+i*sizePerSig+11));
            sigInfo.sigLen=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*sizePerSig+19));
            sigInfo.startBit=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*sizePerSig+21));
            sigInfo.initValue=changeEndian(*reinterpret_cast<c_uint32_t*>(response.data()+i*sizePerSig+23));
            memcpy(sigInfo.signalName,response.data()+i*sizePerSig+27,64);
        }
        return SUCCESS;
    }
    return ret;
}

int delSignalFromSigTable(const char *ioname, c_uint8_t index)
{
    std::string port(ioname);
    uByteArray arr={DELETE_ISIGNAL};
    arr.push_back(index);
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int setIOPortSignalMapping(const char *ioname, const IOSignalConnector *conn, c_uint8_t number)
{
    std::string port(ioname);
    uByteArray arr={SET_SIGNAL_IO_MAPPING};
    for(auto i=0;i<number;++i)
    {
        auto& map=conn[i];
        arr.push_back(map.sigIndex);
        arr.push_back(map.ioType);
        arr.push_back(map.startIoIndex);
        arr.push_back(map.endIoIndex);
    }
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getIOPortSignalMapping(const char *ioname, IOSignalConnector *conn, c_uint8_t *number)
{
    std::string port(ioname);
    uByteArray arr={ADD_ISIGNAL};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        constexpr int sizePerMap=4;
        *number=std::min(*number,(c_uint8_t)(response.size()/sizePerMap));
        for(int i=0;i<*number;++i){
            auto& map=conn[i];
            map.sigIndex=response.at(sizePerMap*i);
            map.ioType=response.at(sizePerMap*i+1);
            map.startIoIndex=response.at(sizePerMap*i+2);
            map.endIoIndex=response.at(sizePerMap*i+3);
        }
        return SUCCESS;
    }
    return ret;
}

int delIOPortSignalMapping(const char *ioname, c_uint8_t sigIndex)
{
    std::string port(ioname);
    uByteArray arr={SET_SIGNAL_IO_MAPPING};
    arr.push_back(sigIndex);
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int setMsgToMsgTable(const char *ioname, const IOMsgConfig *config, c_uint8_t number)
{
    std::string port(ioname);
    uByteArray arr={ADD_IMESSAGE};
    for(int i=0;i<number;++i)
    {
        arr.push_back(config[i].index);
        auto& msgInfo=config[i].msgInfo;
        arr.push_back(msgInfo.busType<<4|(msgInfo.msgIndex&0xf));
        arr.push_back(msgInfo.option);
        auto&& idarr=changeEndianToBytes(msgInfo.msgId);
        arr.insert(arr.end(),idarr.begin(),idarr.end());
        arr.push_back(msgInfo.dataLen);
        arr.insert(arr.end(),msgInfo.msgName,msgInfo.msgName+64);
    }
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getMsgInMsgTable(const char *ioname, IOMsgConfig *config, c_uint8_t *number)
{
    std::string port(ioname);
    uByteArray arr={ADD_IMESSAGE};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        //消息71字节，index:1字节
        constexpr int sizePerMsg=71+1;
        *number=std::min(*number,(c_uint8_t)(response.size()/sizePerMsg));
        for(int i=0;i<*number;++i){
            config[i].index=response.at(i*sizePerMsg);
            auto& msgInfo= config[i].msgInfo;
            msgInfo.busType=response.at(i*sizePerMsg+1)>>4;
            msgInfo.msgIndex=response.at(i*sizePerMsg+1)&0xf;
            msgInfo.option=response.at(i*sizePerMsg+2);
            msgInfo.msgId=changeEndian(*reinterpret_cast<c_uint32_t*>(response.data()+i*sizePerMsg+3));
            msgInfo.dataLen=response.at(i*sizePerMsg+7);
            memcpy(msgInfo.msgName,response.data()+i*sizePerMsg+8,64);
        }
        return SUCCESS;
    }
    return ret;
}

int delMsgFromMsgTable(const char *ioname, c_uint8_t msgIndex)
{
    std::string port(ioname);
    uByteArray arr={DELETE_IMESSAGE};
    arr.push_back(msgIndex);
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int setMsgAutoTxEnable(const char *ioname, c_uint8_t msgIndex, c_uint8_t enable)
{
    std::string port(ioname);
    uByteArray arr={ENABLE_SEND_IMESSAGE};
    arr.push_back(msgIndex);
    arr.push_back(enable);

    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}



int getIOChns(c_int8_t *chns, c_uint16_t len)
{
    std::list<std::string> list;
    auto ret=CommInstance->getAllPorts(Proto_IOControl,list);
    if(SUCCESS!=ret)
        return ret;
    std::string str;
    for(auto& s:list)
    {
        if(!str.empty())
            str.push_back(',');
        str.append(s);
    }
    if(len<str.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(chns,str.c_str(),len);
    return SUCCESS;
}

int closeIO(const char *ioname)
{
    std::string port(ioname);
    auto protocol=Usermanager->getPortProtol(port);
    if(Proto_IOControl!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->ClosePort(port);
}


int setMsgAutoTxConfig(const char *ioname, const MsgCycleConfig *config, c_uint8_t number)
{
    std::string port(ioname);
    uByteArray arr={SET_IMESSAGE_CYCLE};
    for(int i=0;i<number;++i)
    {
        arr.push_back(config[i].index);
        auto&& ddarr=changeEndianToBytes(config[i].delay);
        arr.insert(arr.end(),ddarr.begin(),ddarr.end());
        auto&& idarr=changeEndianToBytes(config[i].cycle);
        arr.insert(arr.end(),idarr.begin(),idarr.end());
    }
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getMsgAutoTxConfig(const char *ioname, MsgCycleConfig *config, c_uint8_t *number)
{
    std::string port(ioname);
    uByteArray arr={SET_IMESSAGE_CYCLE};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        constexpr int sizePerMap=5;
        *number=std::min(*number,(c_uint8_t)(response.size()/sizePerMap));
        for(int i=0;i<*number;++i){
            auto& map=config[i];
            map.index=response.at(sizePerMap*i);
            map.delay=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*sizePerMap+1));
            map.cycle=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+i*sizePerMap+3));
        }
        return SUCCESS;
    }
    return ret;
}

int getMsgAutoTxEnable(const char *ioname, c_uint8_t msgIndex, c_uint8_t *enable)
{
    std::string port(ioname);
    uByteArray arr={ENABLE_SEND_IMESSAGE};
    arr.push_back(msgIndex);
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *enable=response.at(1);
        return SUCCESS;
    }
    return ret;
}

int setMsgSignalMapping(const char *ioname, const IOSignalInMsg *configs, c_uint8_t number)
{
    std::string port(ioname);
    uByteArray arr={SET_SIGNAL_IN_MSG};
    for(int i=0;i<number;++i)
    {
        arr.push_back(configs[i].msgIndex);
        arr.push_back(configs[i].sigNum);
        for(int j=0;j<configs[i].sigNum;j++)
        {
            auto& sigInfo=configs[i].SigInfo[j];
            arr.push_back(sigInfo.sigindex);
            auto&& sbitarr=changeEndianToBytes(sigInfo.startBit);
            arr.insert(arr.end(),sbitarr.begin(),sbitarr.end());
        }
    }
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int getMsgSignalMapping(const char *ioname, IOSignalInMsg *configs, c_uint8_t *number)
{
    std::string port(ioname);
    uByteArray arr={SET_SIGNAL_IN_MSG};
    uByteArray response;
    int ret=sendIOSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        int pos=0;
        int i=0;
        try{
            for(;i<*number;++i)
            {
                if(pos>=response.size())
                    break;
                auto& cfg=configs[i];
                cfg.msgIndex=response.at(pos++);
                cfg.sigNum=response.at(pos++);
                for(auto j=0;j<cfg.sigNum;j++)
                {
                    auto& sig=cfg.SigInfo[j];
                    sig.sigindex=response.at(pos++);
                    sig.startBit=changeEndian(*reinterpret_cast<c_uint16_t*>(response.data()+pos));
                    pos+=2;
                }
            }
        }
        catch(std::out_of_range)
        {
            return ERR_DEVICE_RESPONSE_INVALID;
        }
        *number=i;
        return SUCCESS;

    }
    return ret;
}

int getMsgSignalMapping(const char *ioname, c_uint8_t msgIndex, IOSignalInMsg *messageSignals, c_uint8_t *sigNum)
{
    return 0;
}

int delMsgSignalMapping(const char *ioname, c_uint8_t msgIndex)
{
    std::string port(ioname);
    uByteArray arr={SET_SIGNAL_IN_MSG};
    arr.push_back(msgIndex);
    int ret=sendIOSetCommandCheckOk(port,arr);
    return ret;
}

int DoOutput(const char *ioname, const tagDIOState *output, c_uint16_t number)
{
    TxDataMessage msg;
    msg.option.IoOption.ioOption=0x80|DIO;
    msg.m_Id.canId=0;
    uByteArray data;
    for(c_uint16_t i=0;i<number;++i)
    {
        data.push_back(output[i].index);
        pushToVector(data,output[i].para.frequency);
        pushToVector(data,output[i].para.duty);
        data.push_back(output[i].state);
    }
    msg.data=data.data();
    msg.dataLen=data.size();
    return Usermanager->sendMessage(ioname,Proto_IOControl,&msg,false);
}

int AoOutput(const char *ioname, const tagAOValue *output, c_uint16_t number)
{
    TxDataMessage msg;
    msg.option.IoOption.ioOption=0x80|AO;
    msg.m_Id.canId=0;
    uByteArray data;
    for(c_uint16_t i=0;i<number;++i)
    {
        data.push_back(output[i].index);
        pushToVector(data,output[i].value);
    }
    msg.data=data.data();
    msg.dataLen=data.size();
    return Usermanager->sendMessage(ioname,Proto_IOControl,&msg,false);
}



int UpLoadValue(const char *ioname, Type iotype, const c_uint8_t *index, c_uint16_t number)
{
    if(MsgType==iotype)
        return SUCCESS;
    TxDataMessage msg;
    msg.option.IoOption.ioOption=0x00|iotype;
    msg.m_Id.canId=0;
    uByteArray data;
    if(iotype!=DIO)
    {
        for(c_uint16_t i=0;i<number;++i)
        {
            data.push_back(index[i]);
        }
    }
    msg.data=data.data();
    msg.dataLen=data.size();
    return Usermanager->sendMessage(ioname,Proto_IOControl,&msg,false);
}

int SendMsgByIndex(const char *ioname, const c_uint8_t *index, c_uint16_t number)
{
    TxDataMessage msg;
    msg.option.IoOption.ioOption=0x00|MsgType;
    msg.m_Id.canId=0;
    uByteArray data;
    for(c_uint16_t i=0;i<number;++i)
        {
            data.push_back(index[i]);
        }
    msg.data=data.data();
    msg.dataLen=data.size();
    return Usermanager->sendMessage(ioname,Proto_IOControl,&msg,false);
}

int setIODataCallbacker(const char *ioname, IOValueCallBacker cbs)
{

}
