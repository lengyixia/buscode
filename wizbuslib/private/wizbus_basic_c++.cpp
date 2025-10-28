#include "wizbus_basic_c++.h"
#include "icommunication.h"
#include "usermanager.h"

//static  function
static void analysisCandataObj(CAN_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    wb_uint8_t ff=0;
    ff=messag->option.CanOption.option;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    obj(ff,messag->m_Id.canId,messag->dataLeng,messag->data
        ,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

static void analysisLindataObj(LIN_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    wb_uint8_t ff=0;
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
    wb_uint8_t ff=0;
    ff=messag->option.FrOption.frOption;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.errCodeRaw;
    obj(ff,messag->m_Id.flexrayId.slotId,messag->m_Id.flexrayId.offset,messag->m_Id.flexrayId.repetition
        ,messag->option.FrOption.cycleCount,messag->dataLeng,messag->data
        ,messag->m_timestamp.alltime,ecode,messag->frameName,messag->chnName);
}

int wbSetCanRecvCallBackObj(const wb_int8_t *portname, CAN_RECV_FUNCITON_OBJECT obj)
{
    std::string port(portname);
    auto func=std::bind(analysisCandataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,WizbusCAN,func);
}

int wbSetRecvCallBackObj(const wb_int8_t *portname, RECV_FUNCITON_OBJECT obj)
{
    std::string port(portname);
    return Usermanager->setRxMessageCallBack(port,NOT_CERTAIN,obj);
}

int wbSetDoCanRecvDataCallBackObj(const wb_int8_t *portname, DOCANDATA_FUNCTION_OBJ obj)
{
    std::string port(portname);
    return Usermanager->setDoCanRecvCallBack(port,obj);
}


int wbSetChnsChangeCallBackOBj(PortInfoCallbackObj obj)
{
    return CommInstance->setPortInfoChangedCallback(obj);
}


int wbSetDevRawDataCallBackObj(const wb_int8_t *portName, DevRawDataRecvCallBackObj cb)
{
    std::string devName(portName);
    return Usermanager->setDevRawDataRecvCallBack(devName,cb);
}

int wbSetCanErrorCallBackObj(const wb_int8_t *portName, BUS_ERROR_FUNCTION_OBJ obj)
{
    std::string port(portName);
    return Usermanager->setRecvErrCallback(port,WizbusCAN,obj);
}


int wbSetRecvBusLoadCallBackObj(const wb_int8_t *portname, BUSLOAD_FUNCTION_OBJ obj)
{
    std::string port(portname);
    return Usermanager->setRecvBusLoadCallback(port,obj);
}

int wbSetHandleRecvBusLoadCallBackObj(WB_HANDLE handle, BUSLOAD_FUNCTION_OBJ obj)
{
    return Usermanager->setHandleRecvBusLoadCallback(handle,obj);
}

int wbSetCommStateChangeCallBackObj(CommStateCallBackObj obj)
{
    return CommInstance->setCommStateCallBack(obj);
}

int wbSetDevChangeCallBackOBj(DevInfoCallBackObj obj)
{
    return CommInstance->setDevInfoChangedCallback(obj);
}


int wbSetCanHandleRecvCallBackObj(WB_HANDLE handle, CAN_RECV_FUNCITON_OBJECT obj)
{
    auto func=std::bind(analysisCandataObj,obj,std::placeholders::_1);
    return Usermanager->setHandleRxCallBack(handle,func);
}

int wbSetHandleRecvCallBackObj(WB_HANDLE handle, RECV_FUNCITON_OBJECT obj)
{
    return Usermanager->setHandleRxCallBack(handle,obj);
}

int wbRecvHandleMsg(WB_HANDLE handle, PRxMsgVec& vec, wb_uint32_t* readNum, wb_uint16_t maxwaittime)
{
    return Usermanager->readMessage(handle,vec,readNum,maxwaittime);
}

int wbReadPortMsg(const wb_int8_t *portName, PRxMsgVec& vec, wb_uint32_t* readNum, wb_uint16_t maxwaittime)
{
    std::string port(portName);
    return Usermanager->readMessage(port,NOT_CERTAIN,vec,readNum,maxwaittime);
}

int wbSetLinRecvCallBackObj(const wb_int8_t *chnName, LIN_RECV_FUNCITON_OBJECT obj)
{
    std::string port(chnName);
    auto func=std::bind(analysisLindataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,WizbusLIN,func);
}

int wbSetLinHandleRecvCallBackObj(WB_HANDLE handle, LIN_RECV_FUNCITON_OBJECT obj)
{
    auto func=std::bind(analysisLindataObj,obj,std::placeholders::_1);
    return Usermanager->setHandleRxCallBack(handle,func);
}

int wbSetDoLinRecvDataCallBackObj(const wb_int8_t *portName, DOLINDATA_FUNCTION_OBJ obj)
{
    std::string port(portName);
    return Usermanager->setDoLinRecvCallBack(port,obj);
}

int wbSetFrRecvCallBackObj(const wb_int8_t *portName, FR_RECV_FUNCITON_OBJECT obj)
{
    std::string port(portName);
    auto f=std::bind(analysisFrdataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,WizbusFLEXRAY,f);
}

int wbSetFrHandleRecvCallBackObj(WB_HANDLE handle, FR_RECV_FUNCITON_OBJECT obj)
{
    auto f=std::bind(analysisFrdataObj,obj,std::placeholders::_1);
    return  Usermanager->setHandleRxCallBack(handle,f);
}

int wbSetDIInputChangeCallBackObj(const wb_int8_t *devname,DIInputCallBackObj obj)
{
    return Usermanager->setDiInputCallBack(string(devname),obj);
}

int wbRecvHandleMsgBlocked(WB_HANDLE handle, PRxMsgVec &vec, wb_uint32_t *readNum, wb_uint16_t maxwaittime)
{
   return Usermanager->readMessageBlocked(handle,vec,readNum,maxwaittime);
}

int wbReadPortMsgBlocked(const wb_int8_t *chnName, PRxMsgVec &vec, wb_uint32_t *readNum, wb_uint16_t maxwaittime)
{
    std::string port(chnName);
    return Usermanager->readMessageBlocked(port,NOT_CERTAIN,vec,readNum,maxwaittime);
}

int wbSetEthRawDataCallBackObj(EthRawDataCallbackObj obj)
{
    CommInstance->setEthRawDataCallback(obj);
    return WB_SUCCESS;
}

int wbSetEthCPortStatisticCallBackObj(const wb_int8_t *devname, EthDataStatisticCbObj obj)
{
    Usermanager->setEthStatisticDataCb(devname,obj);
    return SUCCESS;
}

int wbSetEthVPortStatisticCallBackObj(const wb_int8_t *portname, EthDataStatisticCbObj obj)
{
    Usermanager->setEthVPortStatisticDataCb(portname,obj);
    return SUCCESS;
}
