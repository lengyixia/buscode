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

//C风格
struct Get
{
    wb_uint16_t methodId;
    wb_int8_t * transportProtocol;
};
struct Set
{
    wb_uint16_t methodId;
    wb_int8_t *transportProtocol;
};
struct Notified
{
    wb_int8_t* shortName;
    wb_int16_t eventId;
    wb_int8_t *transportProtocol;
};
enum DataType
{
    type_none,//没有或者解析出错
    type_bool,
    type_uint8_t,
    type_int8_t,
    type_uint16_t,
    type_int16_t,
    type_uint32_t,
    type_int32_t,
    type_uint64_t,
    type_int64_t,
    type_float,
    type_double,
};
enum FieldType
{
    Type_TYPE_REFERENCE,
    Type_VECTOR,
    Type_STRUCTURE,
    Type_VALUE,
    Type_ARRAY,
    Type_NONE //没有或者解析出错
};
struct LinearStruct {
    double slope; //斜率
    double intercept;
};
enum Interval{
    CLOSED_Type = 0, //闭区间
    OPENED_Type =1  //开区间
};
struct Limit {
    Interval type;  //区间类型
    long long value;   //值
};
struct CompuScaleTag {
    Limit LowerLimit;
    Limit UpperLimit;
    wb_int8_t* text;

    //是否在给定的区间内
    bool isValueIn(long long v)
    {
        bool b1, b2;
        if (LowerLimit.type == CLOSED_Type)
            b1 = v >= LowerLimit.value;
        else
            b1 = v >LowerLimit.value;
        if (UpperLimit.type == CLOSED_Type)
            b2= v <= UpperLimit.value;
        else
            b2 = v < UpperLimit.value;

        return b1 && b2;
    }
};
struct TextTableType {
    CompuScaleTag compuScales[120];
    int compuScalesNumber;
    wb_int8_t* getTextFromValue(long long v) {
        for(auto& tb: compuScales)
            if(tb.isValueIn(v))
                return tb.text;
        return nullptr;
    }
};

enum CategoryType
{
    Type_Linear,    //y=ax+b
    Type_TextTable, //映射为文本
    Type_Identical, //raw和物理值完全相同
   // Formula_Type,   //公式转化
};

//定义DataConstrs
struct DataConstrsTag {
    double lowerLimit;
    double upperLimit;
};

struct CppTag;
struct SubElementTag
{
    wb_int8_t *shortName;
    CppTag* subCpp;
};
struct Computhed
{
    Category category;
};

struct CppTag
{
    wb_int8_t* shortName;
    FieldCategory categry;
    CppTag *temArgument;
    wb_uint16_t temArgumentNumber;
    SubElementTag *subElement;
    wb_uint16_t subElementNumber;
    struct Computhed *computhed;
    struct DataConstrs* dataConstrs;
    Type type;
    int arraySize;
    int vectorMaxSize;
    int vectorSize=0;
    char string[255];
    unsigned int stringSize;
    double currntValue;//dataConstrs下限;
};

struct Field
{
    wb_int8_t *shortName;
    CppTag* cpp;
    //按照get,set,notifier的顺序排列，0代表没有该函数，1代表有该函数。
    wb_int8_t hasGetSetNotifier;
    Get *getting;
    Set *setting;
    Notified *notifier;
};

struct Argument
{
    wb_int8_t * shortName;
    CppTag* cpp;
    wb_int8_t * direction;
};
struct Method
{
    wb_int8_t * shortName;
    wb_uint8_t  methodId;
    wb_int8_t * transportProtocol;
    Argument *argumentData;
    wb_uint16_t argumentDataNumber;
    wb_int8_t * fireAndForget;
};

//定义服务发现过程中Client的时间信息
struct ClientTimerConfig
{
     wb_uint16_t initalDelayMaxValue;   //ms
     wb_uint16_t initalDelayMinValue;
     wb_uint16_t initialRepetitionsBaseDelay;
     wb_uint16_t initialRepetitionMax;
     wb_uint16_t serviceFindTimeToLive;
};
//定义服务发现过程中Server的时间信息
struct ServerTimerConfig
{
     wb_uint16_t initalDelayMaxValue;   //ms
     wb_uint16_t initalDelayMinValue;
     wb_uint16_t initialRepetitionsBaseDelay;
     wb_uint16_t initialRepetitionMax;
     wb_uint16_t serviceFindTimeToLive;
     wb_uint16_t offerCyclicDelay;
     wb_uint16_t requestResponseDelayMax;
     wb_uint16_t requestResponseDelayMin;
     wb_uint16_t serviceOfferTimeToLive;
};
//地址信息
struct EndpointInfo
{
    wb_int8_t * type; //unicast,multicast;
    wb_int8_t * ipAddressKeepBehavior;
    wb_int8_t * address;
    wb_int8_t * source; //fixed或dhcp
    wb_int8_t * networkMask;
    wb_uint16_t ttl;
    //vlan名称
    wb_int8_t * vlanName;
    //vlan的ID
    wb_uint16_t vlanIdentifier;
};

struct SD
{
    EndpointInfo endpoint;
    wb_int8_t * SDPort;
};

//client实例
struct RequiredServiceInstaceInformation
{
    wb_int8_t * shortName;
    ClientTimerConfig config;
    wb_uint32_t requiredMinorVersion;
    wb_uint16_t requiredServiceInstanceId;
    //实例的协议和端口号
    wb_int8_t * protocol;
    wb_uint16_t port;
    //unicast的Endpoint
    EndpointInfo  unicastEndpoint;
    //sd相关
    SD sd;
};
//service实例
struct ProvidedServiceInstaceInformation
{
    wb_int8_t * shortName;
    ServerTimerConfig config;
    wb_uint16_t serviceInstanceId;
     //实例的协议和端口号
    wb_int8_t * protocol;
    wb_uint16_t port;
     //unicast的Endpoint
    EndpointInfo unicastEndpoint;
    //sd相关
    SD sd;
};
//Deployment标签的EventGroup的信息
struct EventGroupInfomation
{
    wb_int8_t * shortName;
    wb_uint16_t eventGroupId;
    Notified *notifier;
    wb_uint16_t notifierNumber;
};
//网络传输相关设置
struct TransformationPropSetInfo
{
    //数据对齐要求
    wb_uint8_t alignment;
    //字节序
    wb_int8_t * byteOrder;
    //s是否使用了旧版本的字符串序列化方式
    bool implementLengthStringSerialization;
    //某个字段是否为动态长度字段
    bool isDynamicLengthFieldSize;
    //会话功能状态
    wb_int8_t * sessionHandling;
    //数组长度字段的大小
    wb_uint8_t sizeOfArrayLengthField;
    //存储字符串长度的字段
    wb_uint8_t sizeOfStringLengthField;
    //结构体长度的信息
    wb_uint8_t sizeOfStructLengthField;
    //联合体数据长度的字段
    wb_uint8_t sizeOfUnionLengthField;
    //识别联合体当前正在使用的成员类型
    wb_uint8_t sizeOfUnionTypeSelectorField;
    //字节编码
    wb_int8_t * stringEncoding;
};
//服务信息
struct InterfaceInfo
{
   wb_uint16_t serviceInterfaceId;
    //版本信息
   wb_uint16_t interfaceMajorversion;
   wb_uint32_t interfaceMinorVersion;
   wb_int8_t * shortName;
   //field
   Field *field;
   wb_uint16_t fieldNumber;
   //method
   Method* method;
   wb_uint16_t methodNumber;
   //事件组
   EventGroupInfomation* eventGroup;
   wb_uint16_t eventGroupNumber;

   RequiredServiceInstaceInformation *requiredServiceInstaceInfo;
   wb_uint16_t requiredServiceInstaceInfoNumber;

   ProvidedServiceInstaceInformation *providedServiceInstaceInfo;
   wb_uint16_t providedServiceInstaceInfoNumber;

   //传输相关设置
   TransformationPropSetInfo transformationPropSet;

};

class LIBARXML_EXPORT LibArxml :public ArxmlParse
{
private:

    //通过serviceInstance名称找到对应的Machine相应的endpoint(地址信息)
    std::shared_ptr<Endpoint> serviceInstanceNameToEndpint(std::string serviceInstanceName);
    std::shared_ptr<ServiceDiscocery> serviceInstanceNameToSd(std::string serviceInstanceName);

    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> interfaceInformationMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInfo>>> providedServiceInstaceInfoMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInfo>>> requiredServiceInstaceInfoMap;
   // std::shared_ptr<RequiredServiceInstaceInformation[]>(new RequiredServiceInstaceInformation[len6]);
   // std::shared_ptr<RequiredServiceInstaceInformation []> pt =std::shared_ptr<RequiredServiceInstaceInformation[]>(new RequiredServiceInstaceInformation[len6]);
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInformation []>>> providedServiceInstaceInformationMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInformation []>>> requiredServiceInstaceInformationMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Field []>>> fieldMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Get>>> getMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Set>>> setMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Notified>>> notifiedMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr< Method []>>> methodMap;//EventGroupInfo
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<EventGroupInfomation []>>> eventGroupMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<CppTag>>> cppTagMap;
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Argument[]>>> argumentMap;
    //std::shared_ptr<Notified []> pt5 =std::shared_ptr<Notified[]>(new Notified[len5]);
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Notified[]>>> notifiedListMap;
   // std::shared_ptr<Argument[]> argumentMap;



public:

    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Field []>>> GetFieldMap();
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Get>>> getGetMap();
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Set>>> getSetMap();
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Notified>>> getNotifiedMap();
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Method []>>> getMethodMap();//EventGroupInfo
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<EventGroupInfomation []>>> getEventGroupMap();
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<CppTag>>> getCppTagMap();
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Argument[]>>> getArgumentMap();
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Notified[]>>> getNotifiedListMap();
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInformation []>>> GetProvidedServiceInstaceInformation();
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInformation []>>> GetRuiredServiceInstaceInformationMap();
   // std::shared_ptr<Argument[]> argumentMap;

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

    int makefieldMap();





};

#endif // LIBARXML_H
