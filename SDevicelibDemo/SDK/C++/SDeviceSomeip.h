#ifndef SDEVICESOMEIP_H
#define SDEVICESOMEIP_H

#include "SDevSomeip_global.h"
#include "SDevSomeIpDefine.h"
#include "SDevEthArxmlDefine.h"

#define SIGNAME_LEN      120
#define SHORTNAME_LEN    120;


#ifdef __cplusplus
extern "C" {
#endif
typedef void* HANDLE;
//ARXML解析相关接口
//打开一个arxml文件
int SOMEIPFORDY_EXPORT getSomeipDllPath(char* path, c_uint16_t bufferSize);
int SOMEIPFORDY_EXPORT creatArxmlParser(HANDLE *handle, const c_int8_t *filePath);
//关闭一个打开的arxml文件
int SOMEIPFORDY_EXPORT destroyArxmlParser(HANDLE handle);
//关闭所有打开的arxml文件
int SOMEIPFORDY_EXPORT destroyAllParser();
//获取一个arxml中所有的服务接口，多个接口以","分隔
int SOMEIPFORDY_EXPORT getAllServiceInterfaceNames(HANDLE handle,c_int8_t* interfaceNames, c_uint32_t length);
//获取所有服务的实例
int SOMEIPFORDY_EXPORT getAllRequiredServiceInstanceNames(HANDLE handle,c_int8_t* instanceNames,c_uint32_t length);
//获取所有providedServiceInstanceNames
int SOMEIPFORDY_EXPORT getAllProvidedServiceInstanceNames(HANDLE handle,c_int8_t* instanceNames,c_uint32_t length);

//通过服务名称获取服务的所有信息
int SOMEIPFORDY_EXPORT getServiceInterfaceInformation(HANDLE handle,const c_int8_t * interfaceName,InterfaceInfo *interfaceInfo);

//通过接口名称获取服务的client实例
int SOMEIPFORDY_EXPORT getServiceRequiredInstance(HANDLE handle ,const c_int8_t * interfaceName,RequiredServiceInstaceInformation requiredServiceInstaces[],c_uint16_t *Number);

//通过接口名称获取服务的server实例
int SOMEIPFORDY_EXPORT getServiceProvidedInstance(HANDLE handle,const c_int8_t * interfaceName,ProvidedServiceInstaceInformation providedServiceInstaces[],c_uint16_t *Number);
//rwa到phy转化
int SOMEIPFORDY_EXPORT  rawToPhyString(HANDLE handle,long long raw,char * phyStr,c_uint8_t strlen,const char * cppName);

int SOMEIPFORDY_EXPORT  getServiceIdByName(HANDLE handle, const c_int8_t *interfaceName,ServiceId* id);

//someip 通信相关接口
int SOMEIPFORDY_EXPORT libSomeIpInit(int clientId);
int SOMEIPFORDY_EXPORT libSomeIpExit();
int SOMEIPFORDY_EXPORT libStartSomeIp(const char* netWorkInterface,int udpPort,int tcpServerPort,int SdPort=30490);
int SOMEIPFORDY_EXPORT libStopSomeIp();
int SOMEIPFORDY_EXPORT setLibSomeIpLogLevel();

//还未实现
int SOMEIPFORDY_EXPORT setSomeIpSdEndPointOption(const char* ipAddr,int port);


int SOMEIPFORDY_EXPORT addOfferService(const OfferServiceInfo* serviceInfo,
                                             DataTransmitProtocol protocolType,
                                             const char* SdIpAddr,                                            
                                             const EndPoint* GateWayMappedipAddr=nullptr);


int SOMEIPFORDY_EXPORT removeOfferService(ServiceId serviceId);
int SOMEIPFORDY_EXPORT addRequiredService(const RequiredServiceInfo* info, const char *SdIpAddr,const EndPoint* GateWayMappedipAddr=nullptr);
int SOMEIPFORDY_EXPORT removeRequiredService(ServiceId serviceId);


//读取已经配置的一个service是作为提供者还是消费者
int SOMEIPFORDY_EXPORT getServiceRole(ServiceId serviceId,ServiceRole* role);
//读取值
int SOMEIPFORDY_EXPORT readServiceFieldValue(ServiceId serviceId,const char* fieldName,FieldValue* value);
//写入值
int SOMEIPFORDY_EXPORT setServiceFieldValue(ServiceId serviceId,const char* fieldName,const FieldValue* value);
typedef void (*ValueCallBack)(ServiceId serviceId,MethodId methodId,const FieldValue* value,const char* fieldName);
int SOMEIPFORDY_EXPORT setServiceFiledValueCallBack(ValueCallBack cb);
//作为client时，向服务器远程调用函数，也可以调method的 getter方法，此时paramit为空指针
int SOMEIPFORDY_EXPORT callServiceMethod(ServiceId serviceId,MethodId methodId,const FieldValue* paramit,bool needResp);
//作为client 时，向服务器远程调用时，用于接受服务器返回的调用结果
typedef void (*MethodCallRespCallBack)(ServiceId serviceId,MethodId methodId,const FieldValue* result,char returnCode);
int SOMEIPFORDY_EXPORT setMethodCallRespCallback(MethodCallRespCallBack cb);
//作为offer时，用于在接收到client的远程调用计算远程调用的结果并回复client的远程调用,函数返回值：SomeIpReturnCode 类型
//对于 out参数：用于传出回调函数计算的结果输出，需要用户自己申请内存，并把内存的地址和长度给out。
//在用户写此函数的定义时，out 所指向的地址要在此函数执行完毕后依然存在（不能为回调函数内部的局部变量），可以为静态变量或全局变量
typedef  void(*MethodRun)(ServiceId serviceId,MethodId methodId,const FieldValue* in,FieldValue* out);
int SOMEIPFORDY_EXPORT setServiceMethodCallRun(ServiceId serviceId,MethodId methodId,MethodRun function);

//读取最后一次函数调用的结果，可读取服务端或客户端的调用历史结果
int SOMEIPFORDY_EXPORT readLastMethodCallInfo(ServiceId serviceId,MethodId methodId,FieldValue* in,FieldValue* out,char* returnCode);
//通过数据库添加服务
int SOMEIPFORDY_EXPORT addOfferServiceFromDatabase(HANDLE handle,
                                                   const c_int8_t* instanceName,
                                                   const c_int8_t *interfaceName,
                                                   const EndPoint* GateWayMappedipAddr=nullptr);


int SOMEIPFORDY_EXPORT addRequiredServiceFromDatabase(HANDLE handle,
                                                   const c_int8_t* instanceName,
                                                   const c_int8_t *interfaceName,
                                                   EventGroupInfoForSuscript groupToSubcript,//当eventGroupNum==0时为订阅所有
                                                   const EndPoint* GateWayMappedipAddr=nullptr);

//列出服务下面有
int SOMEIPFORDY_EXPORT getServiceInterfaceFieldNames(HANDLE handle,
                                                 const c_int8_t* serviceName,
                                                 char*  name,
                                                 c_uint32_t nameLen
                                                 );

//列出当前的field路径下有哪些类型的元素和元素名称，只会查找到当前级的下一级
//path格式： servicename.fieldname.subelementname.subelementname...
int SOMEIPFORDY_EXPORT getElementInfoInFieldPath(HANDLE handle,
                                                 const c_int8_t* namePath,//一级级使用.连接
                                                 CppValueTemplateInfo*  info,
                                                 c_uint32_t infoNumber,
                                                 c_uint32_t *realNumber
                                                 );

//只有FieldCategory 为 VECTOR的 才可以设置，路径中如果有数组或者VECTOR,必须使用[n]标识第几个（要设定的除外）
int SOMEIPFORDY_EXPORT setServiceValueVectorSize(HANDLE handle,
                                                 const c_int8_t* namePath,//一级级使用.连接
                                                 c_uint32_t  size
                                                 );

//获取field中某一个属性的值类型，路径中如果有数组或者VECTOR,必须使用[n]标识第几个
//type: 定义在ElementValueType中
int SOMEIPFORDY_EXPORT getElementPhysicalType(HANDLE handle,
                                            const c_int8_t* namePath,//每一级间使用.连接
                                            c_uint8_t*  type
                                                      );

//读取数据库field中某一个属性的值类型，路径中如果有数组或者VECTOR,必须使用[n]标识第几个，
int SOMEIPFORDY_EXPORT getElementPhysicalValue(HANDLE handle,
                                               const c_int8_t* namePath,//每一级间使用.连接
                                               ElementValue*  value
                                               );

int SOMEIPFORDY_EXPORT makeDataArrayFromDb(HANDLE handle,
                                           const c_int8_t* serviceName,//每一级间使用.连接,
                                           const c_int8_t* fieldName,//每一级间使用.连接,
                                           char* buffer,
                                           c_uint32_t bufferSize,
                                           c_uint32_t* realSize
                                           );
int SOMEIPFORDY_EXPORT setElementValueToRaw(HANDLE handle,
                                           const c_int8_t* namePath,//每一级间使用.连接
                                           char* rawData,
                                           c_uint32_t rawDataSize,
                                           ElementValue elementValue
                                           );

//从ElementValue中某一个属性的值，路径中如果有数组或者VECTOR,必须使用[n]标识第几个，只能设定叶子节点的值
int SOMEIPFORDY_EXPORT getElementValueFromRaw(HANDLE handle,
                                              const c_int8_t* namePath,//每一级间使用.连接
                                              const FieldValue*  fieldValue,//必须为读取到的值
                                              ElementValue* value
                                              );

int SOMEIPFORDY_EXPORT modifyFieldValueToNetWork(HANDLE handle,
                                                 const c_int8_t* serviceName,
                                                 const c_int8_t* fieldName,
                                                 const FieldValue* value
                                            );

int SOMEIPFORDY_EXPORT modifyVectorCppByRawData(HANDLE handle,
                                                const c_int8_t* namePath,//每一级间使用.连接
                                                const FieldValue*  fieldValue//必须为读取到的值
                                                );

//设定Someip RAW数据接收或发送的回调函数
int SOMEIPFORDY_EXPORT setSomeIpRawDataCallback(EthRawDataCallback cb);

//把数据发送到软件界面显示，用于只使用SDK开发但是需要查看数据的情形
int SOMEIPFORDY_EXPORT sendSomeIpDataToDisplay(const EthRawData* data);

//查询订阅状态
int SOMEIPFORDY_EXPORT getSubscripteState(SubscriptState* OffersState,int* OffersStateNumber,
                                          SubscriptState* requiresState,int* requiresNumber);

int SOMEIPFORDY_EXPORT setSubscripteStateCallback(SubscripteStateCallback);

//添加查询当前发现的提供服务和需求服务功能
//查询当前 SD加入了哪些组播组,多个地址之间用“,”分隔
int SOMEIPFORDY_EXPORT getCurrentSdMuticastAddrs(char* addr,uint32_t len);
//加入新组播组
int SOMEIPFORDY_EXPORT sdJoinNewMultiAddr(char* addr);
int SOMEIPFORDY_EXPORT getServicesNotified(ServiceNotify* offerServices,uint32_t* offerNumber,
                                            ServiceNotify* findServices,uint32_t* findNumber);
//interface for C++
int SOMEIPFORDY_EXPORT setServiceFieldValueCallBackObj(FiedValueCallBackObj);
int SOMEIPFORDY_EXPORT setMethodCallRespCallbackObj(MethodCallRespCallbackObj);
int SOMEIPFORDY_EXPORT setServiceMethodCallRunObj(ServiceId serviceId,MethodId methodId,MethodCallRunObj);
//查询当前服务订阅了哪些事件组
int SOMEIPFORDY_EXPORT getEventGroupsSubscripted(ServiceId serviceId,std::vector<EventGroupId>& ret);
int SOMEIPFORDY_EXPORT setSomeIpRawDataCallbackObj(EthRawDataCallbackObj cb);


int SOMEIPFORDY_EXPORT setSubscripteStateCallbackObj(SubscripteStateCallbackObj);
//解析Someip raw数据，结果存在SomeIpRawDataParsed 类里;
class SomeIpRawDataParsed;
using PSomeIpRawDataParsed=std::unique_ptr<SomeIpRawDataParsed>;
using SomeIpRawDataParsedVec=std::vector<PSomeIpRawDataParsed>;
int SOMEIPFORDY_EXPORT parseSomeIpRawData(const c_int8_t* data,c_uint64_t datalen,SomeIpRawDataParsedVec& result);


class SOMEIPFORDY_EXPORT SomeipForDy
{
public:
    SomeipForDy();
};

#ifdef __cplusplus
} // extern "C"
#endif
#endif // SDEVICESOMEIP_H
