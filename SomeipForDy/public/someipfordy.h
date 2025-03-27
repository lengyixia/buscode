#ifndef SOMEIPFORDY_H
#define SOMEIPFORDY_H

#include "SomeipForDy_global.h"
#include "SomeIpDefine.h"


int SOMEIPFORDY_EXPORT libSomeIpInit();
int SOMEIPFORDY_EXPORT libSomeIpExit();
int SOMEIPFORDY_EXPORT setLibSomeIpLogLevel();

int SOMEIPFORDY_EXPORT startSomeIpNeededEndPoint(const char* ip,int udpPort,int tcpServerPort);

int SOMEIPFORDY_EXPORT setSomeIpClientId(int clientId);
//周期 ms
int SOMEIPFORDY_EXPORT setSomeIpSdParamit(const char* ip/*multicast addr*/,int port,int minCycle/*ms*/,int maxCycle);

//还未实现
int SOMEIPFORDY_EXPORT setSomeIpSdEndPointOption(int clientId);


int SOMEIPFORDY_EXPORT setEndPointsSdWillUse(const EndPoint* first=nullptr,const EndPoint* second=nullptr);
int SOMEIPFORDY_EXPORT addOfferService(const OfferServiceInfo* serviceInfo,bool useFirstEndPoint,bool useSecEndPoint);
int SOMEIPFORDY_EXPORT stopOfferService(ServiceId serviceId);
int SOMEIPFORDY_EXPORT addRequiredService(const RequiredServiceInfo* info);
int SOMEIPFORDY_EXPORT removeRequiredService(ServiceId serviceId);
int SOMEIPFORDY_EXPORT startSomeIp();
int SOMEIPFORDY_EXPORT stopSomeIp();

//读取值
int SOMEIPFORDY_EXPORT readServiceFieldValue(ServiceId serviceId,const char* fieldName,ElementValue* value);
int SOMEIPFORDY_EXPORT setServiceFieldValue(ServiceId serviceId,const char* fieldName,const ElementValue* value);
typedef void (*ValueCallBack)(ServiceId serviceId,const char* fieldName,const ElementValue* value);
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

#endif // SOMEIPFORDY_H
