#ifndef LIBARXML_H
#define LIBARXML_H
#include "arxmlparse.h"

#include "libArxml_global.h"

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

enum Type
{
    none_type,//没有或者解析出错
    bool_type,
    uint8_t_type,
    int8_t_type,
    uint16_t_type,
    int16_t_type,
    uint32_t_type,
    int32_t_type,
    uint64_t_type,
    int64_t_type,
    float_type,
    string_type,
    double_type ,
};
enum FieldCategory
{
    TYPE_REFERENCE,
    VECTOR,
    STRUCTURE,
    VALUE,
    ARRAY,
    STRING,
    NONE //没有或者解析出错
};

//struct Cpp
//{
//    const wb_int8_t * shortName;
//    FieldCategory categry;
//    std::shared_ptr<std::vector<std::shared_ptr<Cpp>>>subField;
//    std::shared_ptr<CompuMethod>  computhed;
//    std::shared_ptr<DataConstrs>  dataConstrs;
//    Type  type;
//    std::shared_ptr<std::vector<const wb_int8_t *>> avaliable;
//};
struct Cpp;
struct SubElement
{
    std::string shortName;
    std::shared_ptr<Cpp> subCpp;
};

struct Cpp
{
    const wb_int8_t * shortName;
    FieldCategory categry;
    std::shared_ptr<std::vector<std::shared_ptr<Cpp>>> temArgument;
    std::shared_ptr<std::vector<std::shared_ptr<SubElement>>> subElement;
    std::shared_ptr<CompuMethod>  computhed;
    std::shared_ptr<DataConstrs>  dataConstrs;
    Type  type;
    //array类型长度
    wb_int32_t arraySize;
    //vector类型最大长度
    wb_int32_t vectorMaxSize;
    wb_int32_t vectorSize=0;
    //string类型
    std::string string;
   // uint32_t stringSize;
    double currntValue;//dataConstrs下限
};

struct FieldInfo
{
    std::string shortName;
    std::shared_ptr<Cpp> Cpp;
    //按照get,set,notifier的顺序排列，0代表没有该函数，1代表有该函数。
    uint8_t hasGetSetNotifier;
    std::shared_ptr<Getting> getting;
    std::shared_ptr<Setting> setting;
    std::shared_ptr<Notifier> notifier;
};
struct ArgumentData
{
    std::string shortName;
    std::shared_ptr<Cpp> cpp;
    std::string direction;
};
struct MethodInfo
{
    std::string shortName;
    std::uint8_t methodId;
    std::string transportProtocol;
    std::shared_ptr<std::vector<std::shared_ptr<ArgumentData>>>ArgumentData;
    std::string fireAndForget;
};
//client实例
struct RequiredServiceInstaceInfo
{
    std::string shortName;
    //std::shared_ptr<ServiceInterfaceDeployment> serviceInterfaceDeployment;
    std::shared_ptr<ClientConfig> config;
    std::uint32_t requiredMinorVersion;
    std::uint16_t requiredServiceInstanceId;
    //实例的协议和端口号
    std::string protocol;
    std::uint16_t port;
    //unicast的Endpoint
    std::shared_ptr<Endpoint> unicastEndpoint;
    //sd相关
    std::shared_ptr<ServiceDiscocery> sd;
};
//service实例
struct ProvidedServiceInstaceInfo
{
    std::string shortName;
    //std::shared_ptr<ServiceInterfaceDeployment> serviceInterfaceDeployment;
    std::shared_ptr<ServerConfig> config;
    std::uint16_t serviceInstanceId;
     //实例的协议和端口号
    std::string protocol;
    std::uint16_t port;
     //unicast的Endpoint
    std::shared_ptr<Endpoint> unicastEndpoint;
    //sd相关
    std::shared_ptr<ServiceDiscocery> sd;
};

//服务信息
struct InterfaceInformation
{
   std::uint16_t serviceInterfaceId;

   std::string shortName;
   //field
   std::shared_ptr<std::vector<std::shared_ptr<FieldInfo>>> field;
   //method
   std::shared_ptr<std::vector<std::shared_ptr<MethodInfo>>> method;
   //事件组
   std::shared_ptr<std::vector< std::shared_ptr<EventGroup>>>eventGroup;

   std::shared_ptr<std::vector<std::shared_ptr<RequiredServiceInstaceInfo>>> requiredServiceInstaceInfo;
   std::shared_ptr<std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>>> providedServiceInstaceInfo;

   //传输相关设置
   std::shared_ptr<TransformationPropSet> transformationPropSet;
   //版本信息
   std::uint16_t interfaceMajorversion;
   std::uint32_t interfaceMinorVersion;
};

class LIBARXML_EXPORT LibArxml :public ArxmlParse
{
private:

    //通过serviceInstance名称找到对应的Machine相应的endpoint(地址信息)
    std::shared_ptr<Endpoint> serviceInstanceNameToEndpint(std::string serviceInstanceName);
    std::shared_ptr<ServiceDiscocery> serviceInstanceNameToSd(std::string serviceInstanceName);

    //服务的信息
    //std::shared_ptr<std::vector<std::shared_ptr<RequiredServiceInstaceInfo>>> requiredServiceInstaceInfo;
    //std::shared_ptr<std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>>> providedServiceInstaceInfo;

    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> interfaceInformationMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInfo>>> providedServiceInstaceInfoMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInfo>>> requiredServiceInstaceInfoMap;
    //std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<FieldInfo>>> fieldInfoMap;
    //std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<MethodInfo>>> methodInfoMap;

public:
    LibArxml();
    ~LibArxml();
    //构造函数传入文件路径
    LibArxml(const char* filePath );
    //初始化解析所有标签
    int init();
    //获取服务的有关的所有信息
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> getInterfaceInformation();

    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInfo>>> getProvidedServiceInstaceInfoMap();

    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInfo>>> getRequiredServiceInstaceInfoMap();
    //解析服务有关的所有信息
    int makeInterfaceInformation(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> interfaceInformationMap);
    //获取所有RequiredServiceInstace名称
    int findRequiredServiceInstaceNames(std::shared_ptr<std::vector<std::string>>requiredServiceInstaceNames);
    //获取所有ProvidedServiceInstace名称
    int findProvidedServiceInstaceNames(std::shared_ptr<std::vector<std::string>>providedServiceInstaceNames);
    //获取服务的所有名称
    int getAllServiceInterfaceNames(std::shared_ptr<std::vector<std::string >> allServiceInterfaceNames);
    //通过服务名称获取服务所有信息
    std::shared_ptr<InterfaceInformation> getInterfaceInformationByName(std::string name);
    //通过服务接口名称找到对应的InterfaceDeployment
    std::shared_ptr<ServiceInterfaceDeployment> serviceInterfaceToInterfaceDeployment(std::string shortName);
    std::shared_ptr<ServiceInterface>  interfaceDeploymentToserviceInterface(std::string shortName);

    int makeCppStruct(std::shared_ptr<Cpp> cpp,std::shared_ptr<CppImplementationDataType> cppImplementationDataType);
    //获取CPP结构体
    int getCppStruct(const wb_int8_t * fieldName,std::shared_ptr<Cpp> cpp);

    int getMethodStruct(const wb_int8_t * fieldName, std::shared_ptr<std::vector<std::shared_ptr<FieldInfo>>> field);

   // int getRequiredServiceInstaceInfo(const wb_int8_t * fieldName)


};

#endif // LIBARXML_H
