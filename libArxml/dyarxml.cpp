#include "dyarxml.h"
#include "arxmlfile.h"
#include <iostream>
#include <string>

//using namespace DingYuArxml;


void arxmlInit(const char * filePath)
{
  if(!arxmlFile)
  {
      arxmlFile.reset(new ArxmlFile(filePath));
  }
  return;
}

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
    int a;
    int b=0;
    std::cout<<endpoint->vlanName<<std::endl;
    if(endpoint==nullptr)
    {
        return 0;
    }

    std::cout<<"1111"<<std::endl;
    endpointinfo->ttl=endpoint->ttl;
    //type
    std::string type = endpoint->type;
    char *charPtr =const_cast<char*>(type.c_str());
    endpointinfo->type=charPtr;
    //ipAddressKeepBehavior
    std::string ipAddressKeepBehavior = endpoint->ipAddressKeepBehavior;
    char *ipAddressKeepBehaviorPtr =const_cast<char*>(ipAddressKeepBehavior.c_str());
    endpointinfo->ipAddressKeepBehavior=ipAddressKeepBehaviorPtr;
    //address
    std::string address = endpoint->address;
    char *addressPtr =const_cast<char*>(address.c_str());
    endpointinfo->address=addressPtr;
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
int getServiceRequiredInstance(const wb_int8_t * interfaceName,RequiredServiceInstaceInformation requiredServiceInstaces[],wb_uint16_t *Number)
{
    int res=0;
    std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> required;
    res=arxmlFile->getServiceRequiredInstance(interfaceName,required);
    if(res==0)
    {
        int len=required.size();
        for(int i=0;i<len;i++)
        {
            //shortName
            std::string name = required.at(i)->shortName;
            char *charPtr =const_cast<char*>(name.c_str());
            requiredServiceInstaces[i].shortName=charPtr;
            //requiredMinorVersion;requiredServiceInstanceId
            requiredServiceInstaces[i].requiredMinorVersion=required.at(i)->requiredMinorVersion;
            requiredServiceInstaces[i].requiredServiceInstanceId=required.at(i)->requiredServiceInstanceId;
            //protocol
            std::string protocol = required.at(i)->shortName;
            char *protocolPtr =const_cast<char*>(protocol.c_str());
            requiredServiceInstaces[i].protocol=protocolPtr;
            //port
            requiredServiceInstaces[i].port=required.at(i)->port;
            //endpoint
            EndpointToEndpointInfo(required.at(i)->unicastEndpoint, requiredServiceInstaces[i].unicastEndpoint);
            //sdport
            std::string sdport = required.at(i)->sd->serviceDiscoveryPort;
            char *sdportPtr =const_cast<char*>(sdport.c_str());
            requiredServiceInstaces[i].sd->SDPort=sdportPtr;
            //sdenpoint
            EndpointToEndpointInfo(required.at(i)->sd->endpoint, requiredServiceInstaces[i].sd->endpoint);
            //config
            ClientConfigToClientTimerConfig(required.at(i)->config,requiredServiceInstaces[i].config);
        }
    }

    return 0;
}

//通过服务名称获取服务的server实例
int getServiceProvidedInstance(const wb_int8_t * interfaceName,ProvidedServiceInstaceInformation providedServiceInstaces[],wb_uint16_t Number)
{
    return 0;
}


