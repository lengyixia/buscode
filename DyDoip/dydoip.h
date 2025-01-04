#ifndef DYDOIP_H
#define DYDOIP_H

#include "DyDoip_global.h"

#ifdef __cplusplus
extern "C" {
#endif
//初始化
void DYDOIP_EXPORT doIpInit();
void DYDOIP_EXPORT doIpSetLogLevel(int level);
//程序结束时调用
void DYDOIP_EXPORT dopIpExit();

void DYDOIP_EXPORT createDoipInstance(Instance* ins);
void DYDOIP_EXPORT setInternetProtocolversion(Instance ins, bool ipv6);
void DYDOIP_EXPORT destroyDoipInstance(Instance ins);
int DYDOIP_EXPORT setMaxRespTime(Instance ins,int ms);

int DYDOIP_EXPORT setDoipAddress(Instance ins,int srcAddr,int targetAddr);
int DYDOIP_EXPORT setConnectTcpType(Instance ins,bool isBlocked);
int DYDOIP_EXPORT setUserSrcIp(Instance ins,bool enable,const char* ip,int port);
int DYDOIP_EXPORT setRoatingActiveType(Instance ins,UINT8 type=0);

int DYDOIP_EXPORT setECUForDiagnostic(Instance ins,const char* VIN);
int DYDOIP_EXPORT setConnectECUDirectly(Instance ins,bool enable,char* ip,int port=13400);

int DYDOIP_EXPORT requestVehicle(char* addr,int port=13400);

int DYDOIP_EXPORT getDeviceInfo(VehicleInfo* info, int number, int* realNumber);

int DYDOIP_EXPORT setFoundVehicleCallback(uint64_t, foundVehicleCallback cb);

int DYDOIP_EXPORT sendRequestWaitResponse(Instance ins,
                                          int serviceId,//服务id
                                          char* requestData,//请求的数据
                                          int requestDataLen,//请求的数据长度
                                          int * ackType, //响应类型
                                          int * nackCode,//响应类型
                                          char* response,//接收回复数据的数组
                                          int responseLen,//数组长度
                                          int* realResponseLen//实际回复的长度
                                          );
int DYDOIP_EXPORT sendKeepAliveResponse(Instance ins);

//interface for C++
int DYDOIP_EXPORT setFoundVehicleCallbackObj(uint64_t id,VehicleInfoCallbakObj cb);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // DYDOIP_H
