#pragma once
#include "ReturnDefine.h"
#include "EcuSimulation_global.h"

/**
 *这个库用来模拟DOIP时被诊断的ECU，内置了大部分UDS诊断请求的响应数据，在此基础上用户可通过注册回调函数的形式回复诊断响应，以打到模拟被诊断ECU的目的
 */

//用于处理TCP请求的回调函数，比如ECU收到诊断数据时，这个函数用于回复诊断结果
typedef void (*doipRequestCallBack)(const char* requestData,const uint64_t dataLen);
//用于处理UDP请求的回调函数，比如ECU收到请求车辆信息的数据时，这个函数用于回复车辆信息等
typedef void (*udpRequestCallBack)(const char* hostIp,const int32_t &hostIpLen,const uint16_t &hostPort,const char* requestData,const uint64_t dataLen);

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief ecuInit：初始化库，构建ecu对象
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT ecuInit();


/**
 * @brief setTcpBind：设定本机使用TCP传输的IP地址和端口
 * @param ip：TCP传输时本机用的IP地址
 * @param port：端口
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setTcpBind(const char *ip,const uint32_t port);


/**
 * @brief setTcpBind：设定本机使用UDP传输的IP地址和端口
 * @param ip：UDP传输时本机用的IP地址
 * @param port：端口
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setUdpBind(const char *ip,const uint32_t port);


/**
 * @brief connectToHost：设定使用TCP诊断时被诊断对象的IP地址和端口
 * @param ip：IP地址
 * @param port：端口
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT connectToHost(const char *ip,const uint32_t port);


/**
 * @brief setUdpHost：设定UDP通信时被诊断对象的IP和端口
 * @param ip：IP地址
 * @param port：端口号
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setUdpHost(const char *ip,const uint32_t port);


/**
 * @brief disconnectFromHost：与被诊断对象断开连接
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT disconnectFromHost();


/**
 * @brief setLogicSourceAddress：设置诊断时本机的逻辑源地址
 * @param sa：逻辑源地址
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setLogicSourceAddress(const uint16_t sa);


/**
 * @brief logicSourceAddress：获取逻辑源地址
 * @return ：逻辑源地址
 */
uint16_t ECUSIMULATION_EXPORT logicSourceAddress();


/**
 * @brief setLogicTargetAddress：设置逻辑目标地址
 * @param ta：逻辑目标地址
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setLogicTargetAddress(const uint16_t ta);


/**
 * @brief logicTargetAddress：获取逻辑目标地址
 * @return ：获取到的逻辑目标地址
 */
uint16_t ECUSIMULATION_EXPORT logicTargetAddress();


/**
 * @brief setFurtherAction：设置FA
 * @param fa：FA值
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setFurtherAction(const uint8_t fa);


/**
 * @brief furtherAction：获取FA参数
 * @return ：FA值
 */
uint8_t ECUSIMULATION_EXPORT furtherAction();


/**
 * @brief setEid：设置EID
 * @param eidData：EID数据指针
 * @param dataLen：EID数据长度，即字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setEid(const char *eidData,const int dataLen);


/**
 * @brief eid：获取EID
 * @param eidBuffer：用户分配好的缓冲区指针
 * @param bufferLen：缓冲区长度，即字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT eid(char *eidBuffer,const int bufferLen);


/**
 * @brief setGid：设置GID
 * @param gidData：GID数据指针
 * @param dataLen：GID数据字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setGid(const char *gidData,const int dataLen);


/**
 * @brief gid：获取GID
 * @param gidBuffer：GID缓冲区指针
 * @param bufferLen：缓冲区字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT gid(char *gidBuffer,const int bufferLen);


/**
 * @brief setVin：设置VIN
 * @param vinData：VIN数据指针
 * @param dataLen：VIN数据字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setVin(const char *vinData,const int dataLen);


/**
 * @brief vin：获取VIN
 * @param vinBuffer：VIN缓冲区指针
 * @param bufferLen：缓冲区字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT vin(char *vinBuffer,const int bufferLen);


/**
 * @brief setTcpRequestCallback：设置使用TCP进行诊断时处理诊断请求的回调函数，即用户自己的处理诊断请求的内容都写在这个回调函数里
 * @param requestCallBack：回调函数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setTcpRequestCallback(doipRequestCallBack requestCallBack);


/**
 * @brief setUdpRequestCallback：设置发送UDP数据的回调函数
 * @param requestCallBack：回调函数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT setUdpRequestCallback(udpRequestCallBack requestCallBack);


/**
 * @brief sendResponse：发送响应数据
 * @param responseData：响应数据
 * @param dataLen：数据字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT sendResponse(const char* responseData,const int64_t dataLen);


/**
 * @brief sendVehicleAnnounce：发送车辆声明报文
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT sendVehicleAnnounce();


/**
 * @brief sendUdpRawData：发送UDP数据
 * @param rawData：用户数据
 * @param dataLen：数据字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT sendUdpRawData(const char *rawData,const int64_t dataLen);


/**
 * @brief sendTcpRawData：发送TCP数据
 * @param rawData：用户数据
 * @param dataLen：数据字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT sendTcpRawData(const char *rawData,const int64_t dataLen);


/**
 * @brief ecuExit退出库
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT ecuExit();


/**
 * @brief hasAutoResponse：用于查询库是否包含了某个诊断请求的回复数据
 * @param diagnosticData：诊断请求数据
 * @param dataLen：诊断数据字节数
 * @return ：函数执行结果
 */
bool ECUSIMULATION_EXPORT hasAutoResponse(const char *diagnosticData,const int64_t dataLen);


/**
 * @brief getAutoResponse：获取某个诊断请求库预定义好的回复数据
 * @param diagnosticData：诊断请求数据
 * @param diagnosticLen：诊断请求数据字节数
 * @param responseData：诊断请求响应数据
 * @param responseLen：响应数据字节数
 * @return ：函数执行结果
 */
EcuReturn ECUSIMULATION_EXPORT getAutoResponse(const char *diagnosticData,const int64_t diagnosticLen, char *responseData, int64_t *responseLen);

#ifdef __cplusplus
}
#endif
