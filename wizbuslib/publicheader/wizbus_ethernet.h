#ifndef WIZBUS_ETHERNET_H
#define WIZBUS_ETHERNET_H
#include "wizbus_types.h"
#include "wizbus_message.h"

using namespace wizbus;
#ifdef __cplusplus
extern "C" {
#endif
//set ethernet port LAN IP
WB_SHARED_EXPORT int wbGetAvaliableEthChns( wb_int8_t *chns,
                                                wb_uint16_t len);
WB_SHARED_EXPORT int wbOpenEthChannel(const char* chnName,wb_uint16_t bufferSize);

WB_SHARED_EXPORT int wbCloseEthChn(const wb_int8_t *chnName);

// ip is a string like "192.168.1.1"
WB_SHARED_EXPORT int wbSetEthChnLanIp(const wb_int8_t *chnName,char* ip);
// out ip is a string like "192.168.1.1"
WB_SHARED_EXPORT int wbGetEthChnLanIp(const wb_int8_t *chnName,char* ip,wb_uint16_t len);

// ip is a hex string like  "11.22.33.44.55.66"
WB_SHARED_EXPORT int wbGetEthChnLanMacAddr(const wb_int8_t *chnName,char* mac,wb_uint16_t len);

//selfNegotiating: if is self-Negotiating,speed:0,100M;1,1000M,mode:0,master;1,slave
WB_SHARED_EXPORT int wbSetEthChnMode(const wb_int8_t *chnName,wb_int8_t selfNegotiating,
                                     wb_int8_t speed,wb_int8_t mode
                                     );
WB_SHARED_EXPORT int wbGetEthChnMode(const wb_int8_t *chnName,wb_int8_t* selfNegotiating,
                                     wb_int8_t* speed,wb_int8_t* mode
                                     );
WB_SHARED_EXPORT int wbSetEthIPV6Address(const wb_int8_t *chnName,char* ip);
WB_SHARED_EXPORT int wbGetEthIPV6Address(const wb_int8_t *chnName,char* ip,wb_uint16_t len);


#ifdef __cplusplus
}//extern "C"
#endif

#endif // WIZBUS_ETHERNET_H
