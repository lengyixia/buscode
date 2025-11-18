#include "SDev_Common_C++.h"
#include "icommunication.h"
#include "usermanager.h"

//static  function
static void analysisCandataObj(CAN_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    c_uint8_t ff=0;
    ff=messag->option.CanOption.option;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    obj(ff,messag->m_Id.canId,messag->dataLeng,messag->data
        ,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

static void analysisLindataObj(LIN_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    c_uint8_t ff=0;
    ff=messag->option.LinOption.needAddChecksum;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    char ustLen;
    char checkSum;
    if(messag->dataLeng==0)
    {
        checkSum=0;
        ustLen=0;
    }
    else
    {
        checkSum=messag->data[messag->dataLeng-1];
        ustLen=messag->dataLeng-1;
    }
    obj(ff,messag->m_Id.linId.linId,ustLen,messag->data
        ,checkSum,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

static void analysisFrdataObj(FR_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    c_uint8_t ff=0;
    ff=messag->option.FrOption.frOption;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    obj(ff,messag->m_Id.flexrayId.slotId,messag->m_Id.flexrayId.offset,messag->m_Id.flexrayId.repetition
        ,messag->option.FrOption.cycleCount,messag->dataLeng,messag->data
        ,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

int SDev_SetCanRecvCallBackObj(const c_int8_t *portname, CAN_RECV_FUNCITON_OBJECT obj)
{
    std::string port(portname);
    auto func=std::bind(analysisCandataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,WizbusCAN,func);
}

int SDev_SetRecvCallBackObj(const c_int8_t *portname, RECV_FUNCITON_OBJECT obj)
{
    std::string port(portname);
    return Usermanager->setRxMessageCallBack(port,NOT_CERTAIN,obj);
}

int SDev_SetDoCanRecvDataCallBackObj(const c_int8_t *portname, DOCANDATA_FUNCTION_OBJ obj)
{
    std::string port(portname);
    return Usermanager->setDoCanRecvCallBack(port,obj);
}


int SDev_SetChnsChangeCallBackOBj(PortInfoCallbackObj obj)
{
    return CommInstance->setPortInfoChangedCallback(obj);
}


int SDev_SetDevRawDataCallBackObj(const c_int8_t *portName, DevRawDataRecvCallBackObj cb)
{
    std::string devName(portName);
    return Usermanager->setDevRawDataRecvCallBack(devName,cb);
}

int SDev_SetCanErrorCallBackObj(const c_int8_t *portName, BUS_ERROR_FUNCTION_OBJ obj)
{
    std::string port(portName);
    return Usermanager->setRecvErrCallback(port,WizbusCAN,obj);
}


int SDev_SetRecvBusLoadCallBackObj(const c_int8_t *portname, BUSLOAD_FUNCTION_OBJ obj)
{
    std::string port(portname);
    return Usermanager->setRecvBusLoadCallback(port,obj);
}

int SDev_SetHandleRecvBusLoadCallBackObj(C_HANDLE handle, BUSLOAD_FUNCTION_OBJ obj)
{
    return Usermanager->setHandleRecvBusLoadCallback(handle,obj);
}

int SDev_SetCommStateChangeCallBackObj(CommStateCallBackObj obj)
{
    return CommInstance->setCommStateCallBack(obj);
}

int SDev_SetDevChangeCallBackOBj(DevInfoCallBackObj obj)
{
    return CommInstance->setDevInfoChangedCallback(obj);
}

int SDev_SetHandleRecvCallBackObj(C_HANDLE handle, RECV_FUNCITON_OBJECT obj)
{
    return Usermanager->setHandleRxCallBack(handle,obj);
}

int SDev_RecvHandleMsg(C_HANDLE handle, PRxMsgVec& vec, c_uint32_t* readNum, c_uint16_t maxwaittime)
{
    return Usermanager->readMessage(handle,vec,readNum,maxwaittime);
}

int SDev_ReadPortMsg(const c_int8_t *portName, PRxMsgVec& vec, c_uint32_t* readNum, c_uint16_t maxwaittime)
{
    std::string port(portName);
    return Usermanager->readMessage(port,NOT_CERTAIN,vec,readNum,maxwaittime);
}

int SDev_SetLinRecvCallBackObj(const c_int8_t *chnName, LIN_RECV_FUNCITON_OBJECT obj)
{
    std::string port(chnName);
    auto func=std::bind(analysisLindataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,WizbusLIN,func);
}


int SDev_SetDoLinRecvDataCallBackObj(const c_int8_t *portName, DOLINDATA_FUNCTION_OBJ obj)
{
    std::string port(portName);
    return Usermanager->setDoLinRecvCallBack(port,obj);
}

int SDev_SetFrRecvCallBackObj(const c_int8_t *portName, FR_RECV_FUNCITON_OBJECT obj)
{
    std::string port(portName);
    auto f=std::bind(analysisFrdataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,WizbusFLEXRAY,f);
}

int SDev_SetDIInputChangeCallBackObj(const c_int8_t *devname,DIInputCallBackObj obj)
{
    return Usermanager->setDiInputCallBack(string(devname),obj);
}

int SDev_RecvHandleMsgBlocked(C_HANDLE handle, PRxMsgVec &vec, c_uint32_t *readNum, c_uint16_t maxwaittime)
{
   return Usermanager->readMessageBlocked(handle,vec,readNum,maxwaittime);
}

int SDev_ReadPortMsgBlocked(const c_int8_t *chnName, PRxMsgVec &vec, c_uint32_t *readNum, c_uint16_t maxwaittime)
{
    std::string port(chnName);
    return Usermanager->readMessageBlocked(port,NOT_CERTAIN,vec,readNum,maxwaittime);
}

int SDev_SetEthRawDataCallBackObj(EthRawDataFromSomeipCallbackObj obj)
{
    CommInstance->setEthRawDataCallback(obj);
    return EXEC_SUCCESS;
}

int SDev_SetEthCPortStatisticCallBackObj(const c_int8_t *devname, EthDataStatisticCbObj obj)
{
    Usermanager->setEthStatisticDataCb(devname,obj);
    return SUCCESS;
}

int SDev_SetEthVPortStatisticCallBackObj(const c_int8_t *portname, EthDataStatisticCbObj obj)
{
    Usermanager->setEthVPortStatisticDataCb(portname,obj);
    return SUCCESS;
}
