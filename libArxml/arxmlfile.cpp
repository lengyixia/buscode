#include "arxmlfile.h"
#include "libarxml.h"

void swapEndian(std::vector<char>& data)
{
    std::reverse(data.begin(), data.end());
}

ArxmlFile::ArxmlFile(const char * filePath)
{
    libArxml.reset(new LibArxml(filePath));
}

LibArxml *ArxmlFile::getArxml() const
{
    return libArxml.get();
}

int ArxmlFile::parse()
{
    return libArxml->parse();
}

int ArxmlFile::getAllServiceInterfaceNames(std::vector<std::string> &serviceInterfaceNames)
{
    std::shared_ptr<std::vector<std::string>> allServiceInterfaceNames=std::make_shared<std::vector<std::string>>();
    libArxml->getAllServiceInterfaceNames(allServiceInterfaceNames);
    for(int i=0;i<allServiceInterfaceNames->size();i++)
    {
        serviceInterfaceNames.push_back(allServiceInterfaceNames->at(i));
    }
    return 0;
}

int ArxmlFile::getAllRequiredServiceInstaceNames(std::vector<std::string> &requiredServiceInstanceNames)
{
    std::shared_ptr<std::vector<std::string>> allServiceInterfaceNames=make_shared<std::vector<std::string>>();
    libArxml->findRequiredServiceInstaceNames(allServiceInterfaceNames);
    for(int i=0;i<allServiceInterfaceNames->size();i++)
    {
        requiredServiceInstanceNames.push_back(allServiceInterfaceNames->at(i));
    }
    return 0;

}

int ArxmlFile::getAllProvidedServiceInstaceNames(std::vector<std::string> &providedServiceInstanceNames)
{

    std::shared_ptr<std::vector<std::string>> allServiceInterfaceNames=make_shared<std::vector<std::string>>();
    libArxml->findProvidedServiceInstaceNames(allServiceInterfaceNames);
    for(int i=0;i<allServiceInterfaceNames->size();i++)
    {
        providedServiceInstanceNames.push_back(allServiceInterfaceNames->at(i));
    }
    return 0;
}

int ArxmlFile::getServiceRequiredInstance(const wb_int8_t * interfaceName,std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> &requiredServiceInstace)
{
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=libArxml->getInterfaceInformation();
    auto it=InterfaceInformationMap->find(interfaceName);
    if(it!=InterfaceInformationMap->end())
    {
        for(int i=0;i<it->second->requiredServiceInstaceInfo->size();i++)
        {
            requiredServiceInstace.push_back(it->second->requiredServiceInstaceInfo->at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
    return 1;
}

int ArxmlFile::getServiceProvidedInstance(const wb_int8_t * interfaceName,std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> &providedServiceInstace)
{
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=libArxml->getInterfaceInformation();
    auto it=InterfaceInformationMap->find(interfaceName);
    if(it!=InterfaceInformationMap->end())
    {
        for(int i=0;i<it->second->providedServiceInstaceInfo->size();i++)
        {
            providedServiceInstace.push_back(it->second->providedServiceInstaceInfo->at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
}

//int ArxmlFile::getServiceInterfaceEndpoint(const wb_int8_t * interfaceNames,std::shared_ptr<Endpoint> &endpoint)
//{
//    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=this->getInterfaceInformation();
//    auto it=InterfaceInformationMap->find(interfaceNames);
//    if(it!=InterfaceInformationMap->end())
//    {
//        //endpoint=it->second->endpoint;
//        return 0;
//    }else
//    {
//        return 1;
//    }
//}

int ArxmlFile::getServiceInterfaceTransformationProset(const wb_int8_t * interfaceNames, std::shared_ptr<TransformationPropSet> &transformationPropSet)
{
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=libArxml->getInterfaceInformation();
    auto it=InterfaceInformationMap->find(interfaceNames);
    if(it!=InterfaceInformationMap->end())
    {
        transformationPropSet=it->second->transformationPropSet;
        return 0;
    }else
    {
        return 1;
    }
}

int ArxmlFile::getServiceInterfaceEventGroup(const wb_int8_t * interfaceNames,std::vector< std::shared_ptr<EventGroup>> &eventGroup)
{

    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=libArxml->getInterfaceInformation();
    auto it=InterfaceInformationMap->find(interfaceNames);
    if(it!=InterfaceInformationMap->end())
    {
        std::shared_ptr<InterfaceInformation> interfaceInformation=it->second;
        for(int i=0;i<interfaceInformation->eventGroup->size();i++)
        {
            eventGroup.push_back(interfaceInformation->eventGroup->at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
}

int ArxmlFile::getServiceInterfaceFiled(const wb_int8_t * interfaceNames, std::vector<std::shared_ptr<FieldInfo>> &interfaceFiled)
{
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=libArxml->getInterfaceInformation();
    auto it=InterfaceInformationMap->find(interfaceNames);
    if(it!=InterfaceInformationMap->end())
    {
        std::shared_ptr<InterfaceInformation> interfaceInformation=it->second;
        for(int i=0;i<interfaceInformation->field->size();i++)
        {
            interfaceFiled.push_back(interfaceInformation->field->at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
}

int ArxmlFile::getServiceInterfaceMethod(const wb_int8_t * interfaceNames, std::vector<std::shared_ptr<MethodInfo>> &interfaceMethod)
{
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=libArxml->getInterfaceInformation();
    auto it=InterfaceInformationMap->find(interfaceNames);
    if(it!=InterfaceInformationMap->end())
    {
        std::shared_ptr<InterfaceInformation> interfaceInformation=it->second;
        for(int i=0;i<interfaceInformation->method->size();i++)
        {
            interfaceMethod.push_back(interfaceInformation->method->at(i));
        }
        return 0;
    }else
    {
        return 1;
    }
}

int ArxmlFile::getCppStruct(const wb_int8_t * fieldName,std::shared_ptr<Cpp> &cpp)
{
    cpp=std::make_shared<Cpp>();
    int res=libArxml->getCppStruct(fieldName,cpp);
//    cpp=cpp2;
    return res;
}

int ArxmlFile::getServiceInterfaceInformation(const wb_int8_t * fieldName,std::shared_ptr<InterfaceInformation> &interfaceInfo)
{
    interfaceInfo=libArxml->getInterfaceInformationByName(fieldName);

    if(interfaceInfo==nullptr)
    {
        return 1;
    }else
    {
        return 0;
    }
}

int ArxmlFile::getFieldInfoByName(const wb_int8_t * fieldName,std::shared_ptr<FieldInfo> &fieldInfo)
{
    std::vector<std::string> names;
    this->getAllServiceInterfaceNames(names);
     std::vector<std::shared_ptr<FieldInfo>> field;
    for(std::string name:names)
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

int ArxmlFile::getMethodInfoByName(const wb_int8_t * methodName,std::shared_ptr<MethodInfo> &methodInfo)
{
    std::vector<std::string> names;
    this->getAllServiceInterfaceNames(names);
     std::vector<std::shared_ptr<MethodInfo>> method;
    for(std::string name:names)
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
int ArxmlFile::getServiceInterfacebyServiceIntanceName(const wb_int8_t * instanceName,std::shared_ptr<InterfaceInformation> &interfaceInfo)
{
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<RequiredServiceInstace >>> requiredServiceInstaceMap =libArxml->getRequiredServiceInstaceMap();
    auto it=requiredServiceInstaceMap->find(instanceName);
    std::shared_ptr<ServiceInterface> serviceInterface;
    if(it!=requiredServiceInstaceMap->end())
    {
        if(it->second->serviceInterfaceDeployment->fieldDeployment->size()>0)
        {
             serviceInterface=it->second->serviceInterfaceDeployment->fieldDeployment->at(0)->serviceInterface;
        }else if(it->second->serviceInterfaceDeployment->methodDeployment->size()>0)
        {
            serviceInterface=it->second->serviceInterfaceDeployment->methodDeployment->at(0)->serviceInterface;
        }else
        {
            return 1;
        }

        this->getServiceInterfaceInformation(serviceInterface->shortName.c_str(),interfaceInfo);
        return 0;
    }else
    {
        std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ProvidedServiceInstace >>> ProvidedServiceInstaceMap =libArxml->getProvidedServiceInstaceMap();
        auto it=ProvidedServiceInstaceMap->find(instanceName);
        if(it!=ProvidedServiceInstaceMap->end())
        {
            if(it->second->serviceInterfaceDeployment->fieldDeployment->size()>0)
            {
                serviceInterface=it->second->serviceInterfaceDeployment->fieldDeployment->at(0)->serviceInterface;
            }else if(it->second->serviceInterfaceDeployment->methodDeployment->size()>0)
            {
                serviceInterface=it->second->serviceInterfaceDeployment->methodDeployment->at(0)->serviceInterface;
            }else {
                return 1;

            }
            this->getServiceInterfaceInformation(serviceInterface->shortName.c_str(),interfaceInfo);
            return 0;
        }
    }
    return 1;
}
//通过服务实例判断服务实例是provided还是required,参数isRequired为true就是Required类型，反之为Provided
int ArxmlFile::getServiceInstanceType(const wb_int8_t * instanceName,bool &isRequired)
{
    std::shared_ptr<InterfaceInformation> interfaceInfo;
    this->getServiceInterfacebyServiceIntanceName(instanceName,interfaceInfo);
    if(interfaceInfo!=nullptr && interfaceInfo->requiredServiceInstaceInfo!=nullptr)
    {
        for(int i=0;i<interfaceInfo->requiredServiceInstaceInfo->size();i++)
        {
            if(interfaceInfo->requiredServiceInstaceInfo->at(i)->shortName==instanceName)
            {
                isRequired=true;
                return 0;
            }
        }
    }
    if(interfaceInfo!=nullptr && interfaceInfo->providedServiceInstaceInfo!=nullptr)
    {
        for(int i=0;i<interfaceInfo->providedServiceInstaceInfo->size();i++)
        {
            if(interfaceInfo->providedServiceInstaceInfo->at(i)->shortName==instanceName)
            {
                isRequired=false;
                return 0;
            }
        }
    }
    return 1;
}

int ArxmlFile::getEventGroupByName(const wb_int8_t * eventGroupName,std::shared_ptr<EventGroup> &eventGroup)
{
    //std::shared_ptr<EventGroup> res=nullptr;
    std::vector<std::string> names;
    this->getAllServiceInterfaceNames(names);
    std::vector<std::shared_ptr<FieldInfo>> field;
    for(std::string name:names)
    {
        std::shared_ptr<InterfaceInformation> interfaceInfo;
        this->getServiceInterfaceInformation(name.c_str(),interfaceInfo);
        if(interfaceInfo!=nullptr && interfaceInfo->eventGroup!=nullptr)
        {
            std::shared_ptr<std::vector< std::shared_ptr<EventGroup>>>event=interfaceInfo->eventGroup;
            if(event!=nullptr)
            {
                for(int i=0;i<event->size();i++)
                {
                    std::shared_ptr<EventGroup> en=event->at(i);
                    if(en->shortName==eventGroupName)
                    {
                        eventGroup= en;
                        return 0;
                    }
                }
            }

        }

    }
    return 1;
}

int ArxmlFile::getRequiredInstanceByRequiredInstance(const wb_int8_t * serviceInstanceName,std::shared_ptr<RequiredServiceInstaceInfo> &requiredServiceInstaces)
{
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInfo>>> requiredServiceInstaceInfoMap=libArxml->getRequiredServiceInstaceInfoMap();
    auto it=requiredServiceInstaceInfoMap->find(serviceInstanceName);
    if(it!=requiredServiceInstaceInfoMap->end())
    {
        requiredServiceInstaces = it->second;
        return 0;
    }
    return 1;

}
//通过RequiredInstance名字获取RequiredInstance
int ArxmlFile:: getProvidedInstanceByProvidedInstance(const wb_int8_t * serviceInstanceName,std::shared_ptr<ProvidedServiceInstaceInfo> &providedServiceInstaces)
{
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInfo>>> providedServiceInstaceInfoMap=libArxml->getProvidedServiceInstaceInfoMap();
    auto it=providedServiceInstaceInfoMap->find(serviceInstanceName);
    if(it!=providedServiceInstaceInfoMap->end())
    {
        providedServiceInstaces = it->second;
        return 0;
    }
    return 1;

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
    elementTemplate=std::shared_ptr<Cpp>(new Cpp(*other.elementTemplate));
    computhed=other.computhed;
    dataConstrs=other.dataConstrs;
    type=other.type;
    arraySize=other.arraySize;
    vectorMaxSize=other.vectorMaxSize;
    string=other.string;
    currntValue=other.currntValue;
}

int Cpp::makeRawData(vector<char> &rawData)
{
    auto category = this->categry;
    int ret = -1;
    switch (category)
    {
    case VECTOR:
    {
        ret = makeRawDataInVector(rawData, std::shared_ptr<Cpp>(this));
        break;
    }
    case STRUCTURE:
    {
        ret = makeRawDataInStructure(rawData, std::shared_ptr<Cpp>(this));
        break;
    }
    case ARRAY:
    {
        ret = makeRawDataInArray(rawData, std::shared_ptr<Cpp>(this));
        break;
    }
    case TYPE_REFERENCE:
    {
        auto type = this->type;
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case float_type:
        {
            float tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        case double_type:
        {
            double tmpVal = this->currntValue;
            rawData.resize(sizeof(tmpVal));
            memcpy(rawData.data(), &tmpVal, sizeof(tmpVal));
            break;
        }
        default:
        {
            break;
        }
        }
    }
    default:
        ret = -1;
        break;
    }
    return ret == -1 ? -1 : 0;
}

int Cpp::makeRawDataInVector(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    auto vectorEles = cpp->subElements;
    int ret = 0;
    for(auto &vectorEle : *vectorEles)
    {
        auto vectorEleCategory = vectorEle->categry;
        int len = makeRawDataByCategory(rawData, vectorEle, vectorEleCategory);
        if(len == -1) return -1;
        ret += len;
    }
    insertLengthData(rawData, ret);
    return ret + 4;
}

int Cpp::makeRawDataInArray(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    auto arrayEles = cpp->subElements;
    int ret = 0;
    for(auto &arrEle : *arrayEles)
    {
        auto arrCategory = arrEle->categry;
        int len = makeRawDataByCategory(rawData, arrEle, arrCategory);
        if(len == -1) return -1;
        ret += len;
    }
    insertLengthData(rawData, ret);
    return ret + 4;
}

int Cpp::makeRawDataInStructure(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    auto elements = cpp->subElements;
    int ret = 0;
    for(auto element : *elements)
    {
        auto subCategory = element->categry;
        int len = makeRawDataByCategory(rawData, element, subCategory);
        if(len == -1) return -1;
        ret += len;
    }
    insertLengthData(rawData, ret);
    return ret + 4;
}

int Cpp::makeRawDataInTypeReference(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    vector<char> tmpData;
    auto cppType = cpp->type;
    switch (cppType)
    {
    case bool_type:
    {
        bool tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(bool));
        memcpy(tmpData.data(), &tmpVal, sizeof(bool));
        swapEndian(tmpData);
        break;
    }
    case uint8_t_type:
    {
        uint8_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint8_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint8_t));
        swapEndian(tmpData);
        break;
    }
    case int8_t_type:
    {
        int8_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int8_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int8_t));
        swapEndian(tmpData);
        break;
    }
    case uint16_t_type:
    {
        uint16_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint16_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint16_t));
        swapEndian(tmpData);
        break;
    }
    case int16_t_type:
    {
        int16_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int16_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int16_t));
        swapEndian(tmpData);
        break;
    }
    case uint32_t_type:
    {
        uint32_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint32_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint32_t));
        swapEndian(tmpData);
        break;
    }
    case int32_t_type:
    {
        int32_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int32_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int32_t));
        swapEndian(tmpData);
        break;
    }
    case uint64_t_type:
    {
        uint64_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(uint64_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(uint64_t));
        swapEndian(tmpData);
        break;
    }
    case int64_t_type:
    {
        int64_t tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(int64_t));
        memcpy(tmpData.data(), &tmpVal, sizeof(int64_t));
        swapEndian(tmpData);
        break;
    }
    case float_type:
    {
        float tmpVal = cpp->currntValue;
        tmpData.resize(sizeof(float));
        memcpy(tmpData.data(), &tmpVal, sizeof(float));
        swapEndian(tmpData);
        break;
    }
    case double_type:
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
    rawData.insert(rawData.begin(), tmpData.begin(), tmpData.end());
    return tmpData.size() == 0 ? -1 : tmpData.size();
}

int Cpp::makeRawDataInString(vector<char> &rawData, std::shared_ptr<Cpp> cpp)
{
    return -1;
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

void Cpp::insertLengthData(vector<char> &rawData, int len)
{
    vector<char> sizeData;
    sizeData.resize(4);
    memcpy(sizeData.data(), &len, sizeof(int));
    swapEndian(sizeData);
    rawData.insert(rawData.begin(), sizeData.begin(), sizeData.end());
}

