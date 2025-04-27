#ifndef ARXMLDEFINE_H
#define ARXMLDEFINE_H

#include <string>
#include <vector>
#include <memory>
#include "SomeIpDefine.h"

using namespace std;
//CppImplementationDataType相关
struct Linear {
    double slope; //斜率
    double intercept;
};
enum IntervalType {
    CLOSED = 0, //闭区间
    OPENED =1  //开区间
};
struct LimitValue {
    IntervalType type;  //区间类型
    long long value;   //值
};
struct CompuScale {
    LimitValue LowerLimit;
    LimitValue UpperLimit;
    std::string text;

    //是否在给定的区间内
    bool isValueIn(long long v)
    {
        bool b1, b2;
        if(LowerLimit.type==UpperLimit.type&& v== LowerLimit.value)
            return true;
        if (LowerLimit.type == CLOSED)
            b1 = v >= LowerLimit.value;
        else
            b1 = v >LowerLimit.value;
        if (UpperLimit.type == CLOSED)
            b2= v <= UpperLimit.value;
        else
            b2 = v < UpperLimit.value;

        return b1 && b2;
    }
};
struct TextTable {
    std::vector<CompuScale> compuScales;
    string getTextFromValue(long long v) {
        for(auto& tb: compuScales)
            if(tb.isValueIn(v))
                return tb.text;
        return "";
    }
};
struct Formula {
    std::string formula;
};

enum Category
{
    Linear_Type,    //y=ax+b
    TextTable_Type, //映射为文本
    Identical_Type, //raw和物理值完全相同
    // Formula_Type,   //公式转化
};
// 定义通用 CompuMethod 结构体
struct CompuMethod {
    Category category;
    std::shared_ptr<Linear> linear;
    std::shared_ptr<TextTable> table;
    //std::shared_ptr<Formula> formula;

    string rawToPhyString(long long raw) {
        switch(category)
        {
        case 0:
        {
            return std::to_string(raw);
            break;
        }
        case 1:
        {
            std::vector<CompuScale> compuScales=table->compuScales;
            for(auto& tb: compuScales)
                if(tb.isValueIn(raw))
                    return tb.text;
            return "";
            // return table->getTextFromValue(raw);
            break;
        }
        default:
            return std::to_string(raw);
        }
        return "";
    }
    std::string phyToRawString(string raw)
    {
        switch(category)
        {
        case 0:
        {
            return raw;
            break;
        }
        case 1:
        {
            std::vector<CompuScale> compuScales=table->compuScales;
            for(auto& tb: compuScales)
                if(tb.text==raw)
                {
                    std::string s=std::to_string(tb.LowerLimit.value);
                    return s;
                }
            return "";
            // return table->getTextFromValue(raw);
            break;
        }
        default:
            return raw;
        }
        return "";
    }


};
//定义DataConstrs
struct DataConstrs {
    double lowerLimit;
    double upperLimit;
};
//
struct SwDataDefPropsConditional
{
    // CompuMethod *compuMethod;
    std::shared_ptr<CompuMethod> compuMethod;
    std::shared_ptr<DataConstrs> dataConstrs;
};
struct CppImplementationDataType;
struct CppImplementationDataTypeElement
{
    std::string shortName;
    std::shared_ptr<CppImplementationDataType> cppImplementationDataType;
    //struct CppImplementationDataType *cppImplementationDataType;
};
//定义CppImplementationDataTypes标签结构体，此结构体大量引用自身
//其中SwDataDefPropsConditional是引用的结束标签，它主要是和Computhed和DataConstrs相关
struct CppImplementationDataType
{
    std::string shortName;
    std::string category;
    std::shared_ptr<std::vector<std::shared_ptr< SwDataDefPropsConditional>>> swDataDefPropsConditional;
    std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataTypeElement>>> cppImplementationDataTypeElement;
    //CppImplementationDataType *dataType;
    std::shared_ptr<CppImplementationDataType> dataType;
    // std::vector<CppImplementationDataType*> *cppTemplateArgument;
    std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataType>>>cppTemplateArgument;
    int32_t arraySize;
    int32_t vectorMaxSize;
    char string[255];
    uint32_t stringSize;
};


//定义服务发现过程中Client的时间信息
struct ClientConfig
{
    std::uint16_t initalDelayMaxValue;   //ms
    std::uint16_t initalDelayMinValue;
    std::uint16_t initialRepetitionsBaseDelay;
    std::uint16_t initialRepetitionMax;
    std::uint16_t serviceFindTimeToLive;
};
//定义服务发现过程中Server的时间信息
struct ServerConfig
{
    std::uint16_t initalDelayMaxValue;   //ms
    std::uint16_t initalDelayMinValue;
    std::uint16_t initialRepetitionsBaseDelay;
    std::uint16_t initialRepetitionMax;
    std::uint16_t serviceFindTimeToLive;
    std::uint16_t offerCyclicDelay;
    std::uint16_t requestResponseDelayMax;
    std::uint16_t requestResponseDelayMin;
    std::uint16_t serviceOfferTimeToLive;
};

//接口信息
struct ArgumentDataPrototype
{
    std::string shortName;
    std::shared_ptr<CppImplementationDataType> cppImplementationDataType;
    std::string direction;
};

//服务的Method相关
struct InterfaceMethod
{
    std::string shortName;
    std::shared_ptr<std::vector<std::shared_ptr<ArgumentDataPrototype>>>argumentDataPrototype;
    std::string fireAndForget;
};
//服务的Field相关
struct InterfaceField
{
    std::string shortName;
    std::shared_ptr<CppImplementationDataType> cppImplementationDataType;
    bool hasGetter;
    bool hasSetter;
    bool hasNotifier;
};
struct Getting
{
    std::uint16_t methodId;
    std::string transportProtocol;
};
struct Setting
{
    std::uint16_t methodId;
    std::string transportProtocol;
};
struct Notifier
{
    std::string shortName;
    std::uint16_t eventId;
    std::string transportProtocol;
};
//定义服务信息接口
struct ServiceInterface
{
    std::string shortName;
    std::shared_ptr<std::vector<std::shared_ptr<InterfaceField>>> interfaceField;
    std::shared_ptr<std::vector<std::shared_ptr<InterfaceMethod>>> interfaceMethod;
};
//ServiceInterfaceDeployment接口，主要是对服务的补充信息
struct FieldDeployment
{
    std::shared_ptr<ServiceInterface> serviceInterface;
    //std::uint8_t hasGetSetNotifier;
    std::shared_ptr<Getting> getting;
    std::shared_ptr<Setting> setting;
    std::shared_ptr<Notifier> notifier;
};
//Deployment标签的method的信息
struct MethodDeployment
{
    // const char* shortName;
    std::shared_ptr<ServiceInterface> serviceInterface;
    std::uint16_t methodId;
    std::string transportProtocol;
};
//Deployment标签的EventGroup的信息
struct EventGroup
{
    std::string shortName;
    std::uint16_t eventGroupId;
    std::shared_ptr<std::vector<std::shared_ptr<Notifier>>>notifier;
};
//和ServiceInterface对应是对ServiceInterface信息的补充，
struct ServiceInterfaceDeployment
{
    std::string shortName;
    std::shared_ptr<std::vector<std::shared_ptr<FieldDeployment>>> fieldDeployment;
    std::shared_ptr<std::vector< std::shared_ptr<MethodDeployment>>> methodDeployment;
    std::shared_ptr<std::vector<std::shared_ptr<EventGroup>>>  eventGroup;
    std::uint16_t serviceInterfaceId;
    std::uint16_t majorversion;
    std::uint32_t minorVersion;
    std::shared_ptr<std::vector<std::string>> serviceInstanceNames;

};

//服务实例(client)
struct RequiredServiceInstace
{
    std::string shortName;
    std::shared_ptr<ServiceInterfaceDeployment> serviceInterfaceDeployment;
    std::shared_ptr<ClientConfig> config;
    std::uint32_t requiredMinorVersion;
    std::uint16_t requiredServiceInstanceId;
    std::string protocol;
    std::uint16_t port;

};
//服务实例(server)
struct ProvidedServiceInstace
{
    std::string shortName;
    std::shared_ptr<ServiceInterfaceDeployment> serviceInterfaceDeployment;
    std::shared_ptr<ServerConfig> config;
    std::uint16_t serviceInstanceId;
    std::string protocol;
    std::uint16_t port;

};

//地址信息
struct Endpoint
{
    std::string type; //unicast,multicast;
    std::string ipAddressKeepBehavior;
    std::string address;
    std::string source; //fixed或dhcp
    std::string networkMask;
    std::uint16_t ttl;
    //vlan名称
    std::string vlanName;
    //vlan的ID
    std::uint16_t vlanIdentifier;
};
struct EthernetPhysicalchanael
{
    struct Endpoint endpoint;
    std::uint16_t vlanIdentifier;
};
struct ServiceDiscocery
{
    std::shared_ptr<Endpoint> endpoint;
    std::string serviceDiscoveryPort;
};
struct EthernetCommunicationConnector
{
    std::string shortName;
    std::shared_ptr<Endpoint> endpoint;
};
//主要包含地址信息引用和
struct MachineDesign
{
    std::string shortName;
    std::shared_ptr<std::vector<std::shared_ptr<EthernetCommunicationConnector>>> ethernetCommunicationConnector;
    std::shared_ptr<std::vector<std::shared_ptr<ServiceDiscocery>>> serviceDiscocery;
};
//枚举是RequiredServiceInstace还是ProvidedServiceInstace
enum ServiceInstaceType
{
    RequiredServiceInstace_Type,
    ProvidedServiceInstace_Type
};
//服务实例和EndPoint(地址信息)之间的映射
struct ServiceInstanceToMachineMappings
{
    std::shared_ptr<EthernetCommunicationConnector> ethernetCommunicationConnector;
    std::shared_ptr<ServiceDiscocery> serviceDiscocery;
    ServiceInstaceType serviceInstace;
    std::shared_ptr<RequiredServiceInstace> requiredServiceInstace;
    std::shared_ptr<ProvidedServiceInstace> providedServiceInstace;
    std::string protocol;
    std::uint16_t port;
};
//网络传输相关设置
struct TransformationPropSet
{
    //数据对齐要求
    std::uint8_t alignment;
    //字节序
    std::string byteOrder;
    //s是否使用了旧版本的字符串序列化方式
    bool implementLengthStringSerialization;
    //某个字段是否为动态长度字段
    bool isDynamicLengthFieldSize;
    //会话功能状态
    std::string sessionHandling;
    //数组长度字段的大小
    uint8_t sizeOfArrayLengthField;
    //存储字符串长度的字段
    uint8_t sizeOfStringLengthField;
    //结构体长度的信息
    uint8_t sizeOfStructLengthField;
    //联合体数据长度的字段
    uint8_t sizeOfUnionLengthField;
    //识别联合体当前正在使用的成员类型
    uint8_t sizeOfUnionTypeSelectorField;
    //字节编码
    std::string stringEncoding;
};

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

typedef ByteArray wbByteArray;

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
    Cpp()=default;
    Cpp(const Cpp& other){
        shortName=other.shortName;
        categry=other.categry;
        for(auto& sub:*other.subElements)
        {
            std::shared_ptr<Cpp> ncpp(new Cpp(*sub));
            subElements->emplace_back(ncpp);
        }
        elementTemplate=std::shared_ptr<Cpp>(new Cpp(*other.elementTemplate));
        computhed=other.computhed;
        dataConstrs=other.dataConstrs;
        type=other.type;
        arraySize=other.arraySize;
        vectorMaxSize=other.vectorMaxSize;
        string=other.string;
        currntValue=other.currntValue;
    }
    std::string structEleName;
    std::string shortName;
    FieldCategory categry;
    /// @date: 2025.04.25 change by mahg
    /// @brief:所有子元素存储在subElement，当为Array 或者vector时，有几个元素就有几个SubElement
    std::shared_ptr<std::vector<std::shared_ptr<Cpp>>> subElements;
    std::shared_ptr<Cpp> elementTemplate;//当为 vector类型时，存储元素的模板原型
    // std::shared_ptr<std::vector<std::shared_ptr<SubElement>>> subElement; //存structure的 元素
    std::shared_ptr<CompuMethod>  computhed;
    std::shared_ptr<DataConstrs>  dataConstrs;
    Type  type;
    //array类型长度
    wb_int32_t arraySize; //无用
    //vector类型最大长度
    wb_int32_t vectorMaxSize;
    wb_int32_t vectorSize=0; //无用
    //string类型
    std::string string;
    // uint32_t stringSize;
    double currntValue;//dataConstrs下限

};

struct FieldInfo
{
    wbByteArray makeFieldData()const{
        return  wbByteArray();
    }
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
    const wb_int8_t* shortName;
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
    const wb_int8_t *shortName;
    CppTag* subCpp;
};
struct Computhed
{
    Category category;
};

struct CppTag
{
    const wb_int8_t* shortName;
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
    char* string;
    double currntValue;//dataConstrs下限;
};

struct Field
{
    const wb_int8_t *shortName;
    FieldCategory categry;
    //按照get,set,notifier的顺序排列，0代表没有该函数，1代表有该函数。
    wb_int8_t hasGetSetNotifier;
    Get *getting;
    Set *setting;
    Notified *notifier;
};

struct Argument
{
    const wb_int8_t * shortName;
    FieldCategory categry;
    const wb_int8_t * direction;
};
struct Method
{
    const wb_int8_t * shortName;
    wb_uint8_t  methodId;
    const wb_int8_t * transportProtocol;
    Argument *argumentData;
    wb_uint16_t argumentDataNumber;
    const wb_int8_t * fireAndForget;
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
    const wb_int8_t * shortName;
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
    const wb_int8_t * shortName;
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
    const wb_int8_t * shortName;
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

#define MAX_NAME_LEN 120
struct CppValueTemplateInfo{
    char name[MAX_NAME_LEN];
    FieldCategory categorgy;
};


#endif // ARXMLDEFINE_H
