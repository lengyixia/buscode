#ifndef DEBUS_SOMEIP_H
#define DEBUS_SOMEIP_H

#include "Debus_Someip_global.h"
#include "Debus_SomeIpDefine.h"
#include "Debus_EthArxmlDefine.h"

#define SIGNAME_LEN      120
#define SHORTNAME_LEN    120;
class Cpp;
using CharVector = std::vector<char>;


#ifdef __cplusplus
extern "C" {
#endif
//ARXML文件的句柄
typedef unsigned long long ARXMLHANDLE;
//获取此DLL运行时的路径
int SDEVSOMEIP_EXPORT getSomeipDllPath(char* path, c_uint16_t bufferSize);
//ARXML解析相关接口
//打开一个arxml文件，文件句柄存储在handle中，之后通过handle来操作文件
//filePath：arxml文件路径
//返回值：函数执行结果，见SomeIpError
int SDEVSOMEIP_EXPORT creatArxmlParser(ARXMLHANDLE *handle, const c_int8_t *filePath);
//关闭一个打开的arxml文件
int SDEVSOMEIP_EXPORT destroyArxmlParser(ARXMLHANDLE handle);
//关闭所有打开的arxml文件
int SDEVSOMEIP_EXPORT destroyAllParser();
//获取该armxl中定义的所有订阅服务的实例,多个实例名称以","分隔
//instanceNames：用户预分配的空间，以存储名称
//length：用户预分配的空间的大小(Byte)
int SDEVSOMEIP_EXPORT getAllRequiredServiceInstanceNames(ARXMLHANDLE handle,c_int8_t* instanceNames,c_uint32_t length);
//获取该armxl中定义的所有提供服务的实例,多个实例名称以","分隔
//instanceNames：用户预分配的空间，以存储名称
//length：用户预分配的空间的大小(Byte)
int SDEVSOMEIP_EXPORT getAllProvidedServiceInstanceNames(ARXMLHANDLE handle,c_int8_t* instanceNames,c_uint32_t length);

//通过服务实例名称获取一个服务的相信参数，结果存储在interfaceInfo中
int SDEVSOMEIP_EXPORT getServiceInterfaceInfoByInstanceName(ARXMLHANDLE handle,const c_int8_t * instanceName,InterfaceInfo *interfaceInfo);

//根据数据库中的定义把RAW值转成PHY的STRING
int SDEVSOMEIP_EXPORT rawToPhyString(ARXMLHANDLE handle,long long raw,char * phyStr,c_uint8_t strlen,const char * cppName);

//根据数据库中服务的名称获取服务的ID信息
int SDEVSOMEIP_EXPORT getServiceIdByName(ARXMLHANDLE handle, const c_int8_t *instanceName,ServiceId* id);

//获取本机本地的ip地址接口
int SDEVSOMEIP_EXPORT getLocalInterface(char* netWorkInterfaceBuffer,int buferLen);
//someip 通信相关接口
//初始化，必须调用，clientId：用户发布或订阅服务时的身份标识
//netWorkInterface：使用的网卡接口的地址，在多网卡设备上必须指定，当查询不到所指定的接口时，返回错误
//SdPort: SomeIP-SD的UDP socket所使用的端口
int SDEVSOMEIP_EXPORT libSomeIpInit(int clientId,const char* netWorkInterface,int SdPort=30490);
//结束someip功能，关闭内部创建的一些socket，在程序退出前调用
int SDEVSOMEIP_EXPORT libSomeIpExit();
//查看 init是否成功，true；成功
bool SDEVSOMEIP_EXPORT getSomeIpInitState();
//变更someip 所使用的网络接口
int SDEVSOMEIP_EXPORT changeSomeIpNetworkInterface(const char* netWorkInterface,int SdPort);
//开始Someip服务的发布订阅功能
//udpPort：当服务使用udp传输数据时，所使用的本地端口
//tcpServerPort：当服务为Provider且为TCP传输时，所创建的本地TCP服务器所用的端口
int SDEVSOMEIP_EXPORT libStartSomeIp(int udpPort,int tcpServerPort);
//停止someip 服务
int SDEVSOMEIP_EXPORT libStopSomeIp();
//设定someipSDK 内部日志级别。目前无日志功能，作为调试保留接口，一直返回0.
int SDEVSOMEIP_EXPORT setLibSomeIpLogLevel();

//设定SOMEIP-SD的ENDPOINT选项，使用不多，暂未实现此功能
int SDEVSOMEIP_EXPORT setSomeIpSdEndPointOption(const char* ipAddr,int port);

//添加一个新提供的服务，在libStartSomeIp后会自动用SOMEIP-SD协议发送此服务信息，并自动接收处理订阅信息
//serviceInfo:服务的详细信息
//protocolType:服务数据的传输方式
//SdIpAddr:SOMEIP-SD 发送此服务的目标地址
//targetSdPort:SOMEIP-SD 发送此服务的目标端口
//GateWayMappedipAddr:当使用我司的网关转发时,此时上位机IP可能和产品的IP不在同一个网段，映射的网关的端口的IP信息（因为此时产品是直接和网关通信，
//所以要把option字段中填充为网关的ip）
int SDEVSOMEIP_EXPORT addOfferService(const OfferServiceInfo* serviceInfo,
                                             DataTransmitProtocol protocolType,
                                             const char* SdIpAddr,
                                             c_uint16_t targetSdPort=30490,
                                             const EndPoint* GateWayMappedipAddr=nullptr);

//删除一个提供的服务
int SDEVSOMEIP_EXPORT removeOfferService(ServiceId serviceId);
//添加一个新需求的服务，在libStartSomeIp后会自动用SOMEIP-SD协议发送发现此服务信息，如果有Offer方，
//则会根据用户的选项决定是否订阅服务
//info:服务的详细信息
//SdIpAddr:SOMEIP-SD 发送此服务的目标地址
//targetSdPort:SOMEIP-SD 发送此服务的目标端口
//GateWayMappedipAddr:当使用我司的网关转发时,此时上位机IP可能和产品的IP不在同一个网段，映射的网关的端口的IP信息（因为此时产品是直接和网关通信，
//所以要把option字段中填充为网关的ip）
int SDEVSOMEIP_EXPORT addRequiredService(const RequiredServiceInfo* info,
                                         const char *SdIpAddr,
                                         c_uint16_t targetSdPort=30490,
                                         const EndPoint* GateWayMappedipAddr=nullptr);
int SDEVSOMEIP_EXPORT removeRequiredService(ServiceId serviceId);


//读取已经配置的一个service是作为提供者还是消费者，
int SDEVSOMEIP_EXPORT getServiceRole(ServiceId serviceId,ServiceRole* role);
//读取服务中的一个属性的最新的值
int SDEVSOMEIP_EXPORT readServiceFieldValue(ServiceId serviceId,const char* fieldName,FieldValue* value);
//设定一个服务的一个属性的值，如果所属的事件组被订阅，则会发出notifier通知,如果服务为required，如果含有setter方法，则会发送setter数据，否则返回个错误（值会更新）
int SDEVSOMEIP_EXPORT setServiceFieldValue(ServiceId serviceId,const char* fieldName,const FieldValue* value);
typedef void (*ValueRespCallBack)(ServiceId serviceId,MethodId methodId,const FieldValue* value,char returnCode,const char* fieldName);
//设定一个回调函数，用于Field的值变更或接收到method call的resp时，通知用户。在收到notifier消息或者方法调用，或方法调用的resp时，会触发。
int SDEVSOMEIP_EXPORT setServiceFiledValueMethodCallRespCallBack(ValueRespCallBack cb);
//作为client时，向服务器远程调用函数，也可以调method的 getter方法，此时paramit为空指针
int SDEVSOMEIP_EXPORT callServiceMethod(ServiceId serviceId,MethodId methodId,const FieldValue* paramit,bool needResp);
int SDEVSOMEIP_EXPORT callServiceMethodInDb(ARXMLHANDLE handle,const c_int8_t* instanceName,const c_int8_t* methodName,const FieldValue* paramit,bool needResp);
//作为offer时，用于在接收到client的远程调用计算远程调用的结果并回复client的远程调用,函数返回值：SomeIpReturnCode 类型
//对于 out参数：用于传出回调函数计算的结果输出，需要用户自己申请内存，并把内存的地址和长度给out。
//在用户写此函数的定义时，out 所指向的地址要在此函数执行完毕后依然存在（不能为回调函数内部的局部变量），可以为静态变量或全局变量
typedef  void(*MethodRun)(ServiceId serviceId,MethodId methodId,const FieldValue* in,FieldValue* out);
int SDEVSOMEIP_EXPORT setServiceMethodCallRun(ServiceId serviceId,MethodId methodId,MethodRun function);

//读取最后一次函数调用的结果，可读取服务端或客户端的调用历史结果
int SDEVSOMEIP_EXPORT readLastMethodCallInfo(ServiceId serviceId,MethodId methodId,FieldValue* in,FieldValue* out,char* returnCode);
/*通过数据库添加提供服务
    handle：数据库句柄
    instanceName：数据库中服务实例名称
    interfaceName：数据库中服务的名称
    GateWayMappedipAddr:当使用我司的网关转发时,此时上位机IP可能和产品的IP不在同一个网段，映射的网关的端口的IP信息（因为此时产品是直接和网关通信，
    所以要把option字段中填充为网关的ip）
*/
int SDEVSOMEIP_EXPORT addOfferServiceFromDatabase(ARXMLHANDLE handle,
                                                   const c_int8_t* instanceName,
                                                   const EndPoint* GateWayMappedipAddr=nullptr);

/*通过数据库添加需求服务
    handle：数据库句柄
    instanceName：数据库中服务实例名称
    interfaceName：数据库中服务的名称
    groupToSubcript:需要订阅的事件组的参数，当eventGroupNum==0时为订阅所有该服务的事件组
    GateWayMappedipAddr:当使用我司的网关转发时,此时上位机IP可能和产品的IP不在同一个网段，映射的网关的端口的IP信息（因为此时产品是直接和网关通信，
    所以要把option字段中填充为网关的ip）
*/
int SDEVSOMEIP_EXPORT addRequiredServiceFromDatabase(ARXMLHANDLE handle,
                                                   const c_int8_t* instanceName,
                                                   EventGroupInfoForSuscript groupToSubcript,
                                                   const EndPoint* GateWayMappedipAddr=nullptr);

//列出服务下面有哪些fields,名称之间用","间隔
//instanceName :服务实例的名称
//name:用户定义的数组首地址，用于存储fields 名称
//nameLen：数组大小
int SDEVSOMEIP_EXPORT getServiceFieldNames(ARXMLHANDLE handle,
                                                 const c_int8_t* instanceName,
                                                 char*  name,
                                                 c_uint32_t nameLen
                                                 );
//列出服务下面有哪些methods,名称之间用","间隔
//instanceName :服务实例的名称
//name:用户定义的数组首地址，用于存储method 名称
//nameLen：数组大小
int SDEVSOMEIP_EXPORT getServiceMethodNames(ARXMLHANDLE handle,
                                           const c_int8_t* instanceName,
                                           char*  name,
                                           c_uint32_t nameLen
                                           );
//读取一个方法的参数的名称列表
int SDEVSOMEIP_EXPORT getMethodParamitNames(ARXMLHANDLE handle,
                                            const c_int8_t* methodName,
                                            char*  name,
                                            c_uint32_t nameLen,
                                            MethodArgDirection direct
                                            );
//当一个方法的参数中元素类型为VECTOR时，设置VECTOR的大小，多级路径之间用"."连接
//namePath：元素路径，格式：instancename.methodname.argname.subelementname.subelementname...
//路径中有vector时，须用[n]标识第几个
//只有FieldCategory 为 VECTOR的 才可以设置，路径中如果有数组或者VECTOR,必须使用[n]标识第几个（要设定的除外）
int SDEVSOMEIP_EXPORT setMethodArgValueVectorSize(ARXMLHANDLE handle,
                                                const c_int8_t* namePath,
                                                c_uint32_t  size
                                                );

int SDEVSOMEIP_EXPORT setMethodArgPhysicalValue(ARXMLHANDLE handle,
                                              const c_int8_t *namePath,
                                              const ElementValue* value);

int SDEVSOMEIP_EXPORT makeMethodArgDataArrayFromDb(ARXMLHANDLE handle,
                                          const c_int8_t* instanceName,
                                          const c_int8_t* methodName,
                                          char* buffer,
                                          c_uint32_t bufferSize,
                                          c_uint32_t* realSize
                                          );
int SDEVSOMEIP_EXPORT rebuildMethodInArgument(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *methodName, char* rawData, c_uint32_t rawDataSize);
int SDEVSOMEIP_EXPORT rebuildMethodOutArgument(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *methodName, char* rawData, c_uint32_t rawDataSize);
//读取方法的参数中一个元素的值
int SDEVSOMEIP_EXPORT getMethodArgPhysicalType(ARXMLHANDLE handle,
                                             const c_int8_t* namePath,//每一级间使用.连接
                                             c_uint8_t*  type
                                             );
int SDEVSOMEIP_EXPORT getMethodArgPhysicalValue(ARXMLHANDLE handle,
                                              const c_int8_t* namePath,//每一级间使用.连接
                                              ElementValue*  value
                                              );

//列出当前的field路径下元素的完整信息
//handle：数据库句柄
//info：用户定义的用于存储信息的数组
//infoNumber：info的个数
//realNumber：实际查询到的个数
int SDEVSOMEIP_EXPORT getElementInfoInField(ARXMLHANDLE handle,
                                           const c_int8_t* instanceName,
                                           const c_int8_t* fieldName,
                                           ArElementInfo* info,
                                           c_uint32_t infoNumber,
                                           c_uint32_t *realInfoNumber
                                           );
//列出当前的ARGUMENT路径下元素的完整信息
//handle：数据库句柄
//info：用户定义的用于存储信息的数组
//infoNumber：info的个数
//realNumber：实际查询到的个数
int SDEVSOMEIP_EXPORT getElementInfoInMethodArg(ARXMLHANDLE handle,
                                           const c_int8_t* instanceName,
                                           const c_int8_t* methodname,
                                           const c_int8_t* argname,
                                           ArElementInfo* info,
                                           c_uint32_t infoNumber,
                                           c_uint32_t *realInfoNumber
                                           );

//当一个元素类型为VECTOR时，设置VECTOR的大小，多级路径之间用"."连接
//namePath：filed路径，格式：instancename.fieldname.subelementname.subelementname...
//路径中有vector时，须用[n]标识第几个
//只有FieldCategory 为 VECTOR的 才可以设置，路径中如果有数组或者VECTOR,必须使用[n]标识第几个（要设定的除外）
int SDEVSOMEIP_EXPORT setServiceValueVectorSize(ARXMLHANDLE handle,
                                                 const c_int8_t* namePath,
                                                 c_uint32_t  size
                                                 );

int SDEVSOMEIP_EXPORT setElementPhysicalValue(ARXMLHANDLE handle,
                                         const c_int8_t *namePath,
                                         const ElementValue* value);

//获取field中某一个属性的值类型，路径中如果有数组或者VECTOR,必须使用[n]标识第几个
//namePath：filed路径，格式：instancename.fieldname.subelementname.subelementname...
//路径中有vector时，须用[n]标识第几个
//type: 定义在ElementValueType中
int SDEVSOMEIP_EXPORT getElementPhysicalType(ARXMLHANDLE handle,
                                            const c_int8_t* namePath,//每一级间使用.连接
                                            c_uint8_t*  type
                                                      );

//读取数据库field中某一个属性的值，路径中如果有数组或者VECTOR,必须使用[n]标识第几个，
int SDEVSOMEIP_EXPORT getElementPhysicalValue(ARXMLHANDLE handle,
                                               const c_int8_t* namePath,//每一级间使用.连接
                                               ElementValue*  value
                                               );
//根据数据库中定义，生成数据，数据存放在buffer中，如果field下面有VECTOR类型的元素，必须事先设定VECTOR的大小，否则大小为0
int SDEVSOMEIP_EXPORT makeFieldValueDataArrayFromDb(ARXMLHANDLE handle,
                                           const c_int8_t* instanceName,
                                           const c_int8_t* fieldName,
                                           char* buffer,
                                           c_uint32_t bufferSize,
                                           c_uint32_t* realSize
                                           );
//修改一个RAW中一个元素的值，
//namePath：元素路径，格式：instancename.fieldname.subelementname.subelementname...
//路径中有vector时，须用[n]标识第几个，n从0开始
//当根据数据库解析的VECTOR中元素的个数<用户指定的个数时，返回错误。比如其中一级为VECTOR，rawData解析出
//只有3个元素，下标只有0，1，2，但是用户指定[3],会返回超出范围错误
int SDEVSOMEIP_EXPORT setElementValueToRaw(ARXMLHANDLE handle,
                                           const c_int8_t* namePath,//每一级间使用.连接
                                           char* rawData,
                                           c_uint32_t rawDataSize,
                                           ElementValue elementValue
                                           );

//从ElementValue中读取某一个属性的值，路径中如果有数组或者VECTOR,必须使用[n]标识第几个，只能读取叶子节点的值
//namePath：元素路径，格式：instancename.fieldname.subelementname.subelementname...
int SDEVSOMEIP_EXPORT getElementValueFromRaw(ARXMLHANDLE handle,
                                              const c_int8_t* namePath,//每一级间使用.连接
                                              const FieldValue*  fieldValue,//必须为读取到的值
                                              ElementValue* value
                                              );
//更新已经配置的服务的field的值，如果为offer，可能触发notifier，如果为required，可能触发setter
int SDEVSOMEIP_EXPORT modifyFieldValueToNetWork(ARXMLHANDLE handle,
                                                 const c_int8_t* instanceName,
                                                 const c_int8_t* fieldName,
                                                 const FieldValue* value
                                            );
//修改数据库中预定义的field的元素的值
//namePath：多级之间用.连接
//namePath：元素路径，格式：instancename.fieldname.subelementname.subelementname...
int SDEVSOMEIP_EXPORT modifyVectorCppByRawData(ARXMLHANDLE handle,
                                                const c_int8_t* namePath,
                                                const FieldValue*  fieldValue
                                                );
//修改数据库中预定义的field的元素的值根据接收到的rawdatra
int SDEVSOMEIP_EXPORT modifyFieldInfoByRawData(ARXMLHANDLE handle, const c_int8_t *fieldName, char* rawData, c_uint32_t rawDataSize);

int SDEVSOMEIP_EXPORT modifyFieldInfoByRawdataIgnoreVectorSize(ARXMLHANDLE handle, const c_int8_t *fieldName, char *rawdata, c_uint32_t rawdataSize);
//设定Someip RAW数据接收或发送的回调函数
int SDEVSOMEIP_EXPORT setSomeIpRawDataCallback(EthRawDataCallback cb);

//把数据发送到软件界面显示，用于只使用SDK开发但是需要查看数据的情形
int SDEVSOMEIP_EXPORT sendSomeIpDataToDisplay(const EthRawData* data);

//查询服务的状态：订阅状态和被订阅状态
int SDEVSOMEIP_EXPORT getSubscripteState(SubscriptState* OffersState,int* OffersStateNumber,
                                          SubscriptState* requiresState,int* requiresNumber);
//设定一个回调，用于服务的状态改变时，及时收到通知
int SDEVSOMEIP_EXPORT setSubscripteStateCallback(SubscripteStateCallback);

//添加查询当前发现的提供服务和需求服务功能
//查询当前 SD加入了哪些组播组,多个地址之间用“,”分隔
int SDEVSOMEIP_EXPORT getCurrentSdMuticastAddrs(char* addr,uint32_t len);
//SOMEIP-SD加入新组播组
int SDEVSOMEIP_EXPORT sdJoinNewMultiAddr(char* addr);
//查询当前收到了哪些提供服务和需求服务的SOMEIP-SD消息
int SDEVSOMEIP_EXPORT getServicesNotified(ServiceNotify* offerServices,uint32_t* offerNumber,
                                            ServiceNotify* findServices,uint32_t* findNumber);


//interface for C++
int SDEVSOMEIP_EXPORT setServiceFieldValueMethodCallRespCallBackObj(FieldValueMethodCallRespCallbackObj);
int SDEVSOMEIP_EXPORT setServiceMethodCallRunObj(ServiceId serviceId,MethodId methodId,MethodCallRunObj);
//查询当前服务订阅了哪些事件组
int SDEVSOMEIP_EXPORT getEventGroupsSubscripted(ServiceId serviceId,std::vector<EventGroupId>& ret);
int SDEVSOMEIP_EXPORT setSomeIpRawDataCallbackObj(EthRawDataCallbackObj cb);


int SDEVSOMEIP_EXPORT setSubscripteStateCallbackObj(SubscripteStateCallbackObj);
//解析Someip raw数据，结果存在SomeIpRawDataParsed 类里;
class SomeIpRawDataParsed;
using PSomeIpRawDataParsed=std::unique_ptr<SomeIpRawDataParsed>;
using SomeIpRawDataParsedVec=std::vector<PSomeIpRawDataParsed>;
int SDEVSOMEIP_EXPORT parseSomeIpRawData(const c_int8_t* data,c_uint64_t datalen,SomeIpRawDataParsedVec& result);

int rebuildCppStruct(CharVector &rawData, std::shared_ptr<Cpp> cppStruct);
int rebuildCppStructIgnoreVectorSize(CharVector &rawData, std::shared_ptr<Cpp> cppStruct);
#ifdef __cplusplus
} // extern "C"
#endif
#endif // DEBUS_SOMEIP_H
