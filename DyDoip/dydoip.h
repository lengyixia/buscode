#ifndef DYDOIP_H
#define DYDOIP_H

#include "DyDoip_global.h"

#ifdef __cplusplus
extern "C" {
#endif
//初始化
void DYDOIP_EXPORT doIpInit(bool isIpV6);
void DYDOIP_EXPORT doIpSetLogLevel(int level);
//程序结束时调用
void DYDOIP_EXPORT dopIpExit();

void DYDOIP_EXPORT setConnectECUDirectly(bool enable,char* ip,int port=13400);
void DYDOIP_EXPORT setDoipAddress(int srcAddr,int targetAddr);

/**
 * @brief setUdpWorkMode  设置UDP的工作方式，UDP主要用来发现车辆信息
 * @param type   type:0;广播，1：单播，2：组播; 当为单播和组播时，需提供ip地址
 * @param address
 * @param port
 */
void DYDOIP_EXPORT setUdpWorkMode(int type,char* address=nullptr,int port=13400);
int  DYDOIP_EXPORT requestVehicleId();

int DYDOIP_EXPORT getDeviceInfo(VehicleInfo* info);

int DYDOIP_EXPORT sendRequestWaitResponse(int serviceId,//服务id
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
