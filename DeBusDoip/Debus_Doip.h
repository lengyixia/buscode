#ifndef DEBUS_DOIP_H
#define DEBUS_DOIP_H

#include "Debus_Doip_global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef char CodeString[128];
void DEBUS_DOIP_EXPORT parseDoIpReturnCodeToString(int ret,CodeString str);
/**
 * @brief doIpInit：初始化库，先初始化再调用其他函数
 */
void DEBUS_DOIP_EXPORT doIpInit();

/**
 * @brief doIpSetLogLevel：设置日志级别
 * @param level：0~6,分别对应trace debug info warn err critical off
 */
void DEBUS_DOIP_EXPORT doIpSetLogLevel(int level);

/**
 * @brief dopIpExit：退出库，最后调用
 */
void DEBUS_DOIP_EXPORT dopIpExit();

//创建一个TCPserver，用于少数场景ECU主动向诊断设备发起连接的场景
int DEBUS_DOIP_EXPORT startTcpSever(int port);
void DEBUS_DOIP_EXPORT stopTcpSever();
/**
 * @brief createDoipInstance：创建一个doip实例
 * @param ins：指向实例的指针
 * @param reserved：保持和老接口兼容，无用
 */
void DEBUS_DOIP_EXPORT createDoipInstance(Instance* ins,bool reserved=false);

//获取已经连接Server的未使用的Ip列表，用","分隔
int DEBUS_DOIP_EXPORT getTcpClientIpLists(char* ipAddr,uint32_t len);
//当我方建立TCP,server，ECU主动连接我方时，把连接的信息设定给DoIp实例
int DEBUS_DOIP_EXPORT setTcpClientConnectionToInstance(Instance ins,
                                                   const char* addr,
                                                   uint32_t maxWaitTime);
/**
 * @brief destroyDoipInstance：销毁某个创建好的实例，释放内存
 * @param ins：指向被销毁实例的指针
 */
void DEBUS_DOIP_EXPORT destroyDoipInstance(Instance ins);

/**
 * @brief setMaxRespTime：设置诊断响应超时时间
 * @param ins：设置DOIP实例对象
 * @param ms：响应超时时间，单位毫秒
 * @return
 */

int DEBUS_DOIP_EXPORT setMaxRespTime(Instance ins,int ms);

/**
 * @brief setDoipAddress：设置诊断实例逻辑目标地址和逻辑源地址
 * @param ins：实例指针
 * @param srcAddr：逻辑源地址
 * @param targetAddr：逻辑目标地址
 * @return
 */
int DEBUS_DOIP_EXPORT setDoipAddress(Instance ins,int srcAddr,int targetAddr);

/**
 * @brief setConnectTcpType：设置TCP建立连接模式，
 * @param ins：实例指针
 * @param isBlocked：true=阻塞连接，false=不阻塞
 * @return
 */
int DEBUS_DOIP_EXPORT setConnectTcpType(Instance ins,bool isBlocked);

/**
 * @brief setUserSrcIp：设置Tester 绑定的本地IP和端口
 * @param ins：实例指针
 * @param enable：是否使能
 * @param ip：IP地址
 * @param port：端口,端口为0时表示随机选择一个端口，多个INS端口不能相同（除非为0）
 * @return
 */
int DEBUS_DOIP_EXPORT setUserSrcIp(Instance ins,bool enable,const char* ip,int port=0);

/**
 * @brief setRoatingActiveType：设置路由激活类型
 * @param ins：实例指针
 * @param type：0=默认类型，1=WWH-OBD类型
 * @return
 */
int DEBUS_DOIP_EXPORT setRoatingActiveType(Instance ins,UINT8 type=0);

//设置禁用路由激活（跳过路由激活步骤）
int DEBUS_DOIP_EXPORT setDisableRoatingActive(Instance ins,bool disable);

/**
 * @brief setECUForDiagnostic：设置要诊断的ECU VIN码
 * @param ins：实例指针
 * @param VIN：车辆识别号
 * @return
 */
int DEBUS_DOIP_EXPORT setECUForDiagnostic(Instance ins,const char* VIN);

/**
 * @brief setConnectECUDirectly：设置直连模式，跳过车辆发现过程
 * @param ins：实例指针
 * @param enable：是否使能
 * @param ip：IPV4或者IPV6
 * @param port：端口号
 * @return
 */
int DEBUS_DOIP_EXPORT setConnectECUDirectly(Instance ins,bool enable,const char* ip,int port=13400);

/**
 * @brief requestVehicle：请求车辆信息
 * @param addr：目标IP
 * @param port：目标端口
 * @return
 */
int DEBUS_DOIP_EXPORT requestVehicle(char* addr,int port=13400);

/**
 * @brief getDeviceInfo：获取诊断实体信息
 * @param info：诊断实体信息缓冲区
 * @param number：缓冲区VehicleInfo对象长度
 * @param realNumber：实际填充到缓冲区的VehicleInfo个数
 * @return
 */
int DEBUS_DOIP_EXPORT getDeviceInfo(VehicleInfo* info, int number, int* realNumber);

/**
 * @brief setFoundVehicleCallback：注册发现车辆后处理车辆信息的回调函数
 * @param cb：用户自定义回调函数
 * @return
 */
int DEBUS_DOIP_EXPORT setFoundVehicleCallback(uint64_t id, foundVehicleCallback cb);

/**
 * @brief sendRequestWaitResponse：发送诊断消息，阻塞等待诊断响应
 * @param ins：实例指针
 * @param serviceId：诊断服务ID
 * @param requestData：诊断数据
 * @param requestDataLen：诊断数据字节数
 * @param ackType:0:正响应，1：负响应
 * @param nackCode：负响应码
 * @param response：响应数据缓冲区
 * @param responseLen：响应数据缓冲区字节数
 * @param realResponseLen：实际填充到响应数据缓冲区的字节数
 * @return
 */
int DEBUS_DOIP_EXPORT sendRequestWaitResponse(Instance ins,
                                          int serviceId,
                                          const char* requestData,
                                          int requestDataLen,
                                          int * ackType,
                                          int * nackCode,
                                          char* response,
                                          int responseLen,
                                          int* realResponseLen
                                          );

/**
 * @brief readLastResponseData
 * @param ins：实例指针
 * @param response：响应数据缓冲区
 * @param responseLen：响应数据缓冲区字节数
 * @param realResponseLen：实际填充到响应数据缓冲区的字节数
 * @return
 */
int DEBUS_DOIP_EXPORT readLastResponseData(Instance ins,
                                          char* response,
                                          int responseLen,
                                          int* realResponseLen
                                          );

/**
 * @brief sendKeepAliveResponse：发送Tester保持在线消息
 * @param ins：实例指针
 * @return
 */
int DEBUS_DOIP_EXPORT sendKeepAliveResponse(Instance ins);

int DEBUS_DOIP_EXPORT  startDoIpAutoTesterPresent(Instance ins,int maxDelayTime);
int DEBUS_DOIP_EXPORT  stopDoIpAutoTesterPresent(Instance ins);
//设定接收原始数据的回调函数
int DEBUS_DOIP_EXPORT setDoIpRawDataCallBack(DoIpRawDataCb cb);

//interface for C++
/**
 * @brief setFoundVehicleCallbackObj：用于处理车辆信息的回调函数
 * @param id：Instance值
 * @param cb：回调函数
 * @return
 */
int DEBUS_DOIP_EXPORT setFoundVehicleCallbackObj(uint64_t id,VehicleInfoCallbakObj cb);
int DEBUS_DOIP_EXPORT setDoIpRawDataCallBackObj(DoIpRawDataCbObj cb);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // DEBUS_DOIP_H
