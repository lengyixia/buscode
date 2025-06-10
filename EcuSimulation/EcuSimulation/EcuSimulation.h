#pragma once
#include "ReturnDefine.h"
#include "EcuSimulation_global.h"
typedef void (*doipRequestCallBack)(const char* requestData,const uint64_t dataLen);
typedef void (*udpRequestCallBack)(const char* hostIp,const int32_t &hostIpLen,const uint16_t &hostPort,const char* requestData,const uint64_t dataLen);

#ifdef __cplusplus
extern "C" {
#endif

EcuReturn ECUSIMULATION_EXPORT ecuInit();
EcuReturn ECUSIMULATION_EXPORT setTcpBind(const char *ip,const uint32_t port);
EcuReturn ECUSIMULATION_EXPORT setUdpBind(const char *ip,const uint32_t port);
EcuReturn ECUSIMULATION_EXPORT connectToHost(const char *ip,const uint32_t port);
EcuReturn ECUSIMULATION_EXPORT setUdpHost(const char *ip,const uint32_t port);
EcuReturn ECUSIMULATION_EXPORT disconnectFromHost();
EcuReturn ECUSIMULATION_EXPORT setLogicSourceAddress(const uint16_t sa);
uint16_t ECUSIMULATION_EXPORT logicSourceAddress();
EcuReturn ECUSIMULATION_EXPORT setLogicTargetAddress(const uint16_t ta);
uint16_t ECUSIMULATION_EXPORT logicTargetAddress();
EcuReturn ECUSIMULATION_EXPORT setFurtherAction(const uint8_t fa);
uint8_t ECUSIMULATION_EXPORT furtherAction();
EcuReturn ECUSIMULATION_EXPORT setEid(const char *eidData,const int dataLen);
EcuReturn ECUSIMULATION_EXPORT eid(char *eidBuffer,const int bufferLen);
EcuReturn ECUSIMULATION_EXPORT setGid(const char *gidData,const int dataLen);
EcuReturn ECUSIMULATION_EXPORT gid(char *gidBuffer,const int bufferLen);
EcuReturn ECUSIMULATION_EXPORT setVin(const char *vinData,const int dataLen);
EcuReturn ECUSIMULATION_EXPORT vin(char *vinBuffer,const int bufferLen);
EcuReturn ECUSIMULATION_EXPORT setTcpRequestCallback(doipRequestCallBack requestCallBack);
EcuReturn ECUSIMULATION_EXPORT setUdpRequestCallback(udpRequestCallBack requestCallBack);
EcuReturn ECUSIMULATION_EXPORT sendResponse(const char* responseData,const int64_t dataLen);
EcuReturn ECUSIMULATION_EXPORT sendVehicleAnnounce();
EcuReturn ECUSIMULATION_EXPORT sendUdpRawData(const char *rawData,const int64_t dataLen);
EcuReturn ECUSIMULATION_EXPORT sendTcpRawData(const char *rawData,const int64_t dataLen);
EcuReturn ECUSIMULATION_EXPORT ecuExit();
bool ECUSIMULATION_EXPORT hasAutoResponse(const char *diagnosticData,const int64_t dataLen);
EcuReturn ECUSIMULATION_EXPORT getAutoResponse(const char *diagnosticData,const int64_t diagnosticLen, char *responseData, int64_t *responseLen);

#ifdef __cplusplus
}
#endif
