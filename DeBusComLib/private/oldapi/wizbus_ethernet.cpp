#include "wizbus_ethernet.h"
#include "Debus_ETHERNET.h"

int wbGetAvaliableEthChns(wb_int8_t *chns, wb_uint16_t len)
{
    return  GetEthChns(chns, len);
}
int wbOpenEthChannel(const char *chnName, wb_uint16_t bufferSize)
{
    return OpenEthChn(chnName, bufferSize);
}

int wbCloseEthChn(const wb_int8_t *chnName)
{
    return CloseEthChn(chnName);
}

int wbSetEthChnLanIpv4(const wb_int8_t *chnName, wb_uint8_t index, char *ip)
{
    return SetEthChnLanIpv4(chnName, index,ip);
}

int wbGetEthChnLanIpv4(const wb_int8_t *chnName, wb_uint8_t index, IpString *ip)
{
    return GetEthChnLanIpv4(chnName, index, ip);
}

int wbSetEthChnLanIpv6(const wb_int8_t *chnName, wb_int8_t index, char *ip)
{
    return SetEthChnLanIpv6(chnName, index, ip);
}

int wbGetEthChnLanIpv6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr)
{
    return GetEthChnLanIpv6(chnName, index, ipStr);
}

int wbSetEthChnLanMacAddr(const wb_int8_t *chnName, char *macStr)
{
    return SetEthChnLanMacAddr(chnName, macStr);
}

int wbGetEthChnLanMacAddr(const wb_int8_t *chnName, char *mac, wb_uint16_t len)
{
    return GetEthChnLanMacAddr(chnName, mac, len);
}

int wbSetEthChnMode(const wb_int8_t *chnName, wb_int8_t selfNegotiating, wb_int8_t speed, wb_int8_t mode, wb_int8_t settingMode)
{
    return SetEthChnMode(chnName, selfNegotiating, speed, mode, settingMode);
}

int wbGetEthChnMode(const wb_int8_t *chnName, wb_int8_t *selfNegotiating, wb_int8_t *speed, wb_int8_t *mode, wb_int8_t *workMode, wb_int8_t *enableSetMd, wb_int8_t *settingMode)
{
    return GetEthChnMode(chnName, selfNegotiating, speed, mode, workMode, enableSetMd, settingMode);
}

int wbSetTargetEcuIpv4(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t *ip, wb_int8_t *mask)
{
    return SetTargetEcuIpv4(chnName, index, ip, mask);
}

int wbGetTargetEcuIpv4(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr, IpString *mask)
{
    return GetTargetEcuIpv4(chnName, index, ipStr, mask);
}

int wbSetTargetEcuIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t *ip, wb_int8_t mask)
{
    return SetTargetEcuIpv6(chnName, index, ip, mask);
}

int wbGetTargetEcuIpv6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr, wb_int8_t *mask)
{
    return GetTargetEcuIpv6(chnName, index, ipStr, mask);
}

int wbSetEcuVlanId(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t id)
{
    return SetEcuVlanId(chnName, index, id);
}

int wbGetEcuVlanId(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t *id)
{
    return GetEcuVlanId(chnName, index, id);
}

int wbSetTesterIpv4(const wb_int8_t *chnName, wb_int8_t *ip)
{
    return SetTesterIpv4(chnName, ip);
}

int wbGetTesterIpv4(const wb_int8_t *chnName, wb_int32_t *ip)
{
    return GetTesterIpv4(chnName, ip);
}

int wbSetTesterIpv6(const wb_int8_t *chnName, wb_int8_t *ip)
{
    return SetTesterIpv6(chnName, ip);
}

int wbGetTesterIpv6(const wb_int8_t *chnName, wb_int8_t *ip, wb_uint16_t len)
{
    return GetTesterIpv6(chnName, ip, len);
}

int wbSetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t *ip)
{
    return SetSpecifyDeviceIpV4(chnName, index, ip);
}

int wbGetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr)
{
    return GetSpecifyDeviceIpV4(chnName, index, ipStr);
}

int wbSetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t *ip)
{
    return SetSpecifyDeviceIpV6(chnName, index, ip);
}

int wbGetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr)
{
    return GetSpecifyDeviceIpV6(chnName, index, ipStr);
}

int wbSetRoutingIpv4(const wb_int8_t *chnName, const wb_int8_t *ip, const wb_int8_t *mask, wb_int16_t vlanid)
{
    return SetRoutingIpv4(chnName, ip, mask, vlanid);
}

int wbGetRoutingIpv4(const wb_int8_t *chnName, wb_int32_t *ip, wb_int32_t *mask, wb_int16_t *vlanid)
{
    return GetRoutingIpv4(chnName, ip, mask, vlanid);
}

int wbSetRoutingIpv6(const wb_int8_t *chnName, const wb_int8_t *ip, wb_int8_t maskLen)
{
    return SetRoutingIpv6(chnName, ip, maskLen);
}

int wbGetRoutingIpv6(const wb_int8_t *chnName, wb_int8_t *ip, const wb_int16_t len, wb_int8_t *maskLen)
{
    return GetRoutingIpv6(chnName, ip, len, maskLen);
}

int wbSetMirrorOption(const wb_int8_t *chnName, wb_int8_t txMirrorEnable, wb_int8_t rxMirrorEnable)
{
    return SetMirrorOption(chnName, txMirrorEnable, rxMirrorEnable);
}

int wbGetMirrorOption(const wb_int8_t *chnName, wb_int8_t *txMirrorEnable, wb_int8_t *rxMirrorEnable)
{
    return GetMirrorOption(chnName, txMirrorEnable, rxMirrorEnable);
}

int wbSetStaticARP(const wb_int8_t *chnName, StaticARP *sarp, wb_uint16_t num)
{
    return SetStaticARP(chnName, sarp, num);
}

int wbGetStaticARP(const wb_int8_t *chnName, StaticARP *sarp, wb_uint16_t length, wb_uint16_t *realSize)
{
    return GetStaticARP(chnName, sarp, length, realSize);
}

int wbSetEcuVlanIdIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t id)
{
    return SetEcuVlanIdIpv6(chnName, index, id);
}

int wbGetEcuVlanIdIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t *id)
{
    return GetEcuVlanIdIpv6(chnName, index, id);
}

int wbSetEthRawDataCallBack(EthRawDataFromSomeipCallback cb)
{
    return SetEthRawDataCallBack(cb);
}

int wbSetEthVPortStatisticEnable(const wb_int8_t *chnName, wb_int8_t enable)
{
    return SetEthVPortStatisticEnable(chnName, enable);
}

int wbGetEthVPortStatisticEnable(const wb_int8_t *chnName, wb_int8_t *enable)
{
    return GetEthVPortStatisticEnable(chnName, enable);
}

int wbReadEthVPortStatistic(const wb_int8_t *chnName, EthStaticsticData *statistic, TIMESTAMP *time)
{
    return ReadEthVPortStatistic(chnName, statistic, time);
}
