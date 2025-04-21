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


int SOMEIPFORDY_EXPORT stopOfferService(ServiceId serviceId);
int SOMEIPFORDY_EXPORT addRequiredService(const RequiredServiceInfo* info, const char *SdIpAddr,const EndPoint* ipAddr=nullptr);
int SOMEIPFORDY_EXPORT removeRequiredService(ServiceId serviceId);

//读取已经配置的一个service是作为提供者还是消费者
int SOMEIPFORDY_EXPORT getServiceRole(ServiceId serviceId,ServiceRole* role);
//读取值
int SOMEIPFORDY_EXPORT readServiceFieldValue(ServiceId serviceId,const char* fieldName,ElementValue* value);
//写入值
int SOMEIPFORDY_EXPORT setServiceFieldValue(ServiceId serviceId,const char* fieldName,const ElementValue* value);
typedef void (*ValueCallBack)(ServiceId serviceId,MethodId methodId,const ElementValue* value,const char* fieldName);
int SOMEIPFORDY_EXPORT setServiceFiledValueCallBack(ValueCallBack cb);
//作为client时，向服务器远程调用函数，也可以调method的 getter方法，此时paramit为空指针
int SOMEIPFORDY_EXPORT callServiceMethod(ServiceId serviceId,MethodId methodId,const ElementValue* paramit);
//作为offer时，用于在接收到client的远程调用计算远程调用的结果并回复client的远程调用,函数返回值：SomeIpReturnCode 类型
typedef char (*MethodRun)(ServiceId serviceId,MethodId methodId,const int8_t* in,uint32_t inLen,const ElementValue* out);
int SOMEIPFORDY_EXPORT setServiceMethodCallRun(ServiceId serviceId,MethodId methodId,MethodRun function);


//interface for C++
int SOMEIPFORDY_EXPORT setServiceFieldValueCallBackObj(FiedValueCallBackObj);
int SOMEIPFORDY_EXPORT setServiceMethodCallRunObj(ServiceId serviceId,MethodId methodId,MethodCallRunObj);

class SOMEIPFORDY_EXPORT SomeipForDy
{
public:
    SomeipForDy();
};

#endif // DYSOMEIP_H
