#ifndef LIBARXML_H
#define LIBARXML_H
#include "arxmlparse.h"

#include "libArxml_global.h"

struct Field
{
    std::string shortName;
    CppImplementationDataType *cppImplementationDataType;
    //按照get,set,notifier的顺序排列，0代表没有该函数，1代表有该函数。
    uint8_t hasGetSetNotifier;
    struct Getting *getting;
    struct Setting *setting;
    struct Notifier *notifier;
};
struct Method
{
    std::string shortName;
    std::uint8_t methodId;
    std::string transportProtocol;
    InterfaceMethod * interfaceMethod;
};
//服务信息
struct InterfaceInformation
{
   std::uint16_t serviceInterfaceId;

   std::string shortName;
   //field
   std::vector<Field*> *field;
   //method
   std::vector<Method*> *method;
   //事件组
   std::vector< EventGroup*>  *eventGroup;
   //Instance是require(0)还是provieed(1)
   ServiceInstaceType serviceInstaceType;
   //requiredServiceInstace,里面的属性serviceInterfaceDeployment已经解析了可以不管
   RequiredServiceInstace *requiredServiceInstace;
   ProvidedServiceInstace *providedServiceInstace;
   //网络地址相关
   Endpoint *endpoint;
   //传输相关设置
   TransformationPropSet *transformationPropSet;
   //版本信息
   std::uint16_t interfaceMajorversion;
   std::uint32_t interfaceMinorVersion;
};

class LIBARXML_EXPORT LibArxml :public ArxmlParse
{
private:
    //通过interfaceDelpoyment名称找到对应的RequiredServiceInstance
    int interfaceDelpoymentToRequiredServiceInstance(std::unordered_map<string,RequiredServiceInstace*>*interfaceDelpoymentToRequiredServiceInstanceMap);
    //通过interfaceDelpoyment名称找到对应的ProvidedServiceInstance
    int interfaceDelpoymentToProvidedServiceInstance(std::unordered_map<string,ProvidedServiceInstace*>*interfaceDelpoymentToProvidedServiceInstanceMap);
    //通过服务接口名称找到对应的InterfaceDeployment
    ServiceInterfaceDeployment* serviceInterfaceToInterfaceDeployment(std::string shortName);
    //通过serviceInstance名称找到对应的Machine相应的endpoint(地址信息)
    Endpoint* serviceInstanceNameToMachine(std::string serviceInstanceName);
    //interfaceDelpoyment名称对应的RequiredServiceInstance
    std::unordered_map<string,RequiredServiceInstace*>*interfaceDelpoymentToRequiredServiceInstanceMap;
    //interfaceDelpoyment名称对应的ProvidedServiceInstance
    std::unordered_map<string,ProvidedServiceInstace*>*interfaceDelpoymentToProvidedServiceInstanceMap;
    //服务的信息
    std::unordered_map<std::string,InterfaceInformation*> *interfaceInformationMap;

public:
    LibArxml();
    ~LibArxml();
    //构造函数传入文件路径
    LibArxml(const char* filePath );
    //初始化解析所有标签
    int init();
    //获取服务的有关的所有信息
    std::unordered_map<std::string,InterfaceInformation*>* getInterfaceInformation();
    //解析服务有关的所有信息
    int makeInterfaceInformation(std::unordered_map<std::string,InterfaceInformation*> *interfaceInformationMap);
    //获取所有RequiredServiceInstace名称
    int findRequiredServiceInstaceNames(std::vector<std::string >*requiredServiceInstaceNames);
    //获取所有ProvidedServiceInstace名称
    int findProvidedServiceInstaceNames(std::vector<std::string >*ProvidedServiceInstaceNames);
    //获取服务的所有名称
    int getAllServiceInterfaceNames(std::vector<std::string >*allServiceInterfaceNames);
    //通过服务名称获取服务所有信息
    InterfaceInformation* getInterfaceInformationByName(std::string name);
};

#endif // LIBARXML_H
