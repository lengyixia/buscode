#ifndef DEBUS_ETHERNET_H
#define DEBUS_ETHERNET_H
#include "Debus_Types.h"

using namespace DeBusDevice;



#ifdef __cplusplus
extern "C" {
#endif


/**
 * @brief unCompressIpv6 字符串类型IPV6 IP转换成uByteArray类型
 * @param ipstr  字符串类型IPV6 IP
 * @return uByteArray 转换后的字节数组
 */
DEBUS_EXPORT  int unCompressIpv6(const c_int8_t *ipstr,uByteArray& ret);

/**
 * @brief  GetEthChns 获取所有可用以太网通道名，不同通道名使用‘,’隔离
 * @param chns 缓存指针
 * @param len 缓存大小
 * @return int 实际获取的通道名长度
 */
DEBUS_EXPORT int  GetEthChns(c_int8_t *chns, c_uint16_t len);

/**
 * @brief  OpenEthChn 打开以太网通道
 * @param chnName 通道名称
 * @param bufferSize 缓冲区大小
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  OpenEthChn(const c_int8_t* chnName, c_uint16_t bufferSize);

/**
 * @brief  CloseEthChn 关闭以太网通道
 * @param chnName 通道名称
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  CloseEthChn(const c_int8_t *chnName);

/**
 * @brief  SetEthChnLanIpv4 设置以太网通道的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv4地址字符串
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetEthChnLanIpv4(const c_int8_t *chnName, c_uint8_t index, char* ip);

/**
 * @brief  GetEthChnLanIpv4 获取以太网通道的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip 存储获取的IPv4地址的结构体指针
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetEthChnLanIpv4(const c_int8_t *chnName, c_uint8_t index, IpString *ip);

/**
 * @brief  SetEthChnLanIpv6 设置以太网通道的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv6地址字符串
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetEthChnLanIpv6(const c_int8_t *chnName, c_uint8_t index, char* ip);

/**
 * @brief  GetEthChnLanIpv6 获取以太网通道的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储获取的IPv6地址的结构体指针
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetEthChnLanIpv6(const c_int8_t *chnName, c_uint8_t index, IpString *ipStr);

/**
 * @brief  SetEthChnLanMacAddr 设置以太网通道的MAC地址
 * @param chnName 通道名称
 * @param macStr MAC地址字符串
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetEthChnLanMacAddr(const c_int8_t *chnName, const char *macStr);

/**
 * @brief  GetEthChnLanMacAddr 获取以太网通道的MAC地址
 * @param chnName 通道名称
 * @param mac 存储MAC地址的缓冲区
 * @param len 缓冲区长度
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetEthChnLanMacAddr(const c_int8_t *chnName, char* mac, c_uint16_t len);

/**
 * @brief  SetEthChnMode :设定以太网的端口的工作模式
 * @param chnName
 * @param selfNegotiating ；自适应
 * @param speed :
 * @param mode
 * @param settingMode
 * @return
 */
DEBUS_EXPORT int  SetEthChnMode(const c_int8_t *chnName,
                                     c_int8_t selfNegotiating,
                                     c_int8_t speed,
                                     c_int8_t mode,
                                     c_int8_t settingMode);

/**
 * @brief  GetEthChnMode 获取以太网通道的工作模式
 * @param chnName 通道名称
 * @param selfNegotiating 自检状态
 * @param speed 速率
 * @param mode 模式
 * @param workMode 工作模式
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetEthChnMode(const c_int8_t *chnName,
                                     c_int8_t* selfNegotiating,
                                     c_int8_t* speed,
                                     c_int8_t* mode,
                                     c_int8_t* workMode,
                                     c_int8_t *enableSetMd,
                                     c_int8_t *settingMode);

/**
 * @brief  SetTargetEcuIpv4 设置目标ECU的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv4地址
 * @param mask 子网掩码
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetTargetEcuIpv4(const c_int8_t *chnName, c_uint8_t index, c_int8_t *ip, c_int8_t *mask);

/**
 * @brief  GetTargetEcuIpv4 获取目标ECU的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储IPv4地址的结构体指针
 * @param mask 存储子网掩码的结构体指针
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetTargetEcuIpv4(const c_int8_t *chnName, c_uint8_t index, IpString *ipStr, IpString *mask);

/**
 * @brief  SetTargetEcuIpv6 设置目标ECU的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv6地址
 * @param mask 子网掩码
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetTargetEcuIpv6(const c_int8_t *chnName, c_uint8_t index, c_int8_t* ip, c_int8_t mask);

/**
 * @brief  GetTargetEcuIpv6 获取目标ECU的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储IPv6地址的结构体指针
 * @param mask 子网掩码
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetTargetEcuIpv6(const c_int8_t *chnName, c_uint8_t index, IpString *ipStr, c_int8_t *mask);

/**
 * @brief  SetEcuVlanId 设置ECU的VLAN
 * @param chnName 通道名称
 * @param index 索引号
 * @param id VLAN
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetEcuVlanId(const c_int8_t *chnName, c_uint8_t index, c_uint16_t id);

/**
 * @brief  GetEcuVlanId 获取ECU的VLAN
 * @param chnName 通道名称
 * @param index 索引号
 * @param id 存储VLAN的缓存
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetEcuVlanId(const c_int8_t *chnName, c_uint8_t index, c_uint16_t *id);

/**
 * @brief  SetTesterIpv4 设置上位机电脑的IPv4地址
 * @param chnName 通道名称
 * @param ip IPv4地址
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetTesterIpv4(const c_int8_t *chnName, const c_int8_t* ip);

/**
 * @brief  GetTesterIpv4 获取上位机电脑的IPv4地址
 * @param chnName 通道名称
 * @param ip 存储IPv4地址的缓存
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetTesterIpv4(const c_int8_t *chnName, c_int32_t* ip);

/**
 * @brief  SetTesterIpv6 设置上位机电脑的IPv6地址
 * @param chnName 通道名称
 * @param ip IPv6地址
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetTesterIpv6(const c_int8_t *chnName, const c_int8_t* ip);

/**
 * @brief  GetTesterIpv6 获取上位机电脑的IPv6地址
 * @param chnName 通道名称
 * @param ip 存储IPv6地址的缓冲区
 * @param len 缓冲区长度
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetTesterIpv6(const c_int8_t *chnName, c_int8_t* ip, c_uint16_t len);

/**
 * @brief  SetSpecifyDeviceIpV4 设置指定设备的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv4地址
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetSpecifyDeviceIpV4(const c_int8_t *chnName, c_uint8_t index, const c_int8_t *ip);

/**
 * @brief  GetSpecifyDeviceIpV4 获取指定设备的IPv4地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储IPv4地址的结构体指针
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetSpecifyDeviceIpV4(const c_int8_t *chnName, c_uint8_t index, IpString *ipStr);

/**
 * @brief  SetSpecifyDeviceIpV6 设置指定设备的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ip IPv6地址
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetSpecifyDeviceIpV6(const c_int8_t *chnName, c_uint8_t index, c_int8_t* ip);

/**
 * @brief  GetSpecifyDeviceIpV6 获取指定设备的IPv6地址
 * @param chnName 通道名称
 * @param index 索引号
 * @param ipStr 存储IPv6地址的结构体指针
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetSpecifyDeviceIpV6(const c_int8_t *chnName, c_uint8_t index, IpString *ipStr);

/**
 * @brief  SetRoutingIpv4 设置路由模式时的IPv4
 * @param chnName 通道名称
 * @param ip IPv4地址
 * @param mask 子网掩码
 * @param vlanid VLAN
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetRoutingIpv4(const c_int8_t *chnName, const c_int8_t* ip,
                                     const c_int8_t* mask, c_int16_t vlanid);

/**
 * @brief  GetRoutingIpv4 获取路由模式的IPv4
 * @param chnName 通道名称
 * @param ip 存储IPv4地址的指针
 * @param mask 存储子网掩码的指针
 * @param vlanid 存储VLAN ID的指针
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetRoutingIpv4(const c_int8_t *chnName, c_int32_t* ip,
                                      c_int32_t* mask, c_int16_t* vlanid);

/**
 * @brief  SetRoutingIpv6 设置路由模式IPv6
 * @param chnName 通道名称
 * @param ip IPv6地址
 * @param maskLen 掩码长度
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetRoutingIpv6(const c_int8_t *chnName, const c_int8_t* ip, c_int8_t maskLen);

/**
 * @brief  GetRoutingIpv6 获取路由模式IPv6
 * @param chnName 通道名称
 * @param ip 存储IPv6地址的缓冲区
 * @param len 缓冲区长度
 * @param maskLen 存储掩码长度
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetRoutingIpv6(const c_int8_t *chnName, c_int8_t* ip,
                                      const c_int16_t len, c_int8_t* maskLen);

/**
 * @brief  SetMirrorOption 设置镜像功能
 * @param chnName 通道名称
 * @param txMirrorEnable 使能发送镜像
 * @param rxMirrorEnable 使能接收镜像
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetMirrorOption(const c_int8_t *chnName, c_int8_t txMirrorEnable,c_int8_t rxMirrorEnable);

/**
 * @brief  GetMirrorOption 获取镜像设置
 * @param chnName 通道名称
 * @param txMirrorEnable 存储使能发送镜像
 * @param rxMirrorEnable 存储使能接收镜像
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetMirrorOption(const c_int8_t *chnName, c_int8_t* txMirrorEnable,c_int8_t* rxMirrorEnable);

/**
 * @brief  SetStaticARP 设置静态ARP
 * @param chnName 通道名称
 * @param sarp 静态ARP结构体数组
 * @param num sarp个数
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetStaticARP(const c_int8_t *chnName, StaticARP *sarp, c_uint16_t num);

/**
 * @brief  GetStaticARP 获取静态ARP
 * @param chnName 通道名称
 * @param sarp 存储静态ARP表项的结构体数组
 * @param length 数组长度
 * @param realSize 实际获取的表项数量
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetStaticARP(const c_int8_t *chnName, StaticARP* sarp, c_uint16_t length, c_uint16_t *realSize);

/**
 * @brief  SetEcuVlanIdIpv6 设置ECU的IPv6 VLAN
 * @param chnName 通道名称
 * @param index 索引号
 * @param id VLAN
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  SetEcuVlanIdIpv6(const c_int8_t *chnName, c_uint8_t index, c_uint16_t id);

/**
 * @brief  GetEcuVlanIdIpv6 获取ECU的IPv6 VLAN
 * @param chnName 通道名称
 * @param index 索引号
 * @param id 存储VLAN的指针
 * @return int 操作结果状态码
 */
DEBUS_EXPORT int  GetEcuVlanIdIpv6(const c_int8_t *chnName, c_uint8_t index, c_uint16_t *id);


DEBUS_EXPORT int  SetEthRawDataCallBack(EthRawDataFromSomeipCallback cb);

//设置车载口是否统计数据
DEBUS_EXPORT int  SetEthVPortStatisticEnable(const c_int8_t *chnName,c_int8_t enable);
DEBUS_EXPORT int  GetEthVPortStatisticEnable(const c_int8_t *chnName,c_int8_t *enable);
DEBUS_EXPORT int  ReadEthVPortStatistic(const c_int8_t *chnName,EthStaticsticData *statistic,DeBusDevice::TIMESTAMP* time);


#ifdef __cplusplus
}//extern "C"
#endif



#endif // DEBUS_ETHERNET_H
