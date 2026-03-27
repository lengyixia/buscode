#include "Debus_Common_CPP.h"
#include "icommunication.h"
#include "usermanager.h"

//static  function
static void analysisCandataObj(CAN_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    c_uint8_t ff=0;
    ff=messag->option.CanOption.option;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    obj(ff,messag->m_Id.canId,messag->dataLeng,messag->data.normalLenData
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
        checkSum=messag->data.normalLenData[messag->dataLeng-1];
        ustLen=messag->dataLeng-1;
    }
    obj(ff,messag->m_Id.linId.linId,ustLen,messag->data.normalLenData
        ,checkSum,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

static void analysisFrdataObj(FR_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    c_uint8_t ff=0;
    ff=messag->option.FrOption.frOption;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    obj(ff,messag->m_Id.flexrayId.slotId,messag->m_Id.flexrayId.offset,
        messag->m_Id.flexrayId.repetition
        ,messag->option.FrOption.cycleCount,messag->dataLeng,messag->data.normalLenData
        ,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

int  SetCanRecvCallBackObj(const c_int8_t *portname, CAN_RECV_FUNCITON_OBJECT obj)
{
    std::string port(portname);
    auto func=std::bind(analysisCandataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,Proto_CAN,func);
}

int  SetRecvCallBackObj(const c_int8_t *portname, RECV_FUNCITON_OBJECT obj)
{
    std::string port(portname);
    return Usermanager->setRxMessageCallBack(port,NOT_CERTAIN,obj);
}

int  SetDoCanRecvDataCallBackObj(const c_int8_t *portname, DIAGDATA_FUNCTION_OBJ obj)
{
    std::string port(portname);
    return Usermanager->setDoCanRecvCallBack(port,obj);
}


int  SetChnsChangeCallBackOBj(PortInfoCallbackObj obj)
{
    return CommInstance->setPortInfoChangedCallback(obj);
}


int  SetDevRawDataCallBackObj(const c_int8_t *portName, DevRawDataRecvCallBackObj cb)
{
    std::string devName(portName);
    return Usermanager->setDevRawDataRecvCallBack(devName,cb);
}

int  SetCanErrorCallBackObj(const c_int8_t *portName, BUS_ERROR_FUNCTION_OBJ obj)
{
    std::string port(portName);
    return Usermanager->setRecvErrCallback(port,Proto_CAN,obj);
}


int  SetRecvBusLoadCallBackObj(const c_int8_t *portname, BUSLOAD_FUNCTION_OBJ obj)
{
    std::string port(portname);
    return Usermanager->setRecvBusLoadCallback(port,obj);
}

int  SetHandleRecvBusLoadCallBackObj(C_HANDLE handle, BUSLOAD_FUNCTION_OBJ obj)
{
    return Usermanager->setHandleRecvBusLoadCallback(handle,obj);
}

int  SetCommStateChangeCallBackObj(CommStateCallBackObj obj)
{
    return CommInstance->setCommStateCallBack(obj);
}

int  SetDevChangeCallBackOBj(DevInfoCallBackObj obj)
{
    return CommInstance->setDevInfoChangedCallback(obj);
}

int  SetHandleRecvCallBackObj(C_HANDLE handle, RECV_FUNCITON_OBJECT obj)
{
    return Usermanager->setHandleRxCallBack(handle,obj);
}

int  RecvHandleMsg(C_HANDLE handle, PRxMsgVec& vec, c_uint32_t* readNum, c_uint16_t maxwaittime)
{
    return Usermanager->readMessage(handle,vec,readNum,maxwaittime);
}

int  ReadPortMsg(const c_int8_t *portName, PRxMsgVec& vec, c_uint32_t* readNum, c_uint16_t maxwaittime)
{
    std::string port(portName);
    return Usermanager->readMessage(port,NOT_CERTAIN,vec,readNum,maxwaittime);
}

int  SetLinRecvCallBackObj(const c_int8_t *chnName, LIN_RECV_FUNCITON_OBJECT obj)
{
    std::string port(chnName);
    auto func=std::bind(analysisLindataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,Proto_LIN,func);
}


int  SetDoLinRecvDataCallBackObj(const c_int8_t *portName, DIAGDATA_FUNCTION_OBJ obj)
{
    std::string port(portName);
    return Usermanager->setDoLinRecvCallBack(port,obj);
}

int  SetFrRecvCallBackObj(const c_int8_t *portName, FR_RECV_FUNCITON_OBJECT obj)
{
    std::string port(portName);
    auto f=std::bind(analysisFrdataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,Proto_FLEXRAY,f);
}

int  SetDIInputChangeCallBackObj(const c_int8_t *devname,DIInputCallBackObj obj)
{
    return Usermanager->setDiInputCallBack(string(devname),obj);
}

int  RecvHandleMsgBlocked(C_HANDLE handle, PRxMsgVec &vec, c_uint32_t *readNum, c_uint16_t maxwaittime)
{
   return Usermanager->readMessageBlocked(handle,vec,readNum,maxwaittime);
}

int  ReadPortMsgBlocked(const c_int8_t *chnName, PRxMsgVec &vec, c_uint32_t *readNum, c_uint16_t maxwaittime)
{
    std::string port(chnName);
    return Usermanager->readMessageBlocked(port,NOT_CERTAIN,vec,readNum,maxwaittime);
}

int  SetEthRawDataCallBackObj(EthRawDataFromSomeipCallbackObj obj)
{
    CommInstance->setEthRawDataCallback(obj);
    return EXEC_SUCCESS;
}

int  SetEthCPortStatisticCallBackObj(const c_int8_t *devname, EthDataStatisticCbObj obj)
{
    Usermanager->setEthStatisticDataCb(devname,obj);
    return SUCCESS;
}

int  SetEthVPortStatisticCallBackObj(const c_int8_t *portname, EthDataStatisticCbObj obj)
{
    Usermanager->setEthVPortStatisticDataCb(portname,obj);
    return SUCCESS;
}

int setIOValueCallbackObj(const c_int8_t *portname, IOValueCallbakerObj obj)
{
    return SUCCESS;
}
