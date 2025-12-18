#ifndef DEBUS_ETHARXMLDEFINE_H
#define DEBUS_ETHARXMLDEFINE_H

#include <string>
#include <vector>
#include "Debus_SomeIpDefine.h"

//数据类型定义
typedef char c_int8_t;
typedef unsigned char c_uint8_t;
typedef short c_int16_t;
typedef unsigned short c_uint16_t;
typedef int c_int32_t;                 ///< 32-bit integer
typedef unsigned int c_uint32_t;       ///< 32-bit unsigned integer
typedef long long c_int64_t;
typedef unsigned long long c_uint64_t;
typedef float c_float32_t;
typedef void* C_HANDLE;

//计算linear类型值的参数
struct Linear {
    double slope; //斜率
    double intercept;//截距
};
enum IntervalType {
    CLOSED = 0, //闭区间
    OPENED =1  //开区间
};
struct LimitValue {
    IntervalType type;  //区间类型
    long long value;   //值
};

//RAW值到PHY值的转换方式
enum Category
{
    Linear_Type,    //y=ax+b
    TextTable_Type, //映射为文本
    Identical_Type, //raw和物理值完全相同
    // Formula_Type,   //公式转化
};
//定义DataConstrs
struct DataConstrs {
    double lowerLimit;
    double upperLimit;
};

//属性的数据类型：VECTOR，STRUCTURE，ARRAY对应ElementValueType中的E_COMPLEX_TYPE
enum FieldCategory
{
    TYPE_REFERENCE, //字面值
    VECTOR,   //动态数组类型
    STRUCTURE,//结构体
    VALUE,    //单个值
    ARRAY,    //固定大小的数组
    STRING,   //字符串
    NONE //没有或者解析出错
};

//C风格
struct Get
{
    c_uint16_t methodId;
    c_int8_t * transportProtocol;
};
struct Set
{
    c_uint16_t methodId;
    c_int8_t *transportProtocol;
};
struct Notified
{
    const c_int8_t* shortName;
    c_int16_t eventId;
    c_int8_t *transportProtocol;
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
    type_string,

};


struct CompuScaleTag {
    LimitValue LowerLimit;
    LimitValue UpperLimit;
    c_int8_t* text;

    //是否在给定的区间内
    bool isValueIn(long long v)
    {
        bool b1, b2;
        if (LowerLimit.type == CLOSED)
            b1 = v >= LowerLimit.value;
        else
            b1 = v >LowerLimit.value;
        if (UpperLimit.type == OPENED)
            b2= v <= UpperLimit.value;
        else
            b2 = v < UpperLimit.value;

        return b1 && b2;
    }
};
struct TextTableType {
    CompuScaleTag compuScales[120];
    int compuScalesNumber;
    c_int8_t* getTextFromValue(long long v) {
        for(auto& tb: compuScales)
            if(tb.isValueIn(v))
                return tb.text;
        return nullptr;
    }
};


struct CppTag;
struct SubElementTag
{
    const c_int8_t *shortName;
    CppTag* subCpp;
};
struct Computhed
{
    Category category;
};

struct CppTag
{
    const c_int8_t* shortName;
    FieldCategory categry;
    CppTag *temArgument;
    c_uint16_t temArgumentNumber;
    SubElementTag *subElement;
    c_uint16_t subElementNumber;
    struct Computhed *computhed;
    struct DataConstrs* dataConstrs;
    DataType type;
    int arraySize;
    int vectorMaxSize;
    int vectorSize=0;
    char* string;
    double currntValue;//dataConstrs下限;
};

struct Field
{
    const c_int8_t *shortName;
    FieldCategory categry;
    //按照get,set,notifier的顺序排列，0代表没有该函数，1代表有该函数。
    c_int8_t hasGetSetNotifier;
    Get *getting;
    Set *setting;
    Notified *notifier;
};

struct Argument
{
    const c_int8_t * shortName;
    FieldCategory categry;
    const c_int8_t * direction;
};
struct Method
{
    const c_int8_t * shortName;
    c_uint8_t  methodId;
    const c_int8_t * transportProtocol;
    Argument *argumentData;
    c_uint16_t argumentDataNumber;
    const c_int8_t * fireAndForget;
};

//定义服务发现过程中Client的时间信息
struct ClientTimerConfig
{
    c_uint16_t initalDelayMaxValue;   //ms
    c_uint16_t initalDelayMinValue;
    c_uint16_t initialRepetitionsBaseDelay;
    c_uint16_t initialRepetitionMax;
    c_uint16_t serviceFindTimeToLive;
};
//定义服务发现过程中Server的时间信息
struct ServerTimerConfig
{
    c_uint16_t initalDelayMaxValue;   //ms
    c_uint16_t initalDelayMinValue;
    c_uint16_t initialRepetitionsBaseDelay;
    c_uint16_t initialRepetitionMax;
    c_uint16_t serviceFindTimeToLive;
    c_uint16_t offerCyclicDelay;
    c_uint16_t requestResponseDelayMax;
    c_uint16_t requestResponseDelayMin;
    c_uint16_t serviceOfferTimeToLive;
};
//地址信息
struct EndpointInfo
{
    c_int8_t * type; //unicast,multicast;
    c_int8_t * ipAddressKeepBehavior;
    c_int8_t * address;
    c_int8_t * source; //fixed或dhcp
    c_int8_t * networkMask;
    c_uint16_t ttl;
    //vlan名称
    c_int8_t * vlanName;
    //vlan的ID
    c_uint16_t vlanIdentifier;
};

struct SD
{
    EndpointInfo endpoint;//发送SD的目标端点
    c_int8_t * SDPort;    //SD的目标端口
};

//client实例
struct RequiredServiceInstaceInformation
{
    const c_int8_t * shortName;
    ClientTimerConfig config;
    c_uint32_t requiredMinorVersion;
    c_uint16_t requiredServiceInstanceId;
    //实例的协议和端口号
    c_int8_t * protocol;
    c_uint16_t port;
    //unicast的Endpoint
    EndpointInfo  unicastEndpoint;
    //sd相关
    SD sd;
};
//service实例
struct ProvidedServiceInstaceInformation
{
    const c_int8_t * shortName;
    ServerTimerConfig config;
    c_uint16_t serviceInstanceId;
        //实例的协议和端口号
    c_int8_t * protocol;
    c_uint16_t port;
        //unicast的Endpoint
    EndpointInfo unicastEndpoint;
    //sd相关
    SD sd;
};
//Deployment标签的EventGroup的信息
struct EventGroupInfomation
{
    const c_int8_t * shortName;
    c_uint16_t eventGroupId;
    Notified *notifier;
    c_uint16_t notifierNumber;
};
//网络传输相关设置
struct TransformationPropSetInfo
{
    //数据对齐要求
    c_uint8_t alignment;
    //字节序
    c_int8_t * byteOrder;
    //s是否使用了旧版本的字符串序列化方式
    bool implementLengthStringSerialization;
    //某个字段是否为动态长度字段
    bool isDynamicLengthFieldSize;
    //会话功能状态
    c_int8_t * sessionHandling;
    //数组长度字段的大小
    c_uint8_t sizeOfArrayLengthField;
    //存储字符串长度的字段
    c_uint8_t sizeOfStringLengthField;
    //结构体长度的信息
    c_uint8_t sizeOfStructLengthField;
    //联合体数据长度的字段
    c_uint8_t sizeOfUnionLengthField;
    //识别联合体当前正在使用的成员类型
    c_uint8_t sizeOfUnionTypeSelectorField;
    //字节编码
    c_int8_t * stringEncoding;
};
//服务信息
struct InterfaceInfo
{
    c_uint16_t serviceInterfaceId;
        //版本信息
    c_uint16_t interfaceMajorversion;
    c_uint32_t interfaceMinorVersion;
    c_int8_t * shortName;
    //field
    Field *field; //属性
    c_uint16_t fieldNumber;
    //method
    Method* method;//方法
    c_uint16_t methodNumber;
    //事件组
    EventGroupInfomation* eventGroup;//事件组
    c_uint16_t eventGroupNumber;

    RequiredServiceInstaceInformation *requiredServiceInstaceInfo;//顶复服务的实例
    c_uint16_t requiredServiceInstaceInfoNumber;

    ProvidedServiceInstaceInformation *providedServiceInstaceInfo;//提供服务的实例
    c_uint16_t providedServiceInstaceInfoNumber;

    //传输相关设置
    TransformationPropSetInfo transformationPropSet;
};

struct ArElementInfo{
    char parentPath[4096];
    char fullPath[4096];
    ElementValueType valueType;
    bool isLeafNode;//是否为叶子节点，当有vector，且没设置大小时，为false
};


#endif // DEBUS_ETHARXMLDEFINE_H
