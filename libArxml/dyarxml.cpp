#include "dyarxml.h"
#include "arxmlfile.h"
#include <iostream>
#include <string>
#include <cstring>


//函数返回码
// 0:正常
// 1:未找到信息
// 2:空指针异常
// 3：解析出错
// 4:指针对象异常
// 5:数组长度不足

//using namespace DingYuArxml;
std::unordered_map<ArxmlFile*,PArxmlFile> RecvHandleMap;

int  creatArxmlParser(HANDLE *h,wb_int8_t * filePath)
{
    ArxmlFile *handle=new ArxmlFile(filePath);
    RecvHandleMap.insert(std::make_pair(handle,PArxmlFile(handle)));
    *h=handle;
    return 0;
}

int  removeArxmlParser(HANDLE handle)
{
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index!=RecvHandleMap.end())
    {
        RecvHandleMap.erase(index);
        return 0;
    }else
    {
        return 1;
    }
}

void destroyArxmlParser()
{
    RecvHandleMap.clear();
}

int LIBARXML_EXPORT arxmlInit(HANDLE handle)
{
    std::vector<std::string> serviceInterfaceNames;
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
    return us->init();
}

int getAllServiceInterfaceNames(HANDLE handle,wb_int8_t* msgsName, wb_uint16_t length)
{
    int ret=0;
    std::vector<std::string> serviceInterfaceNames;
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
    ret=us->getAllServiceInterfaceNames(serviceInterfaceNames);
    std::cout<<"n: "<<ret<<std::endl;
    if(ret != 0)
    {
        return ret;
    }
    std::string str;
    for(auto& s:serviceInterfaceNames)
    {
        if(!str.empty())
            str.push_back(',');
        str.append(s);
    }
    if(length<str.size()+1)
        return 5;
    strncpy(msgsName,str.c_str(),length);
    return 0;
}

int getAllRequiredServiceInstaceNames(HANDLE handle,wb_int8_t* msgsName,wb_uint16_t length)
{
    int ret=0;
    std::vector<std::string> requiredServiceInstanceNames;
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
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
        return 5;
    strncpy(msgsName,str.c_str(),length);
    return ret;
}

int getAllProvidedServiceInstaceNames(HANDLE handle,wb_int8_t* msgsName,wb_uint16_t length)
{
    std::vector<std::string> providedServiceInstanceNames;
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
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
        return 5;
    strncpy(msgsName,str.c_str(),length);
    return res;
}

//通过服务名称获取服务的所有信息
int getServiceInterfaceInformation(const wb_int8_t * interfaceName,InterfaceInfo *interfaceInfo)
{

    return 0;
}

int EndpointToEndpointInfo(std::shared_ptr<Endpoint> endpoint,EndpointInfo *endpointinfo)
{
    if(endpoint==nullptr)
    {
        return 0;
    }
    endpointinfo->ttl=endpoint->ttl;
    //type
    endpointinfo->ipAddressKeepBehavior=const_cast<char *>(endpoint->ipAddressKeepBehavior.c_str());
    //address
    char *addressPtr =const_cast<char*>(endpoint->address.c_str());
    //source
    endpointinfo->source =const_cast<char*>(endpoint->source.c_str());
    //networkMask
    endpointinfo->networkMask =const_cast<char*>(endpoint->networkMask.c_str());
    //vlanName
    endpointinfo->vlanName =const_cast<char*>(endpoint->vlanName.c_str());
    //vlanIdentifier
    endpointinfo->vlanIdentifier=endpoint->vlanIdentifier;
    return 0;
}

int ClientConfigToClientTimerConfig(std::shared_ptr<ClientConfig> config,ClientTimerConfig *timerConfig)
{
    timerConfig->initalDelayMaxValue=config->initalDelayMaxValue;
    timerConfig->initalDelayMinValue=config->initalDelayMinValue;
    timerConfig->initialRepetitionsBaseDelay=config->initialRepetitionsBaseDelay;
    timerConfig->initialRepetitionMax=config->initialRepetitionMax;
    timerConfig->serviceFindTimeToLive=config->serviceFindTimeToLive;
    return 0;
}

//通过服务名称获取服务的client实例
int getServiceRequiredInstance(HANDLE handle,const wb_int8_t * interfaceName,RequiredServiceInstaceInformation requiredServiceInstaces[],wb_uint16_t *number)
{
    std::cout<<"interfaeName:"<<interfaceName<<std::endl;
    int res=0;
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
    std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> required;
    res=us->getServiceRequiredInstance(interfaceName,required);
    if(res==0)
    {
        int len=required.size();
        *number=len;
        for(int i=0;i<len;i++)
        {
            //shortName
            std::cout<<"======"<<std::endl;
            requiredServiceInstaces[i].shortName=const_cast<char*>(required.at(i)->shortName.c_str());
            requiredServiceInstaces[i].requiredMinorVersion=required.at(i)->requiredMinorVersion;
            requiredServiceInstaces[i].requiredServiceInstanceId=required.at(i)->requiredServiceInstanceId;
            requiredServiceInstaces[i].protocol=const_cast<char*>(required.at(i)->protocol.c_str());
            requiredServiceInstaces[i].port=required.at(i)->port;

            EndpointInfo endpoint;
//            EndpointInfo *endpointInfo= new EndpointInfo();
            std::shared_ptr<Endpoint> unicastEndpoint;
            EndpointToEndpointInfo(required.at(0)->unicastEndpoint, requiredServiceInstaces[i].unicastEndpoint);
           // std::memcpy(requiredServiceInstaces[i].unicastEndpoint,&endpoint,sizeof (Endpoint));
            std::cout<<"ttl: "<<endpoint.ttl<<std::endl;

//            requiredServiceInstaces[i].unicastEndpoint=endpointInfo;
//            std::cout<<"ttl: "<<endpointInfo->ttl<<std::endl;
//            std::cout<<"addr222: "<<requiredServiceInstaces[i].unicastEndpoint->address<<std::endl;
//            std::cout<<"vlanName2: "<<endpointInfo->vlanName<<std::endl;

            //sdport
//            std::string sdport = required.at(i)->sd->serviceDiscoveryPort;
//            char *sdportPtr =const_cast<char*>(sdport.c_str());
//            sd->SDPort=sdportPtr;

//            //EndpointToEndpointInfo(required.at(i)->sd->endpoint,sd->endpoint);
//            //requiredServiceInstaces[i].sd=sd;

//            //config
//            ClientTimerConfig *config=new ClientTimerConfig();
//            ClientConfigToClientTimerConfig(required.at(i)->config,config);
//            requiredServiceInstaces[i].config=config;
        }
    }
    return 0;

}

//通过服务名称获取服务的server实例
int getServiceProvidedInstance(const wb_int8_t * interfaceName,ProvidedServiceInstaceInformation providedServiceInstaces[],wb_uint16_t Number)
{
    return 0;
}


