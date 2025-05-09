#include "libarxml.h"
#include "arxmlfile.h"

int LibArxml::parse()
{
    parseFile();
    this->makeInterfaceInformation(this->interfaceInformationMap);
   // makefieldMap();
    return 0;

}

LibArxml:: ~LibArxml()
{
//    for(auto it=this->interfaceDelpoymentToRequiredServiceInstanceMap->begin();it!=this->interfaceDelpoymentToRequiredServiceInstanceMap->end();++it)
//    {
//        delete it->second;
//    }
//    this->interfaceDelpoymentToRequiredServiceInstanceMap->clear();

//    for(auto it=this->interfaceDelpoymentToProvidedServiceInstanceMap->begin();it!=this->interfaceDelpoymentToProvidedServiceInstanceMap->end();++it)
//    {
//        delete it->second;
//    }
//    this->interfaceDelpoymentToProvidedServiceInstanceMap->clear();

//    for(auto it=this->interfaceInformationMap->begin();it!=this->interfaceInformationMap->end();++it)
//    {
//        delete it->second;
//    }
//    this->interfaceInformationMap->clear();

}

LibArxml:: LibArxml(const char* filePath ):ArxmlParse(filePath)
{
    this->interfaceInformationMap=std::make_shared<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>>();
    this->providedServiceInstaceInfoMap=std::make_shared<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInfo>>>();
    this->requiredServiceInstaceInfoMap=std::make_shared<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInfo>>>();
    this->fieldMap=make_shared<std::unordered_map<std::string,std::shared_ptr<Field []>>>();
    this->methodMap=make_shared<std::unordered_map<std::string,std::shared_ptr<Method []>>>();
    this->getMap=make_shared<std::unordered_map<std::string,std::shared_ptr<Get>>>();
    this->setMap=make_shared<std::unordered_map<std::string,std::shared_ptr<Set>>>();
    this->cppTagMap=make_shared<std::unordered_map<std::string,std::shared_ptr<CppTag>>>();

    this->eventGroupMap=make_shared<std::unordered_map<std::string,std::shared_ptr<EventGroupInfomation []>>>();
    this->notifiedMap=make_shared<std::unordered_map<std::string,std::shared_ptr<Notified>>>();
    this->argumentMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<Argument[]>>>();
    this->notifiedListMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<Notified[]>>>();
    this->requiredServiceInstaceInformationMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<RequiredServiceInstaceInformation[]>>>();
    this->providedServiceInstaceInformationMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<ProvidedServiceInstaceInformation[]>>>();

}

int LibArxml::findRequiredServiceInstaceNames(std::shared_ptr<std::vector<std::string>>requiredServiceInstaceNames)
{
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<RequiredServiceInstace >>> requiredServiceInstaceMap=this->getRequiredServiceInstaceMap();
    for(auto it=requiredServiceInstaceMap->begin();it!=requiredServiceInstaceMap->end();it++)
    {
        requiredServiceInstaceNames->push_back(it->second->shortName);
    }
    return 0;
}

int LibArxml::findProvidedServiceInstaceNames(std::shared_ptr<std::vector<std::string >>providedServiceInstaceNames)
{
    std::shared_ptr<std::unordered_map <std::string,std::shared_ptr< ProvidedServiceInstace >>> providedServiceInstaceMap=this->getProvidedServiceInstaceMap();
    for(auto it=providedServiceInstaceMap->begin();it!=providedServiceInstaceMap->end();it++)
    {
        providedServiceInstaceNames->push_back(it->second->shortName);
    }
    return 0;
}

std::shared_ptr<ServiceInterface> LibArxml::interfaceDeploymentToserviceInterface(std::string shortName)
{
     std::shared_ptr<ServiceInterface> serviceInterface=nullptr;
     std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterfaceDeployment>>> serviceInterfaceDeploymentMap=this->getServiceInterfaceDeploymentMap();
     auto it=serviceInterfaceDeploymentMap->find(shortName);
     if(it!=serviceInterfaceDeploymentMap->end())
     {
         serviceInterface= it->second->methodDeployment->at(0)->serviceInterface;
     }
     return serviceInterface;
}

std::shared_ptr<ServiceInterfaceDeployment> LibArxml::serviceInterfaceToInterfaceDeployment(std::string shortName)
{
     std::shared_ptr<ServiceInterface> serviceInterface;
     std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterfaceDeployment>>> serviceInterfaceDeploymentMap=this->getServiceInterfaceDeploymentMap();
     for(auto it =serviceInterfaceDeploymentMap->begin();it!=serviceInterfaceDeploymentMap->end();it++)
     {
         std::shared_ptr<ServiceInterfaceDeployment> serviceInterfaceDeployment=it->second;
         if(serviceInterfaceDeployment->fieldDeployment!=nullptr && serviceInterfaceDeployment->fieldDeployment->size()!=0)
         {//使用fieldDeployment第一个标是因为Field始终指向interface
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
     return nullptr;
}

int LibArxml::makeInterfaceInformation(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> interfaceInformationMap)
{
    std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterface>>> serviceInterface= this->getServiceInterfaceMap();
    for(auto it=serviceInterface->begin();it!=serviceInterface->end();it++)
    {
       std::shared_ptr<std::vector<std::shared_ptr<FieldInfo>>> field=std::make_shared<std::vector<std::shared_ptr<FieldInfo>>>();
       std::shared_ptr<std::vector<std::shared_ptr<MethodInfo>>> method=std::make_shared<std::vector<std::shared_ptr<MethodInfo>>>();
       std::shared_ptr<std::vector<std::shared_ptr<RequiredServiceInstaceInfo>>>requiredServiceInstace=std::make_shared<std::vector<std::shared_ptr<RequiredServiceInstaceInfo>>>();
       //std::shared_ptr<ProvidedServiceInstace> providedServiceInstace=make_shared<ProvidedServiceInstace>();
       std::shared_ptr<std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>>>providedServiceInstace=std::make_shared<std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>>>();
       //Endpoint *endpoint=new Endpoint();
       std::shared_ptr<InterfaceInformation> interfaceInformation=std::make_shared<InterfaceInformation>();
       interfaceInformation->field=field;
       interfaceInformation->method=method;
       interfaceInformation->requiredServiceInstaceInfo=requiredServiceInstace;
       interfaceInformation->providedServiceInstaceInfo=providedServiceInstace;
       std::shared_ptr<ServiceInterface> interface=it->second;
       //shortName
       interfaceInformation->shortName=interface->shortName;

       //field
       std::shared_ptr<std::vector<std::shared_ptr<InterfaceField>>> interfaceField=interface->interfaceField;
       std::string key=interface->shortName;
       std::shared_ptr<ServiceInterfaceDeployment> serviceInterfaceDeployment;
       serviceInterfaceDeployment=this->serviceInterfaceToInterfaceDeployment(key);
       std::shared_ptr<std::vector<std::shared_ptr<FieldDeployment>>>fieldDeployment=serviceInterfaceDeployment->fieldDeployment;
       //id和版本信息
       interfaceInformation->serviceInterfaceId=serviceInterfaceDeployment->serviceInterfaceId;
       interfaceInformation->interfaceMinorVersion=serviceInterfaceDeployment->minorVersion;
       interfaceInformation->interfaceMajorversion=serviceInterfaceDeployment->majorversion;

       for(int i=0;i<interfaceField->size();i++)
       {
          std::shared_ptr<FieldInfo> field=std::make_shared<FieldInfo>();
          field->shortName=interfaceField->at(i)->shortName;             
          //field->Cpp = interfaceField->at(i)->shortName.c_str();
          std::string fieldName=interfaceField->at(i)->shortName;
          std::shared_ptr<Cpp> cp=std::make_shared<Cpp>();
          getCppStruct(fieldName.c_str(),cp);
          field->Cpp=cp;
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

       std::string shortName;
       std::uint8_t methodId;
       std::string transportProtocol;
       std::shared_ptr<std::vector<std::shared_ptr<ArgumentDataPrototype>>>argumentDataPrototype;
       std::string fireAndForget;
      //method
      std::shared_ptr<std::vector<std::shared_ptr<InterfaceMethod>>> interfaceMethod=interface->interfaceMethod;
      std::shared_ptr<std::vector<std::shared_ptr<MethodDeployment>>>methodDeployment=serviceInterfaceDeployment->methodDeployment;
      if(interfaceMethod!=nullptr)
      {
          for(int i=0;i<interfaceMethod->size();i++)
          {

              std::shared_ptr<MethodInfo> method =std::make_shared <MethodInfo>();
              method->shortName=interfaceMethod->at(i)->shortName;
              method->methodId=methodDeployment->at(i)->methodId;
              method->transportProtocol=methodDeployment->at(i)->transportProtocol;
              //method->interfaceMethod=interfaceMethod->at(i);
              std::shared_ptr<std::vector<std::shared_ptr<ArgumentData>>> argumentDatas=std::make_shared<std::vector<std::shared_ptr<ArgumentData>>>();
              std::shared_ptr<std::vector<std::shared_ptr<ArgumentDataPrototype>>>argumentDataPrototype=interfaceMethod->at(i)->argumentDataPrototype;           
              if(argumentDataPrototype!=nullptr)
              {
                  for(int i=0;i<argumentDataPrototype->size();i++)
                  {
                      std::shared_ptr<ArgumentData>argumentData=std::make_shared<ArgumentData>();
                      argumentData->shortName=argumentDataPrototype->at(i)->shortName;
                      argumentData->direction=argumentDataPrototype->at(i)->direction;
                      std::shared_ptr<Cpp> cpp=std::make_shared<Cpp>();
                      std::shared_ptr<CppImplementationDataType> cppImplementationDataType=argumentDataPrototype->at(i)->cppImplementationDataType;
                      this->makeCppStruct(cpp,cppImplementationDataType);
                      argumentData->cpp=cpp;
                      argumentDatas->push_back(argumentData);
                  }
              }

              //argumentData->shortName=interfaceMethod->at(i)->argumentDataPrototype->shortName;
              method->ArgumentData= argumentDatas;
              method->fireAndForget=interfaceMethod->at(i)->fireAndForget;
              interfaceInformation->method->push_back(method);
          }
      }
      //eventgroup
      if(serviceInterfaceDeployment->eventGroup!=nullptr)
      {
          interfaceInformation->eventGroup=serviceInterfaceDeployment->eventGroup;
      }
      //RequiredServiceInstace
      std::string key2=serviceInterfaceDeployment->shortName;
      std::string instanceShortName;
      std::shared_ptr<std::vector<std::string>> serviceInstanceNames=serviceInterfaceDeployment->serviceInstanceNames;
      for(int i=0;i<serviceInstanceNames->size();i++)
      {
          std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<RequiredServiceInstace >>>requiredServiceInstaceMap=this->getRequiredServiceInstaceMap();
          std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ProvidedServiceInstace >>>providedServiceInstaceMap=this->getProvidedServiceInstaceMap();
          if(requiredServiceInstaceMap!=nullptr)
          {
              auto it3=requiredServiceInstaceMap->find(serviceInstanceNames->at(i));
              if(it3!=requiredServiceInstaceMap->end())
              {
                  instanceShortName=it3->second->shortName;
                  std::shared_ptr<RequiredServiceInstaceInfo> requiredServiceInstaceInfo= std::make_shared<RequiredServiceInstaceInfo>();
                  std::shared_ptr<ServiceDiscocery> sd=this->serviceInstanceNameToSd(instanceShortName);
                  requiredServiceInstaceInfo->sd=sd;
                  requiredServiceInstaceInfo->shortName=it3->second->shortName;
                  requiredServiceInstaceInfo->config=it3->second->config;
                  requiredServiceInstaceInfo->requiredMinorVersion=it3->second->requiredMinorVersion;
                  requiredServiceInstaceInfo->requiredServiceInstanceId=it3->second->requiredServiceInstanceId;
                  requiredServiceInstaceInfo->protocol=it3->second->protocol;
                  requiredServiceInstaceInfo->port=it3->second->port;
                  requiredServiceInstaceInfo->shortName=it3->second->shortName;
                  requiredServiceInstaceInfo->unicastEndpoint=serviceInstanceNameToEndpint(instanceShortName);
                  interfaceInformation->requiredServiceInstaceInfo->push_back(requiredServiceInstaceInfo);
                  //interfaceInformation->serviceInstaceType=RequiredServiceInstace_Type;
                  this->requiredServiceInstaceInfoMap->insert(std::make_pair(instanceShortName,requiredServiceInstaceInfo));

              }
          }
          if(providedServiceInstaceMap!=nullptr)
          {
              auto it4=providedServiceInstaceMap->find(serviceInstanceNames->at(i));
              if(it4!=providedServiceInstaceMap->end())
              {
                  instanceShortName=it4->second->shortName;
                  std::shared_ptr<ProvidedServiceInstaceInfo> providedServiceInstaceInfo=std::make_shared<ProvidedServiceInstaceInfo>();
                  std::shared_ptr<ServiceDiscocery> sd=this->serviceInstanceNameToSd(instanceShortName);
                  providedServiceInstaceInfo->sd=sd;
                  providedServiceInstaceInfo->shortName=it4->second->shortName;
                  providedServiceInstaceInfo->config=it4->second->config;
                  //providedServiceInstaceInfo->rerequiredMinorVersion=it4->second
                  providedServiceInstaceInfo->serviceInstanceId=it4->second->serviceInstanceId;
                  providedServiceInstaceInfo->protocol=it4->second->protocol;
                  providedServiceInstaceInfo->port=it4->second->port;
                  providedServiceInstaceInfo->shortName=it4->second->shortName;
                  providedServiceInstaceInfo->unicastEndpoint=serviceInstanceNameToEndpint(instanceShortName);
                  interfaceInformation->providedServiceInstaceInfo->push_back(providedServiceInstaceInfo);
                  this->providedServiceInstaceInfoMap->insert(std::make_pair(instanceShortName,providedServiceInstaceInfo));
              }

          }

      }

      //transformationPropSet
      for(auto it=this->getTransformationPropSet()->begin();it!=this->getTransformationPropSet()->end();it++)
      {
          interfaceInformation->transformationPropSet=it->second;
      }

      interfaceInformationMap->insert(std::make_pair(interfaceInformation->shortName,interfaceInformation));
     // this->requiredServiceInstaceInfoMap->insert(std::make_pair(interfaceInformation->requiredServiceInstaceInfo,interfaceInformation->requiredServiceInstaceInfo));
    //  this->providedServiceInstaceInfoMap->insert(std::make_pair(interfaceInformation->shortName,interfaceInformation->providedServiceInstaceInfo));


   }
     return 0;
}

std::shared_ptr<Endpoint> LibArxml::serviceInstanceNameToEndpint(std::string serviceInstanceName)
{
    std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>> mapping =this->getmapping();
    int n=0;
    std::shared_ptr<Endpoint> endpoint=nullptr;
    for(auto it=mapping->begin();it!=mapping->end();++it)
    {

        if(it->second->requiredServiceInstace!=nullptr && it->second->requiredServiceInstace->shortName==serviceInstanceName)
        {
            if(it->second->ethernetCommunicationConnector!=nullptr)
            {
                 endpoint= it->second->ethernetCommunicationConnector->endpoint;
            }


        }
       // std::cout<<"endpoint3: "<<it->second->providedServiceInstace->shortName<<std::endl;
        if(it->second->providedServiceInstace!= nullptr && it->second->providedServiceInstace->shortName==serviceInstanceName)
        {
            if(it->second->ethernetCommunicationConnector!=nullptr)
            {
                endpoint= it->second->ethernetCommunicationConnector->endpoint;
            }

        }
    }
    //std::cout<<"mapping2"<<std::endl;
    return endpoint;
}

std::shared_ptr<ServiceDiscocery> LibArxml::serviceInstanceNameToSd(std::string serviceInstanceName)
 {

     std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>> mapping =this->getmapping();
     //std::cout<<"mapping: "<<mapping->size()<<std::endl;
     int n=0;
     std::shared_ptr<ServiceDiscocery> sd=nullptr;
     for(auto it=mapping->begin();it!=mapping->end();++it)
     {

         if(it->second->requiredServiceInstace!=nullptr && it->second->requiredServiceInstace->shortName==serviceInstanceName)
         {

             sd= it->second->serviceDiscocery;
         }

         if(it->second->providedServiceInstace!= nullptr && it->second->providedServiceInstace->shortName==serviceInstanceName)
         {
             sd= it->second->serviceDiscocery;

         }
     }
     return sd;
 }

std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceInformation>>> LibArxml:: getInterfaceInformation()
{
    return this->interfaceInformationMap;
}

std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInfo>>> LibArxml::getProvidedServiceInstaceInfoMap()
{
    return this->providedServiceInstaceInfoMap;
}

std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInfo>>> LibArxml::getRequiredServiceInstaceInfoMap()
{
    return this->requiredServiceInstaceInfoMap;
}

int LibArxml::getAllServiceInterfaceNames(std::shared_ptr<std::vector<std::string>> allServiceInterfaceNames)
{
    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterface>>> ser=this->getServiceInterfaceMap();
    for(auto it =ser->begin();it!=ser->end();it++)
    {
        allServiceInterfaceNames->push_back(it->second->shortName);
    }
    return 0;
}

std::shared_ptr<InterfaceInformation> LibArxml::getInterfaceInformationByName(std::string name)
{
    std::shared_ptr<InterfaceInformation> info=nullptr;
    auto it = this->interfaceInformationMap->find(name);
    if (it != this->interfaceInformationMap->end())
    {
        info= it->second;
    }
    return info;
}

int LibArxml::makeCppStruct(std::shared_ptr<Cpp> cpp,std::shared_ptr<CppImplementationDataType> cppImplementationDataType )
{

    cpp->arraySize=cppImplementationDataType->arraySize;
    cpp->vectorMaxSize=cppImplementationDataType->vectorMaxSize;
    /// @date: 2025.04.25 change by mahg
    /// @brief:mahg修改
    // cpp->shortName=cppImplementationDataType->shortName.c_str();
    cpp->shortName=cppImplementationDataType->shortName;
    //此处默认 <SW-DATA-DEF-PROPS>标签下面只有一个<SW-DATA-DEF-PROPS-VARIANTS>标签

    if(cppImplementationDataType->swDataDefPropsConditional!=nullptr &&cppImplementationDataType->swDataDefPropsConditional->size()>0)
    {
       cpp->dataConstrs=cppImplementationDataType->swDataDefPropsConditional->at(0)->dataConstrs;
       cpp->computhed=cppImplementationDataType->swDataDefPropsConditional->at(0)->compuMethod;
       if(cpp->dataConstrs!=nullptr)
       {            
               std::shared_ptr<DataConstrs>  dataConstrs=cpp->dataConstrs;
               cpp->currntValue=dataConstrs->lowerLimit;
       }
    }else
    {
        cpp->dataConstrs=nullptr;
        cpp->computhed=nullptr;
    }
    if(cppImplementationDataType!=nullptr)
    {
        std::unordered_map<std::string,FieldCategory> ca;
        ca.insert(std::make_pair("TYPE_REFERENCE",TYPE_REFERENCE));
        ca.insert(std::make_pair("VECTOR",VECTOR));
        ca.insert(std::make_pair("STRUCTURE",STRUCTURE));
        ca.insert(std::make_pair("VALUE",VALUE));
        ca.insert(std::make_pair("ARRAY",ARRAY));
        ca.insert(std::make_pair("STRING",STRING));
        ca.insert(std::make_pair("NONE",NONE));
        std::string cate=cppImplementationDataType->category;
        auto it=ca.find(cate);
        if(it!=ca.end())
        {
            cpp->categry=it->second;
        }else
        {
            cpp->categry=NONE;
        }
    }
    if(cppImplementationDataType->dataType!=nullptr)
    {
        std::unordered_map<std::string,Type> ty;
        ty.insert(std::make_pair("bool",bool_type));
        ty.insert(std::make_pair("uint8_t",uint8_t_type));
        ty.insert(std::make_pair("int8_t",int8_t_type));
        ty.insert(std::make_pair("uint16_t",uint16_t_type));
        ty.insert(std::make_pair("int16_t",int16_t_type));
        ty.insert(std::make_pair("uint32_t",uint32_t_type));
        ty.insert(std::make_pair("int32_t",int32_t_type));
        ty.insert(std::make_pair("uint64_t",uint64_t_type));
        ty.insert(std::make_pair("int64_t",int64_t_type));
        ty.insert(std::make_pair("float",float_type));
        ty.insert(std::make_pair("double",double_type));
        ty.insert(std::make_pair("string",string_type));
       // ty.insert(std::make_pair("none_type",none_type));
        std::string type=cppImplementationDataType->dataType->shortName;
        auto it=ty.find(type);
        if(it!=ty.end())
        {
            cpp->type=it->second;
        }else
        {
            cpp->type=none_type;
        }
    }
    if(cppImplementationDataType->cppTemplateArgument!=nullptr )
    {
        /// @date: 2025.04.25 change by mahg
        /// @brief:结构体中取消temArgument，所有子元素存储在
        // if(cpp->temArgument ==nullptr)
        // {
        //     std::shared_ptr<std::vector<std::shared_ptr<Cpp>>>temArgument =std::make_shared<std::vector<std::shared_ptr<Cpp>>>();
        //     cpp->temArgument=temArgument;
        // }
       for(int i=0;i<cppImplementationDataType->cppTemplateArgument->size();i++)
       {
           std::shared_ptr<Cpp> cpp2= std::make_shared<Cpp>();
           // std::shared_ptr<std::vector<std::shared_ptr<Cpp>>>temArgument =std::make_shared<std::vector<std::shared_ptr<Cpp>>>();
           // cpp2->temArgument=temArgument;
           makeCppStruct(cpp2,cppImplementationDataType->cppTemplateArgument->at(i));
           /// @date: 2025.04.25 change by mahg
           /// @brief:修改
           // cpp->temArgument->push_back(cpp2);
           cpp->elementTemplate=cpp2;
       }
       if(cpp->categry == ARRAY && cpp->elementTemplate != nullptr)
       {
           for(int i = 0; i < cpp->arraySize; i++)
           {
               auto templateCpp = std::shared_ptr<Cpp>(new Cpp(*cpp->elementTemplate));
               cpp->subElements->push_back(templateCpp);
           }
       }
    }
    if(cppImplementationDataType->cppImplementationDataTypeElement!=nullptr )
    {
        /// @date: 2025.04.25 change by mahg
        /// @brief:修改
        // if(cpp->subElement ==nullptr)
        // {
        //     std::shared_ptr<std::vector<std::shared_ptr<SubElement>>>subElement =std::make_shared<std::vector<std::shared_ptr<SubElement>>>();
        //     cpp->subElement=subElement;
        // }
       // std::shared_ptr<std::vector<std::shared_ptr<SubElement>>>subElement =std::make_shared<std::vector<std::shared_ptr<SubElement>>>();
       for(int i=0;i<cppImplementationDataType->cppImplementationDataTypeElement->size();i++)
       {
            /// @date: 2025.04.25 change by mahg
            /// @brief:修改
           // std::shared_ptr<SubElement> subElement= std::make_shared<SubElement>();
           std::shared_ptr<Cpp> subcpp = std::make_shared<Cpp>();
           makeCppStruct(subcpp,cppImplementationDataType->cppImplementationDataTypeElement->at(i)->cppImplementationDataType);
           // subElement->shortName=cppImplementationDataType->cppImplementationDataTypeElement->at(i)->shortName;
           // subElement->subCpp=subcpp;
           subcpp->structEleName = cppImplementationDataType->cppImplementationDataTypeElement->at(i)->shortName;
           cpp->subElements->push_back(subcpp);
       }
    }
    return 0;
}

int LibArxml::getCppStruct(const wb_int8_t * fieldName,std::shared_ptr<Cpp> cpp)
{
    //std::shared_ptr<FieldSturct> field = std::make_shared<FieldSturct>();
    //从map中找到interfaceField
    //this->serviceInterfaceDeploymentMap();

    std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<InterfaceField>>> interfaceFieldMap=this->getInterfaceFieldMap();

    auto it=interfaceFieldMap->find(fieldName);
    if(it!=interfaceFieldMap->end())
    {
        std::shared_ptr<InterfaceField> interfaceField=it->second;
        std::shared_ptr<CppImplementationDataType> cppImplementationDataType=interfaceField->cppImplementationDataType;
        if(cppImplementationDataType!=nullptr)
        {
            makeCppStruct(cpp, cppImplementationDataType);
        }
    }else
    {
        return 2;
    }
  return 0;

}

int LibArxml::makefieldMap()
{
    for (auto it = this->interfaceInformationMap->begin(); it != this->interfaceInformationMap->end(); ++it) {
            std::cout << "Key: " << it->first << ", Value: " << it->second << std::endl;
            std::shared_ptr<std::vector<std::shared_ptr<FieldInfo>>> fieldInfo=it->second->field;
            std::shared_ptr<std::vector<std::shared_ptr<Field>>> field=std::make_shared<std::vector<std::shared_ptr<Field>>>();
            for(int i=0;i<fieldInfo->size();i++)
            {
                std::shared_ptr<Field> f=std::make_shared<Field>();
                std::shared_ptr<Get> get=std::make_shared<Get>();
                f->getting=get.get();

                std::shared_ptr<Set> set=std::make_shared<Set>();
                f->setting=set.get();

                std::shared_ptr<Notified> notified=std::make_shared<Notified>();
                f->notifier=notified.get();

                f->shortName=const_cast<char*>(fieldInfo->at(i)->shortName.c_str());
                f->getting->transportProtocol=const_cast<char*>(fieldInfo->at(i)->getting->transportProtocol.c_str());
                f->getting->methodId=fieldInfo->at(i)->getting->methodId;

                f->setting->transportProtocol=const_cast<char*>(fieldInfo->at(i)->setting->transportProtocol.c_str());
                f->setting->methodId=fieldInfo->at(i)->setting->methodId;

                f->notifier->transportProtocol=const_cast<char*>(fieldInfo->at(i)->notifier->transportProtocol.c_str());
                f->notifier->eventId=fieldInfo->at(i)->notifier->eventId;//transportProtocol
                f->notifier->transportProtocol=const_cast<char*>(fieldInfo->at(i)->notifier->transportProtocol.c_str());

                field->push_back(f);
            }
           // this->fieldMap->insert(std::make_pair(it->first,field));
        }
    return 0;
}


std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Field []>>> LibArxml::GetFieldMap()
{
    return  this->fieldMap;
}
std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Get>>> LibArxml::getGetMap()
{
    return this->getMap;
}
std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Set>>> LibArxml::getSetMap()
{
    return this->setMap;
}
std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Notified>>> LibArxml::getNotifiedMap()
{
    return this->notifiedMap;
}
std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<Method []>>> LibArxml::getMethodMap()
{
    return  this->methodMap;
}
std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<EventGroupInfomation []>>> LibArxml::getEventGroupMap()
{
    return  this->eventGroupMap;
}
std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<CppTag>>>LibArxml:: getCppTagMap()
{
    return  this->cppTagMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Argument[]>>>LibArxml:: getArgumentMap()
{
    return this->argumentMap;
}
 std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Notified[]>>>LibArxml:: getNotifiedListMap()
 {
     return this->notifiedListMap;
 }
 std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstaceInformation []>>> LibArxml::GetProvidedServiceInstaceInformation()
 {
     return  this->providedServiceInstaceInformationMap;
 }
 std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstaceInformation []>>> LibArxml::GetRuiredServiceInstaceInformationMap()
 {
     return this->requiredServiceInstaceInformationMap;
 }
