#include "wizbus_basic_c++.h"
#include "wizbus_error.h"
#include "icommunication.h"
#include "usermanager.h"

//static  function
static void analysisCandataObj(CAN_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    wb_uint8_t ff=0;
    ff=messag->option.CanOption.option;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.moduleName<<8|messag->m_errCode.errCode;
    obj(ff,messag->m_Id.canId,messag->dataLeng,messag->data
        ,messag->m_timestamp.alltime,ecode,messag->PortName);
}

static void analysisLindataObj(LIN_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    wb_uint8_t ff=0;
    ff=messag->option.LinOption.needAddChecksum;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.moduleName<<8|messag->m_errCode.errCode;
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
        ,checkSum,messag->m_timestamp.alltime,ecode,messag->PortName);
}

static void analysisFrdataObj(FR_RECV_FUNCITON_OBJECT obj,PRxMsg&& messag)
{
    wb_uint8_t ff=0;
    ff=messag->option.FrOption.frOption;
    messag->isTx?SET_BIT(ff,0):ff;
    uint16_t ecode=messag->m_errCode.moduleName<<8|messag->m_errCode.errCode;
    obj(ff,messag->m_Id.flexrayId.slotId,messag->m_Id.flexrayId.offset,messag->m_Id.flexrayId.repetition
        ,messag->option.FrOption.cycleCount,messag->dataLeng,messag->data
        ,messag->m_timestamp.alltime,ecode,messag->frameName,messag->PortName);
}

int wbSetCanRecvCallBackObj(const wb_int8_t *portname, CAN_RECV_FUNCITON_OBJECT obj)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    auto func=std::bind(analysisCandataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,func);
}

int wbSetRecvCallBackObj(const wb_int8_t *portname, RECV_FUNCITON_OBJECT obj)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    return Usermanager->setRxMessageCallBack(port,obj);
}

int wbSetDoCanRecvDataCallBackObj(const wb_int8_t *portname, DOCANDATA_FUNCTION_OBJ obj)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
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
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusCAN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->setRecvErrCallback(port,obj);
}


int wbSetRecvBusLoadCallBackObj(const wb_int8_t *portname, BUSLOAD_FUNCTION_OBJ obj)
{
    std::string port(portname);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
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

int wbRecvHandleMsg(WB_HANDLE handle, PRxMsgVec& vec, wb_uint16_t* readNum, wb_uint16_t maxwaittime)
{
    return Usermanager->readMessage(handle,vec,readNum,maxwaittime);
}

int wbReadPortMsg(const wb_int8_t *portName, PRxMsgVec& vec, wb_uint16_t* readNum, wb_uint16_t maxwaittime)
{
    std::string port(portName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    return Usermanager->readMessage(port,vec,readNum,maxwaittime);
}

int wbSetLinRecvCallBackObj(const wb_int8_t *chnName, LIN_RECV_FUNCITON_OBJECT obj)
{
    std::string port(chnName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusLIN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    auto func=std::bind(analysisLindataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,func);
}

int wbSetLinHandleRecvCallBackObj(WB_HANDLE handle, LIN_RECV_FUNCITON_OBJECT obj)
{
    auto func=std::bind(analysisLindataObj,obj,std::placeholders::_1);
    return Usermanager->setHandleRxCallBack(handle,func);
}

int wbSetDoLinRecvDataCallBackObj(const wb_int8_t *portName, DOLINDATA_FUNCTION_OBJ obj)
{
    std::string port(portName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusLIN!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    return Usermanager->setDoLinRecvCallBack(port,obj);
}

int wbSetFrRecvCallBackObj(const wb_int8_t *portName, FR_RECV_FUNCITON_OBJECT obj)
{
    std::string port(portName);
    if(!Usermanager->isPortOpen(port))
        return PORT_NOT_OPEN;
    auto protocol=Usermanager->getPortProtol(port);
    if(WizbusFLEXRAY!=protocol)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    auto f=std::bind(analysisFrdataObj,obj,std::placeholders::_1);
    return Usermanager->setRxMessageCallBack(port,f);
}

int wbSetFrHandleRecvCallBackObj(WB_HANDLE handle, FR_RECV_FUNCITON_OBJECT obj)
{
    auto f=std::bind(analysisFrdataObj,obj,std::placeholders::_1);
    return  Usermanager->setHandleRxCallBack(handle,f);
}
