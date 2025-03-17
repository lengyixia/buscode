#ifndef ARXMLPARSE_H
#define ARXMLPARSE_H

//#include "arxmlfile.h"
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xpath.h>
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

using namespace std;
//CppImplementationDataType相关
struct Linear {
    double slope;
    double intercept;
};
enum IntervalType {
    CLOSED = 0,
    OPENED =1
};
struct LimitValue {
    IntervalType type;
    double value;
};
struct CompuScale {
    LimitValue LowerLimit;
    LimitValue UpperLimit;
    std::string text;

    bool isValueIn(double v)
    {
        bool b1, b2;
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
    string getTextFromValue(double v) {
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
    Formula_Type,   //公式转化
};
// 定义通用 CompuMethod 结构体
struct CompuMethod {
    Category category;
    Linear *linear;
    TextTable *table;
    Formula *formula;
    /*
    string rawToPhyString(long long raw) {
        switch()
    }
    */
};
//定义DataConstrs
struct DataConstrs {
    double lowerLimit;
    double upperLimit;
};
//
struct SwDataDefPropsConditional
{
    CompuMethod *compuMethod;
    DataConstrs *dataConstrs;
};

struct CppImplementationDataTypeElement
{
    std::string shortName;
    struct CppImplementationDataType *cppImplementationDataType;
};
//定义CppImplementationDataTypes标签结构体，此结构体大量引用自身
//其中SwDataDefPropsConditional是引用的结束标签，它主要是和Computhed和DataConstrs相关
struct CppImplementationDataType
{
    std::string shortName;
    std::string category;
    std::vector< SwDataDefPropsConditional*>* swDataDefPropsConditional;
    std::vector<CppImplementationDataTypeElement*>* cppImplementationDataTypeElement;
    CppImplementationDataType *dataType;
    std::vector<CppImplementationDataType*> *cppTemplateArgument;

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
    struct CppImplementationDataType* cppImplementationDataType;
    std::string direction;
};
//服务的Method相关
struct InterfaceMethod
{
    std::string shortName;
    std::vector< ArgumentDataPrototype*> *argumentDataPrototype;
    bool fireAndForget;
};
//服务的Field相关
struct InterfaceField
{
    std::string shortName;
    struct CppImplementationDataType *cppImplementationDataType;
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
    std::vector<InterfaceField*> *interfaceField;
    std::vector<InterfaceMethod*> *interfaceMethod;
};
//ServiceInterfaceDeployment接口，主要是对服务的补充信息
struct FieldDeployment
{
    ServiceInterface *serviceInterface;
    //std::uint8_t hasGetSetNotifier;
    struct Getting *getting;
    struct Setting *setting;
    struct Notifier *notifier;
};
//Deployment标签的method的信息
struct MethodDeployment
{
   // const char* shortName;
    ServiceInterface* serviceInterface;
    std::uint16_t methodId;
    std::string transportProtocol;
};
//Deployment标签的EventGroup的信息
struct EventGroup
{
    std::string shortName;
    std::uint16_t eventGroupId;
    std::vector<Notifier*> *notifier;
};
//和ServiceInterface对应是对ServiceInterface信息的补充，
struct ServiceInterfaceDeployment
{
    std::string shortName;
    std::vector< FieldDeployment*>  *fieldDeployment;
    std::vector< MethodDeployment*>  *methodDeployment;
    std::vector< EventGroup*>  *eventGroup;
    std::uint16_t serviceInterfaceId;
    std::uint16_t majorversion;
    std::uint32_t minorVersion;
};

//服务实例(client)
struct RequiredServiceInstace
{
    std::string shortName;
  //  std::vector<EventGroup> eventGroups;
    ServiceInterfaceDeployment* serviceInterfaceDeployment;
    ClientConfig *config;
    std::uint32_t requiredMinorVersion;
    std::uint16_t requiredServiceInstanceId;
};
//服务实例(server)
struct ProvidedServiceInstace
{
    std::string shortName;
    //  std::vector<EventGroup> eventGroups;
    ServiceInterfaceDeployment* serviceInterfaceDeployment;
    ServerConfig* config;
    std::uint16_t serviceInstanceId;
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
    Endpoint* endpoint;
    std::string serviceDiscoveryPort;
};
struct EthernetCommunicationConnector
{
    std::string shortName;
    Endpoint* endpoint;
};
//主要包含地址信息引用和
struct MachineDesign
{
    std::string shortName;
    std::vector<EthernetCommunicationConnector*>* ethernetCommunicationConnector;
    std::vector<ServiceDiscocery*>* serviceDiscocery;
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
    EthernetCommunicationConnector* ethernetCommunicationConnector;
    ServiceInstaceType serviceInstace;
    RequiredServiceInstace *requiredServiceInstace;
    ProvidedServiceInstace *providedServiceInstace;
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
    std::unordered_map<std::string, InterfaceField*>* interfaceFieldMap;
    std::unordered_map<std::string, ArgumentDataPrototype*>* interfaceMethodArgumentMap;
    std::unordered_map <std::string, DataConstrs *> *dataConstrsMap;
    std::unordered_map<std::string, CompuMethod*> *compuMethodMap;
    std::unordered_map<std::string, CppImplementationDataType*>* cppImplementationDataTypeMap;
    std::unordered_map<std::string, ServiceInterface*>* serviceInterfaceMap;
    std::unordered_map<std::string, ServiceInterfaceDeployment*>* serviceInterfaceDeploymentMap;
    std::unordered_map<std::string, ClientConfig*>* clientfigMap;
    std::unordered_map<std::string, ServerConfig*>* serverfigMap;
    std::unordered_map<std::string, MachineDesign*>* machineMap;
    std::unordered_map <std::string, Endpoint*>* endpointMap;
    std::unordered_map <std::string, RequiredServiceInstace *>* requiredServiceInstaceMap;
    std::unordered_map <std::string, ProvidedServiceInstace *>* providedServiceInstaceMap;
    std::unordered_map <std::string, EthernetCommunicationConnector*>* ethernetCommunicationConnectorMap;
    std::unordered_map <std::string, ServiceInstanceToMachineMappings*>* mapping ;
    std::unordered_map <std::string, TransformationPropSet*>* transformationPropSet;
    std::unordered_map <std::string, Notifier*>* notifierMap;

    //字符串分割处理函数
    std::vector<std::string>splitString(std::string str, std::string delimiter);
    //处理computedTextTable信息
    int computhedTextTable(xmlNode* node, TextTable *textTable);
    //CppImplementationDataTypes标签中的CPP-IMPLEMENTATION-DATA-TYPE-ELEMENT标签解析函数
    int cppImplementationDataTypeElementTypeStruct(xmlNode * node,CppImplementationDataType* cppImplementtationDataType,std::unordered_map<std::string, CppImplementationDataType*>* cppImplementationDataType);
    //CppImplementationDataTypes标签中的CPP-TEMPLATE-ARGUMENT标签解析函数
    int cppImplementationCppTemplateArgument(xmlNode *xnode,CppImplementationDataType* cpp, std::unordered_map<std::string, CppImplementationDataType*>* cppImplementationDataTypeMap);
    //CppImplementationDataTypes标签中的DataType标签处理函数
    int stdCppImplementationDataType(xmlNode *xnode,CppImplementationDataType* cpp, std::unordered_map<std::string, CppImplementationDataType*>* cppImplementationDataTypeMap);
    //CppImplementationDataTypes标签中的SW-DATA-DEF-PROPS-CONDITIONAL标签
    int cppImplementationDataTypeElementTypeReference(CppImplementationDataType* cpp);
    //CppImplementationDataTypes标签的子标签STD-CPP-IMPLEMENTATION-DATA-TYPE
    int stdCppImplementationDataTypeElementType(xmlNode* node, CppImplementationDataType* cpp, std::unordered_map<std::string, CppImplementationDataType*>* CppImplementationDataType);
    //ServiceInterfaceDeployments标签中的fieldDeployment处理解析
    int fieldDeployment(xmlNode* xnode, std::vector<FieldDeployment*>* feilsDeployment);
    //ServiceInterfaceDeployments标签中的methodDeployment处理解析
    int methodDeployment(xmlNode* xnode, std::vector<MethodDeployment*>* methodDeployment);
    //ServiceInterfaceDeployments标签中的eventGroupDeployment处理解析
    int eventGroupDeployment(xmlNode* xnode, std::vector<EventGroup*>* eventGroup);
    //ServiceInterfaceb标签中的fieldInterface
    int fieldInterface(xmlNode* xnode, std::vector<InterfaceField*> *interfaceField);
    //ServiceInterfaceb标签中的methodInterface
    int methodInterface(xmlNode* xnode, std::vector<InterfaceMethod*>* interfaceMethod);
    //ServiceInterfaceb标签中的methodInterface中的argument标签
    int methodInterfaceArgument(xmlNode* xnode, std::vector< ArgumentDataPrototype*> *argumentDataPrototype);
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
    void setInterfaceFieldMap(std::unordered_map<std::string, InterfaceField*>* interfaceFieldMap);
    std::unordered_map<std::string, InterfaceField*>* getInterfaceFieldMap();
    void setInterfaceMethodArgumentMap (std::unordered_map<std::string, ArgumentDataPrototype*>* interfaceMethodArgumentMap);
    std::unordered_map<std::string, ArgumentDataPrototype*> *getInterfaceMethodArgumentMap();
    std::unordered_map <std::string, DataConstrs*>* getDataConstrsMap();
    void setDataConstrsMap(std::unordered_map<std::string,DataConstrs*> *DataConstrsMap);
    std::unordered_map<std::string, CompuMethod*>* getCompuMethodMap();
    void setCompuMethodMap(std::unordered_map<std::string, CompuMethod*> *CompuMethodMap);
    std::unordered_map<std::string, CppImplementationDataType*> *getCppImplementationDataTypeMap();
    void setCppImplementationDataTypeMap(std::unordered_map<std::string, CppImplementationDataType*>* cppImplementationDataType);
    std::unordered_map<std::string, ServiceInterface*> *getServiceInterfaceMap();
    void setServiceInterfaceMap(std::unordered_map<std::string, ServiceInterface*>*serviceInterfaceMap);
    std::unordered_map<std::string, ServiceInterfaceDeployment*>*getServiceInterfaceDeploymentMap();
    void setServiceInterfaceDeploymentMap(std::unordered_map<std::string, ServiceInterfaceDeployment*> *serviceInterfaceDeploymentMap);
    std::unordered_map<std::string, ClientConfig*>* getClientfigMap();
    void setClientfigMap(std::unordered_map<std::string, ClientConfig*>*clientfigMap );
    std::unordered_map<std::string, ServerConfig*>* getServerfigMap();
    void setServerfigMap(std::unordered_map<std::string, ServerConfig*>* serverfigMap);
    std::unordered_map<std::string, MachineDesign*>* getMachineMap();
    void setMachineMap(std::unordered_map<std::string, MachineDesign*>* machineMap);
    std::unordered_map <std::string, Endpoint*>* getEndpointMap();
    void setEndpointMap(std::unordered_map <std::string, Endpoint*>* endpointMap);
    std::unordered_map <std::string, RequiredServiceInstace *>* getRequiredServiceInstaceMap();
    void setRequiredServiceInstaceMap(std::unordered_map <std::string, RequiredServiceInstace *>*requiredServiceInstaceMap);
    std::unordered_map <std::string, ProvidedServiceInstace *>* getProvidedServiceInstaceMap();
    void setProvidedServiceInstaceMap(std::unordered_map <std::string, ProvidedServiceInstace *>* providedServiceInstaceMap);
    std::unordered_map <std::string, EthernetCommunicationConnector*>* getEthernetCommunicationConnectorMap();
    void setEthernetCommunicationConnectorMap(std::unordered_map <std::string, EthernetCommunicationConnector*>* ethernetCommunicationConnectorMap);
    std::unordered_map <std::string, ServiceInstanceToMachineMappings*>* getmapping() ;
    void setMapping(std::unordered_map <std::string, ServiceInstanceToMachineMappings*>* mapping) ;
    std::unordered_map <std::string, TransformationPropSet*>* getTransformationPropSet();
    void setTransformationPropSet (std::unordered_map <std::string, TransformationPropSet*>*);

    //文件解析相关函数

    //解析client相关的时间信息
    int parseClientConfig(std::unordered_map< std::string, ClientConfig *> *clientConfig);
    //解析service相关的时间信息
    int parseServerConfig(std::unordered_map < std::string, ServerConfig*>* serverConfig);
    //解析DataConstrs(取值范围)
    int parseDataConstrs(std::unordered_map <std::string,DataConstrs*>* dataConstrs);
    //解析CompuMEethod(原始值到物理值的转化)
    int parseCompuMethod(std::unordered_map <std::string, CompuMethod*>* compuMethod);
    //解析网络地址相关
    int parseNetworkEndpoint(std::unordered_map<std::string, Endpoint*>* endpoint);
    //解析服务相关标签
    int parseServiceInterface(std::unordered_map<std::string, ServiceInterface*>* interface1);
    //次标签引用了属性的CompuMEethod，DataConstrs
    int parseCppImplementationDataTypes(std::unordered_map<std::string,CppImplementationDataType*> *cppImplementationDataType);
    //此标签是服务的进一步说明，和serviceInterface对应
    int parseServiceInterfaceDeployment(std::unordered_map<std::string, ServiceInterfaceDeployment*>* interfaceDeployment);
    //解析ServiceInstance的请求者实例，即作为client
    int parseRequiredServiceInstace(std::unordered_map<std::string, RequiredServiceInstace*> *serviceInstace);
    //解析ServiceInstance的提供者实例，即作为service
    int parseProvidedServiceInstace(std::unordered_map<std::string, ProvidedServiceInstace*>* serviceInstace);
    //通信相关解析函数
    //machine里面主要引用了EndPoint
    int parseMachineDesign(std::unordered_map<std::string, MachineDesign*>* machineDesign);
    //服务实例和地址信息映射
    int parseServiceInstanceToMachineMappings(std::unordered_map<std::string, ServiceInstanceToMachineMappings*>* serviceInstanceToMachineMappings);
    //网络传输相关配置信息
    int parseTransformationPropSet(std::unordered_map<std::string, TransformationPropSet*> * transformationPropSet);
    //此函数暂时无实现
    int close();
};

#endif // ARXMLPARSE_H
