#ifndef ETHERNETARXMLPARSE_H
#define ETHERNETARXMLPARSE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include<vector>
#include <libxml/tree.h>
#include <libxml/xpath.h>

#include "Debus_EthArxmlDefine.h"
#include "EthArxmlGlobalDefine.h"

int getLenByDataType(DataType tp);

using namespace std;
class  ETHArxmlParser
{
private:
    //xml解析库用的变量
    xmlDoc* doc;
    xmlXPathContext* xpathCtx;
    xmlXPathContext* defaultxpathCtx;

    //字符串分割处理函数 InterfaceField
    std::vector<std::string>splitString(std::string str, std::string delimiter);
    //CppImplementationDataTypes标签中的CPP-IMPLEMENTATION-DATA-TYPE-ELEMENT标签解析函数
    int cppImplementationDataTypeElementTypeStruct(xmlNode * node,std::shared_ptr<CppImplementationDataType> cppImplementtationDataType,std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>& cppImplementationDataType);
    //CppImplementationDataTypes标签中的CPP-TEMPLATE-ARGUMENT标签解析函数
    int cppImplementationCppTemplateArgument(xmlNode *xnode,std::shared_ptr<CppImplementationDataType> cpp, std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>& cppImplementationDataTypeMap);
    //CppImplementationDataTypes标签中的DataType标签处理函数
    int stdCppImplementationDataType(xmlNode *xnode,std::shared_ptr<CppImplementationDataType> cpp, std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>& cppImplementationDataTypeMap);
    //CppImplementationDataTypes标签中的SW-DATA-DEF-PROPS-CONDITIONAL标签
    int cppImplementationDataTypeElementTypeReference(std::shared_ptr<CppImplementationDataType> cpp);
    //CppImplementationDataTypes标签的子标签STD-CPP-IMPLEMENTATION-DATA-TYPE
    int stdCppImplementationDataTypeElementType(xmlNode* node, std::shared_ptr<CppImplementationDataType> cpp, std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>& CppImplementationDataType);
    //ServiceInterfaceDeployments标签中的fieldDeployment处理解析
    int fieldDeployment(xmlNode* xnode, std::vector<std::shared_ptr<FieldDeployment>>& feilsDeployment);
    //ServiceInterfaceDeployments标签中的methodDeployment处理解析
    int methodDeployment(xmlNode* xnode, std::vector<std::shared_ptr<MethodDeployment>>& methodDeployment);
    //ServiceInterfaceDeployments标签中的eventGroupDeployment处理解析
    int eventGroupDeployment(xmlNode* xnode, std::vector<std::shared_ptr<EventGroup>>& eventGroup);
    //ServiceInterfaceb标签中的fieldInterface
    int fieldInterface(std::vector<std::shared_ptr<InterfaceField> > &interfaceField);
    //ServiceInterfaceb标签中的methodInterface
    int methodInterface(std::vector<std::shared_ptr<InterfaceMethod>> &interfaceMethod);
    //ServiceInterfaceb标签中的methodInterface中的argument标签
    int methodInterfaceArgument(xmlNode* xnode, std::vector<std::shared_ptr<ArgumentDataPrototype>> &argumentDataPrototype);
    //获取文件的命名空间
    std::string getFileXmlns(xmlNodePtr root);
    int makeCppStruct(std::shared_ptr<Cpp> cpp,std::shared_ptr<CppImplementationDataType> cppImplementationDataType);
    std::shared_ptr<ServiceInterfaceDeployment> serviceInterfaceToInterfaceDeployment(std::string shortName);
    std::shared_ptr<ServiceDiscocery> serviceInstanceNameToSd(std::string serviceInstanceName);
    std::shared_ptr<Endpoint> serviceInstanceNameToEndpint(std::string serviceInstanceName);

public:
    ETHArxmlParser();
    //构造函数传入文件路径
    ETHArxmlParser(const std::string& filePath);
    ~ETHArxmlParser();
    //解析文件，会调用所有的解析函数
    int parseFile();

    int makeInterfaceInformation(std::unordered_map<string, std::shared_ptr<InterfaceInformation> > &interfaceInformationMap,
                                 std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInfo>>& proMap,
                                 std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInfo>>& reqMap);
    //以下的get和set函数全是成员变量的对外访问接口，私有成员外部通过get函数获取，通过set函数设置
    std::unordered_map<std::string,std::shared_ptr<InterfaceField>>& getInterfaceFieldMap();
    std::unordered_map<std::string, std::shared_ptr<ArgumentDataPrototype>>& getInterfaceMethodArgumentMap();
    std::unordered_map <std::string, std::shared_ptr<DataConstrs>>& getDataConstrsMap();
    std::unordered_map<std::string, std::shared_ptr<CompuMethod>>& getCompuMethodMap();
    std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>& getCppImplementationDataTypeMap();
    std::unordered_map<std::string,std::shared_ptr<ServiceInterface>>& getServiceInterfaceMap();
    std::unordered_map<std::string,std::shared_ptr<ServiceInterfaceDeployment>>& getServiceInterfaceDeploymentMap();
    std::unordered_map<std::string, std::shared_ptr<ClientConfig>>& getClientfigMap();
    std::unordered_map<std::string, std::shared_ptr<ServerConfig>>& getServerfigMap();
    std::unordered_map<std::string, std::shared_ptr<MachineDesign>>& getMachineMap();
    std::unordered_map<std::string, std::shared_ptr<Endpoint>>& getEndpointMap();
    std::unordered_map <std::string,std::shared_ptr<RequiredServiceInstace >>& getRequiredServiceInstaceMap();
    std::unordered_map <std::string,std::shared_ptr<ProvidedServiceInstace>>& getProvidedServiceInstaceMap();
    std::unordered_map <std::string, std::shared_ptr<EthernetCommunicationConnector>>& getEthernetCommunicationConnectorMap();
    std::unordered_map <std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>& getmapping();
    std::unordered_map <std::string, std::shared_ptr<TransformationPropSet>>& getTransformationPropSet();


    //文件解析相关函数

    //解析client相关的时间信息
    int parseClientConfig(std::unordered_map< std::string,std::shared_ptr<ClientConfig>>& clientConfig);
    //解析service相关的时间信息
    int parseServerConfig(std::unordered_map < std::string, std::shared_ptr<ServerConfig>>& serverConfig);
    //解析DataConstrs(取值范围)
    int parseDataConstrs(std::unordered_map <std::string, std::shared_ptr<DataConstrs>>& dataConstrs);
    //解析CompuMEethod(原始值到物理值的转化)
    int parseCompuMethod(std::unordered_map<std::string, std::shared_ptr<CompuMethod> > &compuMethodMap);
    //解析网络地址相关
    int parseNetworkEndpoint(std::unordered_map<std::string, std::shared_ptr<Endpoint>>& endpoint);
    //解析服务相关标签
    int parseServiceInterface(std::unordered_map<std::string, std::shared_ptr<ServiceInterface>>& interfaces);
    //次标签引用了属性的CompuMEethod，DataConstrs
    int parseCppImplementationDataTypes(std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>& cppImplementationDataType);
    //此标签是服务的进一步说明，和serviceInterface对应
    int parseServiceInterfaceDeployment(std::unordered_map<std::string,std::shared_ptr<ServiceInterfaceDeployment>>& interfaceDeployment);
    //解析ServiceInstance的请求者实例，即作为client
    int parseRequiredServiceInstace(std::unordered_map<std::string, std::shared_ptr<RequiredServiceInstace>>& serviceInstace);
    //解析ServiceInstance的提供者实例，即作为service
    int parseProvidedServiceInstace(std::unordered_map<std::string, std::shared_ptr<ProvidedServiceInstace>>& serviceInstace);
    //通信相关解析函数
    //machine里面主要引用了EndPoint
    int parseMachineDesign(std::unordered_map<std::string, std::shared_ptr<MachineDesign>>& machineDesign);
    //服务实例和地址信息映射
    int parseServiceInstanceToMachineMappings(std::unordered_map<std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>& serviceInstanceToMachineMappings);
    //网络传输相关配置信息
    int parseTransformationPropSet(std::unordered_map<std::string, std::shared_ptr<TransformationPropSet>>& transformationPropSet);
    //此函数暂时无实现
    int close();
    std::unordered_map<std::string,std::shared_ptr<ServiceInterfaceDeployment>>& getinterfaceMptoDeployment();

    int getAllServiceInterfaceNames(std::vector<string>& names);
    int getRequiredServiceIntanceNames(std::vector<string>& names);
    int getProvidedServiceIntanceNames(std::vector<string>& names);
    int getCppStruct(const std::string& fieldName,std::shared_ptr<Cpp> cpp);

 protected:
    std::unordered_map<std::string,std::shared_ptr<ServiceInterfaceDeployment>> m_interfaceMptoDeployment;
     //将解析的所有信息都放入了map集合中，外部通过相应的get和set函数获取和设置
    std::unordered_map<std::string,  std::shared_ptr<InterfaceField>> interfaceFieldMap;
    std::unordered_map<std::string, std::shared_ptr<ArgumentDataPrototype>> interfaceMethodArgumentMap;
    std::unordered_map <std::string, std::shared_ptr<DataConstrs>> dataConstrsMap;
     std::unordered_map<std::string, std::shared_ptr<CompuMethod>> compuMethodMap;
     std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>> cppImplementationDataTypeMap;
     std::unordered_map<std::string,std::shared_ptr<ServiceInterface>> serviceInterfaceMap;
     std::unordered_map<std::string, std::shared_ptr<ServiceInterfaceDeployment>> serviceInterfaceDeploymentMap;
     std::unordered_map<std::string, std::shared_ptr<ClientConfig>> clientfigMap;
     std::unordered_map<std::string,std::shared_ptr< ServerConfig>> serverfigMap;
     std::unordered_map<std::string, std::shared_ptr<MachineDesign>> machineMap;
     std::unordered_map<std::string, std::shared_ptr<Endpoint>> endpointMap;
     std::unordered_map <std::string,std::shared_ptr< RequiredServiceInstace >> requiredServiceInstaceMap;
     std::unordered_map <std::string, std::shared_ptr<ProvidedServiceInstace >> providedServiceInstaceMap;
     std::unordered_map <std::string, std::shared_ptr<EthernetCommunicationConnector>> ethernetCommunicationConnectorMap;
     std::unordered_map <std::string, std::shared_ptr<ServiceInstanceToMachineMappings>> mapping ;
     std::unordered_map <std::string, std::shared_ptr<TransformationPropSet>> transformationPropSet;
     std::unordered_map <std::string,std::shared_ptr< Notifier>> notifierMap;
};

#endif // ETHERNETARXMLPARSE_H
