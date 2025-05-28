#pragma once
#include "ReturnDefine.h"
#include "EcuSimulation_global.h"
typedef void (*doipRequestCallBack)(const char* requestData,const uint64_t dataLen);
//struct EcuPara
//{
//    char m_ecuIp[50] ;//for multi pc network card
//    uint16_t m_ecuPort=13400;
//    uint16_t m_logicSouuceAddress=0x1301;
//    uint16_t m_logicTargetAddress=0x0e80;
//    uint8_t m_furtherAction=0x00;
//    char m_eid[50];
//    char m_gid[50];
//    char m_vin[50];
//};

#ifdef __cplusplus
extern "C" {
#endif
EcuError ECUSIMULATION_EXPORT ecuInit();
EcuError ECUSIMULATION_EXPORT setEcuIpAndPort(const char *ip,const uint32_t port);
EcuError ECUSIMULATION_EXPORT connectToHost(const char *ip,const uint32_t port);
EcuError ECUSIMULATION_EXPORT disconnectFromHost();
EcuError ECUSIMULATION_EXPORT setLogicSourceAddress(const uint16_t sa);
uint16_t ECUSIMULATION_EXPORT logicSourceAddress();
EcuError ECUSIMULATION_EXPORT setLogicTargetAddress(const uint16_t ta);
uint16_t ECUSIMULATION_EXPORT logicTargetAddress();
EcuError ECUSIMULATION_EXPORT setFurtherAction(const uint8_t fa);
uint8_t ECUSIMULATION_EXPORT furtherAction();
EcuError ECUSIMULATION_EXPORT setEid(const char *eidData,const int dataLen);
EcuError ECUSIMULATION_EXPORT eid(char *eidBuffer,const int bufferLen);
EcuError ECUSIMULATION_EXPORT setGid(const char *gidData,const int dataLen);
EcuError ECUSIMULATION_EXPORT gid(char *gidBuffer,const int bufferLen);
EcuError ECUSIMULATION_EXPORT setVin(const char *vinData,const int dataLen);
EcuError ECUSIMULATION_EXPORT vin(char *vinBuffer,const int bufferLen);
EcuError ECUSIMULATION_EXPORT setRequestCallback(doipRequestCallBack requestCallBack);
EcuError ECUSIMULATION_EXPORT sendResponse(const char* responseData,const int64_t dataLen);
EcuError ECUSIMULATION_EXPORT sendVehicleAnnounce(const char *ip,const uint32_t port);
void ECUSIMULATION_EXPORT processEvent();
EcuError ECUSIMULATION_EXPORT ecuExit();
#ifdef __cplusplus
}
#endif
