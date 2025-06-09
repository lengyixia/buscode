#include "EcuSimulation.h"
#include "Ecu.h"

Ecu *g_ecuObj=NULL;

EcuReturn ecuInit()
{
    if(nullptr==g_ecuObj)
    {
        g_ecuObj=new Ecu;
    }
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn setTcpBind(const char *ip, const uint32_t port)
{
    return g_ecuObj->setTcpBind(std::string{ip},port);
}

EcuReturn setTcpRequestCallback(doipRequestCallBack callBack)
{
    return g_ecuObj->setTcpRequestCallback(callBack);
}

EcuReturn ecuExit()
{
    delete g_ecuObj;
    g_ecuObj=NULL;
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn connectToHost(const char *ip, const uint32_t port)
{
    return g_ecuObj->connectToHost(std::string{ip},port);
}

EcuReturn disconnectFromHost()
{
    return g_ecuObj->disconnectFromHost();
}

EcuReturn setLogicSourceAddress(const uint16_t sa)
{
    return g_ecuObj->setLogicSourceAddress(sa);
}

uint16_t logicSourceAddress()
{
    return g_ecuObj->logicSourceAddress();
}

EcuReturn setLogicTargetAddress(const uint16_t ta)
{
    return g_ecuObj->setLogicTargetAddress(ta);
}

uint16_t logicTargetAddress()
{
    return g_ecuObj->logicTargetAddress();
}

EcuReturn setFurtherAction(const uint8_t fa)
{
    return g_ecuObj->setFurtherAction(fa);
}

uint8_t furtherAction()
{
    return g_ecuObj->furtherAction();
}

EcuReturn setEid(const char *eidData, const int dataLen)
{
    return g_ecuObj->setEid(std::string{eidData});
}

EcuReturn eid(char *eidBuffer, const int bufferLen)
{
    auto eid{g_ecuObj->eid()};
    if(eid.empty())
    {
        return EcuReturn::ECU_FAILED;
    }
    if(bufferLen<=eid.length())
    {
        return EcuReturn::ECU_OUT_OF_MEMORY;
    }
    memcpy(eidBuffer,eid.c_str(),eid.length());
    return EcuReturn::ECU_SUCCECUS;
}
EcuReturn setGid(const char *gidData, const int dataLen)
{
    return g_ecuObj->setGid(std::string{gidData});
}

EcuReturn gid(char *gidBuffer, const int bufferLen)
{
    auto gidData{g_ecuObj->gid()};
    if(gidData.empty())
    {
        return EcuReturn::ECU_FAILED;
    }
    if(bufferLen<=gidData.length())
    {
        return EcuReturn::ECU_OUT_OF_MEMORY;
    }
    memcpy(gidBuffer,gidData.c_str(),gidData.length());
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn setVin(const char *vinData, const int dataLen)
{
    return g_ecuObj->setVin(std::string{vinData});
}

EcuReturn vin(char *vinBuffer, const int bufferLen)
{
    auto vinData{g_ecuObj->vin()};
    if(vinData.empty())
    {
        return EcuReturn::ECU_FAILED;
    }
    if(bufferLen<=vinData.length())
    {
        return EcuReturn::ECU_OUT_OF_MEMORY;
    }
    memcpy(vinBuffer,vinData.c_str(),vinData.length());
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn sendResponse(const char *responseData, const int64_t dataLen)
{
   return g_ecuObj->sendTcpRawData(responseData,dataLen);
}

EcuReturn sendVehicleAnnounce()
{
    return g_ecuObj->sendVehicleAnnounce();
}

EcuReturn sendTcpRawData(const char *rawData, const int64_t dataLen)
{
    return g_ecuObj->sendTcpRawData(rawData,dataLen);
}

EcuReturn setUdpBind(const char *ip, const uint32_t port)
{
    return g_ecuObj->setUdpBind(std::string{ip},port);
}

EcuReturn setUdpHost(const char *ip, const uint32_t port)
{
    return g_ecuObj->setUdpHost(std::string{ip},port);
}

EcuReturn sendUdpRawData(const char *rawData, const int64_t dataLen)
{
    return g_ecuObj->sendUdpRawData(rawData,dataLen);
}

EcuReturn setUdpRequestCallback(udpRequestCallBack requestCallBack)
{
return g_ecuObj->setUdpRequestCallback(requestCallBack);
}

bool hasAutoResponse(const char *diagnosticData, const int64_t dataLen)
{
    return g_ecuObj->hasAutoResponse(diagnosticData,dataLen);
}

EcuReturn getAutoResponse(const char *diagnosticData, const int64_t diagnosticLen, char *responseData, int64_t *responseLen)
{
    return g_ecuObj->getAutoResponse(diagnosticData,diagnosticLen,responseData,responseLen);
}

