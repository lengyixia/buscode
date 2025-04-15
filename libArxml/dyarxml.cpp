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
int getServiceInterfaceInformation(HANDLE handle, const wb_int8_t * interfaceName,InterfaceInfo *interfaceInfo)
{
    int res=0;
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=us->getInterfaceInformation();
    auto it=InterfaceInformationMap->find(interfaceName);
    int len=InterfaceInformationMap->size();
    if(it!=InterfaceInformationMap->end())
    {  
        //std::shared_ptr<Field>
        std::shared_ptr<Field> pt (new Field[5]);
        us->fieldMap->insert(std::make_pair(interfaceName,pt));
        interfaceInfo->field=pt.get();
        interfaceInfo->field[0].shortName="00000";
        interfaceInfo->field[1].shortName="11111";
        interfaceInfo->field[2].shortName="222222";


    }
    return 0;
}

int EndpointToEndpointInfo(std::shared_ptr<Endpoint> endpoint,EndpointInfo &endpointinfo)
{
    if(endpoint==nullptr)
    {
        return 0;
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

int ClientConfigToClientTimerConfig(std::shared_ptr<ClientConfig> config,ClientTimerConfig timerConfig)
{
    timerConfig.initalDelayMaxValue=config->initalDelayMaxValue;
    timerConfig.initalDelayMinValue=config->initalDelayMinValue;
    timerConfig.initialRepetitionsBaseDelay=config->initialRepetitionsBaseDelay;
    timerConfig.initialRepetitionMax=config->initialRepetitionMax;
    timerConfig.serviceFindTimeToLive=config->serviceFindTimeToLive;
    return 0;
}

//通过服务名称获取服务的client实例
int getServiceRequiredInstance(HANDLE handle,const wb_int8_t * interfaceName,RequiredServiceInstaceInformation requiredServiceInstaces[],wb_uint16_t *number)
{
    int res=0;
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=us->getInterfaceInformation();
    auto it=InterfaceInformationMap->find(interfaceName);
    int len=InterfaceInformationMap->size();
    *number=len;
    if(it!=InterfaceInformationMap->end())
    {
        for(int i=0;i<it->second->requiredServiceInstaceInfo->size();i++)
        {         
            //shortName           
            requiredServiceInstaces[i].requiredMinorVersion=it->second->requiredServiceInstaceInfo->at(i)->requiredMinorVersion;
            requiredServiceInstaces[i].requiredServiceInstanceId=it->second->requiredServiceInstaceInfo->at(i)->requiredServiceInstanceId;
            requiredServiceInstaces[i].protocol=const_cast<char*>(it->second->requiredServiceInstaceInfo->at(i)->protocol.data());
            requiredServiceInstaces[i].shortName=const_cast<char*>(it->second->requiredServiceInstaceInfo->at(i)->shortName.data());
            requiredServiceInstaces[i].port=it->second->requiredServiceInstaceInfo->at(i)->port;
            EndpointToEndpointInfo(it->second->requiredServiceInstaceInfo->at(i)->unicastEndpoint, requiredServiceInstaces[i].unicastEndpoint);
           // EndpointToEndpointInfo(it->second->requiredServiceInstaceInfo->at(i)->sd->endpoint, requiredServiceInstaces[i].sd.endpoint);
            requiredServiceInstaces[i].sd.SDPort=const_cast<char*>(it->second->requiredServiceInstaceInfo->at(i)->sd->serviceDiscoveryPort.c_str());
            ClientConfigToClientTimerConfig(it->second->requiredServiceInstaceInfo->at(i)->config, requiredServiceInstaces[i].config);
        }
    }

    return 0;
}

//通过服务名称获取服务的server实例
int getServiceProvidedInstance(HANDLE handle,const wb_int8_t * interfaceName,ProvidedServiceInstaceInformation providedServiceInstaces[],wb_uint16_t Number)
{
    int res=0;
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
    std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> provided;
    us->getServiceProvidedInstance(interfaceName,provided);
    for(int i=0;i<provided.size();i++)
    {
        providedServiceInstaces[i].protocol=const_cast<char*>(provided.at(i)->protocol.data());
        std::cout<<"pro:"<<providedServiceInstaces[i].protocol<<std::endl;
        providedServiceInstaces[i].shortName=const_cast<char*>(provided.at(i)->shortName.data());

    }

    return 0;
}


