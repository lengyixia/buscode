#ifndef ETHERNETARXMLFILE_H
#define ETHERNETARXMLFILE_H
#include "SDevEthArxmlDefine.h"
#include "libEthArxml_global.h"
#include "EthArxmlGlobalDefine.h"
#include <vector>

//函数返回码
// 0:正常
// 1:未找到信息
// 2:空指针异常
// 3：解析出错

class ETHERNET_ARXML_EXPORT Cpp
{
public:
    Cpp();
    Cpp(const Cpp& other);
    ElementValueType getValueType()const;
    //这两个函数是相反的过程
    void makeAllElementInfo(std::vector<ArElementInfo>& info,const std::string& uppath/*上一级的路径*/,const std::string& parentPath);
    Cpp* getElementCppByPath(std::vector<std::string> &pathList);
    //-----------------
    int makeRawData(std::shared_ptr<Cpp> cpp, std::vector<char> &rawData);
    int modifyRawDataByName(FieldValue* rawData, std::vector<std::string>& path, ElementValue value);
    int getElementValueByName(const FieldValue* fieldValue, std::vector<std::string>& namePath, ElementValue* value);
    int modifyVectorCppByRawData(const FieldValue* fieldValue);
    std::string shortName; //元素名称，在数据库中为 shortname字段
    std::string structEleTypeName; //数组中元素的类型名称，在数据库中为TYPE-REFERENCE-REF路径中引用的类型的名称
    FieldCategory categry;
    /// @date: 2025.04.25 change by mahg
    /// @brief:所有子元素存储在subElement，当为Array 或者vector时，有几个元素就有几个SubElement
    std::shared_ptr<std::vector<std::shared_ptr<Cpp>>> subElements;
    std::shared_ptr<Cpp> elementTemplate;//当为 vector类型时，存储元素的模板原型
    std::shared_ptr<CompuMethod>  computhed;
    std::shared_ptr<DataConstrs>  dataConstrs;
    DataType  type;
    //array类型长度
    c_int32_t arraySize; //无用
    //vector类型最大长度
    c_int32_t vectorMaxSize;
    c_int32_t vectorSize=0; //无用
    //string类型
    ByteArray rawValue;
    SomeIPElement getPhyValue(){return computhed->getPhyFromRaw(rawValue,type);}
    ByteArray getRawValue()const{return rawValue;}

    //以字符串形式返回raw值
    std::string getRawValueNum()const;
    void setPhyValue(const SomeIPElement& phy){rawValue=computhed->getRawDataFromPhy(phy,type);}
    void setPhyValueNum(const double& phy){
        SomeIPElement p;
        p.setValue(phy);
        rawValue=computhed->getRawDataFromPhy(p,type);
    }
    template<typename T>
    void setRawValue(const T& value){
        static_assert(std::is_arithmetic_v<T>,
                      "模板参数仅支持算术类型（int/float/char/bool 等）");
        rawValue=ByteArray((char*)&value,(char*)&value+sizeof(T));
    }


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

template<>
inline void Cpp::setRawValue<ByteArray>(const ByteArray& raw){rawValue=raw;}
template<>
inline void Cpp::setRawValue<std::string>(const std::string& raw){rawValue=ByteArray(raw.begin(),raw.end());}

class ETHArxmlParser;

class ETHERNET_ARXML_EXPORT EthArxmlFile
{
public:
    EthArxmlFile(const std::string& filePath);
    ~EthArxmlFile();
    int parse();
    //获取服务的所有名称
    int getAllServiceInterfaceNames(std::vector<std::string> &serviceInterfaceNames);
    //获取所有client服务实例的名称
    int getAllRequiredServiceInstaceNames(std::vector<std::string> &requiredServiceInstanceNames);
    //获取所有server服务实例名称
    int getAllProvidedServiceInstaceNames(std::vector<std::string> &providedServiceInstanceNames);
    //通过服务名称获取服务的client实例
    int getServiceRequiredInstance(const std::string& interfaceName,std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> &requiredServiceInstaces);
    //通过服务名称获取服务的server实例
    int getServiceProvidedInstance(const std::string& interfaceName,std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> &providedServiceInstaces);
    //通过服务名称获取传输设置信息
    int getServiceInterfaceTransformationProset(const std::string& interfaceName, std::shared_ptr<TransformationPropSet> &transformationPropSet);
    //通过服务名称获取EventGroup
    int getServiceInterfaceEventGroup(const std::string& interfaceName,std::vector< std::shared_ptr<EventGroup>> &eventGroup);
    //通过服务名称获取Field
    int getServiceInterfaceFiled(const std::string& interfaceName, std::vector<std::shared_ptr<FieldInfo>> &interfaceFiled);
    //通过服务实例名称获取field
    int getServiceInstanceFiled(const std::string& instanceName, std::vector<std::shared_ptr<FieldInfo>> &interfaceFiled);
    //通过服务获取InterfaceMethod
    int getServiceInterfaceMethod(const std::string& interfaceName, std::vector<std::shared_ptr<MethodInfo>> &interfaceMethod);
    //通过服务实例名称获取method
    int getServiceInstanceMethod(const std::string& instanceName, std::vector<std::shared_ptr<MethodInfo>> &interfaceMethod);
    //通过服务名称获取CppImplementationDataTypes
    int getCppStruct(const std::string& fieldName,std::shared_ptr<Cpp> &cpp);
    // 根据path获取cpp结构体：service name.fieldname.property
    int getCppStructByPathName(const std::string& pathName,std::shared_ptr<Cpp> &cpp);
    //通过服务名称获取服务的所有信息
    int getServiceInterfaceInformation(const std::string& interfaceName,std::shared_ptr<InterfaceInformation> &interfaceInfo);
    //通过Field名称获取FieldInfo
    int getFieldInfoByName(const std::string& fieldName,std::shared_ptr<FieldInfo> &fieldInfo);
    //通过method名称获取MethodInfo
    int getMethodInfoByName(const std::string& methodName,std::shared_ptr<MethodInfo> &methodInfo);
    //通过ServiceInstance获取服务
    int getServiceInterfacebyServiceIntanceName(const std::string& instanceName,std::shared_ptr<InterfaceInformation> &interfaceInfo);
    //通过服务实例判断服务实例是provided还是required,参数isRequired为true就是Required类型，反之为Provided
    int getServiceInstanceType(const std::string& instanceName,bool &isRequired);
    //通过eventGroup名称查找eventGroup
    int getEventGroupByName(const std::string& eventGroupName,std::shared_ptr<EventGroup> &eventGroup);
    //通过RequiredInstance名字获取RequiredInstance
    int getRequiredInstanceByRequiredInstance(const std::string& serviceInstanceName,std::shared_ptr<RequiredServiceInstaceInfo> &requiredServiceInstaces);
    //通过RequiredInstance名字获取RequiredInstance
    int getProvidedInstanceByProvidedInstance(const std::string& serviceInstanceName,std::shared_ptr<ProvidedServiceInstaceInfo> &providedServiceInstaces);

    std::shared_ptr<InterfaceInformation> getInterfaceInfoByInterfaceName(const std::string& name);
    std::shared_ptr<InterfaceInformation> getInterfaceInfoByInstanceName(const std::string& insname);
    const std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>& getInterfaceInfoMap()const;

    //以下变量留给外部暂存一些信息用,用作C++ 向C的转化
    std::unordered_map<std::string/*instance 名称*/,std::shared_ptr<std::vector<Field>>> fieldMap;
    std::unordered_map<std::string/*fiedlname*/,std::shared_ptr<Get>> getMap;
    std::unordered_map<std::string/*field name*/,std::shared_ptr<Set>> setMap;
    std::unordered_map<std::string/*field name*/,std::shared_ptr<Notified>> notifiedMap;
    std::unordered_map<std::string/*instance 名称*/,std::shared_ptr<std::vector<Method>>> methodMap;//EventGroupInfo
    std::unordered_map<std::string/*instance 名称*/,std::shared_ptr<std::vector<EventGroupInfomation>>> eventGroupMap;
    std::unordered_map<std::string/*cpp 名称*/,std::shared_ptr<CppTag>> cppTagMap;
    std::unordered_map<std::string/*method 名称*/, std::shared_ptr<std::vector<Argument>>> argumentMap;
    std::unordered_map<std::string/*event group名称*/, std::shared_ptr<std::vector<Notified>>> notifiedListMap;
    std::unordered_map<std::string/*instance name*/,std::shared_ptr<std::vector<ProvidedServiceInstaceInformation>>> serviceNameProvideInstance;
    std::unordered_map<std::string/*instance name*/,std::shared_ptr<std::vector<RequiredServiceInstaceInformation>>> serviceNameRequiredInstance;
    std::unordered_map<std::string/*instance name*/,std::shared_ptr<InterfaceInfo>> serviceInstanceInterfaceInfo;
private:

    ETHArxmlParser* p_ethArxmlParser=nullptr;
    int parseResult=-1;
    std::unordered_map<std::string/*interface name*/,std::shared_ptr<InterfaceInformation>> interfaceInformationMap;
    std::unordered_map<std::string/*instance name*/,std::shared_ptr<ProvidedServiceInstaceInfo>> providedServiceInstaceInfoMap;
    std::unordered_map<std::string/*instance name*/,std::shared_ptr<RequiredServiceInstaceInfo>> requiredServiceInstaceInfoMap;
};

typedef std::shared_ptr<EthArxmlFile> PEthArxmlFile;

#endif // ETHERNETARXMLFILE_H
