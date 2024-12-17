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

typedef long long Instance;

void DYDOIP_EXPORT createDoipInstance(bool ipv6, Instance* ins);
void DYDOIP_EXPORT setInternetProtocolversion(Instance ins, bool ipv6);
void DYDOIP_EXPORT destroyDoipInstance(Instance ins);
int DYDOIP_EXPORT setMaxRespTime(Instance ins,int ms);
int DYDOIP_EXPORT setConnectECUDirectly(Instance ins,bool enable,char* ip,int port=13400);
int DYDOIP_EXPORT setDoipAddress(Instance ins,int srcAddr,int targetAddr);
int DYDOIP_EXPORT setConnectTcpType(Instance ins,bool isBlocked);
int DYDOIP_EXPORT setUserSrcIp(Instance ins,bool enable,const char* ip,int port);

/**
 * @brief setUdpWorkMode  设置UDP的工作方式，UDP主要用来发现车辆信息
 * @param type   type:0;广播，1：单播，2：组播; 当为单播和组播时，需提供ip地址
 * @param address
 * @param port
 */
int DYDOIP_EXPORT setUdpWorkMode(Instance ins,int type,char* address=nullptr,int port=13400);
int DYDOIP_EXPORT requestVehicleId(Instance ins);

int DYDOIP_EXPORT getDeviceInfo(Instance ins,VehicleInfo* info,int number,int* realNumber);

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

#ifdef __cplusplus
} // extern "C"
#endif

#endif // DYDOIP_H
