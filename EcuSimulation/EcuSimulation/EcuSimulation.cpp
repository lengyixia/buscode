#include "EcuSimulation.h"
#include "Ecu.h"

Ecu *g_ecuObj=NULL;

EcuError ecuInit()
{
    if(nullptr==g_ecuObj)
    {
        g_ecuObj=new Ecu;
    }
    return EcuError::ECU_SUCCECUS;
}

EcuError setEcuIpAndPort(const char *ip, const uint32_t port)
{
    g_ecuObj->setEcuIpAndPort(QString{ip},port);
    return EcuError::ECU_SUCCECUS;
}

EcuError setRequestCallback(doipRequestCallBack callBack)
{
    g_ecuObj->setRequestCallback(callBack);
    return EcuError::ECU_SUCCECUS;
}

EcuError ecuExit()
{
    delete g_ecuObj;
    g_ecuObj=NULL;
    return EcuError::ECU_SUCCECUS;
}

EcuError connectToHost(const char *ip, const uint32_t port)
{
    return g_ecuObj->connectToHost(std::string{ip},port);
}

EcuError disconnectFromHost()
{
    return g_ecuObj->disconnectFromHost();
}

EcuError setLogicSourceAddress(const uint16_t sa)
{
    return g_ecuObj->setLogicSourceAddress(sa);
}

quint16 logicSourceAddress()
{
    return g_ecuObj->logicSourceAddress();
}

EcuError setLogicTargetAddress(const uint16_t ta)
{
    return g_ecuObj->setLogicTargetAddress(ta);
}

uint16_t logicTargetAddress()
{
    return g_ecuObj->logicTargetAddress();
}

EcuError setFurtherAction(const uint8_t fa)
{
    return g_ecuObj->setFurtherAction(fa);
}

uint8_t furtherAction()
{
    return g_ecuObj->furtherAction();
}

EcuError setEid(const char *eidData, const int dataLen)
{
    return g_ecuObj->setEid(QString{eidData});
}

EcuError eid(char *eidBuffer, const int bufferLen)
{
    auto eid{g_ecuObj->eid()};
    if(eid.isEmpty())
    {
        return EcuError::ECU_FAILED;
    }
    if(bufferLen<=eid.length())
    {
        return EcuError::ECU_OUT_OF_MEMORY;
    }
    memcpy(eidBuffer,eid.toUtf8(),eid.length());
    return EcuError::ECU_SUCCECUS;
}
EcuError setGid(const char *gidData, const int dataLen)
{
    return g_ecuObj->setGid(QString{gidData});
}

EcuError gid(char *gidBuffer, const int bufferLen)
{
    auto gidData{g_ecuObj->gid()};
    if(gidData.isEmpty())
    {
        return EcuError::ECU_FAILED;
    }
    if(bufferLen<=gidData.length())
    {
        return EcuError::ECU_OUT_OF_MEMORY;
    }
    memcpy(gidBuffer,gidData.toUtf8(),gidData.length());
    return EcuError::ECU_SUCCECUS;
}

EcuError setVin(const char *vinData, const int dataLen)
{
    return g_ecuObj->setVin(QString{vinData});
}

EcuError vin(char *vinBuffer, const int bufferLen)
{
    auto vinData{g_ecuObj->gid()};
    if(vinData.isEmpty())
    {
        return EcuError::ECU_FAILED;
    }
    if(bufferLen<=vinData.length())
    {
        return EcuError::ECU_OUT_OF_MEMORY;
    }
    memcpy(vinBuffer,vinData.toUtf8(),vinData.length());
    return EcuError::ECU_SUCCECUS;
}

EcuError sendResponse(const char *responseData, const int64_t dataLen)
{
   return g_ecuObj->sendResponse(responseData,dataLen);
}

EcuError sendVehicleAnnounce( const char *ip, const uint32_t port)
{
    return g_ecuObj->sendVehicleAnnounce(QString{ip},port);
}

void processEvent()
{
    g_ecuObj->processEvent();
}
