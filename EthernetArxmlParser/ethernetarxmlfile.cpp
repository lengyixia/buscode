#include "ethernetarxmlfile.h"
#include <string>
#include "ethernetarxmlparse.h"

using namespace std;
std::shared_ptr<Cpp> findNextLevelCppByName(std::shared_ptr<Cpp> cpp,const string& name)
{
    switch (cpp->categry) {
    case TYPE_REFERENCE:
    case VALUE:
    case STRING:
        return nullptr;
        break;
    case VECTOR:
    case ARRAY:
    {
        if(cpp->subElements->empty())
            return nullptr;
        auto iter=name.find("[");
        if(iter==string::npos)
        {
            return cpp->subElements->at(0);
        }
        else
        {
            string sub(name.begin()+iter+1,name.end());
            int index=atoi(sub.c_str());
            if(index>=cpp->subElements->size())
            {
                return nullptr;
            }
            return cpp->subElements->at(index);
        }

    }
    break;
    case STRUCTURE:
    {
        for(auto& emp:*cpp->subElements)
        {
            if(emp->shortName==name)
                return emp;
        }
    }
    default:
        break;
    }
    return nullptr;
}
std::vector<std::string> Stringsplit(const std::string& str, const std::string& split)
{
    std::vector<std::string> res;
    size_t curpos=0;
    size_t pos=str.find(split,curpos);
    int step = split.size();
    while(pos!=str.npos)
    {
        auto mid=str.substr(curpos,pos-curpos);
        curpos=(pos+step);
        pos=str.find(split,curpos);
        if(mid.empty())
            continue;
        res.emplace_back(mid);
    }
    if(curpos==str.size()) //以分隔符结尾
        return res;

    std::string last=str.substr(curpos,str.size()-curpos);
    if(!last.empty())
        res.emplace_back(last);
    return res;
}

void swapEndian(std::vector<char>& data)
{
    std::reverse(data.begin(), data.end());
}

EthArxmlFile::EthArxmlFile(const string &filePath)
{
    p_ethArxmlParser=new ETHArxmlParser(filePath);
}

EthArxmlFile::~EthArxmlFile()
{
    for(auto& iterface:interfaceInformationMap){
        iterface.second->eventGroup.clear();
        iterface.second->field.clear();
        iterface.second->method.clear();
        iterface.second->requiredServiceInstaceInfo.clear();
        iterface.second->providedServiceInstaceInfo.clear();
        iterface.second->transformationPropSet.reset();
    }

    for(auto& iterface:providedServiceInstaceInfoMap){
        iterface.second->interfaceInfo.reset();  //防止循环引用，导致释放不了
    }
    for(auto& iterface:requiredServiceInstaceInfoMap){
        iterface.second->interfaceInfo.reset();  //防止循环引用，导致释放不了
    }
    if(p_ethArxmlParser)
        delete p_ethArxmlParser;
}

int EthArxmlFile::parse()
{
    parseResult= p_ethArxmlParser->parseFile();
    if(parseResult==0)
    {
        p_ethArxmlParser->makeInterfaceInformation(interfaceInformationMap,providedServiceInstaceInfoMap,requiredServiceInstaceInfoMap);
    }
    return parseResult;
}

int EthArxmlFile::getAllServiceInterfaceNames(std::vector<std::string> &serviceInterfaceNames)
{
   return  p_ethArxmlParser->getAllServiceInterfaceNames(serviceInterfaceNames);

}

int EthArxmlFile::getAllRequiredServiceInstaceNames(std::vector<std::string> &requiredServiceInstanceNames)
{
    return p_ethArxmlParser->getRequiredServiceIntanceNames(requiredServiceInstanceNames);
}

int EthArxmlFile::getAllProvidedServiceInstaceNames(std::vector<std::string> &providedServiceInstanceNames)
{
    return p_ethArxmlParser->getProvidedServiceIntanceNames(providedServiceInstanceNames);
}

int EthArxmlFile::getServiceRequiredInstance(const string &interfaceName, std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> &requiredServiceInstace)
{
    auto it=interfaceInformationMap.find(interfaceName);
    if(it!=interfaceInformationMap.end())
    {
        for(size_t i=0;i<it->second->requiredServiceInstaceInfo.size();i++)
        {
            requiredServiceInstace.push_back(it->second->requiredServiceInstaceInfo.at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
}

int EthArxmlFile::getServiceProvidedInstance(const string &interfaceName, std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> &providedServiceInstace)
{
    auto it=interfaceInformationMap.find(interfaceName);
    if(it!=interfaceInformationMap.end())
    {
        for(size_t i=0;i<it->second->providedServiceInstaceInfo.size();i++)
        {
            providedServiceInstace.push_back(it->second->providedServiceInstaceInfo.at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
}

int EthArxmlFile::getServiceInterfaceTransformationProset(const string &interfaceNames, std::shared_ptr<TransformationPropSet> &transformationPropSet)
{
    auto it=interfaceInformationMap.find(interfaceNames);
    if(it!=interfaceInformationMap.end())
    {
        transformationPropSet=it->second->transformationPropSet;
        return 0;
    }else
    {
        return 1;
    }
}

int EthArxmlFile::getServiceInterfaceEventGroup(const string &interfaceNames, std::vector< std::shared_ptr<EventGroup>> &eventGroup)
{
    auto it=interfaceInformationMap.find(interfaceNames);
    if(it!=interfaceInformationMap.end())
    {
        std::shared_ptr<InterfaceInformation> interfaceInformation=it->second;
        for(size_t i=0;i<interfaceInformation->eventGroup.size();i++)
        {
            eventGroup.push_back(interfaceInformation->eventGroup.at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
}

int EthArxmlFile::getServiceInterfaceFiled(const string &interfaceNames, std::vector<std::shared_ptr<FieldInfo>> &interfaceFiled)
{
    auto it=interfaceInformationMap.find(interfaceNames);
    if(it!=interfaceInformationMap.end())
    {
        std::shared_ptr<InterfaceInformation> interfaceInformation=it->second;
        for(size_t i=0;i<interfaceInformation->field.size();i++)
        {
            interfaceFiled.push_back(interfaceInformation->field.at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
}

int EthArxmlFile::getServiceInstanceFiled(const std::string &instanceName, std::vector<std::shared_ptr<FieldInfo> > &interfaceFiled)
{
    auto p=getInterfaceInfoByInstanceName(instanceName);
    if(!p)
        return SERVICE_NAME_NOT_FOUND;
    interfaceFiled=p->field;
    return SOMEIP_SUCCESS;
}

int EthArxmlFile::getServiceInterfaceMethod(const string &interfaceNames, std::vector<std::shared_ptr<MethodInfo>> &interfaceMethod)
{
    auto it=interfaceInformationMap.find(interfaceNames);
    if(it!=interfaceInformationMap.end())
    {
        std::shared_ptr<InterfaceInformation> interfaceInformation=it->second;
        for(size_t i=0;i<interfaceInformation->method.size();i++)
        {
            interfaceMethod.push_back(interfaceInformation->method.at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
}

int EthArxmlFile::getServiceInstanceMethod(const std::string &instanceName, std::vector<std::shared_ptr<MethodInfo> > &interfaceMethod)
{
    auto face=getInterfaceInfoByInstanceName(instanceName);
    if(!face)
        return SERVICE_NAME_NOT_FOUND;
    interfaceMethod.insert(interfaceMethod.end(),face->method.begin(),face->method.end());
    return 0;
}

int EthArxmlFile::getCppStruct(const string &fieldName, std::shared_ptr<Cpp> &cpp)
{
    cpp=std::make_shared<Cpp>();
    int res=p_ethArxmlParser->getCppStruct(fieldName,cpp);
    return res;
}

int EthArxmlFile::getCppStructByPathName(const string &pathName, std::shared_ptr<Cpp> &cpp)
{
    string pathStr(pathName);
    vector<string> pathList=Stringsplit(pathStr,".");
    if(pathList.empty())
        return -104; // 路径错误
    if(pathList.size()<=1)
        return -104; // 只传入了以及service名称
    pathList.erase(pathList.begin());
    std::shared_ptr<FieldInfo> fieldInfo;
    auto ret=getFieldInfoByName(pathList[0].data(),fieldInfo);
    if(ret)
        return -104;
    cpp=fieldInfo->Cpp;
    pathList.erase(pathList.begin());
    for(auto &path:pathList)
    {
        cpp=findNextLevelCppByName(cpp,path);
    }
    if(!cpp)
        return -104;
    return 0;
}

int EthArxmlFile::getServiceInterfaceInformation(const string &fieldName, std::shared_ptr<InterfaceInformation> &interfaceInfo)
{
    auto iter=interfaceInformationMap.find(fieldName);
    if(iter==interfaceInformationMap.end())
    {
        interfaceInfo=nullptr;
        return 1;
    }
    interfaceInfo=iter->second;
    return 0;
}

int EthArxmlFile::getFieldInfoByName(const string &fieldName, std::shared_ptr<FieldInfo> &fieldInfo)
{
    std::vector<std::string> names;
    this->getAllServiceInterfaceNames(names);
     std::vector<std::shared_ptr<FieldInfo>> field;
    for(std::string& name:names)
    {
        this->getServiceInterfaceFiled(name.c_str(),field);
        for(int i=0;i<field.size();i++)
        {
            std::string shortName=field.at(i)->shortName;
            if(shortName==fieldName)
            {
                fieldInfo=field.at(i);
                return 0;
            }
        }
    }
    return 1;
}

int EthArxmlFile::getMethodInfoByName(const string &methodName, std::shared_ptr<MethodInfo> &methodInfo)
{
    std::vector<std::string> names;
    this->getAllServiceInterfaceNames(names);
     std::vector<std::shared_ptr<MethodInfo>> method;
    for(std::string& name:names)
    {
        this->getServiceInterfaceMethod(name.c_str(),method);
        for(int i=0;i<method.size();i++)
        {
            std::string shortName=method.at(i)->shortName;
            if(shortName==methodName)
            {
                methodInfo=method.at(i);
                return 0;
            }
        }
    }
    return 1;

}
//通过ServiceInstance获取服务
int EthArxmlFile::getServiceInterfacebyServiceIntanceName(const string &instanceName, std::shared_ptr<InterfaceInformation> &interfaceInfo)
{
    auto& interfaceDeploymrnt=p_ethArxmlParser->getinterfaceMptoDeployment();
    std::string interfaceName;
    auto& requiredServiceInstaceMap=p_ethArxmlParser->getRequiredServiceInstaceMap();
    auto& providedServiceInstaceMap=p_ethArxmlParser->getProvidedServiceInstaceMap();
    auto it=requiredServiceInstaceMap.find(instanceName);
    if(it!=requiredServiceInstaceMap.end())
    {
        for(auto &interfaceDeployPair:interfaceDeploymrnt)
        {
            if(interfaceDeployPair.second==it->second->serviceInterfaceDeployment)
            {
                interfaceName=interfaceDeployPair.first;
            }
        }
    }
    auto it2=providedServiceInstaceMap.find(instanceName);
    if(it2!=providedServiceInstaceMap.end())
    {
        for(auto &interfaceDeployPair:interfaceDeploymrnt)
        {
            if(interfaceDeployPair.second==it2->second->serviceInterfaceDeployment)
            {
                interfaceName=interfaceDeployPair.first;
            }
        }
    }
    return getServiceInterfaceInformation(interfaceName.data(),interfaceInfo);
}
//通过服务实例判断服务实例是provided还是required,参数isRequired为true就是Required类型，反之为Provided
int EthArxmlFile::getServiceInstanceType(const string &instanceName, bool &isRequired)
{
    std::shared_ptr<InterfaceInformation> interfaceInfo;
    this->getServiceInterfacebyServiceIntanceName(instanceName,interfaceInfo);
    if(interfaceInfo)
    {
        for(size_t i=0;i<interfaceInfo->requiredServiceInstaceInfo.size();i++)
        {
            if(interfaceInfo->requiredServiceInstaceInfo.at(i)->shortName==instanceName)
            {
                isRequired=true;
                return 0;
            }
        }
        for(size_t i=0;i<interfaceInfo->providedServiceInstaceInfo.size();i++)
        {
            if(interfaceInfo->providedServiceInstaceInfo.at(i)->shortName==instanceName)
            {
                isRequired=false;
                return 0;
            }
        }
    }
    return 1;
}

int EthArxmlFile::getEventGroupByName(const string &eventGroupName, std::shared_ptr<EventGroup> &eventGroup)
{
    //std::shared_ptr<EventGroup> res=nullptr;
    std::vector<std::string> names;
    this->getAllServiceInterfaceNames(names);
    std::vector<std::shared_ptr<FieldInfo>> field;
    for(std::string& name:names)
    {
        std::shared_ptr<InterfaceInformation> interfaceInfo;
        this->getServiceInterfaceInformation(name.c_str(),interfaceInfo);
        if(interfaceInfo!=nullptr)
        {
            auto& event=interfaceInfo->eventGroup;
            for(int i=0;i<event.size();i++)
            {
                std::shared_ptr<EventGroup> en=event.at(i);
                if(en->shortName==eventGroupName)
                {
                    eventGroup= en;
                    return 0;
                }
            }
        }

    }
    return 1;
}

int EthArxmlFile::getRequiredInstanceByRequiredInstance(const string &serviceInstanceName, std::shared_ptr<RequiredServiceInstaceInfo> &requiredServiceInstaces)
{
    auto it=requiredServiceInstaceInfoMap.find(serviceInstanceName);
    if(it!=requiredServiceInstaceInfoMap.end())
    {
        requiredServiceInstaces = it->second;
        return 0;
    }
    return 1;

}
//通过RequiredInstance名字获取RequiredInstance
int EthArxmlFile:: getProvidedInstanceByProvidedInstance(const string &serviceInstanceName, std::shared_ptr<ProvidedServiceInstaceInfo> &providedServiceInstaces)
{
    auto it=providedServiceInstaceInfoMap.find(serviceInstanceName);
    if(it!=providedServiceInstaceInfoMap.end())
    {
        providedServiceInstaces = it->second;
        return 0;
    }
    return 1;
}

std::shared_ptr<InterfaceInformation> EthArxmlFile::getInterfaceInfoByInstanceName(const std::string &insname)
{
    auto iter=providedServiceInstaceInfoMap.find(insname);
    if(iter!=providedServiceInstaceInfoMap.end())
        return iter->second->interfaceInfo;
    auto iter2=requiredServiceInstaceInfoMap.find(insname);
    if(iter2!=requiredServiceInstaceInfoMap.end())
        return iter2->second->interfaceInfo;
    return nullptr;
}

std::shared_ptr<InterfaceInformation> EthArxmlFile::getInterfaceInfoByInterfaceName(const std::string &name)
{
    auto iter=interfaceInformationMap.find(name);
    if(iter==interfaceInformationMap.end())
        return nullptr;
    return iter->second;
}

const std::unordered_map<string, std::shared_ptr<InterfaceInformation> > &EthArxmlFile::getInterfaceInfoMap() const
{
    return interfaceInformationMap;
}

Cpp::Cpp()
{
    if(subElements == nullptr)
    {
        subElements = make_shared<std::vector<std::shared_ptr<Cpp>>>();
    }
}

Cpp::Cpp(const Cpp &other){
    shortName=other.shortName;
    categry=other.categry;
    if(subElements == nullptr)
    {
        subElements = make_shared<std::vector<std::shared_ptr<Cpp>>>();
    }
    for(auto& sub:*other.subElements)
    {
        std::shared_ptr<Cpp> ncpp(new Cpp(*sub));
        subElements->emplace_back(ncpp);
    }
    if(other.elementTemplate != nullptr)
    {
        elementTemplate=std::shared_ptr<Cpp>(new Cpp(*other.elementTemplate));
    }
    computhed=other.computhed;
    dataConstrs=other.dataConstrs;
    type=other.type;
    arraySize=other.arraySize;
    vectorMaxSize=other.vectorMaxSize;
    string=other.string;
    currntValue=other.currntValue;
    structEleTypeName=other.structEleTypeName;
}

ElementValueType Cpp::getValueType() const
{
    switch (categry) {
    case VECTOR:
    case STRUCTURE:
    case ARRAY:
        return E_COMPLEX_TYPE;
        break;
    case TYPE_REFERENCE:
    case VALUE:
    {
        switch (type) {
        case type_bool:
            return E_BOOL;
            break;
        case type_uint8_t:
            return E_UCHAR;
            break;
        case type_int8_t:
            return E_CHAR;
            break;
        case type_uint16_t:
            return E_USHORT;
            break;
        case type_int16_t:
            return E_SHORT;
            break;
        case type_uint32_t:
            return E_UINT;
            break;
        case type_int32_t:
            return E_INT;
            break;
        case type_uint64_t:
            return E_ULONGLONG;
            break;
        case type_int64_t:
            return E_LONGLONG;
            break;
        case type_float:
            return E_FLOAT;
            break;
        case type_double:
            return E_DOUBLE;
            break;
        default:
            return E_UNKOWN_TYPE;
            break;
        }
    }
    break;
    case STRING:
        return E_STRING;
    default:
        return E_UNKOWN_TYPE;
        break;
    }
}

void Cpp::makeAllElementInfo(std::vector<ArElementInfo> &info, const std::string &uppath, const std::string &parentPath)
{
    std::string myPath;
    if(uppath.empty())
    {
        myPath=shortName;
    }
    else
    {
        if(uppath.back()!=']')//上一级是VECTOR或ARRAY,数组中的元素不能有名字,就用[x]代表了元素的名字
            myPath=uppath+"."+shortName;
    }

    switch (categry) {
    case TYPE_REFERENCE:
    case VALUE:
    case STRING:
    {
        auto& ref=info.emplace_back(ArElementInfo());
        strncpy(ref.parentPath,parentPath.c_str(),sizeof(ArElementInfo::parentPath));
        strncpy(ref.fullPath,myPath.c_str(),sizeof(ArElementInfo::fullPath));
        ref.isLeafNode=true;
        ref.valueType= getValueType();
        break;
    }
    case VECTOR:
    case ARRAY:
    {
        if(subElements->size()==0)
        {
            auto& ref=info.emplace_back(ArElementInfo());
            strncpy(ref.parentPath,parentPath.c_str(),sizeof(ArElementInfo::parentPath));
            strncpy(ref.fullPath,myPath.c_str(),sizeof(ArElementInfo::fullPath));
            ref.isLeafNode=false;
            ref.valueType= getValueType();
        }
        else
        {
            auto vecparentPath=parentPath+"."+shortName;
            for(int i=0;i<subElements->size();i++)
            {
                std::string vecEleName= myPath+"["+std::to_string(i)+"]";
                subElements->at(i)->makeAllElementInfo(info,vecEleName,vecparentPath);
            }
        }
    }
    break;
    case STRUCTURE:
    {
        auto vecparentPath=parentPath+"."+shortName;
        for(int i=0;i<subElements->size();i++)
        {
            std::string strEleName= myPath+"."+shortName;
            subElements->at(i)->makeAllElementInfo(info,strEleName,vecparentPath);
        }
    }
    break;

    default:
        break;
    }
}

Cpp *Cpp::getElementCppByPath(std::vector<std::string>& pathList)
{
    if(pathList.empty()) //路径用完了，返回当前我自己
    {
        return this;
    }
    auto firstring=pathList.front();
    pathList.erase(pathList.begin());
    auto firstiter=firstring.find("[");
    if(firstiter!=string::npos) //ARRAY或者VECTOR
    {
        auto seciter=firstring.find("]");
        if(seciter!=string::npos&&seciter>firstiter)
        {
            int num=atoi(firstring.substr(firstiter,seciter-firstiter).c_str()) ;
            if(num>=subElements->size())
            {
                return nullptr;
            }
            return subElements->at(num)->getElementCppByPath(pathList);
        }
        return nullptr;
    }
    else //
    {
        for(auto& sub:*subElements)
        {
            if(sub->shortName==firstring)
            {
                return sub->getElementCppByPath(pathList);
            }
        }
    }
    return nullptr;
}

int Cpp::makeRawData(std::shared_ptr<Cpp> cpp, std::vector<char> &rawData)
{
    auto category = this->categry;
    int ret = -1;
    vector<char> tmpData;
    switch (category)
    {
    case VECTOR:
    {
        ret = makeRawDataInVector(tmpData, cpp);
        rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
        break;
    }
    case STRUCTURE:
    {
        ret = makeRawDataInStructure(tmpData, cpp);
        rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
        break;
    }
    case ARRAY:
    {
        ret = makeRawDataInArray(tmpData, cpp);
        rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
        break;
    }
    case TYPE_REFERENCE:
    {
        auto type = cpp->type;
        switch (type)
        {
        case type_bool:
        {
            bool tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_uint8_t:
        {
            uint8_t tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_int8_t:
        {
            int8_t tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_uint16_t:
        {
            uint16_t tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_int16_t:
        {
            int16_t tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_uint32_t:
        {
            uint32_t tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_int32_t:
        {
            int32_t tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_uint64_t:
        {
            uint64_t tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_int64_t:
        {
            int64_t tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_float:
        {
            float tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case type_double:
        {
            double tmpVal = cpp->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        default:
        {
            break;
        }
        }

        swapEndian(rawData);
        break;
    }
    default:
        ret = -1;
        break;
    }
    return ret == -1 ? -1 : 0;
}

int Cpp::modifyRawDataByName(FieldValue* rawData, std::vector<std::string> &path, ElementValue value)
{
    auto elementType = value.elementType;
    vector<char> tmpData(rawData->value,rawData->value+rawData->len);
    std::shared_ptr<Cpp> tmpCpp = std::make_shared<Cpp>(*this);
    configCppByRawData(tmpCpp, tmpData);
    if(elementType == E_COMPLEX_TYPE) return -104;
    int ret = modifyCppByCategory(tmpCpp, categry, path, value);
    if(ret)
        return ret;
    vector<char> cppRawData;
    makeRawData(tmpCpp, cppRawData);
    if(cppRawData.size() != rawData->len) return -104;
    memcpy(rawData->value, cppRawData.data(), rawData->len);
    return 0;
}

int Cpp::getElementValueByName(const FieldValue *fieldValue, std::vector<std::string> &namePath, ElementValue *value)
{
    std::vector<char> valueData(fieldValue->value,fieldValue->value+fieldValue->len);

    std::shared_ptr<Cpp> tmpCpp(new Cpp(*this));
    configCppByRawData(tmpCpp, valueData);
    return getElementValueByCategory(tmpCpp, tmpCpp->categry, namePath, *value, nullptr);
}

int Cpp::modifyVectorCppByRawData(const FieldValue *fieldValue)
{
    std::vector<char> valueData(fieldValue->value,fieldValue->value+fieldValue->len);

    auto ct = this->categry;
    return configCppByCategory(ct, valueData);
}

int Cpp::configCppByRawData(vector<char> &rawData)
{
    auto category = this->categry;
    return this->configCppByCategory(category, rawData);
}

int Cpp::configCppByCategory(FieldCategory category, vector<char> &rawData)
{
    switch (category)
    {
    case TYPE_REFERENCE:
    {
        return this->configCppInTypeReference(rawData);
    }
    case VECTOR:
    {
        return this->configCppInVector(rawData);
    }
    case STRUCTURE:
    {
        return this->configCppInStructure(rawData);
    }
    case ARRAY:
    {
        return this->configCppInArray(rawData);
    }
    case STRING:
    {
        return this->configCppInString(rawData);
    }
    default:
        return -1;
    }
    return !(rawData.size() == 0);
}

int Cpp::configCppInTypeReference(vector<char> &rawData)
{
    if(rawData.size() == 0) return -2; // rawData Invalid
    auto type = this->type;
    int typeLen = 0;
    switch (type)
    {
    case type_bool:
    {
        typeLen = sizeof(bool);
        break;
    }
    case type_uint8_t:
    {
        typeLen = sizeof(uint8_t);
        break;
    }
    case type_int8_t:
    {
        typeLen = sizeof(int8_t);
        break;
    }
    case type_uint16_t:
    {
        typeLen = sizeof(uint16_t);
        break;
    }
    case type_int16_t:
    {
        typeLen = sizeof(int16_t);
        break;
    }
    case type_uint32_t:
    {
        typeLen = sizeof(uint32_t);
        break;
    }
    case type_int32_t:
    {
        typeLen = sizeof(int32_t);
        break;
    }
    case type_uint64_t:
    {
        typeLen = sizeof(uint64_t);
        break;
    }
    case type_int64_t:
    {
        typeLen = sizeof(int64_t);
        break;
    }
    case type_float:
    {
        typeLen = sizeof(float);
        break;
    }
    case type_double:
    {
        typeLen = sizeof(double);
        break;
    }
    default:
    {
        return -1; // type error
    }
    }
    if(int(rawData.size()) < typeLen) return -2; //rawData Invalid
    rawData.erase(rawData.begin(), rawData.begin() + typeLen);
    return 0; // success
}

int Cpp::configCppInVector(std::vector<char> &rawData)
{
    int vectorSize = 0;
    if(!getLengthData(rawData, vectorSize)) return -2; // rawDataInvalid
    if(this->categry != VECTOR) return -1; // type error
    vector<char> tmpData(rawData.begin(), rawData.begin() + vectorSize);
    rawData.erase(rawData.begin(), rawData.begin() + vectorSize);
    auto vectorEles = this->subElements;
    size_t index = 0;
    auto templateVec = this->elementTemplate;
    while(tmpData.size())
    {
        if(vectorEles->size() == 0 || index > (vectorEles->size() - 1))
        {
            auto newVectorEle = std::shared_ptr<Cpp>(templateVec);
            vectorEles->push_back(newVectorEle);
        }
        auto vecEleCt = vectorEles->at(index)->categry;
        int ret = vectorEles->at(index)->configCppByCategory(vecEleCt, tmpData);
        if(ret) return ret;
        index++;
    }
    if(index < this->subElements->size())
    {
        this->subElements->resize(index);
    }
    return 0;
}

int Cpp::configCppInArray(std::vector<char> &rawData)
{
    int arraySize = 0;
    if(!getLengthData(rawData, arraySize)) return -2; // rawDataInvalid
    if(this->categry != ARRAY) return -1; // type error
    vector<char> tmpData(rawData.begin(), rawData.begin() + arraySize);
    rawData.erase(rawData.begin(), rawData.begin() + arraySize);
    auto arrayEles = this->subElements;
    for(auto &arrayEle : *arrayEles)
    {
        auto arrayEleCt = arrayEle->categry;
        int ret = arrayEle->configCppByCategory(arrayEleCt, tmpData);
        if(ret) return ret;
    }
    return !(tmpData.size() == 0);
}

int Cpp::configCppInStructure(vector<char> &rawData)
{
    int structSize = 0;
    if(!getLengthData(rawData, structSize)) return -2; // rawDataInvalid
    if(this->categry != STRUCTURE) return -1; // type error
    vector<char> tmpData(rawData.begin(), rawData.begin() + structSize);
    rawData.erase(rawData.begin(), rawData.begin() + structSize);
    auto structEles = this->subElements;
    for(auto &structEle : *structEles)
    {
        auto structEleCt = structEle->categry;
        int ret = structEle->configCppByCategory(structEleCt, tmpData);
        if(ret) return ret;
    }
    return !(tmpData.size() == 0);
}

int Cpp::configCppInString(vector<char> &rawData)
{
    int stringSize = 0;
    if(!getLengthData(rawData, stringSize)) return -2; // rawDataInvalid
    if(this->categry != STRING) return -1; // type error
    if(stringSize > int(rawData.size())) return -2; // rawDataInvalid
    this->string.resize(stringSize);
    memcpy(this->string.data(), rawData.data(), stringSize);
    rawData.erase(rawData.begin(), rawData.begin() + stringSize);
    return 0;
}

int Cpp::makeRawDataInVector(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    auto vectorEles = cpp->subElements;
    int ret = 0;
    vector<char> tmpData;
    for(auto &vectorEle : *vectorEles)
    {
        auto vectorEleCategory = vectorEle->categry;
        int len = makeRawDataByCategory(tmpData, vectorEle, vectorEleCategory);
        if(len == -1) return -1;
        ret += len;
    }
    insertLengthData(tmpData, ret);
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    return ret + 4;
}

int Cpp::makeRawDataInArray(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    auto arrayEles = cpp->subElements;
    int ret = 0;
    vector<char> tmpData;
    for(auto &arrEle : *arrayEles)
    {
        auto arrCategory = arrEle->categry;
        int len = makeRawDataByCategory(tmpData, arrEle, arrCategory);
        if(len == -1) return -1;
        ret += len;
    }
    insertLengthData(tmpData, ret);
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    return ret + 4;
}

int Cpp::makeRawDataInStructure(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    auto elements = cpp->subElements;
    int ret = 0;
    vector<char> tmpData;
    for(auto& element : *elements)
    {
        auto subCategory = element->categry;
        int len = makeRawDataByCategory(tmpData, element, subCategory);
        if(len == -1) return -1;
        ret += len;
    }
    insertLengthData(tmpData, ret);
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    return ret + 4;
}

int Cpp::makeRawDataInTypeReference(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    vector<char> tmpData;
    auto cppType = cpp->type;
    switch (cppType)
    {
    case type_bool:
    {
        bool tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(bool));
        memcpy(tmpData.data(), &tmpVal, sizeof(bool));
        swapEndian(tmpData);
        break;
    }
    case type_uint8_t:
    {
        uint8_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint8_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint8_t));
        swapEndian(tmpData);
        break;
    }
    case type_int8_t:
    {
        int8_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int8_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int8_t));
        swapEndian(tmpData);
        break;
    }
    case type_uint16_t:
    {
        uint16_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint16_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint16_t));
        swapEndian(tmpData);
        break;
    }
    case type_int16_t:
    {
        int16_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int16_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int16_t));
        swapEndian(tmpData);
        break;
    }
    case type_uint32_t:
    {
        uint32_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint32_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint32_t));
        swapEndian(tmpData);
        break;
    }
    case type_int32_t:
    {
        int32_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int32_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int32_t));
        swapEndian(tmpData);
        break;
    }
    case type_uint64_t:
    {
        uint64_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint64_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint64_t));
        swapEndian(tmpData);
        break;
    }
    case type_int64_t:
    {
        int64_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int64_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int64_t));
        swapEndian(tmpData);
        break;
    }
    case type_float:
    {
        float tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(float));
        memcpy(tmpData.data(), &tmpVal, sizeof(float));
        swapEndian(tmpData);
        break;
    }
    case type_double:
    {
        double tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(double));
        memcpy(tmpData.data(), &tmpVal, sizeof(double));
        swapEndian(tmpData);
        break;
    }
    default:
    {
        break;
    }
    }
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    return tmpData.size() == 0 ? -1 : tmpData.size();
}

int Cpp::makeRawDataInString(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    vector<char> tmpData;
    tmpData.resize(cpp->string.size());
    memcpy(tmpData.data(), cpp->string.data(), cpp->string.size());
    rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    insertLengthData(rawData, tmpData.size());
    return tmpData.size() + 4;
}

int Cpp::makeRawDataByCategory(vector<char> &rawData, std::shared_ptr<Cpp> cpp, FieldCategory category)
{
    int len = 0;
    switch (category)
    {
    case TYPE_REFERENCE:
    {
        len = makeRawDataInTypeReference(rawData, cpp);
        break;
    }
    case VECTOR:
    {
        len = makeRawDataInVector(rawData, cpp);
        break;
    }
    case STRUCTURE:
    {
        len = makeRawDataInStructure(rawData, cpp);
        break;
    }
    case ARRAY:
    {
        len = makeRawDataInArray(rawData, cpp);
        break;
    }
    case STRING:
    {
        len = makeRawDataInString(rawData, cpp);
        break;
    }
    default:
    {
        len = -1;
        break;
    }
    }
    return len;
}

int Cpp::configCppByRawData(std::shared_ptr<Cpp> cpp, vector<char> &rawData)
{
    auto category = cpp->categry;
    return configCppByCategory(cpp, category, rawData);
}

int Cpp::configCppByCategory(std::shared_ptr<Cpp> cpp, FieldCategory category, vector<char> &rawData)
{
    switch (category)
    {
    case TYPE_REFERENCE:
    {
        return configCppInTypeReference(cpp, rawData);
    }
    case VECTOR:
    {
        return configCppInVector(cpp, rawData);
    }
    case STRUCTURE:
    {
        return configCppInStructure(cpp, rawData);
    }
    case ARRAY:
    {
        return configCppInArray(cpp, rawData);
    }
    case STRING:
    {
        return configCppInString(cpp, rawData);
    }
    default:
        return -1;
    }
    return !(rawData.size() == 0);
}

int Cpp::configCppInTypeReference(std::shared_ptr<Cpp> cpp, vector<char> &rawData)
{
    if(rawData.size() == 0) return -2; // rawData Invalid
    auto type = cpp->type;
    int typeLen = 0;
    switch (type)
    {
    case type_bool:
    {
        bool tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 1);
        swapEndian(tmpData);
        typeLen = sizeof(bool);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_uint8_t:
    {
        uint8_t tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 1);
        swapEndian(tmpData);
        typeLen = sizeof(uint8_t);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_int8_t:
    {
        int8_t tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 1);
        swapEndian(tmpData);
        typeLen = sizeof(int8_t);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_uint16_t:
    {
        uint16_t tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 2);
        swapEndian(tmpData);
        typeLen = sizeof(uint16_t);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_int16_t:
    {
        int16_t tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 2);
        swapEndian(tmpData);
        typeLen = sizeof(int16_t);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_uint32_t:
    {
        uint32_t tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 4);
        swapEndian(tmpData);
        typeLen = sizeof(uint32_t);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_int32_t:
    {
        int32_t tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 4);
        swapEndian(tmpData);
        typeLen = sizeof(int32_t);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_uint64_t:
    {
        uint64_t tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 8);
        swapEndian(tmpData);
        typeLen = sizeof(uint64_t);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_int64_t:
    {
        int64_t tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 8);
        swapEndian(tmpData);
        typeLen = sizeof(int64_t);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_float:
    {
        float tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 4);
        swapEndian(tmpData);
        typeLen = sizeof(float);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    case type_double:
    {
        double tmpVal;
        vector<char> tmpData(rawData.begin(), rawData.begin() + 8);
        swapEndian(tmpData);
        typeLen = sizeof(double);
        memcpy(&tmpVal, tmpData.data(), typeLen);
        cpp->currntValue = tmpVal;
        break;
    }
    default:
    {
        return -1; // type error
    }
    }
    if(int(rawData.size()) < typeLen) return -2; //rawData Invalid
    rawData.erase(rawData.begin(), rawData.begin() + typeLen);
    return 0; // success
}

int Cpp::configCppInVector(std::shared_ptr<Cpp> cpp, vector<char> &rawData)
{
    int vectorSize = 0;
    if(!getLengthData(rawData, vectorSize)) return -2; // rawDataInvalid
    if(cpp->categry != VECTOR) return -1; // type error
    vector<char> tmpData(rawData.begin(), rawData.begin() + vectorSize);
    rawData.erase(rawData.begin(), rawData.begin() + vectorSize);
    auto vectorEles = cpp->subElements;
    size_t index = 0;
    auto templateVec = cpp->elementTemplate;
    while(tmpData.size())
    {
        if(vectorEles->size() == 0 || index > (vectorEles->size() - 1))
        {
            auto newVectorEle = std::shared_ptr<Cpp>(templateVec);
            vectorEles->push_back(newVectorEle);
        }
        auto vecEleCt = vectorEles->at(index)->categry;
        int ret = configCppByCategory(vectorEles->at(index++), vecEleCt, tmpData);
        if(ret) return ret;
    }
    if(index < cpp->subElements->size())
    {
        cpp->subElements->resize(index);
    }
    return 0;
}

int Cpp::configCppInArray(std::shared_ptr<Cpp> cpp, vector<char> &rawData)
{
    int arraySize = 0;
    if(!getLengthData(rawData, arraySize)) return -2; // rawDataInvalid
    if(cpp->categry != ARRAY) return -1; // type error
    vector<char> tmpData(rawData.begin(), rawData.begin() + arraySize);
    rawData.erase(rawData.begin(), rawData.begin() + arraySize);
    auto arrayEles = cpp->subElements;
    for(auto &arrayEle : *arrayEles)
    {
        auto arrayEleCt = arrayEle->categry;
        int ret = configCppByCategory(arrayEle, arrayEleCt, tmpData);
        if(ret) return ret;
    }
    return !(tmpData.size() == 0);
}

int Cpp::configCppInStructure(std::shared_ptr<Cpp> cpp, vector<char> &rawData)
{
    int structSize = 0;
    if(!getLengthData(rawData, structSize)) return -2; // rawDataInvalid
    if(cpp->categry != STRUCTURE) return -1; // type error
    vector<char> tmpData(rawData.begin(), rawData.begin() + structSize);
    rawData.erase(rawData.begin(), rawData.begin() + structSize);
    auto structEles = cpp->subElements;
    for(auto &structEle : *structEles)
    {
        auto structEleCt = structEle->categry;
        int ret = configCppByCategory(structEle, structEleCt, tmpData);
        if(ret) return ret;
    }
    return !(tmpData.size() == 0);
}

int Cpp::configCppInString(std::shared_ptr<Cpp> cpp, vector<char> &rawData)
{
    int stringSize = 0;
    if(!getLengthData(rawData, stringSize)) return -2; // rawDataInvalid
    if(cpp->categry != STRING) return -1; // type error
    if(stringSize > int(rawData.size())) return -2; // rawDataInvalid
    cpp->string.resize(stringSize);
    memcpy(cpp->string.data(), rawData.data(), stringSize);
    rawData.erase(rawData.begin(), rawData.begin() + stringSize);
    return 0;
}

int Cpp::modifyCppByCategory(std::shared_ptr<Cpp> cpp, FieldCategory category, std::vector<std::string>& pathList, ElementValue value)
{
    switch (category)
    {
    case VECTOR:
    {
        return modifyCppInVector(cpp, pathList, value);
    }
    case STRUCTURE:
    {
        return modifyCppInStructure(cpp, pathList, value);
    }
    case ARRAY:
    {
        return modifyCppInArray(cpp, pathList, value);
    }
    case TYPE_REFERENCE:
    {
        return modifyCppInTypeReference(cpp, pathList, value);
    }
    case STRING:
    {
        return modifyCppInString(cpp, pathList, value);
    }
    default:
        return -104;
    }
    if(pathList.size() != 0) return -104;
    return 0;
}

int Cpp::modifyCppInVector(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue value)
{
    if(pathList.size() == 0) return -104; // 路径Error
    auto vectorStr = pathList[0];
    pathList.erase(pathList.begin());
    auto vectorNumIndexl = vectorStr.find('[');
    auto vectorNumIndexr = vectorStr.find(']');
    size_t vectorIndex = 0;
    if(vectorNumIndexl == std::string::npos || vectorNumIndexr == std::string::npos)
        return -104;
    vectorIndex = std::stoi(vectorStr.substr(vectorNumIndexl + 1, vectorNumIndexr - vectorNumIndexl - 1));
    while ((vectorIndex + 1) != cpp->subElements->size())
    {
        if ((vectorIndex + 1) > cpp->subElements->size())
        {
            cpp->subElements->push_back(make_shared<Cpp>(*cpp->elementTemplate));
        }
        else
        {
            cpp->subElements->pop_back();
        }
    }
    auto vectrorEleCpp = cpp->subElements->at(vectorIndex);
    auto vectorEleCategory = vectrorEleCpp->categry;
    return modifyCppByCategory(vectrorEleCpp, vectorEleCategory, pathList, value);
}

int Cpp::modifyCppInArray(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue value)
{
    if(pathList.size() == 0) return -104;
    auto arrayStr = pathList[0];
    pathList.erase(pathList.begin());
    auto arrayNumIndexl = arrayStr.find('[');
    auto arrayNumIndexr = arrayStr.find(']');
    size_t arrayIndex = 0;
    if(arrayNumIndexl == std::string::npos || arrayNumIndexr == std::string::npos)
        return -1;
    arrayIndex = std::stoi(arrayStr.substr(arrayNumIndexl + 1, arrayNumIndexr - arrayNumIndexl - 1));
    if(arrayIndex + 1 > (cpp->subElements->size())) return -104; // index 越界
    auto arrayEleCpp = cpp->subElements->at(arrayIndex);
    auto arrayEleCategory = arrayEleCpp->categry;
    return modifyCppByCategory(arrayEleCpp, arrayEleCategory, pathList, value);
}

int Cpp::modifyCppInStructure(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue value)
{
    if(pathList.size() == 0) return -104;
    auto structEleName = pathList[0];
    auto structEles = cpp->subElements;
    auto lIndex = structEleName.find('[');
    if(lIndex != std::string::npos)
    {
        structEleName = structEleName.substr(0, lIndex);
    }
    else
    {
        pathList.erase(pathList.begin());
    }
    for(auto &structEle : *structEles)
    {
        if(structEle->shortName == structEleName)
        {
            auto structEleCt = structEle->categry;
            return modifyCppByCategory(structEle, structEleCt, pathList, value);
        }
    }
    return -104;
}

int Cpp::modifyCppInTypeReference(std::shared_ptr<Cpp> cpp, std::vector<std::string>& pathList, ElementValue value)
{
    /// @date: 2025.05.09 change by wtf
    /// @brief: 由于vector元素直接使用vector名字+下标表示，因此在上一层就会将pathList处理掉
    if(pathList.size() != 0) return -104;
    auto typeReferenceType = cpp->type;
    switch (typeReferenceType)
    {
    case type_bool:
    {
        bool tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_uint8_t:
    {
        uint8_t tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_int8_t:
    {
        int8_t tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_uint16_t:
    {
        uint16_t tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_int16_t:
    {
        int16_t tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_uint32_t:
    {
        uint32_t tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_int32_t:
    {
        int32_t tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_uint64_t:
    {
        uint64_t tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_int64_t:
    {
        int64_t tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_float:
    {
        float tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    case type_double:
    {
        double tmpVal = value.value();
        cpp->currntValue = tmpVal;
        break;
    }
    default:
    {
        return -104;
    }
    }
    return 0;
}

int Cpp::modifyCppInString(std::shared_ptr<Cpp> cpp, std::vector<std::string> &pathList, ElementValue value)
{
    if(pathList.size() != 0) return -104;
    int valueLen = strlen(value.Data.stringData);
    cpp->string.resize(valueLen);
    memcpy(cpp->string.data(), value.Data.stringData, valueLen);
    if(pathList.size() != 0) return -104;
    return 0;
}

int Cpp::getElementValueByCategory(std::shared_ptr<Cpp> cpp, FieldCategory category, std::vector<std::string> &pathList, ElementValue &value, std::shared_ptr<Cpp> parentCpp)
{
    switch (category)
    {
    case TYPE_REFERENCE:
    {
        return getElementValueInTypeReference(cpp, pathList, value, parentCpp);
    }
    case VECTOR:
    {
        return getElementValueInVector(cpp, pathList, value, parentCpp);
    }
    case STRUCTURE:
    {
        return getElementValueInStructure(cpp, pathList, value, parentCpp);
    }
    case ARRAY:
    {
        return getElementValueInArray(cpp, pathList, value, parentCpp);
    }
    case STRING:
    {
        return getElementValueInString(cpp, pathList, value, parentCpp);
    }
    default:
        return -104;
    }
    if(pathList.size() != 0) return -104;
    return 0;
}

int Cpp::getElementValueInVector(std::shared_ptr<Cpp> cpp, std::vector<std::string> &pathList, ElementValue &value, std::shared_ptr<Cpp> parentCpp)
{
    if(pathList.size() == 0) return -104; // 路径Error
    auto vectorStr = pathList[0];
    pathList.erase(pathList.begin());
    auto vectorNumIndexl = vectorStr.find('[');
    auto vectorNumIndexr = vectorStr.find(']');
    size_t vectorIndex = 0;
    if(vectorNumIndexl == std::string::npos || vectorNumIndexr == std::string::npos)
        return -104;
    vectorIndex = std::stoi(vectorStr.substr(vectorNumIndexl + 1, vectorNumIndexr - vectorNumIndexl));
    if(vectorIndex > (cpp->subElements->size() - 1)) return -104; // index 越界
    auto vectrorEleCpp = cpp->subElements->at(vectorIndex);
    auto vectorEleCategory = vectrorEleCpp->categry;
    return getElementValueByCategory(vectrorEleCpp, vectorEleCategory, pathList, value, cpp);
}

int Cpp::getElementValueInArray(std::shared_ptr<Cpp> cpp, std::vector<std::string> &pathList, ElementValue &value, std::shared_ptr<Cpp> parentCpp)
{
    if(pathList.size() == 0) return -104;
    auto arrayStr = pathList[0];
    pathList.erase(pathList.begin());
    auto arrayNumIndexl = arrayStr.find('[');
    auto arrayNumIndexr = arrayStr.find(']');
    size_t arrayIndex = 0;
    if(arrayNumIndexl == std::string::npos || arrayNumIndexr == std::string::npos)
        return -104;
    arrayIndex = std::stoi(arrayStr.substr(arrayNumIndexl + 1, arrayNumIndexr - arrayNumIndexl));
    if(arrayIndex > (cpp->subElements->size() - 1)) return -104; // index 越界
    auto arrayEleCpp = cpp->subElements->at(arrayIndex);
    auto arrayEleCategory = arrayEleCpp->categry;
    return getElementValueByCategory(arrayEleCpp, arrayEleCategory, pathList, value, cpp);
}

int Cpp::getElementValueInStructure(std::shared_ptr<Cpp> cpp, std::vector<std::string> &pathList, ElementValue &value, std::shared_ptr<Cpp> parentCpp)
{
    if(pathList.size() == 0) return -104;
    auto structEleName = pathList[0];
    auto structEles = cpp->subElements;
    auto lIndex = structEleName.find('[');
    if(lIndex != std::string::npos)
    {
        structEleName = structEleName.substr(0, lIndex);
    }
    else
    {
        pathList.erase(pathList.begin());
    }
    for(auto &structEle : *structEles)
    {
        if(structEle->shortName == structEleName)
        {
            auto structEleCt = structEle->categry;
            return getElementValueByCategory(structEle, structEleCt, pathList, value, cpp);
        }
    }
    return -104;
}

int Cpp::getElementValueInTypeReference(std::shared_ptr<Cpp> cpp, std::vector<std::string> &pathList, ElementValue &value, std::shared_ptr<Cpp> parentCpp)
{
    /// @date: 2025.05.21 change by name
    /// @brief: 如果field的第一级就是Typereference，即pathList.size() == 0，正常进行处理不需要判断路径有效性
    if(pathList.size() != 0) return -104;
    auto typeReferenceType = cpp->type;
    switch (typeReferenceType)
    {
    case type_bool:
    {
        bool tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_BOOL, tmpVal);
        break;
    }
    case type_uint8_t:
    {
        uint8_t tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_UCHAR, tmpVal);
        break;
    }
    case type_int8_t:
    {
        int8_t tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_CHAR, tmpVal);
        break;
    }
    case type_uint16_t:
    {
        uint16_t tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_USHORT, tmpVal);
        break;
    }
    case type_int16_t:
    {
        int16_t tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_SHORT, tmpVal);
        break;
    }
    case type_uint32_t:
    {
        uint32_t tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_UINT, tmpVal);
        break;
    }
    case type_int32_t:
    {
        int32_t tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_INT, tmpVal);
        break;
    }
    case type_uint64_t:
    {
        uint64_t tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_ULONGLONG, tmpVal);
        break;
    }
    case type_int64_t:
    {
        int64_t tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_LONGLONG, tmpVal);
        break;
    }
    case type_float:
    {
        float tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_FLOAT, tmpVal);
        break;
    }
    case type_double:
    {
        double tmpVal = cpp->currntValue;
        value.setValue(ElementValueType::E_DOUBLE, tmpVal);
        break;
    }
    default:
    {
        return -104;
    }
    }
    return 0;
}

int Cpp::getElementValueInString(std::shared_ptr<Cpp> cpp, std::vector<std::string> &pathList, ElementValue &value, std::shared_ptr<Cpp> parentCpp)
{
    if(pathList.size() != 0) return -104;
    value.setComplexValue(ElementValueType::E_STRING, cpp->string.data(), cpp->string.size());
    if(pathList.size() != 0) return -104;
    return 0;
}

void Cpp::insertLengthData(vector<char> &rawData, int len)
{
    vector<char> sizeData;
    sizeData.resize(4);
    memcpy(sizeData.data(), &len, sizeof(int));
    swapEndian(sizeData);
    rawData.insert(rawData.begin(), sizeData.begin(), sizeData.end());
}

bool Cpp::getLengthData(vector<char> &rawData, int &len)
{
    if(rawData.size() < 4) return false;
    vector<char> tmpData;
    tmpData.resize(4);
    memcpy(tmpData.data(), rawData.data(), tmpData.size());
    rawData.erase(rawData.begin(), rawData.begin() + 4);
    tmpData = changeEndian(tmpData);
    memcpy(&len, tmpData.data(), tmpData.size());
    return true;
}

