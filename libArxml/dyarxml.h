#ifndef DYARXML_H
#define DYARXML_H
#include "libArxml_global.h"
#include "stdio.h"
#include "libarxml.h"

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

<<<<<<< HEAD
/*
=======
>>>>>>> 3ba5a741106d507aa0c51ae8eb4453badcaf8348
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

struct CppTag
{
    wb_int8_t* shortName;
    FieldType categry;
    CppTag *temArgument;
    wb_uint16_t temArgumentNumber;
    SubElementTag *subElement;
    wb_uint16_t subElementNumber;
    struct Computhed *computhed;
    struct DataConstrs* dataConstrs;
    DataType type;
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
    wb_int8_t * methodId;
    wb_int8_t * transportProtocol;
    Argument argumentData;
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
struct EventGroupInfo
{
    wb_int8_t * shortName;
    wb_uint16_t eventGroupId;
    Notified notifier;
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
   EventGroupInfo* eventGroup;
   wb_uint16_t eventGroupNumber;

   RequiredServiceInstaceInformation *requiredServiceInstaceInfo;
   wb_uint16_t requiredServiceInstaceInfoNumber;

   ProvidedServiceInstaceInformation *providedServiceInstaceInfo;
   wb_uint16_t providedServiceInstaceInfoNumber;

   //传输相关设置
<<<<<<< HEAD
   TransformationPropSetInfo transformationPropSet;
=======
   TransformationPropSetInfo *transformationPropSet;

};
>>>>>>> 3ba5a741106d507aa0c51ae8eb4453badcaf8348

};
*/
#define SIGNAME_LEN      120
#define SHORTNAME_LEN    120;

#ifdef __cplusplus
extern "C" {
#endif
typedef void* HANDLE;

int LIBARXML_EXPORT creatArxmlParser(HANDLE *handle,wb_int8_t * filePath);

int LIBARXML_EXPORT removeArxmlParser(HANDLE handle);

int LIBARXML_EXPORT destroyArxmlParser(HANDLE handle);

int LIBARXML_EXPORT arxmlInit(HANDLE handle);

int LIBARXML_EXPORT getAllServiceInterfaceNames(HANDLE handle,wb_int8_t* msgsName, wb_uint16_t length);

int LIBARXML_EXPORT getAllRequiredServiceInstaceNames(HANDLE handle,wb_int8_t* msgsName,wb_uint16_t length);

int LIBARXML_EXPORT getAllProvidedServiceInstaceNames(HANDLE handle,wb_int8_t* msgsName,wb_uint16_t length);

//通过服务名称获取服务的所有信息
int LIBARXML_EXPORT getServiceInterfaceInformation(HANDLE handle,const wb_int8_t * interfaceName,InterfaceInfo *interfaceInfo);

//通过服务名称获取服务的client实例
int LIBARXML_EXPORT getServiceRequiredInstance(HANDLE handle ,const wb_int8_t * interfaceName,RequiredServiceInstaceInformation requiredServiceInstaces[],wb_uint16_t *Number);

//通过服务名称获取服务的server实例
int LIBARXML_EXPORT getServiceProvidedInstance(HANDLE handle,const wb_int8_t * interfaceName,ProvidedServiceInstaceInformation providedServiceInstaces[],wb_uint16_t Number);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // DYARXML_H
