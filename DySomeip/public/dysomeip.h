#ifndef DYSOMEIP_H
#define DYSOMEIP_H

#include "SomeipForDy_global.h"
#include "SomeIpDefine.h"


int SOMEIPFORDY_EXPORT libSomeIpInit(int clientId,const char* netWorkInterface,int udpPort,int tcpServerPort,int SdPort=30490);
int SOMEIPFORDY_EXPORT libSomeIpExit();
int SOMEIPFORDY_EXPORT setLibSomeIpLogLevel();

//还未实现
int SOMEIPFORDY_EXPORT setSomeIpSdEndPointOption(const char* ipAddr,int port);
int SOMEIPFORDY_EXPORT addOfferService(const OfferServiceInfo* serviceInfo,
                                             DataTransmitProtocol protocolType,
                                             const char* SdIpAddr,                                            
                                             const EndPoint* GateWayMappedipAddr=nullptr);

int SOMEIPFORDY_EXPORT getServiceRole(ServiceId serviceId);
int SOMEIPFORDY_EXPORT stopOfferService(ServiceId serviceId);
int SOMEIPFORDY_EXPORT addRequiredService(const RequiredServiceInfo* info, const char *SdIpAddr,const EndPoint* ipAddr=nullptr);
int SOMEIPFORDY_EXPORT removeRequiredService(ServiceId serviceId);

//读取值
int SOMEIPFORDY_EXPORT readServiceFieldValue(ServiceId serviceId,const char* fieldName,ElementValue* value);
//写入值
int SOMEIPFORDY_EXPORT setServiceFieldValue(ServiceId serviceId,const char* fieldName,const ElementValue* value);
typedef void (*ValueCallBack)(ServiceId serviceId,MethodId methodId,const char* fieldName,const ElementValue* value);
int SOMEIPFORDY_EXPORT setServiceFieldValueCallBack(ValueCallBack);
//作为client时，向server请求 getter值，通过回调cb 接收数据，如果cb为空，则可以稍后通过readServiceFieldValue读取。
int SOMEIPFORDY_EXPORT getterServiceFieldValue(ServiceId serviceId,const char* fieldName,ValueCallBack cb);


//interface for C++
int SOMEIPFORDY_EXPORT setServiceFieldValueCallBackObj(ValueCallBackObj);
//作为client时，向server请求 getter值，通过回调cb 接收数据，如果cb为空，则可以稍后通过readServiceFieldValue读取。
int SOMEIPFORDY_EXPORT getterServiceFieldValueByObj(ServiceId serviceId,const char* fieldName,ValueCallBackObj cb);
class SOMEIPFORDY_EXPORT SomeipForDy
{
public:
    SomeipForDy();
};

#endif // DYSOMEIP_H
