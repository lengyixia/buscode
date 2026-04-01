#include "Debus_A2B.h"
#include "icommunication.h"
#include "usermanager.h"
#include "factoryglobal.h"
#include "DecodeDataToMyPdu.h"



enum A2B_CONFIG_COMMAND{
    MASTER_SLAVE_MODE=0x1,
    AUDIO_OUTPUT_SLOT_INDEX=0x10,
    AUDIO_OUTPUT_VOLUME,
    AUDIO_INPUT_SOURCE,
    AUDIO_INPUT_SLOTS_MAPPING,
    AUDIO_INPUT_VOLUME,
    INSIZE_AUDIO_SOURCE_FREQUECY,
    SET_SLOT_BIT_SIZE = 0x20,
    SET_SLOT_NUMBER,
    SET_PDM_PARA,
    SET_SLAVE_NODE_WIRE_LENGTH,
    SET_RESP_CYCLE,
    FIND_SLAVE_NODES,
    SET_SLAVE_PARA,
    CONFIG_SLAVE_PARA_TO_SLAVE,
    SET_LOCAL_PARA,
    SET_TXRX_ENABLE,
    USER_CMD=0xF0,
};

static int sendA2BSetCommandCheckOk(const std::string& portname,const uByteArray& command)
{
    uByteArray response;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,Proto_A2B,command,false,response,MAX_RESPONSE_TIME);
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

static int sendA2BSetCommandWaitResponse(const std::string& portname,const uByteArray& command,uByteArray& response,uint32_t maxwaittime)
{
    uByteArray res;
    int ret=Usermanager->sendChnSetCommandWaitAnswer(portname,Proto_A2B,command,false,res,MAX_RESPONSE_TIME);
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


int GetA2BChns(c_int8_t *chns, c_uint16_t len)
{
    std::list<std::string> list;
    auto ret=CommInstance->getAllPorts(Proto_A2B,list);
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

int OpenA2BChn(const c_int8_t *chnName, c_uint16_t rxQueueSize)
{
    if(Usermanager->portIsOpen(chnName))
        return SUCCESS;
    if(!CommInstance->getIsPortHasRequested())
        CommInstance->getAllPorts();
    auto protocol=CommInstance->getPortProtocol(chnName);
    if(Proto_A2B!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->OpenPort(chnName,rxQueueSize);
}

int CloseA2BChn(const c_int8_t *chnName)
{
    std::string port(chnName);
    auto protocol=Usermanager->getPortProtol(port);
    if(Proto_A2B!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->ClosePort(port);
}

int setA2BWorkMode(const c_int8_t *chnName, c_uint8_t asMaster)
{
    std::string port(chnName);
    uByteArray arr={MASTER_SLAVE_MODE};
    arr.emplace_back(asMaster);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getA2BWorkMode(const c_int8_t *chnName, c_uint8_t *asMaster)
{
    std::string port(chnName);
    uByteArray arr={MASTER_SLAVE_MODE};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        *asMaster=response.at(0);
        return SUCCESS;
    }
    return ret;
}

int setAudioOutputSlots(const c_int8_t *chnName, c_uint8_t leftChanSlot, c_uint8_t rightChanSlot)
{
    std::string port(chnName);
    uByteArray arr={AUDIO_OUTPUT_SLOT_INDEX};
    arr.emplace_back(leftChanSlot);
    arr.emplace_back(rightChanSlot);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getAudioOutputSlots(const c_int8_t *chnName, c_uint8_t *leftChanSlot, c_uint8_t *rightChanSlot)
{
    std::string port(chnName);
    uByteArray arr={AUDIO_OUTPUT_SLOT_INDEX};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *leftChanSlot=response.at(0);
        *rightChanSlot=response.at(1);
        return SUCCESS;
    }
    return ret;
}

int setAudioOutputVolume(const c_int8_t *chnName, c_uint8_t isSilent, c_int16_t Volume)
{
    std::string port(chnName);
    uByteArray arr={AUDIO_OUTPUT_VOLUME};
    arr.emplace_back(isSilent);
    pushback(arr,changeEndianToBytes(Volume));

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}



int setAudioInputSource(const c_int8_t *chnName, c_uint8_t source)
{
    std::string port(chnName);
    uByteArray arr={AUDIO_INPUT_SOURCE};
    arr.emplace_back(source);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getAudioOutputVolume(const c_int8_t *chnName, c_uint8_t *isSilent, c_int16_t *Volume)
{

    std::string port(chnName);
    uByteArray arr={AUDIO_OUTPUT_VOLUME};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        c_uint8_t& s=*isSilent;
        c_int16_t& v=*Volume;
        return parseDataToPara(response,0,s,v)?SUCCESS:ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;

}

int getAudioInputSource(const c_int8_t *chnName, c_uint8_t *source)
{

    std::string port(chnName);
    uByteArray arr={AUDIO_INPUT_SOURCE};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.empty())
            return ERR_DEVICE_RESPONSE_INVALID;
        *source=response.at(0);
        return SUCCESS;
    }
    return ret;
}

int setAudioInputSlotsMapping(const c_int8_t *chnName, c_uint8_t *leftChanSlot, c_uint8_t leftChanNumber, c_uint8_t *rightChanSlot, c_uint8_t rightChanNumber)
{
    std::string port(chnName);
    uByteArray arr={AUDIO_INPUT_SLOTS_MAPPING};
    arr.emplace_back(leftChanNumber);
    arr.insert(arr.end(),leftChanSlot,leftChanSlot+leftChanNumber);
    arr.emplace_back(rightChanNumber);
    arr.insert(arr.end(),rightChanSlot,rightChanSlot+rightChanNumber);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getAudioInputSlotsMapping(const c_int8_t *chnName, c_uint8_t *leftChanSlot, c_uint8_t *leftChanNumber, c_uint8_t *rightChanSlot, c_uint8_t *rightChanNumber)
{
    std::string port(chnName);
    uByteArray arr={AUDIO_INPUT_SLOTS_MAPPING};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        if(response.size()<2)
            return ERR_DEVICE_RESPONSE_INVALID;
        *leftChanNumber=std::min(*leftChanNumber,response.at(0));
        memcpy(leftChanSlot,response.data()+1,*leftChanNumber);
        *rightChanNumber=std::min(*rightChanNumber,response.at(1+*leftChanNumber));
        memcpy(rightChanSlot,response.data()+2+*leftChanNumber,*rightChanNumber);
        return SUCCESS;
    }
    return ret;
}

int setAudioInputVolume(const c_int8_t *chnName, c_uint8_t isSilent, c_int16_t Volume)
{
    std::string port(chnName);
    uByteArray arr={AUDIO_INPUT_VOLUME};
    arr.emplace_back(isSilent);
    pushToVector(arr,Volume);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getAudioInputVolume(const c_int8_t *chnName, c_uint8_t *isSilent, c_int16_t *Volume)
{
    std::string port(chnName);
    uByteArray arr={AUDIO_INPUT_VOLUME};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        return parseDataToPara(response,0,*isSilent,*Volume)?SUCCESS:ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;
}

int setInsideAudioSourceFrequency(const c_int8_t *chnName, c_int16_t Frequency)
{
    std::string port(chnName);
    uByteArray arr={INSIZE_AUDIO_SOURCE_FREQUECY};
    pushToVector(arr,Frequency);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getInsideAudioSourceFrequency(const c_int8_t *chnName, c_int16_t *Frequency)
{
    std::string port(chnName);
    uByteArray arr={INSIZE_AUDIO_SOURCE_FREQUECY};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        return parseDataToPara(response,0,*Frequency)?SUCCESS:ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;
}

int setSlotBitSize(const c_int8_t *chnName, c_uint8_t downBitNumber, c_uint8_t upperBitNumber)
{
    std::string port(chnName);
    uByteArray arr={SET_SLOT_BIT_SIZE};
    arr.emplace_back(downBitNumber);
    arr.emplace_back(upperBitNumber);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getSlotBitSize(const c_int8_t *chnName, c_uint8_t *downBitNumber, c_uint8_t *upperBitNumber)
{
    std::string port(chnName);
    uByteArray arr={SET_SLOT_BIT_SIZE};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        return parseDataToPara(response,0,*downBitNumber,*upperBitNumber)?SUCCESS:ERR_DEVICE_RESPONSE_INVALID;

    }
    return ret;
}

int setTDMPara(const c_int8_t *chnName, c_uint8_t dest, c_uint8_t tdmMode, c_uint8_t tdmSize)
{
    std::string port(chnName);
    uByteArray arr={SET_PDM_PARA};
    arr.emplace_back(dest);
    arr.emplace_back(tdmMode);
    arr.emplace_back(tdmSize);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getTDMPara(const c_int8_t *chnName, c_uint8_t dest, c_uint8_t *tdmMode, c_uint8_t *tdmSize)
{
    std::string port(chnName);
    uByteArray arr={SET_PDM_PARA};
    arr.emplace_back(dest);
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        return parseDataToPara(response,1,*tdmMode,*tdmSize)?SUCCESS:ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;
}

int setSlotsNumber(const c_int8_t *chnName, c_uint8_t downSlotsNumber, c_uint8_t upperSlotsNumber)
{
    std::string port(chnName);
    uByteArray arr={SET_SLOT_NUMBER};
    arr.emplace_back(downSlotsNumber);
    arr.emplace_back(upperSlotsNumber);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getSlotsNumber(const c_int8_t *chnName, c_uint8_t *downSlotsNumber, c_uint8_t *upperSlotsNumber)
{
    std::string port(chnName);
    uByteArray arr={SET_SLOT_NUMBER};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        return parseDataToPara(response,0,*downSlotsNumber,*upperSlotsNumber)?SUCCESS:ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;
}

int setSlaveNodeWireLength(const c_int8_t *chnName, c_uint8_t slaveIndex, c_uint8_t wireLength)
{
    std::string port(chnName);
    uByteArray arr={SET_SLAVE_NODE_WIRE_LENGTH};
    arr.emplace_back(slaveIndex);
    arr.emplace_back(wireLength);

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getSlaveNodeWireLength(const c_int8_t *chnName, c_uint8_t *wireLength, c_uint8_t *slaveNumber)
{
    std::string port(chnName);
    uByteArray arr={SET_SLAVE_NODE_WIRE_LENGTH};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        *slaveNumber=std::min(*slaveNumber,(c_uint8_t)response.size());
        memcpy(wireLength,response.data(),*slaveNumber);
        return SUCCESS;
    }
    return ret;
}

int findSlaveNodes(const c_int8_t *chnName, c_uint8_t *slaveNumber)
{
    std::string port(chnName);
    uByteArray arr={FIND_SLAVE_NODES};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        return parseDataToPara(response,0,*slaveNumber)?SUCCESS:ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;
}

//待补充
int setSlavePara(const c_int8_t *chnName, const A2BSlaveNodePara *para, c_uint8_t paraNumber)
{
    std::string port(chnName);
    uByteArray arr={SET_SLAVE_PARA};
    for(c_uint8_t i=0;i<paraNumber;++i)
    {
        pushToVector(arr,para[i].slaveIndex);
        pushToVector(arr,para[i].dnSlots);
        pushToVector(arr,para[i].upSlots);
        pushToVector(arr,para[i].i2sgCfg);
        pushToVector(arr,para[i].i2sCfg);
        pushToVector(arr,para[i].idnSlots);
        pushToVector(arr,para[i].iupSlots);
        pushToVector(arr,para[i].i2cCfg);
        pushToVector(arr,para[i].upMask0);
        pushToVector(arr,para[i].upMask1);
        pushToVector(arr,para[i].upMask2);
        pushToVector(arr,para[i].upMask3);
        pushToVector(arr,para[i].upOffset);
        pushToVector(arr,para[i].dnMask0);
        pushToVector(arr,para[i].dnMask1);
        pushToVector(arr,para[i].dnMask2);
        pushToVector(arr,para[i].dnMask3);
        pushToVector(arr,para[i].dnOffset);
        pushToVector(arr,para[i].fmtSlot);
    }

    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int getSlavePara(const c_int8_t *chnName, A2BSlaveNodePara *para, c_uint8_t *paraNumber)
{
    std::string port(chnName);
    uByteArray arr={SET_SLAVE_PARA};
    uByteArray response;
    int ret=sendA2BSetCommandWaitResponse(port,arr,response,MAX_RESPONSE_TIME);
    if(!ret)
    {
        std::vector<A2BSlaveNodePara> devPara;
        int currentPos=0,endIndex=0;
        A2BSlaveNodePara last;
        while(parseDataToParaOutEndIndex(response,currentPos,endIndex,
                               last.slaveIndex,
                               last.dnSlots,
                               last.upSlots,
                               last.i2sgCfg,
                               last.i2sCfg,
                               last.idnSlots,
                               last.iupSlots,
                               last.i2cCfg,
                               last.upMask0,
                               last.upMask1,
                               last.upMask2,
                               last.upMask3,
                               last.upOffset,
                               last.dnMask0,
                               last.dnMask1,
                               last.dnMask2,
                               last.dnMask3,
                               last.dnOffset,
                               last.fmtSlot
                               ))
        {
            devPara.emplace_back(last);
            currentPos=endIndex;
        }
        if(*paraNumber<devPara.size())
        {
            *paraNumber=devPara.size();
            return ERR_NO_ENOUGH_SPACE;
        }
        *paraNumber=devPara.size();
        memcpy(para,devPara.data(),*paraNumber*sizeof(A2BSlaveNodePara));
        return SUCCESS;
    }
    return ret;
}

int configSlaveParaToNodes(const c_int8_t *chnName)
{
    std::string port(chnName);
    uByteArray arr={CONFIG_SLAVE_PARA_TO_SLAVE};
    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int setLocalNodePara(const c_int8_t *chnName, const A2BLocalNodePara *para)
{
    std::string port(chnName);
    uByteArray arr={SET_LOCAL_PARA};
    pushToVector(arr,para->dnSlots);
    pushToVector(arr,para->upSlots);
    pushToVector(arr,para->i2sgCfg);
    pushToVector(arr,para->i2sCfg);
    pushToVector(arr,para->idnSlots);
    pushToVector(arr,para->iupSlots);
    pushToVector(arr,para->i2cCfg);
    pushToVector(arr,para->upMask0);
    pushToVector(arr,para->upMask1);
    pushToVector(arr,para->upMask2);
    pushToVector(arr,para->upMask3);
    pushToVector(arr,para->upOffset);
    pushToVector(arr,para->dnMask0);
    pushToVector(arr,para->dnMask1);
    pushToVector(arr,para->dnMask2);
    pushToVector(arr,para->dnMask3);
    pushToVector(arr,para->dnOffset);
    pushToVector(arr,para->fmtSlot);
    int ret=sendA2BSetCommandCheckOk(port,arr);
    return ret;
}

int setTx1Rx1Enable(const c_int8_t *chnName, c_uint8_t enable)
{
    std::string port(chnName);
    uByteArray arr={SET_TXRX_ENABLE};
    pushToVector(arr, enable);
    int ret = sendA2BSetCommandCheckOk(port, arr);
    return ret;
}

int getTx1Rx1Enable(const c_int8_t *chnName, c_uint8_t *enable)
{
    std::string port(chnName);
    uByteArray arr = {SET_TXRX_ENABLE};
    uByteArray response;
    int ret = sendA2BSetCommandWaitResponse(port, arr, response, MAX_RESPONSE_TIME);
    if (!ret)
    {
        return parseDataToPara(response ,0 ,*enable)? SUCCESS: ERR_DEVICE_RESPONSE_INVALID;
    }
    return ret;
}

int setRespCycle(const c_int8_t *chnName, c_uint8_t respcycle)
{
    std::string port(chnName);
    uByteArray arr = {SET_RESP_CYCLE};
    pushToVector(arr, respcycle);
    int ret = sendA2BSetCommandCheckOk(port, arr);
    return ret;
}
