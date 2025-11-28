#ifndef ETHERNETARXMLPARSE_H
#define ETHERNETARXMLPARSE_H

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
#include <libxml/tree.h>
#include <libxml/xpath.h>

#include "SDevEthArxmlDefine.h"
#include "EthArxmlGlobalDefine.h"
 class  ArxmlParse
{
private:
    //xml解析库用的变量
    xmlDoc* doc;
    xmlXPathContext* xpathCtx;
    xmlXPathContext* defaultxpathCtx;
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
    int fieldInterface(std::shared_ptr<std::vector<std::shared_ptr<InterfaceField>>>interfaceField);
    //ServiceInterfaceb标签中的methodInterface
    int methodInterface(std::shared_ptr<std::vector<std::shared_ptr<InterfaceMethod>>> interfaceMethod);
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
    int parseFile();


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
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterfaceDeployment>>> getinterfaceMptoDeployment();
 protected:
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterfaceDeployment>>> m_interfaceMptoDeployment;
};

#endif // ETHERNETARXMLPARSE_H
