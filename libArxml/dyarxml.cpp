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

int makeCppTag(HANDLE handle,std::shared_ptr<CppTag> cppTag, std::shared_ptr<Cpp> cpp)
{
    auto us=static_cast<ArxmlFile*>(handle);
    auto it=us->getCppTagMap()->find(cpp->shortName);
    if(it != us->getCppTagMap()->end())
    {
        cppTag=it->second;
    }
    if(cppTag==nullptr)
    {
        cppTag =std::make_shared<CppTag>();
    }
    cppTag->shortName=const_cast<char*>(cpp->shortName);
    cppTag->categry=cpp->categry;
    cppTag->type=cpp->type;
    cppTag->arraySize=cpp->arraySize;
   // cppTag->computhed->category=cpp->computhed->category;
    cppTag->dataConstrs=cpp->dataConstrs.get();
    cppTag->arraySize=cpp->arraySize;
    cppTag->vectorSize=cpp->vectorSize;
    cppTag->currntValue=cpp->currntValue;

    int len=cpp->temArgument->size();

    std::shared_ptr<CppTag []> pt =std::shared_ptr<CppTag[]>(new CppTag[len]);
    for(int i=0;i<len;i++)
    {
        std::shared_ptr<CppTag> tag=std::make_shared<CppTag>();
        makeCppTag(handle,tag,cpp->temArgument->at(i));
        pt[i]=*tag.get();
    }
    cppTag->temArgument=pt.get();
    cppTag->temArgumentNumber=len;
    int len2=cpp->subElement->size();
    std::shared_ptr<SubElementTag []> subElementTag =std::shared_ptr<SubElementTag [] >(new SubElementTag[len2]);
    for(int i=0;i<cpp->subElement->size();i++)
    {
         subElementTag[i].shortName=const_cast<char*>(cpp->subElement->at(i)->shortName.c_str());
         std::shared_ptr<CppTag> tag2=std::make_shared<CppTag>();
         makeCppTag(handle,tag2,cpp->subElement->at(i)->subCpp);
         subElementTag[i].subCpp=tag2.get();
    }
    cppTag->subElementNumber=len2;
    cppTag->subElement=subElementTag.get();
    us->getCppTagMap()->insert(std::make_pair(cppTag->shortName,cppTag));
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

int ServerConfigToServerTimerConfig(std::shared_ptr<ServerConfig> config,ServerTimerConfig timerConfig)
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
    if(*number<len)
    {
        return 5;
    }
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
            requiredServiceInstaces[i].sd.SDPort=const_cast<char*>(it->second->requiredServiceInstaceInfo->at(i)->sd->serviceDiscoveryPort.data());
            EndpointToEndpointInfo(it->second->requiredServiceInstaceInfo->at(i)->sd->endpoint, requiredServiceInstaces[i].sd.endpoint);
            //requiredServiceInstaces[i].sd.SDPort=const_cast<char*>(it->second->requiredServiceInstaceInfo->at(i)->sd->serviceDiscoveryPort.c_str());
            ClientConfigToClientTimerConfig(it->second->requiredServiceInstaceInfo->at(i)->config, requiredServiceInstaces[i].config);
        }
    }

    return 0;
}

//通过服务名称获取服务的server实例
int getServiceProvidedInstance(HANDLE handle,const wb_int8_t * interfaceName,ProvidedServiceInstaceInformation providedServiceInstaces[],wb_uint16_t *number)
{
    int res=0;
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> InterfaceInformationMap=us->getInterfaceInformation();
    auto it=InterfaceInformationMap->find(interfaceName);
    int len=InterfaceInformationMap->size();
    std::cout<<*number<<std::endl;
    if(*number<len)
    {
        return 5;
    }
    *number=len;
    if(it!=InterfaceInformationMap->end())
    {
        for(int i=0;i<it->second->providedServiceInstaceInfo->size();i++)
        {
            providedServiceInstaces[i].protocol=const_cast<char*>(it->second->requiredServiceInstaceInfo->at(i)->protocol.data());
            providedServiceInstaces[i].shortName=const_cast<char*>(it->second->requiredServiceInstaceInfo->at(i)->shortName.data());
            providedServiceInstaces[i].port=it->second->requiredServiceInstaceInfo->at(i)->port;
            EndpointToEndpointInfo(it->second->requiredServiceInstaceInfo->at(i)->unicastEndpoint, providedServiceInstaces[i].unicastEndpoint);
            providedServiceInstaces[i].sd.SDPort=const_cast<char*>(it->second->requiredServiceInstaceInfo->at(i)->sd->serviceDiscoveryPort.data());
            EndpointToEndpointInfo(it->second->requiredServiceInstaceInfo->at(i)->sd->endpoint, providedServiceInstaces[i].sd.endpoint);
            ServerConfigToServerTimerConfig(it->second->providedServiceInstaceInfo->at(i)->config,providedServiceInstaces[i].config);
        }
    }

    return 0;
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

        interfaceInfo->shortName=const_cast<char*>(it->second->shortName.c_str());
        interfaceInfo->serviceInterfaceId=it->second->serviceInterfaceId;
        interfaceInfo->interfaceMajorversion=it->second->interfaceMajorversion;
        interfaceInfo->interfaceMinorVersion=it->second->interfaceMinorVersion;
        //interfaceInfo->

        //field
        int len=it->second->field->size();
        interfaceInfo->fieldNumber=len;
        std::shared_ptr<Field []> pt =std::shared_ptr<Field[]>(new Field[len]);
        for(int i=0;i<len;i++)
        {
            if(it->second->field->at(i)->getting!=nullptr)
            {
                std::shared_ptr<Get> get =std::make_shared<Get>();
                get->methodId=it->second->field->at(i)->getting->methodId;
                get->transportProtocol=const_cast<char*>(it->second->field->at(i)->getting->transportProtocol.c_str());
                pt[i].getting=get.get();
                us->getGetMap()->insert(std::make_pair(it->second->field->at(0)->shortName,get));
            }else
            {
                pt[i].getting=nullptr;
            }
            if(it->second->field->at(i)->setting!=nullptr)
            {
                std::shared_ptr<Set> set =std::make_shared<Set>();
                set->methodId=it->second->field->at(i)->setting->methodId;
                set->transportProtocol=const_cast<char*>(it->second->field->at(i)->setting->transportProtocol.c_str());
                pt[i].setting=set.get();
                us->getSetMap()->insert(std::make_pair(it->second->field->at(0)->shortName,set));
            }else
            {
                pt[i].setting=nullptr;
            }

            if(it->second->field->at(i)->notifier!=nullptr)
            {
                std::shared_ptr<Notified> notifier =std::make_shared<Notified>();
                notifier->eventId=it->second->field->at(i)->notifier->eventId;
                notifier->transportProtocol=const_cast<char*>(it->second->field->at(i)->notifier->transportProtocol.c_str());
                notifier->shortName=const_cast<char*>(it->second->field->at(i)->notifier->shortName.c_str());
                pt[i].notifier=notifier.get();
                us->getNotifiedMap()->insert(std::make_pair(it->second->field->at(0)->shortName,notifier));
            }else
            {
                pt[i].notifier=nullptr;
            }

            pt[i].shortName=const_cast<char*>(it->second->field->at(i)->shortName.c_str());
            pt[i].hasGetSetNotifier=it->second->field->at(i)->hasGetSetNotifier;
            //cp
            std::shared_ptr<CppTag> cp =std::make_shared<CppTag>();
            makeCppTag(handle,cp,it->second->field->at(i)->Cpp);
            pt[i].cpp=cp.get();
        }

        us->GetFieldMap()->insert(std::make_pair(interfaceName,pt));
        interfaceInfo->field=pt.get();
       //std::cout<<"cpp:"<<interfaceInfo->field->cpp->shortName<<std::endl;
      //  std::cout<<"CPP.category:"<<interfaceInfo->field->cpp->categry<<std::endl;

        //method
        int len2=it->second->method->size();
        interfaceInfo->methodNumber=len2;
        if(len2==0)
        {
            interfaceInfo->method=nullptr;
        }else
        {
            std::shared_ptr<Method []> pt2 =std::shared_ptr<Method[]>(new Method[len2]);
            for(int i=0;i<len2;i++)
            {
                pt2[i].shortName=const_cast<char*>(it->second->method->at(i)->shortName.c_str());
                pt2[i].methodId=it->second->method->at(i)->methodId;
                if(it->second->method->at(i)->fireAndForget!="")
                {
                     pt2[i].fireAndForget=const_cast<char*>(it->second->method->at(i)->fireAndForget.c_str());
                }else{
                    pt2[i].fireAndForget="";
                }

                pt2[i].transportProtocol=const_cast<char*>(it->second->method->at(i)->transportProtocol.c_str());
                //Argument
                int len3=it->second->method->size();
                std::shared_ptr<Argument []> pt3 =std::shared_ptr<Argument[]>(new Argument[len3]);
                for(int j=0;j<len3;j++)
                {
                     std::shared_ptr<CppTag> cp3 =std::make_shared<CppTag>();
                     makeCppTag(handle,cp3,it->second->field->at(j)->Cpp);
                     pt3[j].cpp=cp3.get();
                     pt3[j].shortName=const_cast<char*>(it->second->method->at(j)->ArgumentData->at(j)->shortName.c_str());
                     pt3[j].direction=const_cast<char*>(it->second->method->at(j)->ArgumentData->at(j)->direction.c_str());
                }
                pt2[i].argumentData=pt3.get();
                us->getArgumentMap()->insert(std::make_pair(pt2[i].shortName,pt3));
            }
            interfaceInfo->method=pt2.get();
            us->getMethodMap()->insert(std::make_pair(interfaceName,pt2));
        }

        //eventGroup
        int len4=it->second->eventGroup->size();
        interfaceInfo->eventGroupNumber=len4;
        std::shared_ptr<EventGroupInfomation []> pt4 =std::shared_ptr<EventGroupInfomation[]>(new EventGroupInfomation[len4]);
        for(int i=0;i<len4;i++)
        {
            pt4[i].shortName=const_cast<char*>(it->second->eventGroup->at(i)->shortName.c_str());
            pt4[i].eventGroupId=it->second->eventGroup->at(i)->eventGroupId;
            //Argument
            int len5=it->second->eventGroup->at(i)->notifier->size();
            std::shared_ptr<Notified []> pt5 =std::shared_ptr<Notified[]>(new Notified[len5]);
            for(int j=0;j<len5;j++)
            {
                 pt5[j].shortName=const_cast<char*>(it->second->eventGroup->at(i)->notifier->at(j)->shortName.c_str());
                 pt5[j].transportProtocol=const_cast<char*>(it->second->eventGroup->at(i)->notifier->at(j)->transportProtocol.c_str());
                 pt5[j].eventId=it->second->eventGroup->at(i)->notifier->at(j)->eventId;
            }
            pt4[i].notifier=pt5.get();
            us->getNotifiedListMap()->insert(std::make_pair(pt4[i].shortName,pt5));
        }
        interfaceInfo->eventGroup=pt4.get();
        us->getEventGroupMap()->insert(std::make_pair(interfaceName,pt4));

       // getServiceRequiredInstance
        if(it->second->requiredServiceInstaceInfo->size()>0)
        {
            uint16_t len6=(uint16_t)it->second->requiredServiceInstaceInfo->size();
            interfaceInfo->requiredServiceInstaceInfoNumber=len6;
            std::shared_ptr<RequiredServiceInstaceInformation []> pt =std::shared_ptr<RequiredServiceInstaceInformation[]>(new RequiredServiceInstaceInformation[len6]);
           // RequiredServiceInstaceInformation requiredServiceInstaces[len6];
            getServiceRequiredInstance(handle,interfaceName,pt.get(),&len6);
            interfaceInfo->requiredServiceInstaceInfo=pt.get();
            us->GetRuiredServiceInstaceInformationMap()->insert(std::make_pair(interfaceName,pt));

        }
        if(it->second->providedServiceInstaceInfo->size()>0)
        {
            uint16_t len6=(uint16_t)it->second->providedServiceInstaceInfo->size();
            interfaceInfo->providedServiceInstaceInfoNumber=len6;
            std::shared_ptr<ProvidedServiceInstaceInformation []> pt =std::shared_ptr<ProvidedServiceInstaceInformation[]>(new ProvidedServiceInstaceInformation[len6]);
            //ProvidedServiceInstaceInformation providedServiceInstaces[len6];
            getServiceProvidedInstance(handle,interfaceName,pt.get(),&len6);
            interfaceInfo->providedServiceInstaceInfo=pt.get();
            us->GetProvidedServiceInstaceInformation()->insert(std::make_pair(interfaceName,pt));
        }
    }
    return 0;
}

int  rawToPhyString(HANDLE handle,long long raw,char * phy,const char * cppName)
{
    auto us=static_cast<ArxmlFile*>(handle);
    auto index=RecvHandleMap.find(us);
    if(index==RecvHandleMap.end())
        return 4;
    std::shared_ptr<Cpp> cpp;
    us->getCppStruct(cppName,cpp);
    if(cpp==nullptr)
    {
        return 1;
    }
    std::string s=cpp->computhed->rawToPhyString(raw);
    phy=strcpy(phy,s.c_str());
    return 0;
}

