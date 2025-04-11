#include "dyarxml.h"
#include "arxmlfile.h"
#include <iostream>
#include <string>
#include <cstring>

//using namespace DingYuArxml;

HANDLE creatArxmlParser(char * filePath)
{
   if(!arxmlFile)
   {
       arxmlFile.reset(new ArxmlFile(filePath));
   }
  // return arxmlFile;
}
void  destroyArxmlParser()
{

}

//void arxmlInit(const char * filePath)
//{
//  if(!arxmlFile)
//  {
//      arxmlFile.reset(new ArxmlFile(filePath));
//  }
//  return;
//}

int arxmlParse()
{
    return arxmlFile->init();
}

int getAllServiceInterfaceNames(char msgsName[][120], int *length)
{
    std::vector<std::string> serviceInterfaceNames;
    int res=arxmlFile->getAllServiceInterfaceNames(serviceInterfaceNames);
    for(int i=0;i<serviceInterfaceNames.size();i++)
    {
        int n=0;
        for(int j=0;j<serviceInterfaceNames.at(i).size();j++)
        {
            msgsName[i][j]=serviceInterfaceNames[i][j];
            n=j;
        }
        msgsName[i][n++]='\0';
    }
    int len=serviceInterfaceNames.size();
    *length=len;
    return res;
}

int getAllRequiredServiceInstaceNames(char msgsName[][120],int *length)
{
    std::vector<std::string> requiredServiceInstanceNames;
    int res=arxmlFile->getAllRequiredServiceInstaceNames(requiredServiceInstanceNames);
    for(int i=0;i<requiredServiceInstanceNames.size();i++)
    {
        int n=0;
        for(int j=0;j<requiredServiceInstanceNames.at(i).size();j++)
        {
            msgsName[i][j]=requiredServiceInstanceNames[i][j];
            n=j;
        }
         msgsName[i][n++]='\0';
    }
    int len=requiredServiceInstanceNames.size();
    *length=len;
    return res;
}

int getAllProvidedServiceInstaceNames(char msgsName[][120],int *length)
{
    std::vector<std::string> providedServiceInstanceNames;
    int res=arxmlFile->getAllProvidedServiceInstaceNames(providedServiceInstanceNames);
    for(int i=0;i<providedServiceInstanceNames.size();i++)
    {
        int n=0;
        for(int j=0;j<providedServiceInstanceNames.at(i).size();j++)
        {
            msgsName[i][j]=providedServiceInstanceNames[i][j];
            n=j;
        }
        msgsName[i][n++]='\0';
    }
    int len=providedServiceInstanceNames.size();
    *length=len;
    return res;
}

//通过服务名称获取服务的所有信息
int getServiceInterfaceInformation(const wb_int8_t * interfaceName,InterfaceInfo *interfaceInfo)
{

    return 0;
}

int EndpointToEndpointInfo(std::shared_ptr<Endpoint> endpoint,EndpointInfo *endpointinfo)
{
    std::cout<<endpoint->vlanName<<std::endl;
    if(endpoint==nullptr)
    {
        return 0;
    }
    endpointinfo->ttl=endpoint->ttl;
    //type
    std::string ipAddressKeepBehavior = endpoint->ipAddressKeepBehavior;
    memcpy(endpointinfo->ipAddressKeepBehavior, ipAddressKeepBehavior.data(),ipAddressKeepBehavior.size()+1);
    //std::cout<<"000222222222222222222000:"<<endpointinfo->ipAddressKeepBehavior<<std::endl;

    std::cout<<"ipAddressKeepBehavior: "<<endpointinfo->ipAddressKeepBehavior<<std::endl;
    //address
    std::string address = endpoint->address;
    char *addressPtr =const_cast<char*>(address.c_str());
    endpointinfo->address=addressPtr;
    std::cout<<"addr111: "<<endpointinfo->address<<std::endl;
    //source
    std::string source = endpoint->source;
    char *sourcePtr =const_cast<char*>(source.c_str());
    endpointinfo->source=sourcePtr;
    //networkMask
    std::string networkMask = endpoint->networkMask;
    char *networkMaskPtr =const_cast<char*>(networkMask.c_str());
    endpointinfo->networkMask=networkMaskPtr;
    //vlanName
    std::string vlanName = endpoint->vlanName;
    char *vlanNamePtr =const_cast<char*>(vlanName.c_str());
    endpointinfo->vlanName=vlanNamePtr;
    //vlanIdentifier
    endpointinfo->vlanIdentifier=endpoint->vlanIdentifier;
    std::cout<<"vlanName1: "<<endpointinfo->vlanName<<std::endl;
    std::cout<<"------------------------------------------------------------------"<<std::endl;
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
int getServiceRequiredInstance(const wb_int8_t * interfaceName,RequiredServiceInstaceInformation requiredServiceInstaces[],wb_uint16_t *number)
{
    int res=0;
    std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> required;
    res=arxmlFile->getServiceRequiredInstance(interfaceName,required);
    if(res==0)
    {
        int len=required.size();
        *number=len;
        for(int i=0;i<len;i++)
        {
            //shortName
            std::cout<<"======"<<std::endl;
            std::string name = required.at(i)->shortName;
            //memcpy(requiredServiceInstaces[i].shortName, name.data(),name.size()+1);
           // requiredServiceInstaces[i].shortName=
            //std::cout<<"+++++++"<<std::endl;
            //std::cout<<"name: "<<requiredServiceInstaces[i].shortName<<std::endl;

            //requiredMinorVersion;requiredServiceInstanceId
            requiredServiceInstaces[i].requiredMinorVersion=required.at(i)->requiredMinorVersion;
            requiredServiceInstaces[i].requiredServiceInstanceId=required.at(i)->requiredServiceInstanceId;
            //protocol
            std::string protocol = required.at(i)->protocol;
            char *protocolPtr =const_cast<char*>(protocol.c_str());
            requiredServiceInstaces[i].protocol=protocolPtr;
            std::cout<<"protocol: "<<requiredServiceInstaces[i].protocol<<std::endl;
            //port
            requiredServiceInstaces[i].port=required.at(i)->port;

            SD *sd=new SD();
            EndpointInfo  *sdEndpoint=new EndpointInfo();
            sd->endpoint=sdEndpoint;
            //requiredServiceInstaces[i].sd=sd;


           // EndpointInfo  *endpoint;
            EndpointInfo *endpointInfo= new EndpointInfo();
            EndpointToEndpointInfo(required.at(i)->unicastEndpoint,endpointInfo);
            requiredServiceInstaces[i].unicastEndpoint=endpointInfo;
            std::cout<<"ttl: "<<endpointInfo->ttl<<std::endl;
            std::cout<<"addr222: "<<requiredServiceInstaces[i].unicastEndpoint->address<<std::endl;
            std::cout<<"vlanName2: "<<endpointInfo->vlanName<<std::endl;

            //sdport
            std::string sdport = required.at(i)->sd->serviceDiscoveryPort;
            char *sdportPtr =const_cast<char*>(sdport.c_str());
            sd->SDPort=sdportPtr;

            //EndpointToEndpointInfo(required.at(i)->sd->endpoint,sd->endpoint);
            //requiredServiceInstaces[i].sd=sd;

            //config
            ClientTimerConfig *config=new ClientTimerConfig();
            ClientConfigToClientTimerConfig(required.at(i)->config,config);
            requiredServiceInstaces[i].config=config;
        }
    }
    return 0;

}

//通过服务名称获取服务的server实例
int getServiceProvidedInstance(const wb_int8_t * interfaceName,ProvidedServiceInstaceInformation providedServiceInstaces[],wb_uint16_t Number)
{
    return 0;
}


