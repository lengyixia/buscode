#ifndef ETHARXMLPARSER_H
#define ETHARXMLPARSER_H
#include "ethernetarxmlparse.h"
#include "libEthArxml_global.h"
#include "EthArxmlGlobalDefine.h"
class ETHERNET_ARXML_EXPORT EthArxmlParser :public ArxmlParse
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

    EthArxmlParser();
    ~EthArxmlParser();
    //构造函数传入文件路径
    EthArxmlParser(const char* filePath );
    //初始化解析所有标签
    int parse();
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

#endif // ETHARXMLPARSER_H
