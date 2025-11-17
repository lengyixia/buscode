#ifndef ETHERNETARXMLFILE_H
#define ETHERNETARXMLFILE_H
#include "etharxmldefine.h"
#include "libEthArxml_global.h"
#include "EthArxmlGlobalDefine.h"
#include "etharxmlparser.h"

//函数返回码
// 0:正常
// 1:未找到信息
// 2:空指针异常
// 3：解析出错


enum CppError
{

};

class ETHERNET_ARXML_EXPORT Cpp
{
public:
    Cpp();
    Cpp(const Cpp& other);
    int makeRawData(std::shared_ptr<Cpp> cpp, std::vector<char> &rawData);
    int modifyRawDataByName(FieldValue* rawData, std::vector<std::string>& path, ElementValue value);
    int getElementValueByName(const FieldValue* fieldValue, std::vector<std::string>& namePath, ElementValue* value);
    int modifyVectorCppByRawData(const FieldValue* fieldValue);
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
    std::string structEleName;
    // uint32_t stringSize;
    double currntValue;//dataConstrs下限
    int configCppByRawData(std::vector<char> &rawData);
    int configCppByCategory(FieldCategory category, std::vector<char> &rawData);
    int configCppInTypeReference(std::vector<char> &rawData);
    int configCppInVector(std::vector<char> &rawData);
    int configCppInArray(std::vector<char> &rawData);
    int configCppInStructure(std::vector<char> &rawData);
    int configCppInString(std::vector<char> &rawData);
private:
    static int makeRawDataInVector(std::vector<char> &rawData, std::shared_ptr<Cpp> cpp);
    static int makeRawDataInArray(std::vector<char> &rawData, std::shared_ptr<Cpp> cpp);
    static int makeRawDataInStructure(std::vector<char> &rawData, std::shared_ptr<Cpp> cpp);
    static int makeRawDataInTypeReference(std::vector<char> &rawData, std::shared_ptr<Cpp> cpp);
    static int makeRawDataInString(std::vector<char> &rawData, std::shared_ptr<Cpp> cpp);
    static int makeRawDataByCategory(std::vector<char> &rawData, std::shared_ptr<Cpp> cpp, FieldCategory category);
    static int configCppByRawData(std::shared_ptr<Cpp> cpp, std::vector<char> &rawData);
    static int configCppByCategory(std::shared_ptr<Cpp> cpp, FieldCategory category, std::vector<char> &rawData);
    static int configCppInTypeReference(std::shared_ptr<Cpp> cpp, std::vector<char> &rawData);
    static int configCppInVector(std::shared_ptr<Cpp> cpp, std::vector<char> &rawData);
    static int configCppInArray(std::shared_ptr<Cpp> cpp, std::vector<char> &rawData);
    static int configCppInStructure(std::shared_ptr<Cpp> cpp, std::vector<char> &rawData);
    static int configCppInString(std::shared_ptr<Cpp> cpp, std::vector<char> &rawData);
    static int modifyCppByCategory(std::shared_ptr<Cpp> cpp, FieldCategory category, std::vector<std::string>& pathList, ElementValue value);
    static int modifyCppInVector(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue value);
    static int modifyCppInArray(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue value);
    static int modifyCppInStructure(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue value);
    static int modifyCppInTypeReference(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue value);
    static int modifyCppInString(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue value);
    static int getElementValueByCategory(std::shared_ptr<Cpp> cpp, FieldCategory category, std::vector<std::string>& pathList, ElementValue& value, std::shared_ptr<Cpp> parentCpp);
    static int getElementValueInVector(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue& value, std::shared_ptr<Cpp> parentCpp);
    static int getElementValueInArray(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue& value, std::shared_ptr<Cpp> parentCpp);
    static int getElementValueInStructure(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue& value, std::shared_ptr<Cpp> parentCpp);
    static int getElementValueInTypeReference(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue& value, std::shared_ptr<Cpp> parentCpp);
    static int getElementValueInString(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue& value, std::shared_ptr<Cpp> parentCpp);
    static void insertLengthData(std::vector<char> &rawData, int len);
    static bool getLengthData(std::vector<char> &rawData, int &len);
};

class  EthArxmlParser;

class ETHERNET_ARXML_EXPORT EthArxmlFile
{
public:
    EthArxmlFile(const char * filePath);
    EthArxmlParser* getArxml()const;
    int parse();
    //获取服务的所有名称
    int getAllServiceInterfaceNames(std::vector<std::string> &serviceInterfaceNames);
    //获取所有client服务实例的名称
    int getAllRequiredServiceInstaceNames(std::vector<std::string> &requiredServiceInstanceNames);
    //获取所有server服务实例名称
    int getAllProvidedServiceInstaceNames(std::vector<std::string> &providedServiceInstanceNames);
    //通过服务名称获取服务的client实例
    int getServiceRequiredInstance(const wb_int8_t * interfaceName,std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> &requiredServiceInstaces);
    //通过服务名称获取服务的server实例
    int getServiceProvidedInstance(const wb_int8_t * interfaceName,std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> &providedServiceInstaces);
    //通过服务名称获取服务的Endpoint信息
    //int getServiceInterfaceEndpoint(const wb_int8_t * interfaceName,std::shared_ptr<Endpoint> &endpoint);
    //通过服务名称获取传输设置信息
    int getServiceInterfaceTransformationProset(const wb_int8_t * interfaceName, std::shared_ptr<TransformationPropSet> &transformationPropSet);
    //通过服务名称获取EventGroup
    int getServiceInterfaceEventGroup(const wb_int8_t * interfaceName,std::vector< std::shared_ptr<EventGroup>> &eventGroup);
    //通过服务名称获取Field
    int getServiceInterfaceFiled(const wb_int8_t * interfaceName, std::vector<std::shared_ptr<FieldInfo>> &interfaceFiled);
    //通过服务名称获取InterfaceMethod
    int getServiceInterfaceMethod(const wb_int8_t * interfaceName, std::vector<std::shared_ptr<MethodInfo>> &interfaceMethod);
    //通过服务名称获取CppImplementationDataTypes
    int getCppStruct(const wb_int8_t * fieldName,std::shared_ptr<Cpp> &cpp);
    // 根据path获取cpp结构体：service name.fieldname.property
    int getCppStructByPathName(const wb_int8_t *pathName,std::shared_ptr<Cpp> &cpp);
    //通过服务名称获取服务的所有信息
    int getServiceInterfaceInformation(const wb_int8_t * interfaceName,std::shared_ptr<InterfaceInformation> &interfaceInfo);
    //通过Field名称获取FieldInfo
    int getFieldInfoByName(const wb_int8_t * fieldName,std::shared_ptr<FieldInfo> &fieldInfo);
    //通过method名称获取MethodInfo
    int getMethodInfoByName(const wb_int8_t * methodName,std::shared_ptr<MethodInfo> &methodInfo);
    //通过ServiceInstance获取服务
    int getServiceInterfacebyServiceIntanceName(const wb_int8_t * instanceName,std::shared_ptr<InterfaceInformation> &interfaceInfo);
    //通过服务实例判断服务实例是provided还是required,参数isRequired为true就是Required类型，反之为Provided
    int getServiceInstanceType(const wb_int8_t * instanceName,bool &isRequired);
    //通过eventGroup名称查找eventGroup
    int getEventGroupByName(const wb_int8_t * eventGroupName,std::shared_ptr<EventGroup> &eventGroup);
    //通过RequiredInstance名字获取RequiredInstance
    int getRequiredInstanceByRequiredInstance(const wb_int8_t * serviceInstanceName,std::shared_ptr<RequiredServiceInstaceInfo> &requiredServiceInstaces);
    //通过RequiredInstance名字获取RequiredInstance
    int getProvidedInstanceByProvidedInstance(const wb_int8_t * serviceInstanceName,std::shared_ptr<ProvidedServiceInstaceInfo> &providedServiceInstaces);

private:
    std::unique_ptr<EthArxmlParser> p_ethArxmlParser=nullptr;
};

typedef std::shared_ptr<EthArxmlFile> PEthArxmlFile;

//extern PArxmlFile arxmlFile;
//}
#endif // ETHERNETARXMLFILE_H
