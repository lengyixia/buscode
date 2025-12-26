#include "Debus_Someip.h"
#include "someipmanager.h"
#include <Iphlpapi.h>
#include <iostream>
#include <set>
#include "ethernetArxmlFile.h"
#include "SomeipRawDataParsed.h"
using namespace DySomeIp;
typedef set<string> AdapterIps;

std::shared_mutex handleMutex;
std::unordered_map<ARXMLHANDLE,PEthArxmlFile> ArxmlHandleMap;

#define WRITELOCKMAP std::unique_lock<shared_mutex>lock(handleMutex)
#define READLOCKMAP std::shared_lock<shared_mutex>lock(handleMutex)


#ifdef _WIN32  // Windows平台
#include <windows.h>

std::wstring Utf8ToWchar(const std::string& utf8Str) {
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8Str.c_str(), -1, NULL, 0);
    if (len == 0) {
        throw std::runtime_error("Failed to convert UTF-8 to wchar_t");
    }
    std::wstring wstr(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8Str.c_str(), -1, &wstr[0], len);
    return wstr;
}


std::string lpwstr_to_utf8(LPWSTR wstr) {
    if (wstr == nullptr) {
        return "";
    }

    // 第一步：获取转换所需的UTF-8字节数（包含终止符）
    int utf8_len = WideCharToMultiByte(
        CP_UTF8,               // 目标编码：UTF-8
        0,                     // 转换选项：默认
        wstr,                  // 源宽字符串
        -1,                    // 自动计算源字符串长度（包含终止符）
        nullptr,               // 目标缓冲区：先不分配
        0,                     // 目标缓冲区大小：0（仅获取所需长度）
        nullptr, nullptr       // 不使用默认字符
        );

    if (utf8_len == 0) {
        return ""; // 转换失败
    }

    // 第二步：分配缓冲区并执行转换
    std::string utf8_str(utf8_len, '\0');
    WideCharToMultiByte(
        CP_UTF8,
        0,
        wstr,
        -1,
        &utf8_str[0],          // 目标缓冲区
        utf8_len,              // 目标缓冲区大小
        nullptr, nullptr
        );

    // 移除多余的终止符（因为WideCharToMultiByte会添加\0，而std::string已包含空间）
    utf8_str.pop_back();
    return utf8_str;
}

#define USE_WCHAR_PATH
std::string GetDynamicLibraryPath()
{
    string name(BUILD_OUTPUT_NAME);
    HMODULE hModule = GetModuleHandleA(name.c_str());
    /// @date: 2025.08.20 change by mahg
    /// @brief:修改成wchar,然后统一使用utf-8字符
#ifdef USE_WCHAR_PATH
    WCHAR path[MAX_PATH];
    GetModuleFileName(hModule, path, MAX_PATH);
    std::string fullPath=lpwstr_to_utf8(path);
#else
    CHAR path[MAX_PATH];
    GetModuleFileNameA(hModule, path, MAX_PATH);
    std::string fullPath(path);
#endif
    size_t pos = fullPath.find_last_of("\\/");
    return fullPath.substr(0, pos);
}

#elif __linux__  // Linux平台

std::string GetDynamicLibraryPath()
{
    Dl_info dlInfo;
    dladdr((void*)GetDynamicLibraryPath, &dlInfo);
    char* path = realpath(dlInfo.dli_fname, NULL);
    std::string fullPath(path);
    free(path);
    size_t pos = fullPath.find_last_of("/");
    return fullPath.substr(0, pos);
}
#endif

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

int  creatArxmlParser(ARXMLHANDLE *h,const c_int8_t * filePath)
{
    EthArxmlFile *handle=new EthArxmlFile(filePath);
    int ret=handle->parse();
    if(ret)
        return ret;
    {
        WRITELOCKMAP;
        ArxmlHandleMap.insert(std::make_pair((ARXMLHANDLE)handle,PEthArxmlFile(handle)));
    }
    *h=(ARXMLHANDLE)handle;
    return SOMEIP_SUCCESS;
}

static int makeDataArrayFromDb(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *fieldName,ByteArray& raw)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<FieldInfo> fieldInfo=nullptr;
    std::shared_ptr<InterfaceInformation> info=us->getInterfaceInfoByInstanceName(instanceName);
    if(!info)
        return SERVICE_NAME_NOT_FOUND;
    int ret=us->getFieldInfoByName(fieldName,fieldInfo);
    if(ret)
        return ret;
    auto cpp=fieldInfo->Cpp;
    return cpp->makeRawData(cpp, raw);
}
static int makeMethodInArgDataArrayFromDb(ARXMLHANDLE handle, const c_int8_t *, const c_int8_t *method,ByteArray& raw)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<MethodInfo> fieldInfo=nullptr;
    us->getMethodInfoByName(method,fieldInfo);
    if(!fieldInfo)
        return METHOD_NAME_NOT_FOUND;
    for(const auto& arg:fieldInfo->ArgumentData)
    {
        if(arg->direction!="IN")
            continue;
        std::vector<char> tmprawdata;
        if(arg->cpp)
            arg->cpp->makeRawData(arg->cpp,tmprawdata);
        raw.insert(raw.end(), tmprawdata.begin(), tmprawdata.end());
    }
    return SOMEIP_SUCCESS;
}

int getAllRequiredServiceInstanceNames(ARXMLHANDLE handle,c_int8_t* msgsName,c_uint32_t length)
{
    int ret=0;
    std::vector<std::string> requiredServiceInstanceNames;
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    ret=us->getAllRequiredServiceInstaceNames(requiredServiceInstanceNames);
    if(ret != 0)
    {
        return ret;
    }
    std::string str;
    for(auto& s:requiredServiceInstanceNames)
    {
        if(!str.empty())
            str.push_back(',');
        str.append(s);
    }
    if(length<str.size()+1)
        return NEED_MORE_SPACE;
    strncpy(msgsName,str.c_str(),length);
    return ret;
}

int getAllProvidedServiceInstanceNames(ARXMLHANDLE handle,c_int8_t* msgsName,c_uint32_t length)
{
    std::vector<std::string> providedServiceInstanceNames;
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    int res=us->getAllProvidedServiceInstaceNames(providedServiceInstanceNames);
    if(res != 0)
    {
        return res;
    }
    std::string str;
    for(auto& s:providedServiceInstanceNames)
    {
        if(!str.empty())
            str.push_back(',');
        str.append(s);
    }
    if(length<str.size()+1)
        return NEED_MORE_SPACE;
    strncpy(msgsName,str.c_str(),length);
    return res;
}

int EndpointToEndpointInfo(std::shared_ptr<Endpoint> endpoint,EndpointInfo &endpointinfo)
{
    if(endpoint==nullptr)
    {
        return FUNCTION_PARAMIT_ERROR;
    }
    endpointinfo.ttl=endpoint->ttl;
    //type
    endpointinfo.ipAddressKeepBehavior=const_cast<char *>(endpoint->ipAddressKeepBehavior.c_str());
    //address
    endpointinfo.address =const_cast<char*>(endpoint->address.c_str());
    //source
    endpointinfo.source =const_cast<char*>(endpoint->source.c_str());
    //networkMask
    endpointinfo.networkMask =const_cast<char*>(endpoint->networkMask.c_str());
    //vlanName
    endpointinfo.vlanName =const_cast<char*>(endpoint->vlanName.c_str());
    //vlanIdentifier
    endpointinfo.vlanIdentifier=endpoint->vlanIdentifier;
    return 0;
}

int ClientConfigToClientTimerConfig(std::shared_ptr<ClientConfig> config,ClientTimerConfig& timerConfig)
{
    timerConfig.initalDelayMaxValue=config->initalDelayMaxValue;
    timerConfig.initalDelayMinValue=config->initalDelayMinValue;
    timerConfig.initialRepetitionsBaseDelay=config->initialRepetitionsBaseDelay;
    timerConfig.initialRepetitionMax=config->initialRepetitionMax;
    timerConfig.serviceFindTimeToLive=config->serviceFindTimeToLive;
    return 0;
}

int ServerConfigToServerTimerConfig(std::shared_ptr<ServerConfig> config,ServerTimerConfig& timerConfig)
{
    timerConfig.initalDelayMaxValue=config->initalDelayMaxValue;
    timerConfig.initalDelayMinValue=config->initalDelayMinValue;
    timerConfig.initialRepetitionsBaseDelay=config->initialRepetitionsBaseDelay;
    timerConfig.initialRepetitionMax=config->initialRepetitionMax;
    timerConfig.serviceFindTimeToLive=config->serviceFindTimeToLive;
    timerConfig.offerCyclicDelay=config->offerCyclicDelay;
    timerConfig.requestResponseDelayMax=config->requestResponseDelayMax;
    timerConfig.requestResponseDelayMin=config->requestResponseDelayMin;
    timerConfig.serviceOfferTimeToLive=config->serviceOfferTimeToLive;
    return 0;
}

//通过服务名称获取服务的client实例
static int getServiceRequiredInstance(ARXMLHANDLE handle,const c_int8_t * interfaceName,RequiredServiceInstaceInformation requiredServiceInstaces[],c_uint16_t *number)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    const auto& InterfaceInformationMap=us->getInterfaceInfoMap();
    auto it=InterfaceInformationMap.find(interfaceName);
    int len=it->second->requiredServiceInstaceInfo.size();
    if(*number<len)
    {
        return NEED_MORE_SPACE;
    }
    *number=len;
    if(it!=InterfaceInformationMap.end())
    {
        for(size_t i=0;i<it->second->requiredServiceInstaceInfo.size();i++)
        {
            //shortName
            requiredServiceInstaces[i].requiredMinorVersion=it->second->requiredServiceInstaceInfo.at(i)->requiredMinorVersion;
            requiredServiceInstaces[i].requiredServiceInstanceId=it->second->requiredServiceInstaceInfo.at(i)->requiredServiceInstanceId;
            requiredServiceInstaces[i].protocol=const_cast<char*>(it->second->requiredServiceInstaceInfo.at(i)->protocol.data());
            requiredServiceInstaces[i].shortName=const_cast<char*>(it->second->requiredServiceInstaceInfo.at(i)->shortName.data());
            requiredServiceInstaces[i].port=it->second->requiredServiceInstaceInfo.at(i)->port;
            EndpointToEndpointInfo(it->second->requiredServiceInstaceInfo.at(i)->unicastEndpoint, requiredServiceInstaces[i].unicastEndpoint);
            requiredServiceInstaces[i].sd.SDPort=const_cast<char*>(it->second->requiredServiceInstaceInfo.at(i)->sd->serviceDiscoveryPort.data());
            EndpointToEndpointInfo(it->second->requiredServiceInstaceInfo.at(i)->sd->endpoint, requiredServiceInstaces[i].sd.endpoint);
            //requiredServiceInstaces[i].sd.SDPort=const_cast<char*>(it->second->requiredServiceInstaceInfo->at(i)->sd->serviceDiscoveryPort.c_str());
            ClientConfigToClientTimerConfig(it->second->requiredServiceInstaceInfo.at(i)->config, requiredServiceInstaces[i].config);
        }
    }

    return 0;
}


//通过服务名称获取服务的server实例
static int getServiceProvidedInstance(ARXMLHANDLE handle,const c_int8_t * interfaceName,ProvidedServiceInstaceInformation providedServiceInstaces[],c_uint16_t *number)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    const auto& InterfaceInformationMap=us->getInterfaceInfoMap();
    auto it=InterfaceInformationMap.find(interfaceName);
    int len=it->second->providedServiceInstaceInfo.size();
    if(*number<len)
    {
        return NEED_MORE_SPACE;
    }
    *number=len;
    if(it!=InterfaceInformationMap.end())
    {
        for(size_t i=0;i<it->second->providedServiceInstaceInfo.size();i++)
        {
            providedServiceInstaces[i].protocol=const_cast<char*>(it->second->providedServiceInstaceInfo.at(i)->protocol.data());
            providedServiceInstaces[i].shortName=const_cast<char*>(it->second->providedServiceInstaceInfo.at(i)->shortName.data());
            providedServiceInstaces[i].port=it->second->providedServiceInstaceInfo.at(i)->port;
            EndpointToEndpointInfo(it->second->providedServiceInstaceInfo.at(i)->unicastEndpoint, providedServiceInstaces[i].unicastEndpoint);
            providedServiceInstaces[i].sd.SDPort=const_cast<char*>(it->second->providedServiceInstaceInfo.at(i)->sd->serviceDiscoveryPort.data());
            EndpointToEndpointInfo(it->second->providedServiceInstaceInfo.at(i)->sd->endpoint, providedServiceInstaces[i].sd.endpoint);
            ServerConfigToServerTimerConfig(it->second->providedServiceInstaceInfo.at(i)->config,providedServiceInstaces[i].config);
        }
    }

    return 0;
}


//通过服务名称获取服务的所有信息
int getServiceInterfaceInfoByInstanceName(ARXMLHANDLE handle, const c_int8_t * instanceName,InterfaceInfo *faceInfo)
{
    READLOCKMAP;
    auto ar=ArxmlHandleMap.find(handle);
    if(ar==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=ar->second;

    auto iter=us->serviceInstanceInterfaceInfo.find(instanceName);
    if(iter!=us->serviceInstanceInterfaceInfo.end())
    {
        *faceInfo = *iter->second;
        return SOMEIP_SUCCESS;
    }

    std::shared_ptr<InterfaceInfo> interfaceInfo(new InterfaceInfo);
    const auto& InterfaceInfo=us->getInterfaceInfoByInstanceName(instanceName);
    if(InterfaceInfo)
    {
        interfaceInfo->shortName=const_cast<char*>(InterfaceInfo->shortName.c_str());
        interfaceInfo->serviceInterfaceId=InterfaceInfo->serviceInterfaceId;
        interfaceInfo->interfaceMajorversion=InterfaceInfo->interfaceMajorversion;
        interfaceInfo->interfaceMinorVersion=InterfaceInfo->interfaceMinorVersion;
        //interfaceInfo->

        //field
        int len=InterfaceInfo->field.size();
        interfaceInfo->fieldNumber=len;
        std::shared_ptr<vector<Field>> pt;
        pt->resize(len);

        for(int i=0;i<len;i++)
        {
            if(InterfaceInfo->field.at(i)->getting!=nullptr)
            {
                std::shared_ptr<Get> get =std::make_shared<Get>();
                get->methodId=InterfaceInfo->field.at(i)->getting->methodId;
                get->transportProtocol=const_cast<char*>(InterfaceInfo->field.at(i)->getting->transportProtocol.c_str());
                (*pt)[i].getting=get.get();
                us->getMap.insert(std::make_pair(InterfaceInfo->field.at(0)->shortName,get));
            }else
            {
                (*pt)[i].getting=nullptr;
            }
            if(InterfaceInfo->field.at(i)->setting!=nullptr)
            {
                std::shared_ptr<Set> set =std::make_shared<Set>();
                set->methodId=InterfaceInfo->field.at(i)->setting->methodId;
                set->transportProtocol=const_cast<char*>(InterfaceInfo->field.at(i)->setting->transportProtocol.c_str());
                (*pt)[i].setting=set.get();
                us->setMap.insert(std::make_pair(InterfaceInfo->field.at(0)->shortName,set));
            }else
            {
                (*pt)[i].setting=nullptr;
            }

            if(InterfaceInfo->field.at(i)->notifier!=nullptr)
            {
                std::shared_ptr<Notified> notifier =std::make_shared<Notified>();
                notifier->eventId=InterfaceInfo->field.at(i)->notifier->eventId;
                notifier->transportProtocol=const_cast<char*>(InterfaceInfo->field.at(i)->notifier->transportProtocol.c_str());
                notifier->shortName=const_cast<char*>(InterfaceInfo->field.at(i)->notifier->shortName.c_str());
                (*pt)[i].notifier=notifier.get();
                us->notifiedMap.insert(std::make_pair(InterfaceInfo->field.at(0)->shortName,notifier));
            }else
            {
                (*pt)[i].notifier=nullptr;
            }

            (*pt)[i].shortName=const_cast<char*>(InterfaceInfo->field.at(i)->shortName.c_str());
            (*pt)[i].hasGetSetNotifier=InterfaceInfo->field.at(i)->hasGetSetNotifier;
            (*pt)[i].categry=InterfaceInfo->field.at(i)->Cpp->categry;
        }

        us->fieldMap.insert(std::make_pair(instanceName,pt));
        interfaceInfo->field=pt.get()->data();
        interfaceInfo->fieldNumber=pt->size();
        //method
        int len2=InterfaceInfo->method.size();
        interfaceInfo->methodNumber=len2;
        if(len2==0)
        {
            interfaceInfo->method=nullptr;
        }else
        {
            std::shared_ptr<vector<Method>> pt2(new vector<Method>);
            pt2->resize(len2);
            for(int i=0;i<len2;i++)
            {
                (*pt2)[i].shortName=const_cast<char*>(InterfaceInfo->method.at(i)->shortName.c_str());
                (*pt2)[i].methodId=InterfaceInfo->method.at(i)->methodId;
                if(InterfaceInfo->method.at(i)->fireAndForget!="")
                {
                    (*pt2)[i].fireAndForget=const_cast<char*>(InterfaceInfo->method.at(i)->fireAndForget.c_str());
                }else{
                    (*pt2)[i].fireAndForget="";
                }

                (*pt2)[i].transportProtocol=const_cast<char*>(InterfaceInfo->method.at(i)->transportProtocol.c_str());
                //Argument
                int len3=InterfaceInfo->method.at(i)->ArgumentData.size();
                std::shared_ptr<vector<Argument>> pt3(new vector<Argument>());
                pt3->resize(len3);
                for(int j=0;j<len3;j++)
                {
                    (*pt3)[j].categry=InterfaceInfo->method.at(i)->ArgumentData.at(j)->cpp->categry;
                    (*pt3)[j].shortName=const_cast<char*>(InterfaceInfo->method.at(i)->ArgumentData.at(j)->shortName.c_str());
                    (*pt3)[j].direction=const_cast<char*>(InterfaceInfo->method.at(i)->ArgumentData.at(j)->direction.c_str());
                }
                (*pt2)[i].argumentData=pt3.get()->data();
                (*pt2)[i].argumentDataNumber=pt3->size();
                us->argumentMap.insert(std::make_pair((*pt2)[i].shortName,pt3));
            }
            interfaceInfo->method=pt2.get()->data();
            interfaceInfo->methodNumber=pt2->size();
            us->methodMap.insert(std::make_pair(instanceName,pt2));
        }
        //eventGroup
        int len4=InterfaceInfo->eventGroup.size();
        interfaceInfo->eventGroupNumber=len4;
        std::shared_ptr<vector<EventGroupInfomation>> pt4(new vector<EventGroupInfomation>());
        pt4->resize(len4);
        for(int i=0;i<len4;i++)
        {
            (*pt4)[i].shortName=const_cast<char*>(InterfaceInfo->eventGroup.at(i)->shortName.c_str());
            (*pt4)[i].eventGroupId=InterfaceInfo->eventGroup.at(i)->eventGroupId;
            //Argument
            int len5=InterfaceInfo->eventGroup.at(i)->notifier.size();
            std::shared_ptr<vector<Notified>> pt5(new vector<Notified>());
            pt5->resize(len5);
            for(int j=0;j<len5;j++)
            {
                (*pt5)[j].shortName=const_cast<char*>(InterfaceInfo->eventGroup.at(i)->notifier.at(j)->shortName.c_str());
                (*pt5)[j].transportProtocol=const_cast<char*>(InterfaceInfo->eventGroup.at(i)->notifier.at(j)->transportProtocol.c_str());
                (*pt5)[j].eventId=InterfaceInfo->eventGroup.at(i)->notifier.at(j)->eventId;
            }
            (*pt4)[i].notifier=pt5.get()->data();
            (*pt4)[i].notifierNumber=pt5->size();
            us->notifiedListMap.insert(std::make_pair((*pt4)[i].shortName,pt5));
        }
        interfaceInfo->eventGroup=pt4.get()->data();
        us->eventGroupMap.insert(std::make_pair(instanceName,pt4));

        // getServiceRequiredInstance
        uint16_t len6=(uint16_t)InterfaceInfo->requiredServiceInstaceInfo.size();
        interfaceInfo->requiredServiceInstaceInfoNumber=len6;
        if(len6)
        {
            std::shared_ptr<std::vector<RequiredServiceInstaceInformation>> pt(new std::vector<RequiredServiceInstaceInformation>());
            pt->resize(len6);
            getServiceRequiredInstance(handle,InterfaceInfo->shortName.c_str(),pt->data(),&len6);
            interfaceInfo->requiredServiceInstaceInfo=pt->data();
            us->serviceNameRequiredInstance.insert(std::make_pair(instanceName,pt));
        }
        uint16_t len7=(uint16_t)InterfaceInfo->providedServiceInstaceInfo.size();
        interfaceInfo->providedServiceInstaceInfoNumber=len7;
        if(InterfaceInfo->providedServiceInstaceInfo.size()>0)
        {
            std::shared_ptr<std::vector<ProvidedServiceInstaceInformation>> pt(new std::vector<ProvidedServiceInstaceInformation>());
            pt->resize(len7);
            getServiceProvidedInstance(handle,InterfaceInfo->shortName.c_str(),pt->data(),&len7);
            interfaceInfo->providedServiceInstaceInfo=pt->data();
            us->serviceNameProvideInstance.insert(std::make_pair(instanceName,pt));
        }

        us->serviceInstanceInterfaceInfo.insert(std::make_pair(instanceName,interfaceInfo));
        *faceInfo=*interfaceInfo;
        return SOMEIP_SUCCESS;
    }    
    return SERVICE_NAME_NOT_FOUND;
}

int  rawToPhyString(ARXMLHANDLE handle, long long raw, char * phyStr, c_uint8_t strlen, const char * cppName)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<Cpp> cpp;
    us->getCppStruct(cppName,cpp);
    if(cpp==nullptr)
    {
        return MSGPATH_NOT_FOUND_IN_ARXML;
    }

   std::string s=cpp->computhed->getTextableText(raw);
   strncpy(phyStr,s.c_str(),strlen);
    return 0;
}


int destroyArxmlParser(ARXMLHANDLE handle)
{
    WRITELOCKMAP;
    auto index=ArxmlHandleMap.find(handle);
    if(index!=ArxmlHandleMap.end())
    {
        ArxmlHandleMap.erase(index);
        return 0;
    }else
    {
        return INVALID_ARXML_HANDLE;
    }
}

int destroyAllParser()
{
    WRITELOCKMAP;
    ArxmlHandleMap.clear();
    return 0;
}


AdapterIps getAllComputerAdapterInterface()
{
    AdapterIps adapters;
    //PIP_ADAPTER_INFO结构体指针存储本机网卡信息
    bool reApply=false;
    PIP_ADAPTER_INFO pIpAdapterInfo = new IP_ADAPTER_INFO();
    //得到结构体大小,用于GetAdaptersInfo参数
    unsigned long stSize = sizeof(IP_ADAPTER_INFO);
    //调用GetAdaptersInfo函数,填充pIpAdapterInfo指针变量;其中stSize参数既是一个输入量也是一个输出量
    int nRel = GetAdaptersInfo(pIpAdapterInfo,&stSize);
    //记录网卡数量
    int netCardNum = 0;
    //记录每张网卡上的IP地址数量
    int IPnumPerNetCard = 0;
    BYTE* bytes;
    if (ERROR_BUFFER_OVERFLOW == nRel)
    {
        //如果函数返回的是ERROR_BUFFER_OVERFLOW
        //则说明GetAdaptersInfo参数传递的内存空间不够,同时其传出stSize,表示需要的空间大小
        //这也是说明为什么stSize既是一个输入量也是一个输出量
        //释放原来的内存空间
        delete pIpAdapterInfo;
        //重新申请内存空间用来存储所有网卡信息
        bytes=new BYTE[stSize];
        pIpAdapterInfo = (PIP_ADAPTER_INFO)bytes;
        reApply=true;
        //再次调用GetAdaptersInfo函数,填充pIpAdapterInfo指针变量
        nRel=GetAdaptersInfo(pIpAdapterInfo,&stSize);
    }
    if (ERROR_SUCCESS == nRel)
    {
        //输出网卡信息
        //可能有多网卡,因此通过循环去判断
        while (pIpAdapterInfo)
        {
            cout<<"Adapter Number:"<<++netCardNum<<endl;
            cout<<"Adapter Name:"<<pIpAdapterInfo->AdapterName<<endl;
            cout<<"Adapter Description:"<<pIpAdapterInfo->Description<<endl;
            switch(pIpAdapterInfo->Type)
            {
            case MIB_IF_TYPE_OTHER:
                cout<<"Adapter Type:"<<"OTHER"<<endl;
                break;
            case MIB_IF_TYPE_ETHERNET:
                cout<<"Adapter Type:"<<"ETHERNET"<<endl;
                break;
            case MIB_IF_TYPE_TOKENRING:
                cout<<"Adapter Type:"<<"TOKENRING"<<endl;
                break;
            case MIB_IF_TYPE_FDDI:
                cout<<"Adapter Type:"<<"FDDI"<<endl;
                break;
            case MIB_IF_TYPE_PPP:
                printf("PP\n");
                cout<<"Adapter Type:"<<"PPP"<<endl;
                break;
            case MIB_IF_TYPE_LOOPBACK:
                cout<<"Adapter Type:"<<"LOOPBACK"<<endl;
                break;
            case MIB_IF_TYPE_SLIP:
                cout<<"Adapter Type:"<<"SLIP"<<endl;
                break;
            default:
                cout<<"Adapter Type unknown:"<<pIpAdapterInfo->Type<<endl;
                break;
            }
            cout<<"Adapter Mac Addr:";
            for (DWORD i = 0; i < pIpAdapterInfo->AddressLength; i++)
                if (i < pIpAdapterInfo->AddressLength-1)
                {
                    printf("%02X-", pIpAdapterInfo->Address[i]);
                }
                else
                {
                    printf("%02X\n", pIpAdapterInfo->Address[i]);
                }
            cout<<"Adapter Ip Address:"<<endl;
            //可能网卡有多IP,因此通过循环去判断
            IP_ADDR_STRING *pIpAddrString =&(pIpAdapterInfo->IpAddressList);
            do
            {
                cout<<"Ip Address Number:"<<++IPnumPerNetCard<<endl;
                cout<<"IP Address:"<<pIpAddrString->IpAddress.String<<endl;
                string ip(pIpAddrString->IpAddress.String);
                if(ip!="0.0.0.0")
                    adapters.insert(ip);
                cout<<"Mask Addr:"<<pIpAddrString->IpMask.String<<endl;
                cout<<"GateWay:"<<pIpAdapterInfo->GatewayList.IpAddress.String<<endl;
                pIpAddrString=pIpAddrString->Next;
            } while (pIpAddrString);
            IPnumPerNetCard=0;
            pIpAdapterInfo = pIpAdapterInfo->Next;
            cout<<"--------------------------------------------------------------------"<<endl;
        }
    }
    //释放内存空间
    if (reApply)
        delete[] bytes;
    else
        delete pIpAdapterInfo;
    return adapters;
}


int libStartSomeIp(int udpPort, int tcpServerPort)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    int ret=SomeIpMng->startSomeIpNeededEndPoint(udpPort,tcpServerPort);
    if(ret)
        return ret;
    SomeIpMng->startTcpServer();
    SomeIpMng->startSomeIp();
    return SOMEIP_SUCCESS;
}

int libStopSomeIp()
{
    if(!SomeIpMng)
       return SOMEIP_LIB_NOT_INIT;
    SomeIpMng->stopSomeIp();

    return SOMEIP_SUCCESS;
}



int addOfferService(const OfferServiceInfo *serviceInfo, DataTransmitProtocol protocol, const char *SdIpAddr, c_uint16_t targetSdPort, const EndPoint *GateWayMappedipAddr)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->addOfferService(*serviceInfo,SdIpAddr,targetSdPort,protocol,GateWayMappedipAddr);
}

int removeOfferService(ServiceId serviceId)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    SomeIpMng->removeOfferService(serviceId);
    return SOMEIP_SUCCESS;
}

int addRequiredService(const RequiredServiceInfo *info, const char *SdIpAddr, c_uint16_t targetSdPort, const EndPoint *ipAddr)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    SomeIpMng->addRequestServiceInfo(*info,SdIpAddr,targetSdPort,ipAddr);
    return SOMEIP_SUCCESS;
}

int removeRequiredService(ServiceId serviceId)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    SomeIpMng->removeRequestService(serviceId);
    return SOMEIP_SUCCESS;
}

int readServiceFieldValue(ServiceId serviceId, const char *fieldName, FieldValue *value)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->readServiceFieldValue(serviceId,fieldName,*value);
}

int setServiceFieldValue(ServiceId serviceId, const char *fieldName, const FieldValue *value)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->setServiceFieldValue(serviceId,fieldName,*value);
}


int setServiceFieldValueMethodCallRespCallBackObj(FieldValueMethodCallRespCallbackObj obj)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    SomeIpMng->setServiceMethodCallRespFieldValCallBackObj(obj);
    return SOMEIP_SUCCESS;
}

int setLibSomeIpLogLevel()
{
    return 0;
}

int getServiceRole(ServiceId serviceId, ServiceRole *role)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->getServiceRole(serviceId,role);
}

int setServiceFiledValueMethodCallRespCallBack(ValueRespCallBack cb)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    using namespace std::placeholders;
    auto obj=std::bind(cb,_1,_2,_3,_4,_5);
    SomeIpMng->setServiceMethodCallRespFieldValCallBackObj(obj);
    return SOMEIP_SUCCESS;
}

int callServiceMethod(ServiceId serviceId, MethodId methodId, const FieldValue *paramit, bool needResp)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->callServiceMethod(serviceId,methodId,paramit,needResp);
}


int setServiceMethodCallRunObj(ServiceId serviceId, MethodId methodId, MethodCallRunObj obj)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->setServiceMethodCallRunObj(serviceId,methodId,obj);
}


int setServiceMethodCallRun(ServiceId serviceId, MethodId methodId, MethodRun function)
{
    using namespace std::placeholders;
    auto f=std::bind(function,_1,_2,_3,_4);
    return setServiceMethodCallRunObj(serviceId,methodId,f);
}

bool isFieldHasGetting(uint8_t state)
{
    return state & 0x04;
}

bool isFieldHasSetting(uint8_t state)
{
    return state & 0x02;
}

bool isFieldHasNotifier(uint8_t state)
{
    return state & 0x01;
}

int addOfferServiceFromDatabase(ARXMLHANDLE handle, const c_int8_t *instanceName, const EndPoint *GateWayMappedipAddr)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<InterfaceInformation> iface = us->getInterfaceInfoByInstanceName(string(instanceName));
    if(iface == nullptr)
        return SERVICE_NAME_NOT_FOUND;
    auto fields = iface->field;
    int fieldSize = fields.size();
    vector<ServiceField> serviceFields;
    serviceFields.resize(fieldSize);
    int inx = 0;
    vector<ByteArray> fieldValueVec;
    fieldValueVec.reserve(64);
    for(auto& fd : fields)
    {
        auto status = fd->hasGetSetNotifier;
        if(isFieldHasGetting(status))
        {
            serviceFields[inx].fieldFunction.getter=fd->getting->methodId;
        }
        if(isFieldHasSetting(status))
        {
            serviceFields[inx].fieldFunction.setter=fd->setting->methodId;
        }
        if(isFieldHasNotifier(status))
        {
            serviceFields[inx].fieldFunction.notify=fd->notifier->eventId;
        }
        serviceFields[inx].fieldName=fd->shortName.c_str();


        //添加fieldvalue
        auto& value=fieldValueVec.emplace_back(ByteArray());
        makeDataArrayFromDb(handle,instanceName,serviceFields[inx].fieldName,value);
        serviceFields[inx].fieldValue.value=value.data();
        serviceFields[inx].fieldValue.len=value.size();
        inx++;
    }
    vector<MethodId> serviceMethods;
    auto & meths=iface->method;
    for(auto& m:meths)
    {
        serviceMethods.emplace_back((MethodId)m->methodId);
    }
    std::shared_ptr<ProvidedServiceInstaceInfo> providedServiceInstaces;
    auto ret=us->getProvidedInstanceByProvidedInstance(instanceName,providedServiceInstaces);
    if(ret==SOMEIP_SUCCESS)
    {

        OfferServiceInfo offer;
        offer.serviceId=iface->serviceInterfaceId;
        offer.instanceId=providedServiceInstaces->serviceInstanceId;
        offer.majorVersion=iface->interfaceMajorversion;
        offer.minorVersion=iface->interfaceMinorVersion;
        offer.ttl=providedServiceInstaces->sd->endpoint->ttl;
        if(!offer.ttl) offer.ttl=3;
        offer.field=serviceFields.data();
        offer.fieldNumber=serviceFields.size();
        offer.methodId=serviceMethods.data();
        offer.methodIdNumber=serviceMethods.size();
        auto eventGrp = iface->eventGroup;
        vector<EventGroupInfo> eventGroups;
        eventGroups.resize(eventGrp.size());
        int index=0;
        vector<vector<uint16_t>> eventGroupevents;
        for(auto& egrp : eventGrp)
        {
            eventGroups[index].eventGroupId=egrp->eventGroupId;            
            auto notifiers=egrp->notifier;
            auto &events=eventGroupevents.emplace_back(vector<uint16_t>());
            for(auto& event : notifiers)
            {
                events.push_back(event->eventId);
            }
            eventGroups[index].notifierId=events.data();
            eventGroups[index].idNumber=events.size();
            index++;
        }

        offer.eventGroup=eventGroups.data();
        offer.eventGroupNumber=eventGroups.size();
        DataTransmitProtocol protocol=UseUdpOrTcp;
        if(providedServiceInstaces->protocol=="UDP")
            protocol= UseUdpOnly;
        if(providedServiceInstaces->protocol=="TCP")
            protocol = UseTcpOnly;
        return addOfferService(&offer, protocol, providedServiceInstaces->sd->endpoint->address.data(),atoi(providedServiceInstaces->sd->serviceDiscoveryPort.c_str()), GateWayMappedipAddr);
    }
    else{
        std::shared_ptr<RequiredServiceInstaceInfo> requiredServiceInstaces;
        ret=us->getRequiredInstanceByRequiredInstance(instanceName,requiredServiceInstaces);
        if(ret==SOMEIP_SUCCESS){
            OfferServiceInfo offer;
            offer.serviceId=iface->serviceInterfaceId;
            offer.instanceId=requiredServiceInstaces->requiredServiceInstanceId;
            offer.majorVersion=iface->interfaceMajorversion;
            offer.minorVersion=iface->interfaceMinorVersion;
            offer.ttl=requiredServiceInstaces->sd->endpoint->ttl;
            if(!offer.ttl) offer.ttl=3;
            offer.field=serviceFields.data();
            offer.fieldNumber=serviceFields.size();
            offer.methodId=serviceMethods.data();
            offer.methodIdNumber=serviceMethods.size();
            auto eventGrp = iface->eventGroup;
            vector<EventGroupInfo> eventGroups;
            eventGroups.resize(eventGrp.size());
            int index=0;
            vector<vector<uint16_t>> eventGroupevents;
            for(auto& egrp : eventGrp)
            {
                eventGroups[index].eventGroupId=egrp->eventGroupId;
                auto notifiers=egrp->notifier;
                auto& events=eventGroupevents.emplace_back(vector<uint16_t>());
                for(auto& event : notifiers)
                {
                    events.push_back(event->eventId);
                }
                eventGroups[index].notifierId=events.data();
                eventGroups[index].idNumber=events.size();
                index++;
            }
            offer.eventGroup=eventGroups.data();
            offer.eventGroupNumber=eventGroups.size();
            DataTransmitProtocol protocol=UseUdpOrTcp;
            if(requiredServiceInstaces->protocol=="UDP")
                protocol= UseUdpOnly;
            if(requiredServiceInstaces->protocol=="TCP")
                protocol = UseTcpOnly;
            return addOfferService(&offer, protocol, requiredServiceInstaces->sd->endpoint->address.data(),atoi(requiredServiceInstaces->sd->serviceDiscoveryPort.c_str()),GateWayMappedipAddr);
        }
        else
            return SERVICE_NAME_NOT_FOUND;
    }
}

int addRequiredServiceFromDatabase(ARXMLHANDLE handle, const c_int8_t *instanceName, EventGroupInfoForSuscript groupToSubcript, const EndPoint *GateWayMappedipAddr)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<InterfaceInformation> iface = us->getInterfaceInfoByInstanceName(string(instanceName));
    if(iface == nullptr)
        return SERVICE_NAME_NOT_FOUND;
    auto fields = iface->field;
    int fieldSize = fields.size();
    vector<ServiceField> serviceFields;
    serviceFields.resize(fieldSize);
    vector<ByteArray> fieldValueArr;
    fieldValueArr.resize(fieldSize);
    int inx = 0;
    vector<ByteArray> fieldValueVec;
    fieldValueVec.reserve(64);
    for(auto& fd : fields)
    {
        auto status = fd->hasGetSetNotifier;
        if(isFieldHasGetting(status))
        {
            serviceFields[inx].fieldFunction.getter=fd->getting->methodId;
        }
        if(isFieldHasSetting(status))
        {
            serviceFields[inx].fieldFunction.setter=fd->setting->methodId;
        }
        if(isFieldHasNotifier(status))
        {
            serviceFields[inx].fieldFunction.notify=fd->notifier->eventId;
        }
        serviceFields[inx].fieldName=fd->shortName.c_str();
        //添加filed value

        ByteArray& value=fieldValueVec.emplace_back(ByteArray());
        makeDataArrayFromDb(handle,instanceName,serviceFields[inx].fieldName,value);
        serviceFields[inx].fieldValue.value=value.data();
        serviceFields[inx].fieldValue.len=value.size();

        inx++;
    }
    std::shared_ptr<ProvidedServiceInstaceInfo> providedServiceInstaces;
    auto ret=us->getProvidedInstanceByProvidedInstance(instanceName,providedServiceInstaces);
    if(ret==SOMEIP_SUCCESS)
    {
        struct RequiredServiceInfo rqsInfo;
        rqsInfo.serviceId = iface->serviceInterfaceId;
        rqsInfo.instanceId = providedServiceInstaces->serviceInstanceId;
        rqsInfo.majorVersion = iface->interfaceMajorversion;
        rqsInfo.minorVersion = iface->interfaceMinorVersion;
        rqsInfo.ttl = providedServiceInstaces->sd->endpoint->ttl;
        if(!rqsInfo.ttl) rqsInfo.ttl=3;
        rqsInfo.field=serviceFields.data();
        rqsInfo.fieldNumber=serviceFields.size();       
        auto eventGrps = iface->eventGroup;
        vector<uint16_t> eventGrpVec;
        if(groupToSubcript.eventGroupNum == 0)
        {
            for(auto &eventGrp : eventGrps)
            {
                eventGrpVec.push_back(eventGrp->eventGroupId);
            }
            groupToSubcript.eventGroupId=eventGrpVec.data();
            groupToSubcript.eventGroupNum = eventGrpVec.size();
        }
        rqsInfo.groupToSubscript=groupToSubcript;
        rqsInfo.groupToSubscript.subscritptWhenFound=1;
        rqsInfo.groupToSubscript.initialData=1;
        return addRequiredService(&rqsInfo, providedServiceInstaces->sd->endpoint->address.data(),atoi(providedServiceInstaces->sd->serviceDiscoveryPort.c_str()),GateWayMappedipAddr);
    }
    else
    {
        std::shared_ptr<RequiredServiceInstaceInfo> requiredServiceInstaces;
        ret=us->getRequiredInstanceByRequiredInstance(instanceName,requiredServiceInstaces);
        if(ret==0){
            struct RequiredServiceInfo rqsInfo;
            rqsInfo.serviceId = iface->serviceInterfaceId;
            rqsInfo.instanceId = requiredServiceInstaces->requiredServiceInstanceId;
            rqsInfo.majorVersion = iface->interfaceMajorversion;
            rqsInfo.minorVersion = iface->interfaceMinorVersion;
            rqsInfo.ttl = requiredServiceInstaces->sd->endpoint->ttl;
            if(!rqsInfo.ttl) rqsInfo.ttl=3;
            rqsInfo.field=serviceFields.data();
            rqsInfo.fieldNumber=serviceFields.size();
            auto eventGrps = iface->eventGroup;
            vector<uint16_t> eventGrpVec;
            if(groupToSubcript.eventGroupNum == 0)
            {
                for(auto &eventGrp : eventGrps)
                {
                    eventGrpVec.push_back(eventGrp->eventGroupId);
                }
                groupToSubcript.eventGroupId=eventGrpVec.data();
                groupToSubcript.eventGroupNum = eventGrpVec.size();
            }
            rqsInfo.groupToSubscript=groupToSubcript;
            rqsInfo.groupToSubscript.subscritptWhenFound=1;
            rqsInfo.groupToSubscript.initialData=1;
            if(requiredServiceInstaces->protocol=="TCP")
                rqsInfo.groupToSubscript.isReliable = 1;
            else
                rqsInfo.groupToSubscript.isReliable = 0;

            return addRequiredService(&rqsInfo, requiredServiceInstaces->sd->endpoint->address.data(),atoi(requiredServiceInstaces->sd->serviceDiscoveryPort.c_str()),GateWayMappedipAddr);
        }
        else
            return SERVICE_NAME_NOT_FOUND;

    }
}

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

int getServiceFieldNames(ARXMLHANDLE handle, const c_int8_t *instanceName, char *name, c_uint32_t nameLen)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::vector<std::shared_ptr<FieldInfo>> interfaceFiled;
    auto ptr=us->getInterfaceInfoByInstanceName(instanceName);
    int ret=us->getServiceInterfaceFiled(ptr->shortName,interfaceFiled);
    if(ret)
        return ret;
    string nameStr;
    for(auto& f:interfaceFiled)
    {
        if(!nameStr.empty())
            nameStr.append(",");
        nameStr.append(f->shortName);
    }
    if(nameStr.size()>=nameLen)
        return NEED_MORE_SPACE;
    strncpy(name,nameStr.c_str(),nameLen);
    return SOMEIP_SUCCESS;
}

std::shared_ptr<Cpp> makeCppFromTemplate(std::shared_ptr<Cpp>& temp){
    if(!temp)
        return nullptr;
    return std::shared_ptr<Cpp>(new Cpp(*temp));
}

int getPathCpp(ARXMLHANDLE handle, const c_int8_t *namePath,Cpp*& cpp)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    string pth(namePath);
    auto strvec=Stringsplit(pth,".");
    if(strvec.size()<3) //必须到field层
        return PATH_IS_INVALID;
    strvec.erase(strvec.begin()); //serviceinstance
    std::shared_ptr<FieldInfo> fieldInfo;
    int ret=us->getFieldInfoByName(strvec.at(0).c_str(),fieldInfo);
    if(ret)
        return ret;
    strvec.erase(strvec.begin()); //field
    auto fcpp=fieldInfo->Cpp;
    if(!fcpp)
        return GET_FIELD_CPPINFO_FAIL;
    if(fcpp->shortName!=strvec.front())
        return PATH_IS_INVALID;
    strvec.erase(strvec.begin()); //field的第一层 cpp名字
    cpp=fcpp->getElementCppByPath(strvec);
    return cpp?SOMEIP_SUCCESS:PATH_IS_INVALID;
}
int getMethodArgPathCpp(ARXMLHANDLE handle, const c_int8_t *namePath,Cpp*& cpp)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    string pth(namePath);
    auto strvec=Stringsplit(pth,".");
    if(strvec.size()<4) //必须到cpp层
        return PATH_IS_INVALID;
    strvec.erase(strvec.begin()); //serviceinstance
    std::shared_ptr<MethodInfo> methodInfo;
    int ret=us->getMethodInfoByName(strvec.at(0).c_str(),methodInfo);
    if(ret)
        return ret;
    std::shared_ptr<ArgumentData> tarPara;
    for(auto& pa:methodInfo->ArgumentData)
    {
        if(pa->shortName==strvec.at(1))
            tarPara=pa;
    }
    if(!tarPara)
        return GET_METHOD_ARGPARA_FAIL;
    auto mcpp=tarPara->cpp;
    if(!mcpp)
        return GET_METHOD_ARGPARA_CPP_FAIL;
    if(mcpp->shortName!=strvec.front())
        return PATH_IS_INVALID;
    strvec.erase(strvec.begin()); //ARG的第一层 cpp名字
    cpp=mcpp->getElementCppByPath(strvec);
    return cpp?SOMEIP_SUCCESS:PATH_IS_INVALID;

}

int setServiceValueVectorSize(ARXMLHANDLE handle, const c_int8_t *namePath, c_uint32_t size)
{
    Cpp* cpp;
    int ret=getPathCpp(handle,namePath,cpp);
    if(ret)
        return ret;

    if(!cpp)
        return PATH_IS_INVALID;
    if(cpp->categry!=VECTOR)
        return ELEMENT_IS_NOT_VECTOR;
    if(size>cpp->vectorMaxSize)
        return OVER_MAX_VECTOR_SIZE;
    if(size==0)
    {
        if(!cpp->subElements->empty())
        {
            cpp->elementTemplate=std::move(cpp->subElements->at(0));
            cpp->subElements->clear();
        }
        return SOMEIP_SUCCESS;
    }
    while(cpp->subElements->size()<size)
    {
        cpp->subElements->emplace_back(makeCppFromTemplate(cpp->elementTemplate));
    }
    cpp->subElements->resize(size);
    return SOMEIP_SUCCESS;
}

int getCppPhyType(Cpp* & cpp){
    switch (cpp->categry) {
    case VECTOR:
    case STRUCTURE:
    case ARRAY:
        return E_COMPLEX_TYPE;
        break;
    case TYPE_REFERENCE:
    case VALUE:
    {
        switch (cpp->type) {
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

        return 1;
    }
        break;
    case STRING:
        return E_STRING;
    default:
        return E_UNKOWN_TYPE;
        break;
    }
}

int getElementPhysicalType(ARXMLHANDLE handle, const c_int8_t *namePath, c_uint8_t *type)
{
    Cpp* cpp;
    int ret=getPathCpp(handle,namePath,cpp);
    if(ret)
        return ret;
    if(!cpp)
        return GET_FIELD_CPPINFO_FAIL;
    *type=getCppPhyType(cpp);
    return SOMEIP_SUCCESS;
}


int getElementPhysicalValue(ARXMLHANDLE handle, const c_int8_t *namePath, ElementValue *value)
{
    Cpp* cpp;
    int ret=getPathCpp(handle,namePath,cpp);
    if(ret)
        return ret;
    value->elementType=(ElementValueType)getCppPhyType(cpp);
    switch (value->elementType) {
    case E_BOOL:
        value->Data.boolData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_UCHAR:
        value->Data.uchData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_CHAR:
        value->Data.chData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_UWORD:
        value->Data.ushData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_WORD:
        value->Data.shData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_UDWORD:
        value->Data.uinData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_DWORD:
        value->Data.inData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_ULONGLONG:
        value->Data.ullData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_LONGLONG:
        value->Data.llData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_FLOAT:
        value->Data.flData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_DOUBLE:
        value->Data.dbData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_STRING:
        value->Data.stringData=cpp->rawValue.data();
        return SOMEIP_SUCCESS;
        break;
    default:
        break;
    }
    return VALUE_TYPE_NOT_MATCH;
}

int modifyFieldValueToNetWork(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *fieldName, const FieldValue* value)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<FieldInfo> fieldInfo=nullptr;
    std::shared_ptr<InterfaceInformation> info=us->getInterfaceInfoByInstanceName(instanceName);
    if(info)
        return SERVICE_NAME_NOT_FOUND;
    int ret=us->getFieldInfoByName(fieldName,fieldInfo);
    if(ret)
        return ret;
    return setServiceFieldValue(info->serviceInterfaceId,fieldName,value);
}


int makeFieldValueDataArrayFromDb(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *fieldName, char *buffer, c_uint32_t bufferSize, c_uint32_t *realSize)
{
    ByteArray rawData;
    int ret=makeDataArrayFromDb(handle,instanceName,fieldName,rawData);
    if(ret)
        return ret;
    *realSize=rawData.size();
    if(rawData.size()>bufferSize)
        return NEED_MORE_SPACE;
    memcpy(buffer,rawData.data(),rawData.size());
    return SOMEIP_SUCCESS;
}

int getElementValueFromRaw(ARXMLHANDLE handle, const c_int8_t *namePath, const FieldValue *fieldValue, ElementValue *value)
{   
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    string pth(namePath);
    auto strvec=Stringsplit(pth,".");
    if(strvec.size()<2) //必须到field层
        return PATH_IS_INVALID;
    strvec.erase(strvec.begin()); //service
    std::shared_ptr<FieldInfo> fieldInfo;
    std::string fieldName = strvec.at(0);
    auto lIndex = fieldName.find('[');
    if(lIndex != std::string::npos)
    {
        fieldName = fieldName.substr(0, lIndex);
    }
    else
    {
        strvec.erase(strvec.begin()); //field
    }
    int ret=us->getFieldInfoByName(fieldName.c_str(),fieldInfo);
    if(ret)
        return ret;
    auto cpp=fieldInfo->Cpp;
    if(!cpp)
        return GET_FIELD_CPPINFO_FAIL;
   return cpp->getElementValueByName(fieldValue,strvec,value);
}

int setElementValueToRaw(ARXMLHANDLE handle, const c_int8_t *namePath, char *rawData, c_uint32_t rawDataSize, ElementValue elementValue)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    string pth(namePath);
    auto strvec=Stringsplit(pth,".");
    if(strvec.size()<2) //必须到field层
        return PATH_IS_INVALID;
    strvec.erase(strvec.begin()); //service
    std::shared_ptr<FieldInfo> fieldInfo;
    std::string fieldName = strvec.at(0);
    auto lIndex = fieldName.find('[');
    if(lIndex != std::string::npos)
    {
        fieldName = fieldName.substr(0, lIndex);
    }
    else
    {
        strvec.erase(strvec.begin()); //field
    }
    int ret=us->getFieldInfoByName(fieldName.c_str(),fieldInfo);
    if(ret)
        return ret;
    auto cpp=fieldInfo->Cpp;
    if(!cpp)
        return GET_FIELD_CPPINFO_FAIL;
    FieldValue fv{rawData,rawDataSize};
    return cpp->modifyRawDataByName(&fv,strvec,elementValue);
}


int getEventGroupsSubscripted(ServiceId serviceId, vector<EventGroupId> &ret)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->getEventGroupsHasBeenSubscripted(serviceId,ret);
}

int modifyVectorCppByRawData(ARXMLHANDLE handle, const c_int8_t *namePath, const FieldValue *fieldValue)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    string pth(namePath);
    auto strvec=Stringsplit(pth,".");
    if(strvec.size()<2) //必须到field层
        return PATH_IS_INVALID;
    strvec.erase(strvec.begin()); //service
    std::shared_ptr<FieldInfo> fieldInfo;
    std::string fieldName = strvec.at(0);
    auto lIndex = fieldName.find('[');
    if(lIndex != std::string::npos)
    {
        fieldName = fieldName.substr(0, lIndex);
    }
    else
    {
        strvec.erase(strvec.begin()); //field
    }
    int ret=us->getFieldInfoByName(fieldName.c_str(),fieldInfo);
    if(ret)
        return ret;
    auto cpp=fieldInfo->Cpp;
    if(cpp->categry != VECTOR)
        return ELEMENT_IS_NOT_VECTOR;
    if(!cpp)
        return GET_FIELD_CPPINFO_FAIL;
    return cpp->modifyVectorCppByRawData(fieldValue);
}

int readLastMethodCallInfo(ServiceId serviceId, MethodId methodId, FieldValue *in, FieldValue *out, char *returnCode)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->readLastCallInfomation(serviceId,methodId,in,out,returnCode);
}



int getServiceIdByName(ARXMLHANDLE handle, const c_int8_t *instanceName, ServiceId *id)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    const auto&& face=us->getInterfaceInfoByInstanceName(instanceName);
    if(face){
      *id=face->serviceInterfaceId;
        return SOMEIP_SUCCESS;
    }
    return SERVICE_NAME_NOT_FOUND;
}

int setSomeIpRawDataCallback(EthRawDataCallback cb)
{
    if(!cb)
    {
       return setSomeIpRawDataCallbackObj(nullptr);
    }

    auto f = [=](const PEthRawData&& data){
        cb(data.get());
    };
    return setSomeIpRawDataCallbackObj(f);
}

int setSomeIpRawDataCallbackObj(EthRawDataCallbackObj cb)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
     SomeIpMng->setSomeipRawDataRecvCb(cb);
    return SOMEIP_SUCCESS;
}

int parseSomeIpRawData(const c_int8_t *data, c_uint64_t datalen, SomeIpRawDataParsedVec &result)
{
    ByteArray raw(data,data+datalen);
    SomeIpManager::parseSomeIpRawData(raw,result);;
    return SOMEIP_SUCCESS;
}

int sendSomeIpDataToDisplay(const EthRawData *data)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->sendSomeIpDataToIengine(data);
}

int setSubscripteStateCallbackObj(SubscripteStateCallbackObj obj)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
     SomeIpMng->setSubscriptCb(obj);
    return SOMEIP_SUCCESS;
}

int getSubscripteState(SubscriptState *OffersState, int *OffersStateNumber, SubscriptState *requiresState, int *requiresNumber)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return  SomeIpMng->getSubcriptState(OffersState,OffersStateNumber,requiresState,requiresNumber);
}

int setSubscripteStateCallback(SubscripteStateCallback cb)
{
    if(!cb)
        return setSubscripteStateCallbackObj(nullptr);
    auto f = [=](const SubscriptState* OffersState,int OffersStateNumber,
                 const SubscriptState* requiresState,int requiresNumber){
        cb(OffersState,OffersStateNumber,requiresState,requiresNumber);
    };
    return  setSubscripteStateCallbackObj(f);
}

int getCurrentSdMuticastAddrs(char *addr, uint32_t len)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    string s=SomeIpMng->getSdMultcastAddr();
    if(len<s.size()+1)
        return NEED_MORE_SPACE;
    strcpy(addr,s.c_str());
    return SOMEIP_SUCCESS;
}

int sdJoinNewMultiAddr(char *addr)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->AddNewSdMultiAddr(addr)?SOMEIP_SUCCESS:UDP_JOIN_MULTICAST_FAIL;
}

int getServicesNotified(ServiceNotify *offerServices, uint32_t *offerNumber, ServiceNotify *findServices, uint32_t *findNumber)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    return SomeIpMng->getNotifyService(offerServices,offerNumber,findServices,findNumber);
}

int libSomeIpExit()
{
    if(SomeIpMng)
    {
        SomeIpMng->closeIengineComm();
        SomeIpMng->stopSomeIp();
    }
    SomeIpMng.reset();
    return SOMEIP_SUCCESS;
}

int getSomeipDllPath(char *path, c_uint16_t bufferSize)
{
    string apath=GetDynamicLibraryPath();
    if(apath.size()+1>=bufferSize)
        return NEED_MORE_SPACE;
    strcpy(path,apath.c_str());
    return SOMEIP_SUCCESS;
}

int modifyFieldInfoByRawData(ARXMLHANDLE handle, const c_int8_t *fieldName, char *rawData, c_uint32_t rawDataSize)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<FieldInfo> fieldInfo{nullptr};
    int ret{us->getFieldInfoByName(fieldName, fieldInfo)};
    if(ret)
        return ret;
    std::vector<char> rawvector{std::vector<char>(rawData, rawData + rawDataSize)};
    return rebuildCppStruct(rawvector, fieldInfo->Cpp);
}

int libSomeIpInit(int clientId, const char *netWorkInterface, int SdPort)
{
    if(SomeIpMng)
        return SOMEIP_SUCCESS;
    auto interfaceIps=getAllComputerAdapterInterface();
    if(std::find(interfaceIps.begin(),interfaceIps.end(),string(netWorkInterface))==interfaceIps.end())
        return NETWORK_INTERFACE_INVALID;
    int result;
    SomeIpMng.reset(new SomeIpManager(clientId,netWorkInterface,SdPort,result));
    if(result)
        SomeIpMng.reset();
    return result;
}

bool getSomeIpInitState()
{
    return SomeIpMng?true:false;
}

int changeSomeIpNetworkInterface(const char *netWorkInterface, int SdPort)
{
    if(!SomeIpMng)
        return SOMEIP_LIB_NOT_INIT;
    auto interfaceIps=getAllComputerAdapterInterface();
    if(std::find(interfaceIps.begin(),interfaceIps.end(),string(netWorkInterface))==interfaceIps.end())
        return NETWORK_INTERFACE_INVALID;
    SomeIpMng->resetSomeIpNetworkInterface(netWorkInterface);
    return SOMEIP_SUCCESS;
}

int setCppValue(Cpp*& cpp,const ElementValue *value)
{
    switch (value->elementType) {
    case E_BOOL:
        cpp->setPhyValueNum(value->Data.boolData);
        return SOMEIP_SUCCESS;
        break;
    case E_UCHAR:
        cpp->setPhyValueNum(value->Data.uchData);
        return SOMEIP_SUCCESS;
        break;
    case E_CHAR:
        cpp->setPhyValueNum(value->Data.chData);
        return SOMEIP_SUCCESS;
        break;
    case E_UWORD:
        cpp->setPhyValueNum(value->Data.ushData);
        return SOMEIP_SUCCESS;
        break;
    case E_WORD:
        cpp->setPhyValueNum(value->Data.shData);
        return SOMEIP_SUCCESS;
        break;
    case E_UDWORD:
        cpp->setPhyValueNum(value->Data.uinData);
        return SOMEIP_SUCCESS;
        break;
    case E_DWORD:
        cpp->setPhyValueNum(value->Data.inData);
        return SOMEIP_SUCCESS;
        break;
    case E_ULONGLONG:
        cpp->setPhyValueNum(value->Data.ullData);
        return SOMEIP_SUCCESS;
        break;
    case E_LONGLONG:
        cpp->setPhyValueNum(value->Data.llData);
        return SOMEIP_SUCCESS;
        break;
    case E_FLOAT:
        cpp->setPhyValueNum(value->Data.flData);
        return SOMEIP_SUCCESS;
        break;
    case E_DOUBLE:
        cpp->setPhyValueNum(value->Data.dbData);
        return SOMEIP_SUCCESS;
        break;
    case E_STRING:
    {
        string dt(value->Data.stringData);
        cpp->rawValue=ByteArray(dt.begin(),dt.end());
    }
        return SOMEIP_SUCCESS;
        break;
    default:
        break;
    }
    return VALUE_TYPE_NOT_MATCH;
}

int setElementPhysicalValue(ARXMLHANDLE handle, const c_int8_t *namePath, const ElementValue *value)
{
    Cpp* cpp;
    int ret=getPathCpp(handle,namePath,cpp);
    if(ret)
        return ret;
    return setCppValue(cpp,value);
}

int getLocalInterface(char *netWorkInterfaceBuffer, int buferLen)
{
    auto interfaceIps=getAllComputerAdapterInterface();
    string ipstr;
    for(auto& face:interfaceIps)
    {
        if(!ipstr.empty())
            ipstr.append(",");
        ipstr.append(face);
    }

    if(buferLen<ipstr.size()+1)
        return NEED_MORE_SPACE;
    strcpy(netWorkInterfaceBuffer,ipstr.c_str());
    return SOMEIP_SUCCESS;
}

int getServiceMethodNames(ARXMLHANDLE handle, const c_int8_t *instanceName, char *name, c_uint32_t nameLen)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::vector<std::shared_ptr<MethodInfo>> interfaceMethod;
    auto ptr=us->getInterfaceInfoByInstanceName(instanceName);
    int ret=us->getServiceInterfaceMethod(ptr->shortName,interfaceMethod);
    if(ret)
        return ret;
    string nameStr;
    for(auto& f:interfaceMethod)
    {
        if(!nameStr.empty())
            nameStr.append(",");
        nameStr.append(f->shortName);
    }
    if(nameStr.size()>=nameLen)
        return NEED_MORE_SPACE;
    strncpy(name,nameStr.c_str(),nameLen);
    return SOMEIP_SUCCESS;
}

int getMethodParamitNames(ARXMLHANDLE handle, const c_int8_t *methodName, char *name, c_uint32_t nameLen, MethodArgDirection direct)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<MethodInfo> MethodInfo;
    int ret=us->getMethodInfoByName(methodName,MethodInfo);
    if(ret)
        return ret;
    string dircType="IN";
    if(direct==MethodArgDirection::ARGOUT)
        dircType="OUT";

    string nameStr;
    for(auto& f:MethodInfo->ArgumentData)
    {
        if(f->direction!=dircType)
            continue;
        if(!nameStr.empty())
            nameStr.append(",");
        nameStr.append(f->shortName);
    }
    if(nameStr.size()>=nameLen)
        return NEED_MORE_SPACE;
    strncpy(name,nameStr.c_str(),nameLen);
    return SOMEIP_SUCCESS;
}


int setMethodArgValueVectorSize(ARXMLHANDLE handle, const c_int8_t *namePath, c_uint32_t size)
{
    Cpp* cpp;
    int ret=getMethodArgPathCpp(handle,namePath,cpp);
    if(ret)
        return ret;

    if(!cpp)
        return PATH_IS_INVALID;
    if(cpp->categry!=VECTOR)
        return ELEMENT_IS_NOT_VECTOR;
    if(size>cpp->vectorMaxSize)
        return OVER_MAX_VECTOR_SIZE;
    if(size==0)
    {
        if(!cpp->subElements->empty())
        {
            cpp->elementTemplate=std::move(cpp->subElements->at(0));
            cpp->subElements->clear();
        }
        return SOMEIP_SUCCESS;
    }
    while(cpp->subElements->size()<size)
    {
        cpp->subElements->emplace_back(makeCppFromTemplate(cpp->elementTemplate));
    }
    cpp->subElements->resize(size);
    return SOMEIP_SUCCESS;
}

int setMethodArgPhysicalValue(ARXMLHANDLE handle, const c_int8_t *namePath, const ElementValue *value)
{
    Cpp* cpp;
    int ret=getMethodArgPathCpp(handle,namePath,cpp);
    if(ret)
        return ret;
    return setCppValue(cpp,value);
}

int makeMethodArgDataArrayFromDb(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *methodName, char *buffer, c_uint32_t bufferSize, c_uint32_t *realSize)
{
    ByteArray rawData;
    int ret=makeMethodInArgDataArrayFromDb(handle,instanceName,methodName,rawData);
    if(ret)
        return ret;
    *realSize=rawData.size();
    if(rawData.size()>bufferSize)
        return NEED_MORE_SPACE;
    memcpy(buffer,rawData.data(),rawData.size());
    return SOMEIP_SUCCESS;
}

int callServiceMethodInDb(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *methodName, const FieldValue *paramit, bool needResp)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    auto inter=us->getInterfaceInfoByInstanceName(instanceName);
    if(!inter)
        return   SERVICE_NAME_NOT_FOUND;
    std::shared_ptr<MethodInfo> methodInfo;
    us->getMethodInfoByName(methodName,methodInfo);
    if(!methodInfo)
        return  METHOD_NAME_NOT_FOUND;
    return callServiceMethod(inter->serviceInterfaceId,methodInfo->methodId,paramit,needResp);
}

int getMethodArgPhysicalValue(ARXMLHANDLE handle, const c_int8_t *namePath, ElementValue *value)
{
    Cpp* cpp;
    int ret=getMethodArgPathCpp(handle,namePath,cpp);
    if(ret)
        return ret;
    value->elementType=(ElementValueType)getCppPhyType(cpp);
    switch (value->elementType) {
    case E_BOOL:
        value->Data.boolData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_UCHAR:
        value->Data.uchData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_CHAR:
        value->Data.chData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_UWORD:
        value->Data.ushData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_WORD:
        value->Data.shData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_UDWORD:
        value->Data.uinData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_DWORD:
        value->Data.inData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_ULONGLONG:
        value->Data.ullData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_LONGLONG:
        value->Data.llData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_FLOAT:
        value->Data.flData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_DOUBLE:
        value->Data.dbData=cpp->getPhyValue().getValueNum();
        return SOMEIP_SUCCESS;
        break;
    case E_STRING:
        value->Data.stringData=cpp->rawValue.data();
        return SOMEIP_SUCCESS;
        break;
    default:
        break;
    }
    return VALUE_TYPE_NOT_MATCH;
}

int getMethodArgPhysicalType(ARXMLHANDLE handle, const c_int8_t *namePath, c_uint8_t *type)
{
    Cpp* cpp;
    int ret=getMethodArgPathCpp(handle,namePath,cpp);
    if(ret)
        return ret;
    *type=getCppPhyType(cpp);
    return SOMEIP_SUCCESS;
}

int getElementInfoInField(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *fieldName, ArElementInfo *info, c_uint32_t infoNumber, c_uint32_t* realInfoNumber)
{
    string pth=string(instanceName)+"."+fieldName;
    Cpp* cpp;
    int ret=getPathCpp(handle,pth.c_str(),cpp);
    if(ret)
        return ret;
    vector<ArElementInfo> vecInfo;
    cpp->makeAllElementInfo(vecInfo,"","");
    *realInfoNumber=vecInfo.size();
    if(vecInfo.size()>infoNumber)
        return NEED_MORE_SPACE;
    for(size_t i=0;i<*realInfoNumber;i++)
    {
        info[i].isLeafNode=vecInfo.at(i).isLeafNode;
        info[i].valueType=vecInfo.at(i).valueType;
        strcpy(info[i].fullPath,vecInfo.at(i).fullPath);
        strcpy(info[i].parentPath,vecInfo.at(i).parentPath);
    }

    return SOMEIP_SUCCESS;
}

int getElementInfoInMethodArg(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *methodname, const c_int8_t *argname, ArElementInfo *info, c_uint32_t infoNumber, c_uint32_t *realInfoNumber)
{
    string pth=string(instanceName)+"."+methodname+"."+argname;
    Cpp* cpp;
    int ret=getMethodArgPathCpp(handle,pth.c_str(),cpp);
    if(ret)
        return ret;
    vector<ArElementInfo> vecInfo;
    cpp->makeAllElementInfo(vecInfo,"","");
    *realInfoNumber=vecInfo.size();
    if(vecInfo.size()>infoNumber)
        return NEED_MORE_SPACE;
    for(size_t i=0;i<*realInfoNumber;i++)
    {
        info[i].isLeafNode=vecInfo.at(i).isLeafNode;
        info[i].valueType=vecInfo.at(i).valueType;
        strcpy(info[i].fullPath,vecInfo.at(i).fullPath);
        strcpy(info[i].parentPath,vecInfo.at(i).parentPath);

    }
    return SOMEIP_SUCCESS;
}

int getSubelementSize(CharVector &rawData)
{
    if (rawData.size() < 4)
        return 0;
    CharVector tmpRawdata{rawData.begin(), rawData.begin() + 4};
    rawData.erase(rawData.begin(), rawData.begin() + 4);
    // 转换字节序
    std::reverse(tmpRawdata.begin(), tmpRawdata.end());
    int elementsize{0};
    memcpy(&elementsize, tmpRawdata.data(), tmpRawdata.size());
    return elementsize;
}

int rebuildCppStruct(CharVector &rawData, std::shared_ptr<Cpp> cppStruct)
{
    auto category{cppStruct->categry};
    switch (category) {
    case STRING:
    {
        int dataSize{getSubelementSize(rawData)};
        if (rawData.size() < dataSize)
            return PARSE_RAWDATA_ERROR;
        cppStruct->rawValue = CharVector(rawData.begin(), rawData.begin() + dataSize);
        rawData.erase(rawData.begin(), rawData.begin() + dataSize);
    }
        break;
    case VECTOR:
    {
        int dataSize{getSubelementSize(rawData)};
        if (rawData.size() < dataSize)
            return PARSE_RAWDATA_ERROR; // 剩余长度不足以解析VECTOR类型
        CharVector tmpRawdata{rawData.begin(), rawData.begin() + dataSize};
        rawData.erase(rawData.begin(), rawData.begin() + dataSize);
        auto subElements{cppStruct->subElements};
        int index{0};
        auto templateVec{cppStruct->elementTemplate}; // vector元素构建模板
        while (tmpRawdata.size())
        {
            if (subElements->size() == 0 || index > (subElements->size() - 1))
            {
                auto newVectorEle = make_shared<Cpp>(*templateVec);
                subElements->push_back(newVectorEle);
            }
            auto ret{rebuildCppStruct(tmpRawdata, subElements->at(index))};
            if (ret != 0)
                return PARSE_RAWDATA_ERROR;
            index ++;
        }
        if(index < subElements->size())
        {
            subElements->resize(index);
        }
        break;
    }
    case STRUCTURE:
    case ARRAY:
    {
        int dataSize{getSubelementSize(rawData)};
        if (rawData.size() < dataSize)
            return PARSE_RAWDATA_ERROR; // 剩余长度不足以解析ARRAY类型
        CharVector tmpRawdata{rawData.begin(), rawData.begin() + dataSize};
        rawData.erase(rawData.begin(), rawData.begin() + dataSize);
        auto subElements{cppStruct->subElements};
        for (auto subElement: *subElements)
        {
            auto ret{rebuildCppStruct(tmpRawdata, subElement)};
            if (ret != 0)
                return PARSE_RAWDATA_ERROR;
        }
        break;
    }
    case TYPE_REFERENCE:
    {
        auto dataType{cppStruct->type};
        switch (dataType) {
        case type_bool:
        case type_int8_t:
        case type_uint8_t:
        {
            if (rawData.size() < 1) return PARSE_RAWDATA_ERROR;
            cppStruct->rawValue = CharVector(rawData.data(), rawData.data() + 1);
            rawData.erase(rawData.begin(), rawData.begin() + 1);
            break;
        }
        case type_int16_t:
        case type_uint16_t:
        {
            if (rawData.size() < 2) return PARSE_RAWDATA_ERROR;
            cppStruct->rawValue = CharVector(rawData.data(), rawData.data() + 2);
            rawData.erase(rawData.begin(), rawData.begin() + 2);
            std::reverse(cppStruct->rawValue.begin(), cppStruct->rawValue.end());
            break;
        }
        case type_int32_t:
        case type_uint32_t:
        case type_float:
        {
            if (rawData.size() < 4) return PARSE_RAWDATA_ERROR;
            cppStruct->rawValue = CharVector(rawData.data(), rawData.data() + 4);
            rawData.erase(rawData.begin(), rawData.begin() + 4);
            std::reverse(cppStruct->rawValue.begin(), cppStruct->rawValue.end());
            break;
        }
        case type_int64_t:
        case type_uint64_t:
        case type_double:
        {
            if (rawData.size() < 8) return PARSE_RAWDATA_ERROR;
            cppStruct->rawValue = CharVector(rawData.data(), rawData.data() + 8);
            rawData.erase(rawData.begin(), rawData.begin() + 8);
            std::reverse(cppStruct->rawValue.begin(), cppStruct->rawValue.end());
            break;
        }
        case type_string:
        {
            cppStruct->rawValue = rawData;
            break;
        }
        default:
            break;
        }
        break;
    }
    default:
        return PARSE_RAWDATA_ERROR;
    }
    return SOMEIP_SUCCESS;
}

int rebuildMethodOutArgument(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *methodName, char *rawData, c_uint32_t rawDataSize)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<MethodInfo> methodInfo{nullptr};
    us->getMethodInfoByName(methodName,methodInfo);
    if(!methodInfo)
        return METHOD_NAME_NOT_FOUND;
    CharVector rawVecData{rawData, rawData + rawDataSize};
    for (const auto &argument: methodInfo->ArgumentData)
    {
        if (argument->direction != "IN")
        {
            rebuildCppStruct(rawVecData, argument->cpp);
        }
    }
    if (rawVecData.size())
        return PARSE_RAWDATA_ERROR;
    return SOMEIP_SUCCESS;
}

int rebuildMethodInArgument(ARXMLHANDLE handle, const c_int8_t *instanceName, const c_int8_t *methodName, char *rawData, c_uint32_t rawDataSize)
{
    READLOCKMAP;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<MethodInfo> methodInfo{nullptr};
    us->getMethodInfoByName(methodName,methodInfo);
    if(!methodInfo)
        return METHOD_NAME_NOT_FOUND;
    CharVector rawVecData{rawData, rawData + rawDataSize};
    for (const auto &argument: methodInfo->ArgumentData)
    {
        if (argument->direction != "OUT")
        {
            rebuildCppStruct(rawVecData, argument->cpp);
        }
    }
    if (rawVecData.size())
        return PARSE_RAWDATA_ERROR;
    return SOMEIP_SUCCESS;
}

int modifyFieldInfoByRawdataIgnoreVectorSize(ARXMLHANDLE handle, const c_int8_t *fieldName, char *rawdata, c_uint32_t rawdataSize)
{
    READLOCKMAP;
    std::cout << "sajdlksajdlksajdlks" << std::endl;
    auto iter=ArxmlHandleMap.find(handle);
    if(iter==ArxmlHandleMap.end())
        return INVALID_ARXML_HANDLE;
    auto us=iter->second;
    std::shared_ptr<FieldInfo> fieldInfo{nullptr};
    int ret{us->getFieldInfoByName(fieldName, fieldInfo)};
    if(ret)
        return ret;
    std::vector<char> rawvector{std::vector<char>(rawdata, rawdata + rawdataSize)};
    return rebuildCppStructIgnoreVectorSize(rawvector, fieldInfo->Cpp);
}

int rebuildCppStructIgnoreVectorSize(CharVector &rawData, std::shared_ptr<Cpp> cppStruct)
{
    auto category{cppStruct->categry};
    switch (category) {
    case STRING:
    {
        int dataSize{getSubelementSize(rawData)};
        if (rawData.size() < dataSize)
            return PARSE_RAWDATA_ERROR; // 剩余长度与解析出的长度不相符
        cppStruct->rawValue = CharVector(rawData.begin(), rawData.begin() + dataSize);
        rawData.erase(rawData.begin(), rawData.begin() + dataSize);
    }
        break;
    case VECTOR:
    {
        int dataSize{getSubelementSize(rawData)};
        if (rawData.size() < dataSize)
            return PARSE_RAWDATA_ERROR; // 剩余长度不足以解析VECTOR类型
        CharVector tmpRawdata{rawData.begin(), rawData.begin() + dataSize};
        rawData.erase(rawData.begin(), rawData.begin() + dataSize);
        auto subElements{cppStruct->subElements};
        int subElementSize{(int)subElements->size()};
        int index{0};
        while ((index <= (subElementSize - 1)) && tmpRawdata.size())
        {
            auto ret{rebuildCppStruct(tmpRawdata, subElements->at(index))};
            if (ret != 0)
                return PARSE_RAWDATA_ERROR;
            index ++;
        }
        break;
    }
    case STRUCTURE:
    case ARRAY:
    {
        int dataSize{getSubelementSize(rawData)};
        if (rawData.size() < dataSize)
            return PARSE_RAWDATA_ERROR; // 剩余长度不足以解析ARRAY类型
        CharVector tmpRawdata{rawData.begin(), rawData.begin() + dataSize};
        rawData.erase(rawData.begin(), rawData.begin() + dataSize);
        auto subElements{cppStruct->subElements};
        for (auto subElement: *subElements)
        {
            auto ret{rebuildCppStruct(tmpRawdata, subElement)};
            if (ret != 0)
                return PARSE_RAWDATA_ERROR;
        }
        break;
    }
    case TYPE_REFERENCE:
    {
        auto dataType{cppStruct->type};
        switch (dataType) {
        case type_bool:
        case type_int8_t:
        case type_uint8_t:
        {
            if (rawData.size() < 1) return PARSE_RAWDATA_ERROR;
            cppStruct->rawValue = CharVector(rawData.data(), rawData.data() + 1);
            rawData.erase(rawData.begin(), rawData.begin() + 1);
            break;
        }
        case type_int16_t:
        case type_uint16_t:
        {
            if (rawData.size() < 2) return PARSE_RAWDATA_ERROR;
            cppStruct->rawValue = CharVector(rawData.data(), rawData.data() + 2);
            rawData.erase(rawData.begin(), rawData.begin() + 2);
            std::reverse(cppStruct->rawValue.begin(), cppStruct->rawValue.end());
            break;
        }
        case type_int32_t:
        case type_uint32_t:
        case type_float:
        {
            if (rawData.size() < 4) return PARSE_RAWDATA_ERROR;
            cppStruct->rawValue = CharVector(rawData.data(), rawData.data() + 4);
            rawData.erase(rawData.begin(), rawData.begin() + 4);
            std::reverse(cppStruct->rawValue.begin(), cppStruct->rawValue.end());
            break;
        }
        case type_int64_t:
        case type_uint64_t:
        case type_double:
        {
            if (rawData.size() < 8) return PARSE_RAWDATA_ERROR;
            cppStruct->rawValue = CharVector(rawData.data(), rawData.data() + 8);
            rawData.erase(rawData.begin(), rawData.begin() + 8);
            std::reverse(cppStruct->rawValue.begin(), cppStruct->rawValue.end());
            break;
        }
        case type_string:
        {
            cppStruct->rawValue = rawData;
            break;
        }
        default:
            break;
        }
        break;
    }
    default:
        return PARSE_RAWDATA_ERROR;
    }
    return SOMEIP_SUCCESS;
}
