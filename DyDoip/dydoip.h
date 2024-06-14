#ifndef DYDOIP_H
#define DYDOIP_H

#include "DyDoip_global.h"
typedef struct tagDeviceInfo{
    int status;
    char VIN[128];
    char EID[128];
    char GID[128];
    int logicAddr;
    char ecuIpAddr[128];
    int ecuPort;
}DeviceInfo;

#ifdef __cplusplus
extern "C" {
#endif
//初始化
void DYDOIP_EXPORT doIpInit();
//程序结束时调用
void DYDOIP_EXPORT dopIpExit();

void DYDOIP_EXPORT setConnectECUDirectly(bool enable,char* ip,int port=13400);
void DYDOIP_EXPORT setDoipAddress(int srcAddr,int targetAddr);
/**
 * @brief requestVehicleId
 * @param type:0;广播，1：单播，2：组播
 * @return
 */
int DYDOIP_EXPORT requestVehicleId(int type,DeviceInfo* info);

int DYDOIP_EXPORT getDeviceInfo(DeviceInfo* info);

int DYDOIP_EXPORT sendRequestWaitResponse(int serviceId,//服务id
                                          char* requestData,//请求的数据
                                          int * ackType, //响应类型
                                          char* response,//接收回复数据的数组
                                          int responseLen,//数组长度
                                          int* realResponseLen//实际回复的长度
                                          );

#ifdef __cplusplus
} // extern "C"
#endif

#endif // DYDOIP_H
