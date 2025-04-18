#ifndef ARXMLPARSE_H
#define ARXMLPARSE_H

//#include "arxmlfile.h"

#include <queue>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <memory>

#include<iostream>
#include<vector>
#include <map>
#include "libArxml_global.h"
#include <libxml/tree.h>
#include <libxml/xpath.h>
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
         char c [8];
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


 class LIBARXML_EXPORT ArxmlParse
{
private:
    //xml解析库用的变量
    xmlDoc* doc;
    xmlXPathContext* xpathCtx;
    //将解析的所有信息都放入了map集合中，外部通过相应的get和set函数获取和设置
    std::shared_ptr<std::unordered_map<std::string,  std::shared_ptr<InterfaceField>>> interfaceFieldMap;
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ArgumentDataPrototype>>> interfaceMethodArgumentMap;
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<DataConstrs>>> dataConstrsMap;
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CompuMethod>>> compuMethodMap;
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataTypeMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterface>>> serviceInterfaceMap;
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterfaceDeployment>>> serviceInterfaceDeploymentMap;
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ClientConfig>>> clientfigMap;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr< ServerConfig>>> serverfigMap;
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<MachineDesign>>> machineMap;
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Endpoint>>> endpointMap;
    std::shared_ptr<std::unordered_map <std::string,std::shared_ptr< RequiredServiceInstace >>> requiredServiceInstaceMap;
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ProvidedServiceInstace >>> providedServiceInstaceMap;
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<EthernetCommunicationConnector>>> ethernetCommunicationConnectorMap;
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>> mapping ;
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<TransformationPropSet>>> transformationPropSet;
    std::shared_ptr<std::unordered_map <std::string,std::shared_ptr< Notifier>>> notifierMap;
    //std::shared_ptr<std::unordered_map <std::string,std::shared_ptr< InterfaceField>>> interfaceFieldMap;

    //字符串分割处理函数 InterfaceField
    std::vector<std::string>splitString(std::string str, std::string delimiter);
    //处理computedTextTable信息
    int computhedTextTable(xmlNode* node, std::shared_ptr<TextTable> textTable);
    //CppImplementationDataTypes标签中的CPP-IMPLEMENTATION-DATA-TYPE-ELEMENT标签解析函数
    int cppImplementationDataTypeElementTypeStruct(xmlNode * node,std::shared_ptr<CppImplementationDataType> cppImplementtationDataType,std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataType);
    //CppImplementationDataTypes标签中的CPP-TEMPLATE-ARGUMENT标签解析函数
    int cppImplementationCppTemplateArgument(xmlNode *xnode,std::shared_ptr<CppImplementationDataType> cpp, std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataTypeMap);
    //CppImplementationDataTypes标签中的DataType标签处理函数
    int stdCppImplementationDataType(xmlNode *xnode,std::shared_ptr<CppImplementationDataType> cpp, std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataTypeMap);
    //CppImplementationDataTypes标签中的SW-DATA-DEF-PROPS-CONDITIONAL标签
    int cppImplementationDataTypeElementTypeReference(std::shared_ptr<CppImplementationDataType> cpp);
    //CppImplementationDataTypes标签的子标签STD-CPP-IMPLEMENTATION-DATA-TYPE
    int stdCppImplementationDataTypeElementType(xmlNode* node, std::shared_ptr<CppImplementationDataType> cpp, std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> CppImplementationDataType);
    //ServiceInterfaceDeployments标签中的fieldDeployment处理解析
    int fieldDeployment(xmlNode* xnode, std::shared_ptr<std::vector<std::shared_ptr<FieldDeployment>>> feilsDeployment);
    //ServiceInterfaceDeployments标签中的methodDeployment处理解析
    int methodDeployment(xmlNode* xnode, std::shared_ptr<std::vector<std::shared_ptr<MethodDeployment>>> methodDeployment);
    //ServiceInterfaceDeployments标签中的eventGroupDeployment处理解析
    int eventGroupDeployment(xmlNode* xnode, std::shared_ptr<std::vector<std::shared_ptr<EventGroup>>> eventGroup);
    //ServiceInterfaceb标签中的fieldInterface
    int fieldInterface(xmlNode* xnode, std::shared_ptr<std::vector<std::shared_ptr<InterfaceField>>>interfaceField);
    //ServiceInterfaceb标签中的methodInterface
    int methodInterface(xmlNode* xnode, std::shared_ptr<std::vector<std::shared_ptr<InterfaceMethod>>> interfaceMethod);
    //ServiceInterfaceb标签中的methodInterface中的argument标签
    int methodInterfaceArgument(xmlNode* xnode, std::shared_ptr<std::vector<std::shared_ptr< ArgumentDataPrototype>>>argumentDataPrototype);
    //获取文件的命名空间
    std::string getFileXmlns(xmlNodePtr root);
public:
    ArxmlParse();
    //构造函数传入文件路径
    ArxmlParse(const char* filePath);
    ~ArxmlParse();
    //解析文件，会调用所有的解析函数
    int init();


    //以下的get和set函数全是成员变量的对外访问接口，私有成员外部通过get函数获取，通过set函数设置
    void setInterfaceFieldMap(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceField>>> interfaceFieldMap);
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceField>>> getInterfaceFieldMap();
    void setInterfaceMethodArgumentMap (std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ArgumentDataPrototype>>> interfaceMethodArgumentMap);
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ArgumentDataPrototype>>> getInterfaceMethodArgumentMap();
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<DataConstrs>>> getDataConstrsMap();
    void setDataConstrsMap(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<DataConstrs>>>DataConstrsMap);
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CompuMethod>>> getCompuMethodMap();
    void setCompuMethodMap( std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CompuMethod>>> CompuMethodMap);
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> getCppImplementationDataTypeMap();
    void setCppImplementationDataTypeMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataType);
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterface>>> getServiceInterfaceMap();
    void setServiceInterfaceMap(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterface>>>serviceInterfaceMap);
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterfaceDeployment>>> getServiceInterfaceDeploymentMap();
    void setServiceInterfaceDeploymentMap(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterfaceDeployment>>> serviceInterfaceDeploymentMap);
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ClientConfig>>> getClientfigMap();
    void setClientfigMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ClientConfig>>>clientfigMap );
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServerConfig>>> getServerfigMap();
    void setServerfigMap(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServerConfig>>> serverfigMap);
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<MachineDesign>>> getMachineMap();
    void setMachineMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<MachineDesign>>> machineMap);
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Endpoint>>> getEndpointMap();
    void setEndpointMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Endpoint>>> endpointMap);
    std::shared_ptr<std::unordered_map <std::string,std::shared_ptr<RequiredServiceInstace >>> getRequiredServiceInstaceMap();
    void setRequiredServiceInstaceMap(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<RequiredServiceInstace>>>requiredServiceInstaceMap);
    std::shared_ptr<std::unordered_map <std::string,std::shared_ptr<ProvidedServiceInstace>>> getProvidedServiceInstaceMap();
    void setProvidedServiceInstaceMap(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ProvidedServiceInstace >>> providedServiceInstaceMap);
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<EthernetCommunicationConnector>>> getEthernetCommunicationConnectorMap();
    void setEthernetCommunicationConnectorMap(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<EthernetCommunicationConnector>>> ethernetCommunicationConnectorMap);
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>> getmapping() ;
    void setMapping(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>> mapping) ;
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<TransformationPropSet>>> getTransformationPropSet();
    void setTransformationPropSet (std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<TransformationPropSet>>>transformationPropSet);


    //文件解析相关函数

    //解析client相关的时间信息
    int parseClientConfig(std::shared_ptr<std::unordered_map< std::string,std::shared_ptr<ClientConfig>>>clientConfig);
    //解析service相关的时间信息
    int parseServerConfig(std::shared_ptr<std::unordered_map < std::string, std::shared_ptr<ServerConfig>>> serverConfig);
    //解析DataConstrs(取值范围)
    int parseDataConstrs(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<DataConstrs>>> dataConstrs);
    //解析CompuMEethod(原始值到物理值的转化)
    int parseCompuMethod(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CompuMethod>>>compuMethodMap);
    //解析网络地址相关
    int parseNetworkEndpoint(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Endpoint>>> endpoint);
    //解析服务相关标签
    int parseServiceInterface(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterface>>> interfaces);
    //次标签引用了属性的CompuMEethod，DataConstrs
    int parseCppImplementationDataTypes(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataType);
    //此标签是服务的进一步说明，和serviceInterface对应
    int parseServiceInterfaceDeployment(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterfaceDeployment>>> interfaceDeployment);
    //解析ServiceInstance的请求者实例，即作为client
    int parseRequiredServiceInstace(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<RequiredServiceInstace>>> serviceInstace);
    //解析ServiceInstance的提供者实例，即作为service
    int parseProvidedServiceInstace(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ProvidedServiceInstace>>> serviceInstace);
    //通信相关解析函数
    //machine里面主要引用了EndPoint
    int parseMachineDesign(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<MachineDesign>>> machineDesign);
    //服务实例和地址信息映射
    int parseServiceInstanceToMachineMappings(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>> serviceInstanceToMachineMappings);
    //网络传输相关配置信息
    int parseTransformationPropSet(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<TransformationPropSet>>> transformationPropSet);
    //此函数暂时无实现
    int close();
};

#endif // ARXMLPARSE_H
