#ifndef ETHARXMLGLOBALDEFINE_H
#define ETHARXMLGLOBALDEFINE_H

#include "SDevEthArxmlDefine.h"
#include <variant>

using ValueVariant = std::variant<bool,uint8_t,int8_t,uint16_t,int16_t,uint32_t,int32_t,uint64_t,int64_t,float,double,std::string>;

struct CompuScale {
    LimitValue LowerLimit;
    LimitValue UpperLimit;
    std::string text;

    //是否在给定的区间内
    bool isValueIn(long long v)
    {
        bool b1, b2;
        if((LowerLimit.value == UpperLimit.value) && (LowerLimit.value == v))
            return true;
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
    std::string getTextFromValue(long long v) {
        for(auto& tb: compuScales)
            if(tb.isValueIn(v))
                return tb.text;
        return "";
    }
};


struct Formula {
    std::string formula;
};
// rawvalue与phyvalue相互转换的结构体
struct SomeIPElement
{
    DataType elementType=DataType::type_none;

    SomeIPElement(DataType type,double value)
    {
        elementType=type;
        switch (elementType)
        {
        case type_bool:
        {
            bool tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_uint8_t:
        {
            uint8_t tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_int8_t:
        {
            int8_t tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_uint16_t:
        {
            uint16_t tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_int16_t:
        {
            int16_t tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_uint32_t:
        {
            uint32_t tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_int32_t:
        {
            int32_t tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_uint64_t:
        {
            uint64_t tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_int64_t:
        {
            int64_t tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_float:
        {
            float tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        case type_double:
        {
            double tmpvalue=value;
            setvalue(tmpvalue);
            break;
        }
        default:
            return;
        }
    }

    union
    {   bool boolValue;
        uint8_t uint8Value;
        int8_t int8Value;
        uint16_t uint16Value;
        int16_t int16Value;
        uint32_t uint32Value;
        int32_t int32Value;
        uint64_t uint64Value;
        int64_t int64Value;
        float floatValue;
        double doubleValue;
        char textValue[64];
    }elementValue;

    void setvalue(const ValueVariant& value)
    {
        switch (elementType)
        {
        case type_bool:
            elementValue.boolValue=std::get<bool>(value);
            break;
        case type_uint8_t:
            elementValue.uint8Value=std::get<uint8_t>(value);
            break;
        case type_int8_t:
            elementValue.int8Value=std::get<int8_t>(value);
            break;
        case type_uint16_t:
            elementValue.uint16Value=std::get<uint16_t>(value);
            break;
        case type_int16_t:
            elementValue.int16Value=std::get<int16_t>(value);
            break;
        case type_uint32_t:
            elementValue.uint32Value=std::get<uint32_t>(value);
            break;
        case type_int32_t:
            elementValue.int32Value=std::get<int32_t>(value);
            break;
        case type_uint64_t:
            elementValue.uint64Value=std::get<uint64_t>(value);
            break;
        case type_int64_t:
            elementValue.int64Value=std::get<int64_t>(value);
            break;
        case type_float:
            elementValue.floatValue=std::get<float>(value);
            break;
        case type_double:
            elementValue.doubleValue=std::get<double>(value);
            break;
        default:
            return;
        }
    }

    ValueVariant getValue() const
    {
        switch (elementType)
        {
        case type_bool:
            return elementValue.boolValue;
        case type_uint8_t:
            return elementValue.uint8Value;
        case type_int8_t:
            return elementValue.int8Value;
        case type_uint16_t:
            return elementValue.uint16Value;
        case type_int16_t:
            return elementValue.int16Value;
        case type_uint32_t:
            return elementValue.uint32Value;
        case type_int32_t:
            return elementValue.int32Value;
        case type_uint64_t:
            return elementValue.uint64Value;
        case type_int64_t:
            return elementValue.int64Value;
        case type_float:
            return elementValue.floatValue;
        case type_double:
            return elementValue.doubleValue;
        default:
            return 0;
        }
    }

};

// 定义通用 CompuMethod 结构体
struct CompuMethod {
    Category category;
    std::shared_ptr<Linear> linear;
    std::shared_ptr<TextTable> table;

    void convertRawToPhysical(SomeIPElement &data)
    {
        if(category!=Linear_Type)
            return;
        switch (data.getValue().index())
        {
        case 0:
        {
            bool value=std::get<bool>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 1:
        {
            uint8_t value=std::get<uint8_t>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 2:
        {
            int8_t value=std::get<int8_t>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 3:
        {
            uint16_t value=std::get<uint16_t>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 4:
        {
            int16_t value=std::get<int16_t>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 5:
        {
            uint32_t value=std::get<uint32_t>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 6:
        {
            int32_t value=std::get<int32_t>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 7:
        {
            uint64_t value=std::get<uint64_t>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 8:
        {
            int64_t value=std::get<int64_t>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 9:
        {
            float value=std::get<float>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        case 10:
        {
            double value=std::get<double>(data.getValue());
            value=linear->slope*value+linear->intercept;
            data.setvalue(value);
            break;
        }
        default:
            return;
        }
    }

    void convertPhysicalToRaw(SomeIPElement &data)
    {
        if(category!=Linear_Type)
            return;
        switch (data.getValue().index())
        {
        case 0:
        {
            bool value=std::get<bool>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 1:
        {
            uint8_t value=std::get<uint8_t>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 2:
        {
            int8_t value=std::get<int8_t>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 3:
        {
            uint16_t value=std::get<uint16_t>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 4:
        {
            int16_t value=std::get<int16_t>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 5:
        {
            uint32_t value=std::get<uint32_t>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 6:
        {
            int32_t value=std::get<int32_t>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 7:
        {
            uint64_t value=std::get<uint64_t>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 8:
        {
            int64_t value=std::get<int64_t>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 9:
        {
            float value=std::get<float>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        case 10:
        {
            double value=std::get<double>(data.getValue());
            value=(value-linear->intercept)/linear->slope;
            data.setvalue(value);
            break;
        }
        default:
            return;
        }
    }

    std::string getTextableText(long long raw)
    {
        if(category!=TextTable_Type)
            return "";
        std::vector<CompuScale> compuScales=table->compuScales;
        for(auto& tb: compuScales)
            if(tb.isValueIn(raw))
                return tb.text;
        return "";
    }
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
    std::shared_ptr<std::vector<std::string>> requiredInstanceNames;
    std::shared_ptr<std::vector<std::string>> providedInstanceNames;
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

class Cpp;
struct FieldInfo
{
    ByteArray makeFieldData()const{
        return  ByteArray();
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

#endif // ETHARXMLGLOBALDEFINE_H
