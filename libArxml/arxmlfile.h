#ifndef ARXMLFILE_H
#define ARXMLFILE_H
#include "arxmldefine.h"
#include "libArxml_global.h"

//函数返回码
// 0:正常
// 1:未找到信息
// 2:空指针异常
// 3：解析出错

//数据类型定义
typedef char wb_int8_t;
typedef unsigned char wb_uint8_t;
typedef short wb_int16_t;
typedef unsigned short wb_uint16_t;
typedef int wb_int32_t;                 ///< 32-bit integer
typedef unsigned int wb_uint32_t;       ///< 32-bit unsigned integer
typedef long long wb_int64_t;
typedef unsigned long long wb_uint64_t;
typedef float wb_float32_t;
typedef void* WB_HANDLE;

typedef std::vector<wb_uint8_t> wbByteArray;
class  LibArxml;

class LIBARXML_EXPORT ArxmlFile
{
public:
    ArxmlFile(const char * filePath);
    LibArxml* getArxml()const;
    int parse();
    //获取服务的所有名称
    int getAllServiceInterfaceNames(std::vector<std::string> &serviceInterfaceNames);
    //获取所有client服务实例的名称
    int getAllRequiredServiceInstaceNames(std::vector<std::string> &requiredServiceInstanceNames);
    //获取所有server服务实例名称
    int getAllProvidedServiceInstaceNames(std::vector<std::string> &providedServiceInstanceNames);
    //通过服务名称获取服务的client实例
    int getServiceRequiredInstance(const wb_int8_t * interfaceName,std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> &requiredServiceInstaces);
    //通过服务名称获取服务的server实例
    int getServiceProvidedInstance(const wb_int8_t * interfaceName,std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> &providedServiceInstaces);
    //通过服务名称获取服务的Endpoint信息
    //int getServiceInterfaceEndpoint(const wb_int8_t * interfaceName,std::shared_ptr<Endpoint> &endpoint);
    //通过服务名称获取传输设置信息
    int getServiceInterfaceTransformationProset(const wb_int8_t * interfaceName, std::shared_ptr<TransformationPropSet> &transformationPropSet);
    //通过服务名称获取EventGroup
    int getServiceInterfaceEventGroup(const wb_int8_t * interfaceName,std::vector< std::shared_ptr<EventGroup>> &eventGroup);
    //通过服务名称获取Field
    int getServiceInterfaceFiled(const wb_int8_t * interfaceName, std::vector<std::shared_ptr<FieldInfo>> &interfaceFiled);
    //通过服务名称获取InterfaceMethod
    int getServiceInterfaceMethod(const wb_int8_t * interfaceName, std::vector<std::shared_ptr<MethodInfo>> &interfaceMethod);
    //通过服务名称获取CppImplementationDataTypes
    int getCppStruct(const wb_int8_t * fieldName,std::shared_ptr<Cpp> &cpp);
    //通过服务名称获取服务的所有信息
    int getServiceInterfaceInformation(const wb_int8_t * interfaceName,std::shared_ptr<InterfaceInformation> &interfaceInfo);
    //通过Field名称获取FieldInfo
    int getFieldInfoByName(const wb_int8_t * fieldName,std::shared_ptr<FieldInfo> &fieldInfo);
    //通过method名称获取MethodInfo
    int getMethodInfoByName(const wb_int8_t * methodName,std::shared_ptr<MethodInfo> &methodInfo);
    //通过ServiceInstance获取服务
    int getServiceInterfacebyServiceIntanceName(const wb_int8_t * instanceName,std::shared_ptr<InterfaceInformation> &interfaceInfo);
    //通过服务实例判断服务实例是provided还是required,参数isRequired为true就是Required类型，反之为Provided
    int getServiceInstanceType(const wb_int8_t * instanceName,bool &isRequired);
    //通过eventGroup名称查找eventGroup
    int getEventGroupByName(const wb_int8_t * eventGroupName,std::shared_ptr<EventGroup> &eventGroup);
    //通过RequiredInstance名字获取RequiredInstance
    int getRequiredInstanceByRequiredInstance(const wb_int8_t * serviceInstanceName,std::shared_ptr<RequiredServiceInstaceInfo> &requiredServiceInstaces);
    //通过RequiredInstance名字获取RequiredInstance
    int getProvidedInstanceByProvidedInstance(const wb_int8_t * serviceInstanceName,std::shared_ptr<ProvidedServiceInstaceInfo> &providedServiceInstaces);

private:
    unique_ptr<LibArxml> libArxml=nullptr;
};

typedef std::shared_ptr<ArxmlFile> PArxmlFile;

//extern PArxmlFile arxmlFile;
//}
#endif // ARXMLFILE_H
