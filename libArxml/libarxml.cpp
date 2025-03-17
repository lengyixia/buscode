#include "libarxml.h"

int LibArxml::init()
{
    ArxmlParse::init();

    this->interfaceDelpoymentToRequiredServiceInstance(this->interfaceDelpoymentToRequiredServiceInstanceMap);
    this->interfaceDelpoymentToProvidedServiceInstance(this->interfaceDelpoymentToProvidedServiceInstanceMap);
    this->makeInterfaceInformation(this->interfaceInformationMap);

}

LibArxml:: ~LibArxml()
{
    for(auto it=this->interfaceDelpoymentToRequiredServiceInstanceMap->begin();it!=this->interfaceDelpoymentToRequiredServiceInstanceMap->end();++it)
    {
        delete it->second;
    }
    this->interfaceDelpoymentToRequiredServiceInstanceMap->clear();

    for(auto it=this->interfaceDelpoymentToProvidedServiceInstanceMap->begin();it!=this->interfaceDelpoymentToProvidedServiceInstanceMap->end();++it)
    {
        delete it->second;
    }
    this->interfaceDelpoymentToProvidedServiceInstanceMap->clear();

    for(auto it=this->interfaceInformationMap->begin();it!=this->interfaceInformationMap->end();++it)
    {
        delete it->second;
    }
    this->interfaceInformationMap->clear();

}

LibArxml:: LibArxml(const char* filePath ):ArxmlParse(filePath)
{
    this->interfaceInformationMap=new std::unordered_map<std::string,InterfaceInformation*>();
    this->interfaceDelpoymentToRequiredServiceInstanceMap=new std::unordered_map<string,RequiredServiceInstace*>();
    this->interfaceDelpoymentToProvidedServiceInstanceMap=new std::unordered_map<string,ProvidedServiceInstace*>();
}

int LibArxml::findRequiredServiceInstaceNames(std::vector<std::string >*requiredServiceInstaceNames)
{
    std::unordered_map <std::string, RequiredServiceInstace *>* requiredServiceInstaceMap=this->getRequiredServiceInstaceMap();
    for(auto it=requiredServiceInstaceMap->begin();it!=requiredServiceInstaceMap->end();it++)
    {
        requiredServiceInstaceNames->push_back(it->second->shortName);
    }
    return 0;
}

int LibArxml::findProvidedServiceInstaceNames(std::vector<std::string >*providedServiceInstaceNames)
{
    std::unordered_map <std::string, ProvidedServiceInstace *>* providedServiceInstaceMap=this->getProvidedServiceInstaceMap();
    for(auto it=providedServiceInstaceMap->begin();it!=providedServiceInstaceMap->end();it++)
    {
        providedServiceInstaceNames->push_back(it->second->shortName);
    }
    return 0;
}

int LibArxml::interfaceDelpoymentToRequiredServiceInstance(std::unordered_map<string,RequiredServiceInstace*>*interfaceDelpoymentToRequiredServiceInstanceMap)
{
    std::unordered_map <std::string, RequiredServiceInstace *>* requiredServiceInstace=this->getRequiredServiceInstaceMap();
    for(auto it=requiredServiceInstace->begin();it!=requiredServiceInstace->end();it++)
    {
        RequiredServiceInstace *requiredServiceInstace=it->second;
   //     requiredServiceInstace->serviceInterfaceDeployment
        std::string key=requiredServiceInstace->serviceInterfaceDeployment->shortName;
        interfaceDelpoymentToRequiredServiceInstanceMap->insert(std::make_pair(key,requiredServiceInstace));
    }
    return 0;
}

int LibArxml::interfaceDelpoymentToProvidedServiceInstance(std::unordered_map<string,ProvidedServiceInstace*>*interfaceDelpoymentToProvidedServiceInstanceMap)
{

    std::unordered_map <std::string, ProvidedServiceInstace *>* providedServiceInstaceMap=this->getProvidedServiceInstaceMap();
    for(auto it=providedServiceInstaceMap->begin();it!=providedServiceInstaceMap->end();it++)
    {
        ProvidedServiceInstace *providedServiceInstace=it->second;
        std::string key=providedServiceInstace->serviceInterfaceDeployment->shortName;
        interfaceDelpoymentToProvidedServiceInstanceMap->insert(std::make_pair(key,providedServiceInstace));
    }
    return 0;
}

ServiceInterfaceDeployment* LibArxml::serviceInterfaceToInterfaceDeployment(std::string shortName)
{
     ServiceInterface *serviceInterface;
     std::unordered_map<std::string, ServiceInterfaceDeployment*>* serviceInterfaceDeploymentMap=this->getServiceInterfaceDeploymentMap();
     for(auto it =serviceInterfaceDeploymentMap->begin();it!=serviceInterfaceDeploymentMap->end();it++)
     {
         ServiceInterfaceDeployment *serviceInterfaceDeployment=it->second;
         if(serviceInterfaceDeployment->fieldDeployment!=nullptr && serviceInterfaceDeployment->fieldDeployment->size()!=0)
         {
             serviceInterface=serviceInterfaceDeployment->fieldDeployment->at(0)->serviceInterface;
         }else if(serviceInterfaceDeployment->methodDeployment!=nullptr && serviceInterfaceDeployment->methodDeployment->size()!=0)
         {
             serviceInterface=serviceInterfaceDeployment->methodDeployment->at(0)->serviceInterface;
         }

         if(serviceInterface->shortName==shortName)
         {
             return serviceInterfaceDeployment;
         }
     }
}

int LibArxml::makeInterfaceInformation(std::unordered_map<std::string,InterfaceInformation*> *interfaceInformationMap)
{
    std::unordered_map<std::string, ServiceInterface*> * serviceInterface= this->getServiceInterfaceMap();
    for(auto it=serviceInterface->begin();it!=serviceInterface->end();it++)
    {
       std::vector<Field*> *field=new std::vector<Field*>();
       std::vector<Method*> *method=new  std::vector<Method*>();
       RequiredServiceInstace *requiredServiceInstace=new RequiredServiceInstace();
       ProvidedServiceInstace *providedServiceInstace=new ProvidedServiceInstace();
       //Endpoint *endpoint=new Endpoint();
       InterfaceInformation *interfaceInformation=new InterfaceInformation();
       interfaceInformation->field=field;
       interfaceInformation->method=method;
       interfaceInformation->requiredServiceInstace=requiredServiceInstace;
       interfaceInformation->providedServiceInstace=providedServiceInstace;
       ServiceInterface * interface=it->second;
       //shortName
       interfaceInformation->shortName=interface->shortName;

       //field
       std::vector<InterfaceField*> *interfaceField=interface->interfaceField;
       std::string key=interface->shortName;
       ServiceInterfaceDeployment * serviceInterfaceDeployment;
       serviceInterfaceDeployment=this->serviceInterfaceToInterfaceDeployment(key);
       std::vector< FieldDeployment*>  *fieldDeployment=serviceInterfaceDeployment->fieldDeployment;      
       //id和版本信息
       interfaceInformation->serviceInterfaceId=serviceInterfaceDeployment->serviceInterfaceId;
       interfaceInformation->interfaceMinorVersion=serviceInterfaceDeployment->minorVersion;
       interfaceInformation->interfaceMajorversion=serviceInterfaceDeployment->majorversion;

       for(int i=0;i<interfaceField->size();i++)
       {
          Field *field=new Field;
          field->shortName=interfaceField->at(i)->shortName;             
          field->cppImplementationDataType = interfaceField->at(i)->cppImplementationDataType;
          bool get=interfaceField->at(i)->hasGetter;
          if(get)
          {
               field->getting=fieldDeployment->at(i)->getting;
          }
          bool set=interfaceField->at(i)->hasSetter;
          if(set)
          {
                field->setting=fieldDeployment->at(i)->setting;
          }
          bool notifier=interfaceField->at(i)->hasNotifier;
          if(notifier)
          {
              field->notifier=fieldDeployment->at(i)->notifier;
          }
          std::vector<bool> boolArray = {get, set, notifier};
          uint8_t result = 0;
          for (bool bit : boolArray)
          {
                 result = (result << 1) | (bit ? 1 : 0);
          }
          field->hasGetSetNotifier=result;
          interfaceInformation->field->push_back(field);
      }
      //method
      std::vector<InterfaceMethod*> *interfaceMethod=interface->interfaceMethod;
      std::vector< MethodDeployment*>*methodDeployment=serviceInterfaceDeployment->methodDeployment;
      for(int i=0;i<interfaceMethod->size();i++)
      {
          Method *method =new Method;
          method->shortName=interfaceMethod->at(i)->shortName;
          method->methodId=methodDeployment->at(i)->methodId;
          method->transportProtocol=methodDeployment->at(i)->transportProtocol;
          method->interfaceMethod=interfaceMethod->at(i);
          interfaceInformation->method->push_back(method);
      }

      //ProvidedServiceInstace
      interfaceInformation->eventGroup=serviceInterfaceDeployment->eventGroup;
      std::string key2=serviceInterfaceDeployment->shortName;
      std::string instanceShortName;
      auto it3 = this->interfaceDelpoymentToRequiredServiceInstanceMap->find(key2);
      if (it3 != this->interfaceDelpoymentToRequiredServiceInstanceMap->end())
      {
          interfaceInformation->requiredServiceInstace=it3->second;
          interfaceInformation->serviceInstaceType=RequiredServiceInstace_Type;
          instanceShortName=it3->second->shortName;
      }

      auto it4 = this->interfaceDelpoymentToProvidedServiceInstanceMap->find(key2);
      if (it4 != this->interfaceDelpoymentToProvidedServiceInstanceMap->end())
      {
          interfaceInformation->providedServiceInstace=it4->second;
          interfaceInformation->serviceInstaceType=ProvidedServiceInstace_Type;
          instanceShortName=it4->second->shortName;
      }
      //Endpoint
      Endpoint *endpont=serviceInstanceNameToMachine(instanceShortName);
      interfaceInformation->endpoint=endpont;

      //transformationPropSet
      for(auto it=this->getTransformationPropSet()->begin();it!=this->getTransformationPropSet()->end();it++)
      {
          interfaceInformation->transformationPropSet=it->second;
      }
      interfaceInformationMap->insert(std::make_pair(interfaceInformation->shortName,interfaceInformation));
   }
     return 0;
}

Endpoint* LibArxml::serviceInstanceNameToMachine(std::string serviceInstanceName)
{
    std::unordered_map <std::string, ServiceInstanceToMachineMappings*>* mapping =this->getmapping();
    for(auto it=mapping->begin();it!=mapping->end();it++)
    {
        if(it->second->requiredServiceInstace!=nullptr && it->second->requiredServiceInstace->shortName==serviceInstanceName)
        {
            return it->second->ethernetCommunicationConnector->endpoint;
        }else
            if(it->second->providedServiceInstace!= nullptr && it->second->providedServiceInstace->shortName==serviceInstanceName)
        {
            return it->second->ethernetCommunicationConnector->endpoint;
        }
    }
}

std::unordered_map<std::string,InterfaceInformation*> *LibArxml:: getInterfaceInformation()
{
    return this->interfaceInformationMap;
}

int LibArxml::getAllServiceInterfaceNames(std::vector<std::string >*allServiceInterfaceNames)
{
    std::unordered_map<std::string, ServiceInterface*> * ser=this->getServiceInterfaceMap();
    for(auto it =ser->begin();it!=ser->end();it++)
    {
        allServiceInterfaceNames->push_back(it->second->shortName);
    }
    return 0;
}

InterfaceInformation* LibArxml::getInterfaceInformationByName(std::string name)
{
    auto it = this->interfaceInformationMap->find(name);
    if (it != this->interfaceInformationMap->end())
    {
        return it->second;
    }else
    {
        return nullptr;
    }
}
