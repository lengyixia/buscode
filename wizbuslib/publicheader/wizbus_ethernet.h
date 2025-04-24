#ifndef WIZBUS_ETHERNET_H
#define WIZBUS_ETHERNET_H
#include "wizbus_types.h"
#include "wizbus_message.h"

using namespace wizbus;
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

WB_SHARED_EXPORT wbByteArray unCompressIpv6(const wb_int8_t *ipstr);
//set ethernet port LAN IP
WB_SHARED_EXPORT int wbGetAvaliableEthChns( wb_int8_t *chns,
                                                wb_uint16_t len);
WB_SHARED_EXPORT int wbOpenEthChannel(const char* chnName,wb_uint16_t bufferSize);

WB_SHARED_EXPORT int wbCloseEthChn(const wb_int8_t *chnName);

// ip is a string like "192.168.1.1"
//WB_SHARED_EXPORT int wbSetEthChnLanIpv4(const wb_int8_t *chnName,char* ip1,char* ip2,char* ip3);
WB_SHARED_EXPORT int wbSetEthChnLanIpv4(const wb_int8_t *chnName, wb_uint8_t index, char* ip);
// out ip1、ip2 is a string like "192.168.1.1;192.168.1.2"
//WB_SHARED_EXPORT int wbGetEthChnLanIpv4(const wb_int8_t *chnName,char* ip,wb_uint16_t len);
WB_SHARED_EXPORT int wbGetEthChnLanIpv4(const wb_int8_t *chnName, wb_uint8_t index, IpString *ip);

//WB_SHARED_EXPORT int wbSetEthChnLanIpv6(const wb_int8_t *chnName,char* ip,char* ip2);
WB_SHARED_EXPORT int wbSetEthChnLanIpv6(const wb_int8_t *chnName, wb_int8_t index, char* ip);

//WB_SHARED_EXPORT int wbGetEthChnLanIpv6(const wb_int8_t *chnName,char* ip,wb_uint16_t len);
WB_SHARED_EXPORT int wbGetEthChnLanIpv6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr);

WB_SHARED_EXPORT int wbSetEthChnLanMacAddr(const wb_int8_t *chnName, char *macStr);
// ip is a hex string like  "11.22.33.44.55.66"
WB_SHARED_EXPORT int wbGetEthChnLanMacAddr(const wb_int8_t *chnName,char* mac,wb_uint16_t len);

//selfNegotiating: if is self-Negotiating,speed:0,100M;1,1000M,mode:0,master;1,slave
//WB_SHARED_EXPORT int wbSetEthChnMode(const wb_int8_t *chnName,wb_int8_t selfNegotiating,
//                                     wb_int8_t speed,wb_int8_t mode
//                                     );
WB_SHARED_EXPORT int wbGetEthChnMode(const wb_int8_t *chnName,wb_int8_t* selfNegotiating,
                                     wb_int8_t* speed,wb_int8_t* mode,wb_int8_t* workMode
                                     );

/**
 * @brief set guard tested ECU's ip. this function is only used for Device Guard.
 * @param devName
 * @param ip ，like "192.168.1.1"
 * @return Function execution result，see wizbus_error.h defined.
 */
//WB_SHARED_EXPORT int  wbSetTargetEcuIpv4(const wb_int8_t *chnName,
//                                            wb_int8_t* ip,
//                                            wb_int8_t* mask,
//                                            wb_int8_t *ipstr2,
//                                            wb_int8_t *mask2,
//                                            wb_int8_t *ipstr3,
//                                            wb_int8_t *mask3
//                                            );
WB_SHARED_EXPORT int  wbSetTargetEcuIpv4(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t *ip, wb_int8_t *mask);

//WB_SHARED_EXPORT int  wbGetTargetEcuIpv4(const wb_int8_t *chnName,
//                                          wb_int32_t* ip,
//                                          wb_int32_t* mask,
//                                          wb_int32_t *ip2,
//                                          wb_int32_t *mask2,
//                                          wb_int32_t *ip3,
//                                          wb_int32_t *mask3
//                                         );

WB_SHARED_EXPORT int  wbGetTargetEcuIpv4(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr, IpString *mask);
//IPV6 setting
//WB_SHARED_EXPORT int  wbSetTargetEcuIpv6(const wb_int8_t *chnName,
//                                                wb_int8_t* ip,
//                                                wb_int8_t mask,
//                                                wb_int8_t* ip2,
//                                                wb_int8_t mask2
//                                              );
WB_SHARED_EXPORT int  wbSetTargetEcuIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t* ip, wb_int8_t mask);
//WB_SHARED_EXPORT int  wbGetTargetEcuIpv6(const wb_int8_t *chnName,
//                                                wb_int8_t* ip,
//                                                wb_uint16_t len,
//                                                wb_int8_t* mask,
//                                                wb_int8_t* ip2,
//                                                wb_uint16_t len2,
//                                                wb_int8_t* mask2
//                                              );
WB_SHARED_EXPORT int  wbGetTargetEcuIpv6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr, wb_int8_t *mask);


//WB_SHARED_EXPORT int wbSetEcuVlanId(const wb_int8_t *chnName,
//                                          wb_uint16_t id1,
//                                          wb_uint16_t id2,
//                                          wb_uint16_t id3
//                                      );
WB_SHARED_EXPORT int wbSetEcuVlanId(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t id);
//WB_SHARED_EXPORT int wbGetEcuVlanId(const wb_int8_t *chnName,
//                                          wb_uint16_t *id1,
//                                          wb_uint16_t *id2,
//                                          wb_uint16_t *id3
//                                      );
WB_SHARED_EXPORT int wbGetEcuVlanId(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t *id);
WB_SHARED_EXPORT int wbSetTesterIpv4(const wb_int8_t *chnName,
                                           wb_int8_t* ip
                                    );
WB_SHARED_EXPORT int wbGetTesterIpv4(const wb_int8_t *chnName,
                                           wb_int32_t* ip
                                        );
WB_SHARED_EXPORT int wbSetTesterIpv6(const wb_int8_t *chnName,
                                           wb_int8_t* ip
                                        );
WB_SHARED_EXPORT int wbGetTesterIpv6(const wb_int8_t *chnName,
                                           wb_int8_t* ip,
                                           wb_uint16_t len
                                        );

//WB_SHARED_EXPORT int wbSetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t *ipstr1,wb_int8_t* ipstr2,wb_int8_t* ipstr3);
WB_SHARED_EXPORT int wbSetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t *ip);
//WB_SHARED_EXPORT int wbGetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int32_t *ip1,
//                                                                      wb_int32_t* ip2,
//                                                                      wb_int32_t* ip3);
WB_SHARED_EXPORT int wbGetSpecifyDeviceIpV4(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr);

//WB_SHARED_EXPORT int wbSetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t *ipstr1,wb_int8_t* ipstr2);
WB_SHARED_EXPORT int wbSetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t index, wb_int8_t* ip);
//WB_SHARED_EXPORT int wbGetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t *ipstr1,wb_uint16_t ip1Len,
//                                                                      wb_int8_t* ipstr2,wb_uint16_t ip2Len);
WB_SHARED_EXPORT int wbGetSpecifyDeviceIpV6(const wb_int8_t *chnName, wb_int8_t index, IpString *ipStr);

WB_SHARED_EXPORT int wbSetRoutingIpv4(const wb_int8_t *chnName,
                                     const wb_int8_t* ip,
                                     const wb_int8_t* mask,
                                      wb_int16_t vlanid
                                     );
WB_SHARED_EXPORT int wbGetRoutingIpv4(const wb_int8_t *chnName,
                                      wb_int32_t* ip,
                                      wb_int32_t* mask,
                                      wb_int16_t* vlanid
                                      );
WB_SHARED_EXPORT int wbSetRoutingIpv6(const wb_int8_t *chnName,
                                      const wb_int8_t* ip,
                                            wb_int8_t maskLen
                                      );
WB_SHARED_EXPORT int wbGetRoutingIpv6(const wb_int8_t *chnName,
                                      wb_int8_t* ip,
                                      const wb_int16_t len,
                                      wb_int8_t* maskLen
                                      );
WB_SHARED_EXPORT int wbSetMirrorOption(const wb_int8_t *chnName,
                                             wb_int8_t txMirrorEnable,
                                             wb_int8_t rxMirrorEnable
                                      );
WB_SHARED_EXPORT int wbGetMirrorOption(const wb_int8_t *chnName,
                                             wb_int8_t* txMirrorEnable,
                                             wb_int8_t* rxMirrorEnable
                                       );
WB_SHARED_EXPORT int wbSetStaticARP(const wb_int8_t *chnName, StaticARP *sarp, wb_uint16_t num);
WB_SHARED_EXPORT int wbGetStaticARP(const wb_int8_t *chnName, StaticARP* sarp, wb_uint16_t length, wb_uint16_t *realSize);
WB_SHARED_EXPORT int wbSetEcuVlanIdIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t id);
WB_SHARED_EXPORT int wbGetEcuVlanIdIpv6(const wb_int8_t *chnName, wb_int8_t index, wb_uint16_t *id);
#ifdef __cplusplus
}//extern "C"
#endif

#endif // WIZBUS_ETHERNET_H
