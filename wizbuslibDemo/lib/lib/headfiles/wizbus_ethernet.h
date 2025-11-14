#ifndef WIZBUS_ETHERNET_H
#define WIZBUS_ETHERNET_H
#include "wizbus_types.h"
#include "wizbus_eth_data.h"
#include "wizbus_message.h"

#ifdef __cplusplus
extern "C" {
#endif

struct IpString{
    char ip[128]={};
};

struct StaticARP{
    char ip[255]={};
    char mac[255]={};
};

/**
 * @brief unCompressIpv6 字符串类型IPV6 IP转换成wbByteArray类型
 * @param ipstr  字符串类型IPV6 IP
 * @return wbByteArray 转换后的字节数组
 */
WB_SHARED_EXPORT wbByteArray unCompressIpv6(const wb_int8_t *ipstr);


/**
 * @brief wbGetAvaliableEthChns 获取所有可用以太网通道名，不同通道名使用‘,’隔离
 * @param chns 缓存指针
 * @param len 缓存大小
 * @return int 实际获取的通道名长度
 */
WB_SHARED_EXPORT int wbGetAvaliableEthChns(wb_int8_t *chns, wb_uint16_t len);

/**
 * @brief wbOpenEthChannel 打开以太网通道
 * @param chnName 通道名称
 * @param bufferSize 缓冲区大小
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbOpenEthChannel(const char* chnName, wb_uint16_t bufferSize);

/**
 * @brief wbCloseEthChn 关闭以太网通道
 * @param chnName 通道名称
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbCloseEthChn(const wb_int8_t *chnName);

/**
 * @brief wbSetEthChnLanIpv4 设置以太网通道的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv4地址字符串
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetEthChnLanIpv4(const wb_int8_t *chnName, wb_uint8_t index, char* ip);

/**
 * @brief wbGetEthChnLanIpv4 获取以太网通道的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip 存储获取的IPv4地址的结构体指针
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetEthChnLanIpv4(const wb_int8_t *chnName, wb_uint8_t index, IpString *ip);

/**
 * @brief wbSetEthChnLanIpv6 设置以太网通道的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv6地址字符串
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetEthChnLanIpv6(const wb_int8_t *chnName, wb_int8_t index, char* ip);

/**
 * @brief wbGetEthChnLanIpv6 获取以太网通道的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储获取的IPv6地址的结构体指针
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetEthChnLanIpv6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr);

/**
 * @brief wbSetEthChnLanMacAddr 设置以太网通道的MAC地址
 * @param chnName 通道名称
 * @param macStr MAC地址字符串
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetEthChnLanMacAddr(const wb_int8_t *chnName, char *macStr);

/**
 * @brief wbGetEthChnLanMacAddr 获取以太网通道的MAC地址
 * @param chnName 通道名称
 * @param mac 存储MAC地址的缓冲区
 * @param len 缓冲区长度
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetEthChnLanMacAddr(const wb_int8_t *chnName, char* mac, wb_uint16_t len);

WB_SHARED_EXPORT int wbSetEthChnMode(const wb_int8_t *chnName,
                                     wb_int8_t selfNegotiating,
                                     wb_int8_t speed,
                                     wb_int8_t mode,
                                     wb_int8_t settingMode);

/**
 * @brief wbGetEthChnMode 获取以太网通道的工作模式
 * @param chnName 通道名称
 * @param selfNegotiating 自检状态
 * @param speed 速率
 * @param mode 模式
 * @param workMode 工作模式
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetEthChnMode(const wb_int8_t *chnName, wb_int8_t* selfNegotiating,
                                     wb_int8_t* speed, wb_int8_t* mode, wb_int8_t* workMode, wb_int8_t *enableSetMd, wb_int8_t *settingMode);

/**
 * @brief wbSetTargetEcuIpv4 设置目标ECU的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv4地址
 * @param mask 子网掩码
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetTargetEcuIpv4(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t *ip, wb_int8_t *mask);

/**
 * @brief wbGetTargetEcuIpv4 获取目标ECU的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储IPv4地址的结构体指针
 * @param mask 存储子网掩码的结构体指针
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetTargetEcuIpv4(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr, IpString *mask);

/**
 * @brief wbSetTargetEcuIpv6 设置目标ECU的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv6地址
 * @param mask 子网掩码
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetTargetEcuIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t* ip, wb_int8_t mask);

/**
 * @brief wbGetTargetEcuIpv6 获取目标ECU的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储IPv6地址的结构体指针
 * @param mask 子网掩码
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetTargetEcuIpv6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr, wb_int8_t *mask);

/**
 * @brief wbSetEcuVlanId 设置ECU的VLAN
 * @param chnName 通道名称
 * @param index 索引号
 * @param id VLAN
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetEcuVlanId(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t id);

/**
 * @brief wbGetEcuVlanId 获取ECU的VLAN
 * @param chnName 通道名称
 * @param index 索引号
 * @param id 存储VLAN的缓存
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetEcuVlanId(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t *id);

/**
 * @brief wbSetTesterIpv4 设置上位机电脑的IPv4地址
 * @param chnName 通道名称
 * @param ip IPv4地址
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetTesterIpv4(const wb_int8_t *chnName, wb_int8_t* ip);

/**
 * @brief wbGetTesterIpv4 获取上位机电脑的IPv4地址
 * @param chnName 通道名称
 * @param ip 存储IPv4地址的缓存
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetTesterIpv4(const wb_int8_t *chnName, wb_int32_t* ip);

/**
 * @brief wbSetTesterIpv6 设置上位机电脑的IPv6地址
 * @param chnName 通道名称
 * @param ip IPv6地址
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetTesterIpv6(const wb_int8_t *chnName, wb_int8_t* ip);

/**
 * @brief wbGetTesterIpv6 获取上位机电脑的IPv6地址
 * @param chnName 通道名称
 * @param ip 存储IPv6地址的缓冲区
 * @param len 缓冲区长度
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetTesterIpv6(const wb_int8_t *chnName, wb_int8_t* ip, wb_uint16_t len);

/**
 * @brief wbSetSpecifyDeviceIpV4 设置指定设备的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv4地址
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t *ip);

/**
 * @brief wbGetSpecifyDeviceIpV4 获取指定设备的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储IPv4地址的结构体指针
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr);

/**
 * @brief wbSetSpecifyDeviceIpV6 设置指定设备的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv6地址
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t* ip);

/**
 * @brief wbGetSpecifyDeviceIpV6 获取指定设备的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储IPv6地址的结构体指针
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr);

/**
 * @brief wbSetRoutingIpv4 设置路由模式时的IPv4
 * @param chnName 通道名称
 * @param ip IPv4地址
 * @param mask 子网掩码
 * @param vlanid VLAN
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetRoutingIpv4(const wb_int8_t *chnName, const wb_int8_t* ip,
                                     const wb_int8_t* mask, wb_int16_t vlanid);

/**
 * @brief wbGetRoutingIpv4 获取路由模式的IPv4
 * @param chnName 通道名称
 * @param ip 存储IPv4地址的指针
 * @param mask 存储子网掩码的指针
 * @param vlanid 存储VLAN ID的指针
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetRoutingIpv4(const wb_int8_t *chnName, wb_int32_t* ip,
                                      wb_int32_t* mask, wb_int16_t* vlanid);

/**
 * @brief wbSetRoutingIpv6 设置路由模式IPv6
 * @param chnName 通道名称
 * @param ip IPv6地址
 * @param maskLen 掩码长度
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetRoutingIpv6(const wb_int8_t *chnName, const wb_int8_t* ip, wb_int8_t maskLen);

/**
 * @brief wbGetRoutingIpv6 获取路由模式IPv6
 * @param chnName 通道名称
 * @param ip 存储IPv6地址的缓冲区
 * @param len 缓冲区长度
 * @param maskLen 存储掩码长度
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetRoutingIpv6(const wb_int8_t *chnName, wb_int8_t* ip,
                                      const wb_int16_t len, wb_int8_t* maskLen);

/**
 * @brief wbSetMirrorOption 设置镜像功能
 * @param chnName 通道名称
 * @param txMirrorEnable 使能发送镜像
 * @param rxMirrorEnable 使能接收镜像
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetMirrorOption(const wb_int8_t *chnName, wb_int8_t txMirrorEnable,wb_int8_t rxMirrorEnable);

/**
 * @brief wbGetMirrorOption 获取镜像设置
 * @param chnName 通道名称
 * @param txMirrorEnable 存储使能发送镜像
 * @param rxMirrorEnable 存储使能接收镜像
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetMirrorOption(const wb_int8_t *chnName, wb_int8_t* txMirrorEnable,wb_int8_t* rxMirrorEnable);

/**
 * @brief wbSetStaticARP 设置静态ARP
 * @param chnName 通道名称
 * @param sarp 静态ARP结构体数组
 * @param num sarp个数
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetStaticARP(const wb_int8_t *chnName, StaticARP *sarp, wb_uint16_t num);

/**
 * @brief wbGetStaticARP 获取静态ARP
 * @param chnName 通道名称
 * @param sarp 存储静态ARP表项的结构体数组
 * @param length 数组长度
 * @param realSize 实际获取的表项数量
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetStaticARP(const wb_int8_t *chnName, StaticARP* sarp, wb_uint16_t length, wb_uint16_t *realSize);

/**
 * @brief wbSetEcuVlanIdIpv6 设置ECU的IPv6 VLAN
 * @param chnName 通道名称
 * @param index 索引号
 * @param id VLAN
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbSetEcuVlanIdIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t id);

/**
 * @brief wbGetEcuVlanIdIpv6 获取ECU的IPv6 VLAN
 * @param chnName 通道名称
 * @param index 索引号
 * @param id 存储VLAN的指针
 * @return int 操作结果状态码
 */
WB_SHARED_EXPORT int wbGetEcuVlanIdIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t *id);


WB_SHARED_EXPORT int wbSetEthRawDataCallBack(EthRawDataCallback cb);

//设置车载口是否统计数据
WB_SHARED_EXPORT int wbSetEthVPortStatisticEnable(const wb_int8_t *chnName,wb_int8_t enable);
WB_SHARED_EXPORT int wbGetEthVPortStatisticEnable(const wb_int8_t *chnName,wb_int8_t *enable);
WB_SHARED_EXPORT int wbReadEthVPortStatistic(const wb_int8_t *chnName,EthStaticsticData *statistic,wizbus::TIMESTAMP* time);


#ifdef __cplusplus
}//extern "C"
#endif

#endif // WIZBUS_ETHERNET_H
