#include "arxmlparse.h"
//#include "ArxmlParse.h"
#include <string>
#include <vector>
#include <sstream>
#include <libxml/xpathInternals.h>

void ArxmlParse::setInterfaceFieldMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<InterfaceField>>> interfaceFieldMap)
{
    this->interfaceFieldMap=interfaceFieldMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<InterfaceField>>> ArxmlParse::getInterfaceFieldMap()
{
    return this->interfaceFieldMap;
}
void ArxmlParse::setInterfaceMethodArgumentMap(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ArgumentDataPrototype>>> interfaceMethodArgumentMap)
{
    this->interfaceMethodArgumentMap=interfaceMethodArgumentMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ArgumentDataPrototype>>> ArxmlParse::getInterfaceMethodArgumentMap()
{
    return interfaceMethodArgumentMap;
}
std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<DataConstrs>>> ArxmlParse::getDataConstrsMap()
{
    return this->dataConstrsMap=dataConstrsMap;
}
void ArxmlParse::setDataConstrsMap(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<DataConstrs>>> dataConstrsMap)
{
    this->dataConstrsMap=dataConstrsMap;
}
 std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CompuMethod>>> ArxmlParse::getCompuMethodMap()
{
    return this->compuMethodMap;
}
//void setCompuMethodMap(std::unordered_map<std::string, CompuMethod> *CompuMethodMap);
void ArxmlParse::setCompuMethodMap( std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CompuMethod>>> compuMethodMap)
{
    this->compuMethodMap=compuMethodMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> ArxmlParse::getCppImplementationDataTypeMap()
{
    return this->cppImplementationDataTypeMap;
}
void ArxmlParse::setCppImplementationDataTypeMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataType)
{
    this->cppImplementationDataTypeMap=cppImplementationDataType;
}
std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<ServiceInterface>>> ArxmlParse::getServiceInterfaceMap()
{
    return this->serviceInterfaceMap;
}
void ArxmlParse::setServiceInterfaceMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterface>>>serviceInterfaceMap)
{
    this->serviceInterfaceMap=serviceInterfaceMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterfaceDeployment>>> ArxmlParse::getServiceInterfaceDeploymentMap()
{
    return this->serviceInterfaceDeploymentMap;
}
void ArxmlParse::setServiceInterfaceDeploymentMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterfaceDeployment>>>serviceInterfaceDeploymentMap)
{
    this->serviceInterfaceDeploymentMap=serviceInterfaceDeploymentMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ClientConfig>>> ArxmlParse::getClientfigMap()
{
    return this->clientfigMap;
}
void ArxmlParse::setClientfigMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ClientConfig>>>clientfigMap )
{
    this->clientfigMap=clientfigMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServerConfig>>> ArxmlParse::getServerfigMap()
{
    return this->serverfigMap;
}
void ArxmlParse::setServerfigMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServerConfig>>> serverfigMap)
{
    this->serverfigMap=serverfigMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<MachineDesign>>> ArxmlParse::getMachineMap()
{
    return this->machineMap;
}
void ArxmlParse::setMachineMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<MachineDesign>>> machineMap)
{
    this->machineMap=machineMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Endpoint>>> ArxmlParse::getEndpointMap()
{
    return this->endpointMap;
}
void ArxmlParse::setEndpointMap(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Endpoint>>> endpointMap)
{
    this->endpointMap=endpointMap;
}
std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<RequiredServiceInstace >>> ArxmlParse::getRequiredServiceInstaceMap()
{
    return this->requiredServiceInstaceMap;
}
void ArxmlParse::setRequiredServiceInstaceMap(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstace>>>requiredServiceInstaceMap)
{
    this->requiredServiceInstaceMap=requiredServiceInstaceMap;
}
std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ProvidedServiceInstace >>> ArxmlParse::getProvidedServiceInstaceMap()
{
    return this->providedServiceInstaceMap;
}
void ArxmlParse::setProvidedServiceInstaceMap(std::shared_ptr<std::unordered_map <std::string,std::shared_ptr<ProvidedServiceInstace >>> providedServiceInstaceMap)
{
    this->providedServiceInstaceMap=providedServiceInstaceMap;
}
std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<EthernetCommunicationConnector>>> ArxmlParse::getEthernetCommunicationConnectorMap()
{
    return ethernetCommunicationConnectorMap;
}
void ArxmlParse::setEthernetCommunicationConnectorMap(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<EthernetCommunicationConnector>>> ethernetCommunicationConnectorMap)
{
    this->ethernetCommunicationConnectorMap=ethernetCommunicationConnectorMap;
}
std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>> ArxmlParse::getmapping()
{
    //std::cout<<"6666666666666666666666666666666666"<<std::endl;
    return this->mapping;
}
//std::unordered_map <std::string, ServiceInstanceToMachineMappings*>* mapping ;
void ArxmlParse::setMapping(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>> mapping)
{
    this->mapping=mapping;
}
std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<TransformationPropSet>>>ArxmlParse::getTransformationPropSet()
{
    return this->transformationPropSet;
}
void ArxmlParse::setTransformationPropSet (std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<TransformationPropSet>>>)
{
    this->transformationPropSet=transformationPropSet;
}

ArxmlParse::ArxmlParse(const char* filePath )
{
    //创建DOC
    //const char* filePath = "C:/Users/wangjian/Desktop/arxml/12.arxml";
    std::cout<<"filePath: "<<filePath<<std::endl;

    xmlDoc* doc = xmlReadFile(filePath, nullptr, 0);
    if (doc == nullptr) {
        std::cerr << "Failed to parse XML file." << std::endl;
        xmlCleanupParser();
    }
    this->doc = doc;

    // 创建XPath上下文
    xmlXPathContextPtr xpathCtx = xmlXPathNewContext(this->doc);
    if (xpathCtx == nullptr) {
        std::cerr << "Failed to create XPath context." << std::endl;
        xmlFreeDoc(doc);
    }
    this->xpathCtx = xpathCtx;
    xmlNodePtr root = xmlDocGetRootElement(doc);
    //获取命名空间
    std::string xmlns =getFileXmlns(root);

    // 注册命名空间
    if (xmlXPathRegisterNs(this->xpathCtx, (const xmlChar*)"ns", (const xmlChar*)xmlns.c_str()) != 0) {

        fprintf(stderr, "命名空间注册失败\n");
        xmlXPathFreeContext(xpathCtx);
        xmlFreeDoc(doc);
        xmlCleanupParser();
        //  return 1;
    }

    this->interfaceFieldMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<InterfaceField>>>();
    this->interfaceMethodArgumentMap=std::make_shared<std::unordered_map<std::string,std::shared_ptr<ArgumentDataPrototype>>>();
    this->dataConstrsMap=std::make_shared<std::unordered_map <std::string, std::shared_ptr<DataConstrs>>>();
    this->compuMethodMap= std::make_shared<std::unordered_map<std::string, std::shared_ptr<CompuMethod>>>();
    this->cppImplementationDataTypeMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>>();
    this->serviceInterfaceMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<ServiceInterface>>>();
    this->serviceInterfaceDeploymentMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<ServiceInterfaceDeployment>>>();
    this->clientfigMap=std::make_shared<std::unordered_map<std::string,std::shared_ptr<ClientConfig>>>();
    this->serverfigMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<ServerConfig>>>();
    this->machineMap=std::make_shared<std::unordered_map<std::string,std::shared_ptr<MachineDesign>>>();
    this->endpointMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<Endpoint>>>();
    this->requiredServiceInstaceMap=std::make_shared<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstace>>>();
    this->providedServiceInstaceMap=std::make_shared<std::unordered_map<std::string,std::shared_ptr<ProvidedServiceInstace>>>();
    this->ethernetCommunicationConnectorMap=std::make_shared<std::unordered_map<std::string, std::shared_ptr<EthernetCommunicationConnector>>>();
    this->mapping=std::make_shared<std::unordered_map<std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>>();
    this->transformationPropSet=std::make_shared<std::unordered_map<std::string, std::shared_ptr<TransformationPropSet>>>();
    this->notifierMap=std::make_shared<std::unordered_map <std::string, std::shared_ptr<Notifier>>>();

}

ArxmlParse::~ArxmlParse()
{

    // 释放文档资源
      xmlFreeDoc(this->doc);
      // 清理 libxml2
      xmlCleanupParser();

//    for(auto it=this->interfaceFieldMap->begin();it!=this->interfaceFieldMap->end();++it)
//    {
//        delete it->second;
//    }
//    this->interfaceFieldMap->clear();

//    for(auto it=this->interfaceMethodArgumentMap->begin();it!=this->interfaceMethodArgumentMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->interfaceMethodArgumentMap->clear();

//    for(auto it=this->dataConstrsMap->begin();it!=this->dataConstrsMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->dataConstrsMap->clear();

//    for(auto it=this->compuMethodMap->begin();it!=this->compuMethodMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->compuMethodMap->clear();

//    for(auto it=this->cppImplementationDataTypeMap->begin();it!=this->cppImplementationDataTypeMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->cppImplementationDataTypeMap->clear();

//    for(auto it=this->serviceInterfaceMap->begin();it!=this->serviceInterfaceMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->serviceInterfaceMap->clear();

//    for(auto it=this->serviceInterfaceDeploymentMap->begin();it!=this->serviceInterfaceDeploymentMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->serviceInterfaceDeploymentMap->clear();

//    for(auto it=this->clientfigMap->begin();it!=this->clientfigMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->clientfigMap->clear();

//    for(auto it=this->serverfigMap->begin();it!=this->serverfigMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->serverfigMap->clear();

//    for(auto it=this->machineMap->begin();it!=this->machineMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->machineMap->clear();
//    for(auto it=this->endpointMap->begin();it!=this->endpointMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->endpointMap->clear();

//    for(auto it=this->requiredServiceInstaceMap->begin();it!=this->requiredServiceInstaceMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->requiredServiceInstaceMap->clear();

//    for(auto it=this->providedServiceInstaceMap->begin();it!=this->providedServiceInstaceMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->providedServiceInstaceMap->clear();
//    for(auto it=this->ethernetCommunicationConnectorMap->begin();it!=this->ethernetCommunicationConnectorMap->end();it++)
//    {
//        delete it->second;
//    }
//    this->ethernetCommunicationConnectorMap->clear();

}
//init函数解析所有标签
int ArxmlParse::init()
{

    this->parseCompuMethod(this->compuMethodMap);

    this->parseDataConstrs(this->dataConstrsMap);
    this->parseCppImplementationDataTypes(this->cppImplementationDataTypeMap);

    this->parseServiceInterface(this->serviceInterfaceMap);
    this->parseServiceInterfaceDeployment(this->serviceInterfaceDeploymentMap);

    this->parseClientConfig(this->clientfigMap);
    this->parseServerConfig(this->serverfigMap);

    this->parseRequiredServiceInstace(this->requiredServiceInstaceMap);
    this->parseProvidedServiceInstace(this->providedServiceInstaceMap);
    this->parseNetworkEndpoint(this->endpointMap);
    this->parseMachineDesign(this->machineMap);
    this->parseServiceInstanceToMachineMappings(this->mapping);
    this->parseTransformationPropSet(this->transformationPropSet);

    return 0;
}
//字符串分割函数
std::vector<std::string> ArxmlParse::splitString(std::string str, std::string delimiter)
{
    std::vector<std::string> tokens;
    size_t start = 0;
    size_t end = str.find(delimiter);
    while (end != std::string::npos) {
        tokens.push_back(str.substr(start, end - start));
        start = end + 1;
        end = str.find(delimiter, start);
    }
    tokens.push_back(str.substr(start));
    return tokens;
}

int ArxmlParse::computhedTextTable(xmlNode* xnode, std::shared_ptr<TextTable> textTable)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlAttr* attr;
    xmlChar* attrName;
    CompuScale compuScale;
    xpathObj = xmlXPathEvalExpression((const xmlChar*)".//ns:COMPU-SCALE", this->xpathCtx);
    if (xpathObj == nullptr || xpathObj->nodesetval->nodeNr == 0)
    {
        return 0;
    }
    nodes = xpathObj->nodesetval;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        this->xpathCtx->node = node;
        if (node->type == XML_ELEMENT_NODE)
        {
           // // std::cout << "attr:   " << attrName << std::endl;
            //LOWER-LIMIT
            xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:LOWER-LIMIT", this->xpathCtx);
            if (xpathObj2 == nullptr || xpathObj2->nodesetval->nodeNr == 0)
            {
                continue;
            }
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            if (node2->type == XML_ELEMENT_NODE)
            {
                //获取标签属性
                attr = node2->properties;
                attrName = xmlGetProp(node2, attr->name);
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    compuScale.text = (const char*)content;
                    compuScale.LowerLimit.value=std::stod((const char*)content);
                    if ((const char*)attrName == "CLOSED")
                    {
                        compuScale.LowerLimit.type = CLOSED;
                    }
                    else
                    {
                        compuScale.LowerLimit.type = OPENED;
                    }
                }
            }
            //UPPER-LIMIT
            xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:UPPER-LIMIT", this->xpathCtx);
            if (xpathObj2 == nullptr || xpathObj2->nodesetval->nodeNr == 0)
            {
                continue;
            }
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            if (node2->type == XML_ELEMENT_NODE)
            {
                //获取标签属性
                attr = node2->properties;
                attrName = xmlGetProp(node2, attr->name);
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    compuScale.text = (const char*)content;
                    compuScale.UpperLimit.value = std::stod((const char*)content);
                    if ((const char*)attrName == "CLOSED")
                    {
                        compuScale.UpperLimit.type = CLOSED;
                    }
                    else
                    {
                        compuScale.UpperLimit.type = OPENED;
                    }
                }
            }
            //VT
            xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:VT", this->xpathCtx);
            if (xpathObj2 != nullptr || xpathObj2->nodesetval->nodeNr != 0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node2->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        compuScale.text = (const char*)content;
                        //// std::cout << "text11111111111111111111: " << compuScale.text << std::endl;
                    }
                }
            }
        }
        textTable->compuScales.push_back(compuScale);
    }
    return 0;
}

int ArxmlParse::parseClientConfig(std::shared_ptr<std::unordered_map < std::string, std::shared_ptr<ClientConfig>>>clientConfig)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    const char* shortName;
    const char* sXpathExpr = "//ns:SOMEIP-SD-CLIENT-SERVICE-INSTANCE-CONFIG";
    std::string xpathExpr = sXpathExpr;
    // 执行XPath查询
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        std::cerr << "Failed to evaluate XPath expression." << std::endl;
        return 1;
    }
    // 获取查询结果的节点集
    nodes = xpathObj->nodesetval;
    std::string shortNameXpathExpr = "ns:SHORT-NAME";
    std::string delayMaxNameXpathExpr = ".//ns:INITIAL-DELAY-MAX-VALUE";
    std::string delayMinNameXpathExpr = ".//ns:INITIAL-DELAY-MIN-VALUE";
    std::string repetitionBaseDelayShortNameXpathExpr = ".//ns:INITIAL-REPETITIONS-BASE-DELAY";
    std::string repetitionsMaxShortNameXpathExpr =  ".//ns:INITIAL-REPETITIONS-MAX";
    std::string timrToLiveShortNameXpathExpr = ".//ns:SERVICE-FIND-TIME-TO-LIVE";
    if (nodes != nullptr)
    {
        for (int i = 0; i < nodes->nodeNr; ++i)
        {
            node = nodes->nodeTab[i];
            this->xpathCtx->node = node;
            if (node->type == XML_ELEMENT_NODE)
            {
                ClientConfig* clientfig = new ClientConfig();
                //SHORTNAME
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)shortNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        // std::cout << "content: " << content << std::endl;
                        shortName = (const char *)content;
                       // xmlFree(content);
                    }
                }
                xmlXPathFreeObject(xpathObj2);


                //INITIAL-DELAY-MAX-VALUE
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)delayMaxNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        clientfig->initalDelayMaxValue = std::stoi((char*)content);
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //INITIAL-DELAY-MIN-VALUE
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)delayMinNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        // std::cout << "delayMinNamenodes: " << static_cast<uint8_t>(*content) << std::endl;
                        clientfig->initalDelayMinValue = std::stoi((char*)content);
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //INITIAL-REPETITIONS-BASE-DELAY
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)repetitionBaseDelayShortNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                xmlNode* node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        // std::cout << "repetitionBaseDelayShortNameXpathExpr: " << static_cast<uint16_t>(*content) << std::endl;
                        clientfig->initialRepetitionsBaseDelay = std::stoi((char*)content);
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //INITIAL-REPETITIONS-MAX
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)repetitionsMaxShortNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        // std::cout << "repetitionsMaxShortNameXpathExpr: " << static_cast<uint8_t>(*content) << std::endl;
                        clientfig->initialRepetitionMax = std::stoi((char*)content);
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //SERVICE-FIND-TIME-TO-LIVE
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)timrToLiveShortNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        // std::cout << "repetitionsMaxShortNameXpathExpr: " << static_cast<uint16_t>(*content) << std::endl;
                        clientfig->serviceFindTimeToLive = std::stoi((char*)content);
                    }
                }
                xmlXPathFreeObject(xpathObj2);
                clientConfig->insert(std::make_pair(shortName, clientfig));
                //delete(clientfig);
            }
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::parseServerConfig(std::shared_ptr<std::unordered_map < std::string, std::shared_ptr<ServerConfig>>> serverConfig)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    const char* shortName;
    const char* sXpathExpr = "//ns:SOMEIP-SD-SERVER-SERVICE-INSTANCE-CONFIG";
    std::string xpathExpr = sXpathExpr;
    // 执行XPath查询
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        std::cerr << "Failed to evaluate XPath expression." << std::endl;
        return 1;
    }
    // 获取查询结果的节点集
    nodes = xpathObj->nodesetval;
    std::string shortNameXpathExpr = "ns:SHORT-NAME";
    std::string delayMaxNameXpathExpr = ".//ns:INITIAL-DELAY-MAX-VALUE";
    std::string delayMinNameXpathExpr = ".//ns:INITIAL-DELAY-MIN-VALUE";
    std::string repetitionBaseDelayShortNameXpathExpr = ".//ns:INITIAL-REPETITIONS-BASE-DELAY";
    std::string repetitionsMaxShortNameXpathExpr = ".//ns:INITIAL-REPETITIONS-MAX";
    std::string offerCyclicDelay =".//ns:OFFER-CYCLIC-DELAY";
    std::string requestResponseDelayMax =".//ns:MAX-VALUE";
    std::string requestResponseDelayMin = ".//ns:MIN-VALUE";
    std::string timrToLiveShortNameXpathExpr = ".//ns:SERVICE-OFFER-TIME-TO-LIVE";
    if (nodes != nullptr)
    {
        for (int i = 0; i < nodes->nodeNr; ++i)
        {
            node = nodes->nodeTab[i];
            this->xpathCtx->node = node;
            if (node->type == XML_ELEMENT_NODE)
            {
                ServerConfig* servercig = new ServerConfig();
                //SHORTNAME
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)shortNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        shortName = (const char*)content;
                        // std::cout << "shortName: " << content << std::endl;
                    }
                }

                //INITIAL-DELAY-MAX-VALUE
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)delayMaxNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        servercig->initalDelayMaxValue = std::stoi((char*)content);
                        // std::cout << "INITIAL-DELAY-MAX-VALUE: " << content << std::endl;
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //INITIAL-DELAY-MIN-VALUE
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)delayMinNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        servercig->initalDelayMinValue = std::stoi((char*)content);
                        // std::cout << "INITIAL-DELAY-MIN-VALUE: " << content << std::endl;
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //INITIAL-REPETITIONS-BASE-DELAY
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)repetitionBaseDelayShortNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                xmlNode* node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        servercig->initialRepetitionsBaseDelay = std::stoi((char*)content);
                        // std::cout << "INITIAL-REPETITIONS-BASE-DELAY: " << content << std::endl;
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //INITIAL-REPETITIONS-MAX
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)repetitionsMaxShortNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        servercig->initialRepetitionMax = std::stoi((char*)content);
                        // std::cout << "INITIAL-REPETITIONS-MAX: " << content << std::endl;
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //OFFER-CYCLIC-DELAY
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)offerCyclicDelay.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        servercig->offerCyclicDelay = std::stoi((char*)content);
                        // std::cout << "OFFER-CYCLIC-DELAY: " << content << std::endl;
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //MAX-VALUE
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)requestResponseDelayMax.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        servercig->requestResponseDelayMax = std::stoi((char*)content);
                        // std::cout << "MAX-VALUE: " << content << std::endl;
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //MIN-VALUE
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)requestResponseDelayMin.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        servercig->requestResponseDelayMin = std::stoi((char*)content);
                        // std::cout << "MIN-VALUE: " << content << std::endl;
                    }
                }
                xmlXPathFreeObject(xpathObj2);

                //SERVICE-FIND-TIME-TO-LIVE
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)timrToLiveShortNameXpathExpr.c_str(), this->xpathCtx);
                if (xpathObj2 == nullptr)
                {
                    return 1;
                }
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        servercig->serviceFindTimeToLive = std::stoi((char*)content);
                        // std::cout << "SERVICE-FIND-TIME-TO-LIVE: " << content << std::endl;
                    }
                }
               // xmlXPathFreeObject(xpathObj2);
                serverConfig->insert(std::make_pair(shortName, servercig));
                //delete(servercig);
            }
        }
    xmlXPathFreeObject(xpathObj);
    }
    return 0;
}

int ArxmlParse::parseDataConstrs(std::shared_ptr<std::unordered_map <std::string, std::shared_ptr<DataConstrs>>> dataConstrs)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    std::string xpathExpr = "//ns:SHORT-NAME[text()='DataConstrs']";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    // std::cout << "sum: " << nodes->nodeNr << std::endl;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        if (node->type == XML_ELEMENT_NODE)
        {
            this->xpathCtx->node = node->next->next;
            xpathObj2 = xmlXPathEvalExpression((const xmlChar *)".//ns:DATA-CONSTR", this->xpathCtx);
            if (xpathObj2 == nullptr)
            {
                return 1;
            }
            nodes2 = xpathObj2->nodesetval;
            for (int i = 0; i < nodes2->nodeNr; i++)
            {
                node2 = nodes2->nodeTab[i];
                this->xpathCtx->node = node2;
                if (node2->type == XML_ELEMENT_NODE)
                {
                    DataConstrs* dataCon = new DataConstrs();
                    //SHORT-NAME
                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
                    if (xpathObj3 == nullptr|| xpathObj3->nodesetval->nodeNr==0)
                    {
                        continue;
                    }
                    nodes3 = xpathObj3->nodesetval;
                    node3 = nodes3->nodeTab[0];
                    if (node3->type == XML_ELEMENT_NODE)
                    {
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                            shortName = (const char*)content;
                        }
                    }
                    xmlXPathFreeObject(xpathObj3);
                    //LOWER-LIMIT
                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)".//ns:LOWER-LIMIT", this->xpathCtx);
                    if (xpathObj3 == nullptr || xpathObj3->nodesetval->nodeNr==0)
                    {
                        continue;
                    }
                    nodes3 = xpathObj3->nodesetval;
                    node3 = nodes3->nodeTab[0];
                    if (node3->type == XML_ELEMENT_NODE)
                    {
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                            dataCon->lowerLimit= std::stod((const char*)content);
                        }
                    }
                    xmlXPathFreeObject(xpathObj3);
                    //UPPER-LIMIT
                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)".//ns:UPPER-LIMIT", this->xpathCtx);
                    if (xpathObj3 == nullptr || xpathObj3->nodesetval->nodeNr == 0)
                    {
                        continue;
                    }
                    nodes3 = xpathObj3->nodesetval;
                    node3 = nodes3->nodeTab[0];
                    if (node3->type == XML_ELEMENT_NODE)
                    {
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                           // // std::cout << "upper: " << content << std::endl;
                            dataCon->upperLimit = std::stod((const char*)content);
                        }
                    }
                    xmlXPathFreeObject(xpathObj3);
                    dataConstrs->insert(std::make_pair(shortName, dataCon));
                }
            }
            xmlXPathFreeObject(xpathObj2);
        }
    }
    xmlXPathFreeObject(xpathObj);
}

int ArxmlParse::parseCompuMethod(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CompuMethod>>>compuMethodMap)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    xmlXPathObject* xpathObj4;
    xmlNodeSet* nodes4;
    xmlNode* node4;
    std::string shortName;
    std::string category;
    std::string xpathExpr = "//ns:SHORT-NAME[text()='CompuMethods']";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr &&  xpathObj->nodesetval ==nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
   // // std::cout << "sum: " << nodes->nodeNr << std::endl;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        if (node->type == XML_ELEMENT_NODE)
        {
            this->xpathCtx->node = node->next->next;
            xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:COMPU-METHOD", this->xpathCtx);
            if (xpathObj2 == nullptr)
            {
                return 1;
            }
            nodes2 = xpathObj2->nodesetval;
            // std::cout << "sum: " << nodes2->nodeNr << std::endl;
            for (int i = 0; i < nodes2->nodeNr; i++)
            {
                node2 = nodes2->nodeTab[i];
                this->xpathCtx->node = node2;
                if (node2->type == XML_ELEMENT_NODE)
                {
                   // DataType dataType;
                    CompuMethod* compu = new CompuMethod();
                    //SHORT-NAME
                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
                    if (xpathObj3 != nullptr || xpathObj3->nodesetval !=nullptr)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        if (node3->type == XML_ELEMENT_NODE)
                        {
                            xmlChar* content = xmlNodeGetContent(node3);
                            if (content)
                            {
                                shortName = (const char*)content;
                            }
                        }
                        xmlXPathFreeObject(xpathObj3);
                    }

                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)".//ns:CATEGORY", this->xpathCtx);
                    if (xpathObj3 != nullptr || xpathObj3->nodesetval !=nullptr)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        if (node3->type == XML_ELEMENT_NODE)
                        {
                            xmlChar* content = xmlNodeGetContent(node3);
                            if (content)
                            {
                                std::string s = (const char*)content;
                                if (s == "TEXTTABLE")
                                {
                                    compu->category = TextTable_Type;
                                    std::shared_ptr<TextTable> textTable = std::make_shared<TextTable>();
                                    compu->table = textTable;
                                    computhedTextTable(node3, textTable);
                                }
                                else if (s == "IDENTICAL")
                                {
                                    compu->category = Identical_Type;
                                }
                                else if(s == "Linear_Type")
                                {
                                    compu->category = Linear_Type;
                                }
                            }
                        }
                    }
                    compuMethodMap->insert(std::make_pair(shortName,compu));
                }
            }
            xmlXPathFreeObject(xpathObj2);
        }
    }
    xmlXPathFreeObject(xpathObj);
}

int ArxmlParse::parseNetworkEndpoint(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<Endpoint>>> endpoint)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    std::string xpathExpr = "//ns:SHORT-NAME[text()='CommunicationClusters']";
    std::string xpathExpr2;
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
 //   // std::cout << "sum: " << nodes->nodeNr << std::endl;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        if (node->type == XML_ELEMENT_NODE)
        {
           this->xpathCtx->node = node->next->next;
           xpathObj2= xmlXPathEvalExpression((xmlChar*)".//ns:NETWORK-ENDPOINT", this->xpathCtx);
           if (xpathObj2 == nullptr)
           {
               return 1;
           }
           nodes2 = xpathObj2->nodesetval;
           //// std::cout << "sum2: " << nodes2->nodeNr << std::endl;
           for (int i = 0; i < nodes2->nodeNr; i++)
           {
               node2=nodes2->nodeTab[i];
               if (node2->type == XML_ELEMENT_NODE)
               {
                   Endpoint* endpt = new Endpoint{" "," "," "," "," ",0};
                   this->xpathCtx->node = node2;
                   for (int i = 0; i <= 5; i++)
                   {
                       switch (i) {
                       case 0:
                           xpathExpr2 = ".//ns:IP-ADDRESS-KEEP-BEHAVIOR";
                           break;
                       case 1:
                           xpathExpr2 = ".//ns:IPV-4-ADDRESS";
                           break;
                       case 2:
                           xpathExpr2 = ".//ns:IPV-4-ADDRESS-SOURCE";
                           break;
                       case 3:
                           xpathExpr2 = ".//ns:NETWORK-MASK";
                           break;
                       case 4:
                           xpathExpr2 = ".//ns:TTL";
                           break;
                       default:
                           xpathExpr2 = ".//ns:SHORT-NAME";
                       }
                       xpathObj3 = xmlXPathEvalExpression((xmlChar*)xpathExpr2.c_str(), this->xpathCtx);
                       if (xpathObj3 == nullptr || xpathObj3->nodesetval->nodeNr==0)
                       {
                          // // std::cout << "exit" << std::endl;
                           continue;
                       }
                       nodes3 = xpathObj3->nodesetval;
                       node3 = nodes3->nodeTab[0];
                       if (node3->type == XML_ELEMENT_NODE)
                       {
                           xmlChar* content = xmlNodeGetContent(node3);
                           //// std::cout << "content: " << content << std::endl;
                           if (content)
                           {
                              // // std::cout << "i："<<i << std::endl;
                               switch (i) {
                               case 0:
                                   endpt->ipAddressKeepBehavior = (const char*)content;
                                   break;
                               case 1:
                                   endpt->address = (const char*)content;
                                   break;
                               case 2:
                                   endpt->source = (const char*)content;
                                   break;
                               case 3:
                                   endpt->networkMask = (const char*)content;
                                   break;
                               case 4:
                                   endpt->ttl = std::stoi((const char*)content);
                                   break;
                               default:
                                   shortName = (const char*)content;
                               }
                           }
                       }
                   }
                    //VLAN
                   this->xpathCtx->node = node2->parent->parent;
                   xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:VLAN-IDENTIFIER", this->xpathCtx);
                   if (xpathObj3 != nullptr&& xpathObj3->nodesetval->nodeNr!=0)
                   {
                       nodes3 = xpathObj3->nodesetval;
                       node3 = nodes3->nodeTab[0];
                       xmlChar* content = xmlNodeGetContent(node3);
                       if (content)
                       {
                           endpt->vlanIdentifier=std::stoi((const char *)content);
                       }
                    }
                   this->xpathCtx->node = node2->parent->parent;
                   xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:VLAN/ns:SHORT-NAME", this->xpathCtx);
                   if (xpathObj3 != nullptr&& xpathObj3->nodesetval->nodeNr!=0)
                   {
                       nodes3 = xpathObj3->nodesetval;
                       node3 = nodes3->nodeTab[0];
                       xmlChar* content = xmlNodeGetContent(node3);
                       if (content)
                       {
                           endpt->vlanName=(const char *)content;
                       }
                    }

                   endpoint->insert(std::make_pair(shortName, endpt));
                   xmlXPathFreeObject(xpathObj3);
               }            
           }
           xmlXPathFreeObject(xpathObj2);
        }
    }
     xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::fieldInterface(xmlNode* xnode, std::shared_ptr<std::vector<std::shared_ptr<InterfaceField>>> interfaceField)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    std::string shortName;
    this->xpathCtx->node = xnode;
    xpathObj = xmlXPathEvalExpression((xmlChar*)".//ns:FIELD", this->xpathCtx);
    if (xpathObj != nullptr && xpathObj->nodesetval->nodeNr!=0)
    {
        nodes = xpathObj->nodesetval;
        for (int i = 0; i < nodes->nodeNr; i++)
        {
            node = nodes->nodeTab[i];
            if (node->type == XML_ELEMENT_NODE)
            {
                std::shared_ptr<InterfaceField> field = std::make_shared<InterfaceField>();
                this->xpathCtx->node = node;
                //SHORT-NAME
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    node2 = nodes2->nodeTab[0];
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        field->shortName = (const char*)content;
                       // field->shortName=
                       // // std::cout << "shortName: " << content << std::endl;
                    }
                    xmlXPathFreeObject(xpathObj2);
                }
                //HAS-GETTER
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:HAS-GETTER", this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    node2 = nodes2->nodeTab[0];
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        std::string s = (const char*)content;
                        if (s == "true")
                        {
                            field->hasGetter = true;
                        } else
                        {
                            field->hasGetter = false;
                        }
                      //  // std::cout << "hasGetter: " << content << std::endl;
                    }
                    xmlXPathFreeObject(xpathObj2);
                }
                //HAS-GETTER
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:HAS-NOTIFIER", this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    node2 = nodes2->nodeTab[0];
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        std::string s = (const char*)content;
                        if (s == "true")
                        {
                            field->hasNotifier = true;
                        }
                        else
                        {
                            field->hasNotifier = false;
                        }
                    }
                    xmlXPathFreeObject(xpathObj2);
                }
                //HAS-GETTER
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:HAS-SETTER", this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    node2 = nodes2->nodeTab[0];
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        std::string s = (const char*)content;
                        if (s == "true")
                        {
                            field->hasSetter = true;
                        }
                        else
                        {
                            field->hasSetter= false;
                        }
                    }
                    xmlXPathFreeObject(xpathObj2);
                }
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:TYPE-TREF", this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    node2 = nodes2->nodeTab[0];
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        std::string ss = std::string((const char*)content);
                        std::vector<std::string> skey = this->splitString(ss, "/");
                        std::string key = skey.back();
                        auto it = this->cppImplementationDataTypeMap->find(key);
                        if (it != this->cppImplementationDataTypeMap->end())
                        {
                            field->cppImplementationDataType= it->second;
                        }
                        else
                        {
                            field->cppImplementationDataType = nullptr;
                        }

                    }
                    xmlXPathFreeObject(xpathObj2);
                }
                interfaceField->push_back(field);
                this->interfaceFieldMap->insert(std::make_pair(field->shortName,field));
             //   this->interfaceFieldMap->insert(std::make_pair(field->shortName, field));
            }
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::methodInterfaceArgument(xmlNode* xnode, std::shared_ptr<std::vector< std::shared_ptr<ArgumentDataPrototype>>> argumentDataPrototype)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    std::string shortName;
    this->xpathCtx->node = xnode;
    xpathObj = xmlXPathEvalExpression((xmlChar*)".//ns:ARGUMENT-DATA-PROTOTYPE", this->xpathCtx);
    if (xpathObj != nullptr && xpathObj->nodesetval->nodeNr != 0)
    {
        nodes = xpathObj->nodesetval;
        for (int i = 0; i < nodes->nodeNr; i++)
        {
            std::shared_ptr<ArgumentDataPrototype> argu = std::make_shared<ArgumentDataPrototype>();
            node = nodes->nodeTab[i];
            this->xpathCtx->node = node;
            //SHORT-NAME
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    argu->shortName = (const char*)content;
                   // // std::cout << "shortName: " << content << std::endl;
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //HAS-GETTER
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:DIRECTION", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    argu->direction = (const char*)content;
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //TYPE-TREF
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:TYPE-TREF", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    std::string ss = std::string((const char*)content);
                    std::vector<std::string> skey = this->splitString(ss, "/");
                    std::string key = skey.back();
                    auto it = this->cppImplementationDataTypeMap->find(key);
                    if (it != this->cppImplementationDataTypeMap->end())
                    {
                        argu->cppImplementationDataType = it->second;
                    }
                    else
                    {
                        argu->cppImplementationDataType = nullptr;
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
            argumentDataPrototype->push_back(argu);
         //   this->interfaceMethodArgumentMap->insert(std::make_pair(argu->shortName, argu));
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::methodInterface(xmlNode* xnode,std::shared_ptr< std::vector<std::shared_ptr<InterfaceMethod>>> interfaceMethod)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    std::string shortName;
    this->xpathCtx->node = xnode;
    xpathObj = xmlXPathEvalExpression((xmlChar*)".//ns:CLIENT-SERVER-OPERATION", this->xpathCtx);
    // std::cout << "argument sum1: " << xpathObj->nodesetval->nodeNr << std::endl;
    if (xpathObj != nullptr && xpathObj->nodesetval->nodeNr != 0)
    {
        nodes = xpathObj->nodesetval;
        for (int i = 0; i < nodes->nodeNr; i++)
        {
            std::shared_ptr<InterfaceMethod> method =std::make_shared<InterfaceMethod>();
            node = nodes->nodeTab[i];
            this->xpathCtx->node = node;
            //SHORT-NAME
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)"./ns:SHORT-NAME", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                  //  // std::cout << "shortName: " << content << std::endl;
                    method->shortName = (const char*)content;
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //ARGUMENT-DATA-PROTOTYPE
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:FIRE-AND-FORGET", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    method->fireAndForget = (const char*)content;
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //ARGUMENTS
            std::shared_ptr<std::vector<std::shared_ptr<ArgumentDataPrototype>>> argument = std::make_shared<std::vector<std::shared_ptr<ArgumentDataPrototype>>>();
            methodInterfaceArgument(node, argument);
            method->argumentDataPrototype = argument;
            interfaceMethod->push_back(method);
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse:: parseServiceInterface(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterface>>> interfaceMap)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    std::string xpathExpr = "//ns:SHORT-NAME[text()='ServiceInterfaces']";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        if (node->type == XML_ELEMENT_NODE)
        {
            this->xpathCtx->node = node->next->next;
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SERVICE-INTERFACE", this->xpathCtx);
            if (xpathObj2 == nullptr)
            {
                return 1;
            }
            nodes2 = xpathObj2->nodesetval;

            for (int i = 0; i < nodes2->nodeNr; i++)
            {
                //std::shared_ptr<std::vector<InterfaceField>> interfaceField;
                //std::shared_ptr<std::vector<InterfaceMethod>> interfaceMethod;

                std::shared_ptr<std::vector<std::shared_ptr<InterfaceField>>> field = std::make_shared<std::vector<std::shared_ptr<InterfaceField>>>();
                std::shared_ptr<std::vector<std::shared_ptr<InterfaceMethod>>> method =std::make_shared<std::vector<std::shared_ptr<InterfaceMethod>>>();
                std::shared_ptr<ServiceInterface> interface = std::make_shared<ServiceInterface>();
                interface->interfaceField=field;
                interface->interfaceMethod=method;
                node2 = nodes2->nodeTab[i];
                this->xpathCtx->node = node2;
                xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
                if (xpathObj3 != nullptr&& xpathObj3->nodesetval->nodeNr!=0)
                {
                    nodes3 = xpathObj3->nodesetval;
                    node3 = nodes3->nodeTab[0];
                    xmlChar* content = xmlNodeGetContent(node3);
                    if (content)
                    {
                        shortName= (const char*)content;
                        interface->shortName = shortName;
                    }
                    xmlXPathFreeObject(xpathObj3);
                }
                this->fieldInterface(node2, interface->interfaceField);
                this->methodInterface(node2, interface->interfaceMethod);
                interfaceMap->insert(std::make_pair(shortName, interface));
            }
            xmlXPathFreeObject(xpathObj2);
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::cppImplementationDataTypeElementTypeStruct(xmlNode *xnode,std::shared_ptr<CppImplementationDataType> cpp, std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataTypeMap)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    this->xpathCtx->node = xnode;
    //SHORT-NAME
    xpathObj = xmlXPathEvalExpression((const xmlChar*)".//ns:CPP-IMPLEMENTATION-DATA-TYPE-ELEMENT", this->xpathCtx);
    if (xpathObj != nullptr || xpathObj->nodesetval->nodeNr != 0)
    {
        nodes = xpathObj->nodesetval;
        for (int i = 0; i < nodes->nodeNr; i++)
        {
            node = nodes->nodeTab[i];
            this->xpathCtx->node = node;
            if (node->type == XML_ELEMENT_NODE)
            {
                //SHORT-NAME
                xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    node2 = nodes2->nodeTab[0];
                    if (node2->type == XML_ELEMENT_NODE)
                    {
                        xmlChar* content = xmlNodeGetContent(node2);
                        if (content)
                        {
                            shortName = (const char*)content;      
                        }
                    }
                    xmlXPathFreeObject(xpathObj2);
                }

                xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:TYPE-REFERENCE-REF", this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    for (int i = 0; i < nodes2->nodeNr; i++)
                    {
                        node2 = nodes2->nodeTab[i];
                        this->xpathCtx->node = node2;
                        if (node2->type == XML_ELEMENT_NODE)
                        {
                            xmlChar* content = xmlNodeGetContent(node2);
                            if (content)
                            {
                                std::string ss = std::string((const char*)content);
                                std::vector<std::string> skey = this->splitString(ss, "/");
                                std::string key = skey.back().c_str();
                                auto it = cppImplementationDataTypeMap->find(key);
                                if (it != cppImplementationDataTypeMap->end())
                                {        
                                    std::shared_ptr<CppImplementationDataTypeElement> cpp2=std::make_shared<CppImplementationDataTypeElement>();
                                    cpp2->shortName=shortName;
                                    cpp2->cppImplementationDataType=it->second;
                                    if (cpp != nullptr)
                                    {
                                        cpp->cppImplementationDataTypeElement->push_back(cpp2);
                                    }
                                }
                                else
                                {
                                    std::string ss = std::string((const char*)content);
                                    std::vector<std::string> skey = this->splitString(ss, "/");
                                    std::string targetText = skey.back().c_str();
                                    std::string xpathExpr = "//ns:*[text()='" + targetText + "']";
                                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)xpathExpr.c_str(), this->xpathCtx);
                                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                                    {
                                        nodes3 = xpathObj3->nodesetval;
                                        node3 = nodes3->nodeTab[0];
                                        node3 = node3->parent;
                                        //std::vector< SwDataDefPropsConditional*>* sw = new std::vector<SwDataDefPropsConditional*>();
                                        //std::vector<CppImplementationDataTypeElement*>* cp = new std::vector< CppImplementationDataTypeElement*>();
                                        //CppImplementationDataType* type = new CppImplementationDataType();
                                        //std::vector<CppImplementationDataType*> *cppTemplateArgument=new std::vector<CppImplementationDataType*>();

                                        std::shared_ptr<std::vector<std::shared_ptr< SwDataDefPropsConditional>>> sw=std::make_shared<std::vector<std::shared_ptr< SwDataDefPropsConditional>>>();
                                        std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataTypeElement>>> cp=std::make_shared<std::vector<std::shared_ptr<CppImplementationDataTypeElement>>>();
                                        std::shared_ptr< CppImplementationDataType> type=std::make_shared<CppImplementationDataType>();
                                        std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataType>>> cppTemplateArgument=std::make_shared<std::vector<std::shared_ptr<CppImplementationDataType>>>();

                                        std::shared_ptr<CppImplementationDataType> cpp2 = std::make_shared<CppImplementationDataType>();
                                        cpp2->swDataDefPropsConditional=sw;
                                        cpp2->cppImplementationDataTypeElement=cp;
                                        cpp2->dataType=type;
                                        cpp2->cppTemplateArgument=cppTemplateArgument;
                                        stdCppImplementationDataTypeElementType(node3, cpp2, cppImplementationDataTypeMap);
                                        std::shared_ptr<CppImplementationDataTypeElement> cpp3 =std::make_shared<CppImplementationDataTypeElement>();
                                        cpp3->shortName=shortName;
                                        cpp3->cppImplementationDataType=cpp2;
                                        if (cpp != nullptr)
                                        {
                                           cpp->cppImplementationDataTypeElement->push_back(cpp3);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::cppImplementationCppTemplateArgument(xmlNode *xnode,std::shared_ptr<CppImplementationDataType> cpp, std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataTypeMap)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    this->xpathCtx->node = xnode;
    //SHORT-NAME
    xpathObj = xmlXPathEvalExpression((const xmlChar*)".//ns:CPP-TEMPLATE-ARGUMENT", this->xpathCtx);
    if (xpathObj != nullptr || xpathObj->nodesetval->nodeNr != 0)
    {
        nodes = xpathObj->nodesetval;
        for (int i = 0; i < nodes->nodeNr; i++)
        {
            node = nodes->nodeTab[i];
            this->xpathCtx->node = node;
            if (node->type == XML_ELEMENT_NODE)
            {
                xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:TEMPLATE-TYPE-REF", this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    for (int i = 0; i < nodes2->nodeNr; i++)
                    {
                        node2 = nodes2->nodeTab[i];
                        this->xpathCtx->node = node2;
                        if (node2->type == XML_ELEMENT_NODE)
                        {
                            xmlChar* content = xmlNodeGetContent(node2);
                            if (content)
                            {
                                std::string ss = std::string((const char*)content);
                                std::vector<std::string> skey = this->splitString(ss, "/");
                                std::string key = skey.back().c_str();
                                auto it = cppImplementationDataTypeMap->find(key);
                                if (it != cppImplementationDataTypeMap->end())
                                {
                                     //如果该节点已经解析
                                    //std::vector<CppImplementationDataType*> *cppTemplateArgument;
                                    //CppImplementationDataTypeElement* cpp2 = new CppImplementationDataTypeElement{ shortName,it->second };
                                    std::shared_ptr<CppImplementationDataType> cppImplementationDataType=it->second;
                                    if (cpp != nullptr)
                                    {
                                        cpp->cppTemplateArgument->push_back(cppImplementationDataType);
                                    }
                                }
                                else
                                {
                                    //节点没有解析，定位到对应的节点并解析该节点
                                    std::string ss = std::string((const char*)content);
                                    std::vector<std::string> skey = this->splitString(ss, "/");
                                    std::string targetText = skey.back().c_str();
                                    std::string xpathExpr = "//ns:*[text()='" + targetText + "']";
                                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)xpathExpr.c_str(), this->xpathCtx);
                                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                                    {
                                        nodes3 = xpathObj3->nodesetval;
                                        node3 = nodes3->nodeTab[0];
                                        node3 = node3->parent;
                                        std::shared_ptr<std::vector<std::shared_ptr< SwDataDefPropsConditional>>> sw=std::make_shared<std::vector<std::shared_ptr< SwDataDefPropsConditional>>>();
                                        std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataTypeElement>>> cp=std::make_shared<std::vector<std::shared_ptr<CppImplementationDataTypeElement>>>();
                                        std::shared_ptr< CppImplementationDataType> type=std::make_shared<CppImplementationDataType>();
                                        std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataType>>> cppTemplateArgument=std::make_shared<std::vector<std::shared_ptr<CppImplementationDataType>>>();

                                        std::shared_ptr<CppImplementationDataType> cpp2 = std::make_shared<CppImplementationDataType>();
                                        cpp2->swDataDefPropsConditional=sw;
                                        cpp2->cppImplementationDataTypeElement=cp;
                                        cpp2->dataType=type;
                                        cpp2->cppTemplateArgument=cppTemplateArgument;
                                        //递归解析该节点
                                        stdCppImplementationDataTypeElementType(node3, cpp2, cppImplementationDataTypeMap);
                                        if (cpp != nullptr)
                                        {
                                           cpp->cppTemplateArgument->push_back(cpp2);
                                        }

                                    }
                                }
                            }
                        }
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::stdCppImplementationDataType(xmlNode *xnode,std::shared_ptr<CppImplementationDataType> cpp, std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataTypeMap)
{
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    this->xpathCtx->node = xnode;
    xpathObj2 = xmlXPathEvalExpression((const xmlChar*)"./ns:TYPE-REFERENCE-REF", this->xpathCtx);
    if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
    {
        nodes2 = xpathObj2->nodesetval;
        for (int i = 0; i < nodes2->nodeNr; i++)
        {
            node2 = nodes2->nodeTab[i];
            this->xpathCtx->node = node2;
            if (node2->type == XML_ELEMENT_NODE)
            {
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    std::string ss = std::string((const char*)content);
                    std::vector<std::string> skey = this->splitString(ss, "/");
                    std::string key = skey.back().c_str();
                    auto it = cppImplementationDataTypeMap->find(key);
                    if (it != cppImplementationDataTypeMap->end())
                    {
                         //如果该节点已经解析
                        std::shared_ptr<CppImplementationDataType> cppImplementationDataType=it->second;
                        cpp->dataType=cppImplementationDataType;
                    }
                    else
                    {
                        //节点没有解析，定位到对应的节点并解析该节点
                        std::string ss = std::string((const char*)content);
                        std::vector<std::string> skey = this->splitString(ss, "/");
                        std::string targetText = skey.back().c_str();
                        std::string xpathExpr = "//ns:*[text()='" + targetText + "']";
                        xpathObj3 = xmlXPathEvalExpression((const xmlChar*)xpathExpr.c_str(), this->xpathCtx);
                        if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                        {
                            nodes3 = xpathObj3->nodesetval;
                            node3 = nodes3->nodeTab[0];
                            node3 = node3->parent;
                            std::shared_ptr<std::vector<std::shared_ptr< SwDataDefPropsConditional>>> sw=std::make_shared<std::vector<std::shared_ptr< SwDataDefPropsConditional>>>();
                            std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataTypeElement>>> cp=std::make_shared<std::vector<std::shared_ptr<CppImplementationDataTypeElement>>>();
                            std::shared_ptr< CppImplementationDataType> type=std::make_shared<CppImplementationDataType>();
                            std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataType>>> cppTemplateArgument=std::make_shared<std::vector<std::shared_ptr<CppImplementationDataType>>>();

                            std::shared_ptr<CppImplementationDataType> cpp2 = std::make_shared<CppImplementationDataType>();
                            cpp2->swDataDefPropsConditional=sw;
                            cpp2->cppImplementationDataTypeElement=cp;
                            //cpp2->CppImplementationDataType=type;
                            cpp2->dataType=type;
                            cpp2->cppTemplateArgument=cppTemplateArgument;
                            //递归解析该节点
                            stdCppImplementationDataTypeElementType(node3, cpp2, cppImplementationDataTypeMap);
                            cpp->dataType=cpp2;
                         }
                        xmlXPathFreeObject(xpathObj3);
                    }
                }
            }
         }
     } else
     {
        cpp->dataType=nullptr;
     }
     xmlXPathFreeObject(xpathObj2);
     return 0;
}

int ArxmlParse::stdCppImplementationDataTypeElementType(xmlNode* node, std::shared_ptr<CppImplementationDataType> cpp,  std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> cppImplementationDataType)
{
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    std::string category;
//    std::vector< SwDataDefPropsConditional*>* sw = new std::vector<SwDataDefPropsConditional*>();
//    std::vector<CppImplementationDataTypeElement*>* cp = new std::vector< CppImplementationDataTypeElement*>();
//    CppImplementationDataType* type = new CppImplementationDataType();
//    std::vector<CppImplementationDataType*>* cppTemplateArgument=new std::vector<CppImplementationDataType*>();

    std::shared_ptr<std::vector<std::shared_ptr< SwDataDefPropsConditional>>> sw=std::make_shared<std::vector<std::shared_ptr< SwDataDefPropsConditional>>>();
    std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataTypeElement>>> cp=std::make_shared<std::vector<std::shared_ptr<CppImplementationDataTypeElement>>>();
    std::shared_ptr< CppImplementationDataType> type=std::make_shared<CppImplementationDataType>();
    std::shared_ptr<std::vector<std::shared_ptr<CppImplementationDataType>>> cppTemplateArgument=std::make_shared<std::vector<std::shared_ptr<CppImplementationDataType>>>();

    if (cpp == nullptr)
    {
        cpp = make_shared<CppImplementationDataType>();
        cpp->swDataDefPropsConditional=sw;
        cpp->cppImplementationDataTypeElement=cp;
        cpp->dataType=type;
        cpp->cppTemplateArgument=cppTemplateArgument;
    }
    this->xpathCtx->node = node;
    //SHORT-NAME
    xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
    if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
    {
        nodes2 = xpathObj2->nodesetval;
        node2 = nodes2->nodeTab[0];
        if (node2->type == XML_ELEMENT_NODE)
        {
            xmlChar* content = xmlNodeGetContent(node2);
            if (content)
            {
               shortName = (const char*)content;
               cpp->shortName = shortName;
               auto it = cppImplementationDataType->find(shortName);
               if (it != cppImplementationDataType->end())
               {
                   return 0;
               }
            }
        }
        xmlXPathFreeObject(xpathObj2);
    }


    //CATEGORY
    xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:CATEGORY", this->xpathCtx);
    if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
    {
        nodes2 = xpathObj2->nodesetval;
        node2 = nodes2->nodeTab[0];
        if (node2->type == XML_ELEMENT_NODE)
        {
            xmlChar* content = xmlNodeGetContent(node2);
            if (content)
            {

                category = (const char*)content;
                std::cout<<"category"<<category<<std::endl;
                cpp->category = category;
                if(category=="VECTOR")
                 {
                    xmlNode* node22=node2;
                    this->xpathCtx->node=node22->next->next;
                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)".//ns:SD", this->xpathCtx);
                    std::cout<<"size: "<<xpathObj3->nodesetval->nodeNr<<std::endl;
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        for (int i = 0; i < nodes3->nodeNr; i++)
                        {
                            node3 = nodes3->nodeTab[i];
                            if(node3->type==XML_ELEMENT_NODE)
                            {
                                //获取标签属性
                                xmlAttr* attr;
                                xmlChar* attrName;
                                attr = node3->properties;
                                attrName = xmlGetProp(node3, attr->name);
                                xmlChar* content = xmlNodeGetContent(node3);
                                if (content)
                                {
                                  std::string n=(const char*)attrName;
                                  if (n == "MaxSize")
                                  {
                                     cpp->vectorMaxSize=std::stoi((const char *)content);
                                  }
                                }

                            }
                        }
                    }
                }
                else if(category=="ARRAY")
                {
                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)".//ns:ARRAY-SIZE", this->xpathCtx);
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        if (node3->type == XML_ELEMENT_NODE)
                        {
                            xmlChar* content = xmlNodeGetContent(node3);
                            if (content)
                            {
                                cpp->arraySize=std::stoi((const char *)content);
                            }
                        }
                    }
                }
                else if(category=="STRING")
                {
                    xmlNode* node22=node2;
                    this->xpathCtx->node=node22->next->next;
                    xpathObj3 = xmlXPathEvalExpression((const xmlChar*)".//ns:SD", this->xpathCtx);
                    std::cout<<"size: "<<xpathObj3->nodesetval->nodeNr<<std::endl;
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        for (int i = 0; i < nodes3->nodeNr; i++)
                        {
                            node3 = nodes3->nodeTab[i];
                            if(node3->type==XML_ELEMENT_NODE)
                            {
                                //获取标签属性
                                xmlAttr* attr;
                                xmlChar* attrName;
                                attr = node3->properties;
                                attrName = xmlGetProp(node3, attr->name);
                                xmlChar* content = xmlNodeGetContent(node3);
                                if (content)
                                {
                                  std::string n=(const char*)attrName;
                                  if (n == "MaxSize")
                                  {
                                      cpp->stringSize=std::stoi((const char *)content);

                                  }
                                }

                            }
                        }
                    }
                }
            }
        }
        xmlXPathFreeObject(xpathObj2);
    }
    //SW-DATA-DEF-PROPS-CONDITIONAL
    this->xpathCtx->node = node;
    xpathObj2 = xmlXPathEvalExpression((const xmlChar*)".//ns:SW-DATA-DEF-PROPS-CONDITIONAL", this->xpathCtx);
    if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
    {
        nodes2 = xpathObj2->nodesetval;
        node2 = nodes2->nodeTab[0];       
        if (node2->type == XML_ELEMENT_NODE)
        {
            xmlChar* content = xmlNodeGetContent(node2);
            if(content)
            {
                std::string con=std::string((const char *)content);
                if(con.length()>0)
                {
                     cppImplementationDataTypeElementTypeReference(cpp);
                }
            }
        }
    }
    xmlXPathFreeObject(xpathObj2);
    cppImplementationDataTypeElementTypeStruct(node,cpp, cppImplementationDataType);
    cppImplementationCppTemplateArgument(node,cpp,cppImplementationDataType);
    stdCppImplementationDataType(node,cpp,cppImplementationDataType);
    cppImplementationDataType->insert(std::make_pair(shortName, cpp));
    return 0;
}

int ArxmlParse::cppImplementationDataTypeElementTypeReference(std::shared_ptr<CppImplementationDataType> cpp)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    //DataConstrs* constrs = nullptr;
    std::shared_ptr<DataConstrs> constrs=std::make_shared<DataConstrs>();
    //CompuMethod* computhed = nullptr;
    std::shared_ptr<CompuMethod> computhed=std::make_shared<CompuMethod>();
    std::shared_ptr<SwDataDefPropsConditional> sw =std::make_shared<SwDataDefPropsConditional>();

    //DataConstrs
    xpathObj = xmlXPathEvalExpression((const xmlChar*)".//ns:DATA-CONSTR-REF", this->xpathCtx);
    if (xpathObj != nullptr && xpathObj->nodesetval->nodeNr != 0)
    {
        nodes = xpathObj->nodesetval;
        node = nodes->nodeTab[0];
        if (node->type == XML_ELEMENT_NODE)
        {
            xmlChar* content = xmlNodeGetContent(node);
            if (content)
            {
                std::string ss = std::string((const char*)content);
                std::vector<std::string> skey = this->splitString(ss, "/");
                const char* key = skey.back().c_str();
                try {
                    constrs = this->dataConstrsMap->at(key);
                }
                catch (const std::out_of_range& e) {
                    std::cerr << "Error: " << e.what() << std::endl;
                }
            }
        }
        xmlXPathFreeObject(xpathObj);
    }

    //COMPUTHED
    xpathObj = xmlXPathEvalExpression((const xmlChar*)".//ns:COMPU-METHOD-REF", this->xpathCtx);
    if (xpathObj != nullptr && xpathObj->nodesetval->nodeNr != 0)
    {
        nodes = xpathObj->nodesetval;
        node = nodes->nodeTab[0];
        if (node->type == XML_ELEMENT_NODE)
        {
            xmlChar* content = xmlNodeGetContent(node);
            if (content)
            {
                std::string ss = std::string((const char*)content);
                std::vector<std::string> skey = this->splitString(ss, "/");
                std::string key = skey.back();
                // 使用 at() 方法访问元素
                try {
                    computhed = this->compuMethodMap->at(key);
                }
                catch (const std::out_of_range& e) {
                    std::cerr << "Error: " << e.what() << std::endl;
                }
            }
        }
        xmlXPathFreeObject(xpathObj);
    }
    sw->dataConstrs = constrs;
    sw->compuMethod = computhed;
    cpp->swDataDefPropsConditional->push_back(sw);
    return 0;
}

int ArxmlParse::parseCppImplementationDataTypes(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<CppImplementationDataType>>> CppImplementationDataTypeMap)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    const char* shortName;
    xmlXPathContext* xpathCtx;
    std::string xpathExpr = "//ns:SHORT-NAME[text()='CppImplementationDataTypes']";
    //std::string xpathExpr2;
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        if (node->type == XML_ELEMENT_NODE)
        {
            this->xpathCtx->node = node->next->next;         
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:STD-CPP-IMPLEMENTATION-DATA-TYPE", this->xpathCtx);
            if (xpathObj2 == nullptr)
            {
                return 1;
            }
            nodes2 = xpathObj2->nodesetval;
            for (int j = 0; j < nodes2->nodeNr; j++)
            {
                node2 = nodes2->nodeTab[j];
                if (node->type == XML_ELEMENT_NODE)
                {
                     stdCppImplementationDataTypeElementType(node2,nullptr, CppImplementationDataTypeMap);
                }
            }
            xmlXPathFreeObject(xpathObj2);
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::fieldDeployment(xmlNode* xnode,std::shared_ptr<std::vector<std::shared_ptr<FieldDeployment>>> feilsDeployment)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    const char* shortName;
    xmlXPathContext* xpathCtx;
    std::string xpathExpr = ".//ns:SOMEIP-FIELD-DEPLOYMENT";
    this->xpathCtx->node = xnode;
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 0;
    }
    nodes = xpathObj->nodesetval;
  //  // std::cout << "sum: " << nodes->nodeNr << std::endl;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        std::shared_ptr<Getting> getting = std::make_shared<Getting>();
        std::shared_ptr<Setting> setting = std::make_shared< Setting>();
        std::shared_ptr<Notifier> notifier = std::make_shared< Notifier>();
        shared_ptr<FieldDeployment> feils = std::make_shared<FieldDeployment>();

        //FIELD-REF
        node = nodes->nodeTab[i];
        this->xpathCtx->node = node;
        if (node->type == XML_ELEMENT_NODE)
        {
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:FIELD-REF", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    std::string ss = std::string((const char*)content);
                    std::vector<std::string> skey = this->splitString(ss, "/");                  
                    std::string key2 = skey[skey.size() - 2];                   
                    auto it = this->serviceInterfaceMap->find(key2);
                    if (it != this->serviceInterfaceMap->end())
                    {
                        feils->serviceInterface = it->second;                   
                    }
                    else
                    {
                       feils->serviceInterface=nullptr;
                    }
                 }
              xmlXPathFreeObject(xpathObj2);
            }
        }

        //GET
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:GET/ns:METHOD-ID", this->xpathCtx);
        //// std::cout << "sum--------: "<<xpathObj2->nodesetval->nodeNr << std::endl;
        if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if(content)
            {
                 getting->methodId = std::stoi((const char*)content);
            }
           xmlXPathFreeObject(xpathObj2);
        }
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:GET/ns:TRANSPORT-PROTOCOL", this->xpathCtx);
       // // std::cout << "sum--------: " << xpathObj2->nodesetval->nodeNr << std::endl;
        if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            std::string protocol = (const char*)content;
            if(content)
            {
                 getting->transportProtocol = protocol;
            }

           xmlXPathFreeObject(xpathObj2);
        }

        //SET
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SET/ns:METHOD-ID", this->xpathCtx);
        if (xpathObj2 != nullptr && xpathObj2->nodesetval!=nullptr)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if(content)
            {
                 setting->methodId = std::stoi((const char*)content);
            }
            xmlXPathFreeObject(xpathObj2);
        }

        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SET/ns:TRANSPORT-PROTOCOL", this->xpathCtx);
        if (xpathObj2 != nullptr && xpathObj2->nodesetval!=nullptr)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if(content)
            {
                std::string protocol = (const char*)content;
                setting->transportProtocol = protocol;
            }

            xmlXPathFreeObject(xpathObj2);
        }

        //NOTIFIER
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:NOTIFIER/ns:SHORT-NAME", this->xpathCtx);
        if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if(content)
            {
                  notifier->shortName =(const char*)content;
            }
            xmlXPathFreeObject(xpathObj2);
        }
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:NOTIFIER/ns:EVENT-ID", this->xpathCtx);
        //// std::cout << "sum--------: " << xpathObj2->nodesetval->nodeNr << std::endl;
        if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if(content)
            {
                  notifier->eventId =std::stoi((const char*)content);
            }
            xmlXPathFreeObject(xpathObj2);
        }
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:NOTIFIER/ns:TRANSPORT-PROTOCOL", this->xpathCtx);
       // // std::cout << "sum--------: " << xpathObj2->nodesetval->nodeNr << std::endl;
        if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if(content)
            {
                  std::string protocol = (const char*)content;
                  notifier->transportProtocol = protocol;
            }
        }
        feils->getting = getting;
        feils->setting = setting;
        feils->notifier = notifier;
        this->notifierMap->insert(std::make_pair(notifier->shortName,notifier));
        feilsDeployment->push_back(feils);
    }
   xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::methodDeployment(xmlNode* xnode, std::shared_ptr<std::vector<std::shared_ptr<MethodDeployment>>> methodDeployment)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    const char* shortName;
    xmlXPathContext* xpathCtx;
    std::string xpathExpr = ".//ns:SOMEIP-METHOD-DEPLOYMENT";
    this->xpathCtx->node = xnode;
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        std::shared_ptr<MethodDeployment> method = std::make_shared< MethodDeployment>();

        //FIELD-REF
        node = nodes->nodeTab[i];
        this->xpathCtx->node = node;
        if (node->type == XML_ELEMENT_NODE)
        {
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:METHOD-REF", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
               // for (int j = 0; j < nodes2->nodeNr; j++)
                if(content)
                {
                    std::string ss = std::string((const char*)content);
                    std::vector<std::string> skey = this->splitString(ss, "/");
                    //std::string key = skey.back().c_str();
                    std::string key = skey[skey.size() - 2];
                    auto it = this->serviceInterfaceMap->find(key);
                    if (it != this->serviceInterfaceMap->end())
                    {
                        method->serviceInterface = it->second;                   
                    }
                    else
                    {
                        method->serviceInterface = nullptr;                 
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
        }
        //METHOD-ID
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:METHOD-ID", this->xpathCtx);
        if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if (content)
            {
                method->methodId = std::stoi((const char*)content);
            }
            xmlXPathFreeObject(xpathObj2);
        }
        //TRANSPORT-PROTOCOL
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:TRANSPORT-PROTOCOL", this->xpathCtx);
        if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if (content)
            {
                std::string protocol = (const char*)content;
                method->transportProtocol = protocol;
            }
            xmlXPathFreeObject(xpathObj2);
        }
        methodDeployment->push_back(method);
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::eventGroupDeployment(xmlNode* xnode, std::shared_ptr<std::vector<std::shared_ptr<EventGroup>>> event)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    const char* shortName;
    xmlXPathContext* xpathCtx;
    std::string xpathExpr = ".//ns:SOMEIP-EVENT-GROUP";
    this->xpathCtx->node = xnode;
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        std::shared_ptr<std::vector<std::shared_ptr<Notifier>>> notifier=std::make_shared<std::vector<std::shared_ptr<Notifier>>>();
        std::shared_ptr<EventGroup> eventGroup = std::make_shared<EventGroup>();
        eventGroup->notifier=notifier;
        //FIELD-REF
        node = nodes->nodeTab[i];
        this->xpathCtx->node = node;
        if (node->type == XML_ELEMENT_NODE)
        {
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:EVENT-REF", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                // std::cout<<"999999: "<<nodes2->nodeNr<<std::endl;
                for (int j = 0; j < nodes2->nodeNr; j++)
                {
                    node2 = nodes2->nodeTab[i];
                    xmlChar* content = xmlNodeGetContent(node2);
                    if(content)
                    {
                        std::string ss = std::string((const char*)content);
                        std::vector<std::string> skey = this->splitString(ss, "/");
                        std::string key = skey.back().c_str();
                        //std::string key = skey[skey.size() - 2];
                        auto it = this->notifierMap->find(key);
                        if (it != this->notifierMap->end())
                        {
                            eventGroup->notifier->push_back(it->second);
                            // std::cout << "method0000" << std::endl;
                        }
                        else{
                            // std::cout << "method1111" << std::endl;
                        }
                    }

                }
                xmlXPathFreeObject(xpathObj2);
            }
        }
        //METHOD-ID
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:EVENT-GROUP-ID", this->xpathCtx);
        if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if (content)
            {
                eventGroup->eventGroupId = std::stoi((const char*)content);
            }
            xmlXPathFreeObject(xpathObj2);
        }
        //TRANSPORT-PROTOCOL
        xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
        if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2 = xpathObj2->nodesetval;
            node2 = nodes2->nodeTab[0];
            xmlChar* content = xmlNodeGetContent(node2);
            if (content)
            {
                eventGroup->shortName = (const char*)content;

            }
            xmlXPathFreeObject(xpathObj2);
        }
        event->push_back(eventGroup);
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::parseServiceInterfaceDeployment(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInterfaceDeployment>>> interfaceDeploymentMap)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    std::string xpathExpr = "//ns:SHORT-NAME[text()='ServiceInterfaceDeployments']";
    std::string xpathExpr2;
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    // std::cout << "sum: " << nodes->nodeNr << std::endl;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        if (node->type == XML_ELEMENT_NODE)
        {
            this->xpathCtx->node = node->next->next;
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SOMEIP-SERVICE-INTERFACE-DEPLOYMENT", this->xpathCtx);
            if (xpathObj2 != nullptr)
            {
                nodes2 = xpathObj2->nodesetval;
                for (int i = 0; i < nodes2->nodeNr; i++)
                {
                    std::shared_ptr<ServiceInterfaceDeployment> serviceInterfaceDeployment = std::make_shared<ServiceInterfaceDeployment>();
                    std::shared_ptr<std::vector<std::shared_ptr<FieldDeployment>>> fileMap = std::make_shared<std::vector<std::shared_ptr<FieldDeployment>>>();
                    std::shared_ptr<std::vector<std::shared_ptr<MethodDeployment>>> methodMap = std::make_shared<std::vector<std::shared_ptr<MethodDeployment>>>();
                    std::shared_ptr<std::vector<std::shared_ptr<EventGroup>>> eventGroup = std::make_shared<std::vector<std::shared_ptr<EventGroup>>>();
                    node2 = nodes2->nodeTab[i];
                    fieldDeployment(node2, fileMap);
                    methodDeployment(node2, methodMap);
                    eventGroupDeployment(node2,eventGroup);

                    this->xpathCtx->node = node2;
                    //SHORT-NAME
                    xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0 && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                            shortName = (const char*)content;
                        }
                        xmlXPathFreeObject(xpathObj3);
                    }

                    //SERVICE-INTERFACE-ID
                    xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:SERVICE-INTERFACE-ID", this->xpathCtx);
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                            serviceInterfaceDeployment->serviceInterfaceId = std::stoi((const char*)content);
                        }
                        xmlXPathFreeObject(xpathObj3);
                    }

                    //MAJOR-VERSION
                    xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:SERVICE-INTERFACE-VERSION/ns:MAJOR-VERSION", this->xpathCtx);
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                           // // std::cout << "MAJOR-VERSION: " << content << std::endl;
                            serviceInterfaceDeployment->majorversion = std::stoi((const char*)content);
                        }
                        xmlXPathFreeObject(xpathObj3);
                    }
                    //MINOR-VERSION
                    xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:SERVICE-INTERFACE-VERSION/ns:MINOR-VERSION", this->xpathCtx);
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                            serviceInterfaceDeployment->minorVersion = std::stoi((const char*)content);
                        }
                        xmlXPathFreeObject(xpathObj3);
                    }
                    serviceInterfaceDeployment->fieldDeployment = fileMap;
                    serviceInterfaceDeployment->methodDeployment = methodMap;
                    serviceInterfaceDeployment->eventGroup=eventGroup;
                    serviceInterfaceDeployment->shortName=shortName;
                    serviceInterfaceDeployment->serviceInstanceNames=std::make_shared<std::vector<std::string>>();
                    interfaceDeploymentMap->insert(std::make_pair(shortName, serviceInterfaceDeployment));
                }
                xmlXPathFreeObject(xpathObj2);
            }
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::parseRequiredServiceInstace(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr<RequiredServiceInstace>>> serviceInstace)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    std::string shortName;
    xmlXPathContext* xpathCtx;
    std::string xpathExpr = "//ns:REQUIRED-SOMEIP-SERVICE-INSTANCE";
    //this->xpathCtx->node = xnode;
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        RequiredServiceInstace* instance = new RequiredServiceInstace();
        //SHORT-NAME
        node = nodes->nodeTab[i];
        this->xpathCtx->node = node;
        if (node->type == XML_ELEMENT_NODE)
        {
            //SHORT_NAME
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node2->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    //for (int j = 0; j < nodes2->nodeNr; j++)
                    if(content)
                    {
                        shortName = (const char*)content;
                        instance->shortName = shortName;
                    }
                }

                xmlXPathFreeObject(xpathObj2);
            }
            //REQUIRED-MINOR-VERSION
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:REQUIRED-MINOR-VERSION", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node2->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if(content)
                    {
                        instance->requiredMinorVersion =std::stoi((const char*)content);
                    }

                }
                xmlXPathFreeObject(xpathObj2);
            }

            //REQUIRED-SERVICE-INSTANCE-ID
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:REQUIRED-SERVICE-INSTANCE-ID", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node2->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    if(content)
                    {
                        instance->requiredServiceInstanceId = std::stoi((const char*)content);
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //SERVICE-INTERFACE-DEPLOYMENT-REF
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SERVICE-INTERFACE-DEPLOYMENT-REF", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if(node2->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    //for (int j = 0; j < nodes2->nodeNr; j++)
                    if(content)
                    {
                        std::string ss = std::string((const char*)content);
                        std::vector<std::string> skey = this->splitString(ss, "/");
                        std::string key = skey.back().c_str();
                        auto it = this->serviceInterfaceDeploymentMap->find(key);
                        if (it != this->serviceInterfaceDeploymentMap->end())
                        {
                            instance->serviceInterfaceDeployment = it->second;
                            instance->serviceInterfaceDeployment->serviceInstanceNames->push_back(shortName);

                        }
                        else
                        {
                            instance->serviceInterfaceDeployment = nullptr;
                        }
                    }
                    xmlXPathFreeObject(xpathObj2);
                }
            }
            //SD-CLIENT-CONFIG-REF
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SD-CLIENT-CONFIG-REF", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
               if(node2->type == XML_ELEMENT_NODE)
               {
                   xmlChar* content = xmlNodeGetContent(node2);
                  // for (int j = 0; j < nodes2->nodeNr; j++)
                   if(content)
                   {
                     //  // std::cout << "shortName: " << content << std::endl;
                       std::string ss = std::string((const char*)content);
                       std::vector<std::string> skey = this->splitString(ss, "/");
                       std::string key = skey.back().c_str();
                       auto it = this->clientfigMap->find(key);
                       if (it != this->clientfigMap->end())
                       {
                           instance->config = it->second;
                       }
                       else
                       {
                           instance->config = nullptr;
                       }
                   }
               }
                xmlXPathFreeObject(xpathObj2);
            }
        }
        serviceInstace->insert(std::make_pair(shortName, instance));
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::parseProvidedServiceInstace(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ProvidedServiceInstace>>> serviceInstace)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    std::string shortName;
    xmlXPathContext* xpathCtx;
    std::string xpathExpr = "//ns:PROVIDED-SOMEIP-SERVICE-INSTANCE";
    //this->xpathCtx->node = xnode;
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        ProvidedServiceInstace* instance = new ProvidedServiceInstace();
        //SHORT-NAME
        node = nodes->nodeTab[i];
        this->xpathCtx->node = node;
        if (node->type == XML_ELEMENT_NODE)
        {
            //SHORT_NAME
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                //// std::cout << "sum2: " << nodes2->nodeNr << std::endl;
                for (int j = 0; j < nodes2->nodeNr; j++)
                {
                    shortName = (const char*)content;
                    instance->shortName = shortName;
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //SERVICE-INSTANCE-ID
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SERVICE-INSTANCE-ID", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                if (node->type == XML_ELEMENT_NODE)
                {
                    xmlChar* content = xmlNodeGetContent(node2);
                    instance->serviceInstanceId = std::stoi((const char*)content);
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //SERVICE-INTERFACE-DEPLOYMENT-REF
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SERVICE-INTERFACE-DEPLOYMENT-REF", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                //// std::cout << "sum2: " << nodes2->nodeNr << std::endl;
                for (int j = 0; j < nodes2->nodeNr; j++)
                {
                    std::string ss = std::string((const char*)content);
                    std::vector<std::string> skey = this->splitString(ss, "/");
                    std::string key = skey.back().c_str();
                    auto it = this->serviceInterfaceDeploymentMap->find(key);
                    if (it != this->serviceInterfaceDeploymentMap->end())
                    {
                        instance->serviceInterfaceDeployment = it->second;
                    }
                    else
                    {
                        instance->serviceInterfaceDeployment = nullptr;
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //SD-SERVER-CONFIG-REF
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SD-SERVER-CONFIG-REF", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                for (int j = 0; j < nodes2->nodeNr; j++)
                {
                    //  // std::cout << "shortName: " << content << std::endl;
                    std::string ss = std::string((const char*)content);
                    std::vector<std::string> skey = this->splitString(ss, "/");
                    std::string key = skey.back().c_str();
                    auto it = this->serverfigMap->find(key);
                    if (it != this->serverfigMap->end())
                    {
                        instance->config = it->second;
                    }
                    else
                    {
                        instance->config = nullptr;
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
            serviceInstace->insert(std::make_pair(shortName, instance));
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::parseMachineDesign(std::shared_ptr<std::unordered_map<std::string,std::shared_ptr< MachineDesign>>> machineDesignMap)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    std::string xpathExpr = "//ns:MACHINE-DESIGN";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
   // // std::cout << "sum1111111:" << nodes->nodeNr << std::endl;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        this->xpathCtx->node = node;
        if (node->type == XML_ELEMENT_NODE)
        {
            std::shared_ptr<std::vector<std::shared_ptr<EthernetCommunicationConnector>>> e = std::make_shared<std::vector<std::shared_ptr<EthernetCommunicationConnector>>>();
            std::shared_ptr<std::vector<std::shared_ptr<ServiceDiscocery>>> s =std::make_shared<std::vector<std::shared_ptr<ServiceDiscocery>>>();
            std::shared_ptr<MachineDesign> machine=std::make_shared<MachineDesign>();
            machine->ethernetCommunicationConnector=e;
            machine->serviceDiscocery=s;

            //SHORT_NAME
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)"./ns:SHORT-NAME", this->xpathCtx);
            //// std::cout << "sum1111 " << xpathObj2->nodesetval->nodeNr << std::endl;
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    shortName = (const char*)content;
                    machine->shortName = shortName;
                    //// std::cout << "shortName： " << shortName << std::endl;
                }
                xmlXPathFreeObject(xpathObj2);
            }

            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:ETHERNET-COMMUNICATION-CONNECTOR", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                //  xmlChar* content = xmlNodeGetContent(node2);
                for (int j = 0; j < nodes2->nodeNr; j++)
                {
                    node2 = nodes2->nodeTab[j];
                    this->xpathCtx->node = node2;
                    std::shared_ptr<EthernetCommunicationConnector> eth = std::make_shared<EthernetCommunicationConnector>();
                    std::string name;
                    //SHORT_NAME
                    xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                            name = (const char*)content;
                            eth->shortName = name;
                           // machine->ethernetCommunicationConnector->insert(std::make_pair(shortName,))
                        }
                        xmlXPathFreeObject(xpathObj3);
                    }
                    //UNICAST-NETWORK-ENDPOINT-REF
                    xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:UNICAST-NETWORK-ENDPOINT-REF", this->xpathCtx);
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                            //name = (const char*)content;
                            std::string ss = std::string((const char*)content);
                            std::vector<std::string> skey = this->splitString(ss, "/");
                            std::string key = skey.back().c_str();
                            auto it = this->endpointMap->find(key);
                            if (it != this->endpointMap->end())
                            {
                                eth->endpoint = it->second;
                                // std::cout << "eth找到了"<<name << endl;

                            }
                            else
                            {
                                //machine->ethernetCommunicationConnector = nullptr;
                                // std::cout << "eth没有找到" << endl;
                            }
                        }
                        xmlXPathFreeObject(xpathObj3);
                    }
                    machine->ethernetCommunicationConnector->push_back(eth);
                    this->ethernetCommunicationConnectorMap->insert(std::make_pair(name, eth));
                }
                xmlXPathFreeObject(xpathObj2);
            }

            //SOMEIP-SERVICE-DISCOVERY
            this->xpathCtx->node = node;
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SOMEIP-SERVICE-DISCOVERY", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                //  xmlChar* content = xmlNodeGetContent(node2);
                for (int j = 0; j < nodes2->nodeNr; j++)
                {
                    std::shared_ptr<ServiceDiscocery> dis = std::make_shared<ServiceDiscocery>();
                    node2 = nodes2->nodeTab[j];
                    this->xpathCtx->node = node2;
                    //SOMEIP-SERVICE-DISCOVERY-PORT
                    xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:SOMEIP-SERVICE-DISCOVERY-PORT", this->xpathCtx);
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                            dis->serviceDiscoveryPort = (const char*)content;
                        }
                        xmlXPathFreeObject(xpathObj3);
                    }
                    //MULTICAST-SD-IP-ADDRESS-REF
                    xpathObj3 = xmlXPathEvalExpression((xmlChar*)".//ns:MULTICAST-SD-IP-ADDRESS-REF", this->xpathCtx);
                    if (xpathObj3 != nullptr && xpathObj3->nodesetval != nullptr && xpathObj3->nodesetval->nodeNr!=0)
                    {
                        nodes3 = xpathObj3->nodesetval;
                        node3 = nodes3->nodeTab[0];
                        xmlChar* content = xmlNodeGetContent(node3);
                        if (content)
                        {
                            std::string ss = std::string((const char*)content);
                            std::vector<std::string> skey = this->splitString(ss, "/");
                            std::string key = skey.back().c_str();
                            auto it = this->endpointMap->find(key);
                            if (it != this->endpointMap->end())
                            {
                                dis->endpoint = it->second;
                                // std::cout << "dis找到了" << endl;
                            }
                            else
                            {
                                dis->endpoint = nullptr;
                                // std::cout << "eth没有找到" << endl;
                            }
                        }
                        xmlXPathFreeObject(xpathObj3);
                    }
                    machine->serviceDiscocery->push_back(dis);
                }
                xmlXPathFreeObject(xpathObj2);
            }
            machineDesignMap->insert(std::make_pair(shortName, machine));
        }

    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::parseServiceInstanceToMachineMappings(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<ServiceInstanceToMachineMappings>>> serviceInstanceToMachineMappings)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    std::string xpathExpr = "//ns:SOMEIP-SERVICE-INSTANCE-TO-MACHINE-MAPPING";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        this->xpathCtx->node = node;
        ServiceInstanceToMachineMappings* mapping = new ServiceInstanceToMachineMappings();
        if (node->type == XML_ELEMENT_NODE)
        {
            //SHORT-NAME
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    shortName = (const char*)content;
                   // // std::cout << "shortName " << shortName << std::endl;
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //COMMUNICATION-CONNECTOR-REF
            std::string eth;
            std::string makey;
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:COMMUNICATION-CONNECTOR-REF", this->xpathCtx);
            // std::cout << "sum666:" << xpathObj2->nodesetval->nodeNr << std::endl;
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    std::string ss = std::string((const char*)content);
                    std::vector<std::string> skey = this->splitString(ss, "/");
                    makey=skey.at(2);
                    std::string key = skey.back().c_str();
                    eth=key;
                    auto it = this->ethernetCommunicationConnectorMap->find(key);
                    if (it != this->ethernetCommunicationConnectorMap->end())
                    {
                        mapping->ethernetCommunicationConnector = it->second;

                    }
                    else
                    {
                       // // std::cout << "ethernetCommunicationConnector没找到 "  << std::endl;
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
            //sd
            std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<MachineDesign>>>  machine=this->getMachineMap();
            auto it=machine->find(makey);
            if(it !=machine->end())
            {
                 std::shared_ptr<std::vector<std::shared_ptr<ServiceDiscocery>>> serviceDiscocery=it->second->serviceDiscocery;
                 std::shared_ptr<std::vector<std::shared_ptr<EthernetCommunicationConnector>>> ethernetCommunicationConnector=it->second->ethernetCommunicationConnector;
                 int index=0;
                 for(int i=0;i<ethernetCommunicationConnector->size();i++)
                 {
                     if(ethernetCommunicationConnector->at(i)->shortName==eth)
                     {
                         index=i;
                         break;
                     }
                 }
                 std::shared_ptr<ServiceDiscocery> sd=serviceDiscocery->at(index);
                 mapping->serviceDiscocery=sd;
            }




            //PORT
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:UDP-PORT", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    //tcp_type,    udp_type
                    mapping->port = std::stoi((const char*)content);
                    mapping->protocol = "UDP";
                }
            }
            else
            {
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:TCP-PORT", this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    node2 = nodes2->nodeTab[0];
                    xmlChar* content = xmlNodeGetContent(node2);
                    if (content)
                    {
                        //tcp_type,    udp_type
                        mapping->port = std::stoi((const char*)content);
                        mapping->protocol = "TCP";
                    }
                }
            }
            xmlXPathFreeObject(xpathObj2);
            //SERVICE-INSTANCE-REF
            xpathObj2 = xmlXPathEvalExpression((xmlChar*)".//ns:SERVICE-INSTANCE-REF", this->xpathCtx);
            if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
            {
                nodes2 = xpathObj2->nodesetval;
                node2 = nodes2->nodeTab[0];
                xmlChar* content = xmlNodeGetContent(node2);
                if (content)
                {
                    std::string ss = std::string((const char*)content);
                    std::vector<std::string> skey = this->splitString(ss, "/");
                    std::string key = skey.back().c_str();
                    auto it = this->requiredServiceInstaceMap->find(key);
                    if (it != this->requiredServiceInstaceMap->end())
                    {
                        mapping->requiredServiceInstace = it->second;
                        mapping->requiredServiceInstace->protocol=mapping->protocol;
                        mapping->requiredServiceInstace->port=mapping->port;

                        mapping->serviceInstace = RequiredServiceInstace_Type;
                       // // std::cout << "requireinstance找到了 " << shortName << std::endl;
                    }
                    else
                    {
                        auto it = this->providedServiceInstaceMap->find(key);
                        if (it != this->providedServiceInstaceMap->end())
                        {
                            mapping->providedServiceInstace = it->second;
                            mapping->providedServiceInstace->protocol=mapping->protocol;
                            mapping->providedServiceInstace->port=mapping->port;
                            mapping->serviceInstace = ProvidedServiceInstace_Type;
                          // // std::cout << "promacine找到了 " << shortName << std::endl;
                        }
                        else
                        {
                          //  // std::cout << "machine 没有找到 " << shortName << std::endl;
                        }
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
            serviceInstanceToMachineMappings->insert(std::make_pair(shortName, mapping));
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

int ArxmlParse::parseTransformationPropSet(std::shared_ptr<std::unordered_map<std::string, std::shared_ptr<TransformationPropSet>>> transformationPropSet)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xmlXPathObject* xpathObj3;
    xmlNodeSet* nodes3;
    xmlNode* node3;
    std::string shortName;
    std::string s;
    std::string xpathExpr = "//ns:TRANSFORMATION-PROPS-SET";
    std::string xpathExpr2;
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(), this->xpathCtx);
    if (xpathObj == nullptr)
    {
        return 1;
    }
    nodes = xpathObj->nodesetval;
    //  // std::cout << "sum: " << nodes->nodeNr << std::endl;
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        node = nodes->nodeTab[i];
        if (node->type == XML_ELEMENT_NODE)
        {
            TransformationPropSet* set = new TransformationPropSet();
            this->xpathCtx->node = node;
            for (int i = 0; i <= 11; i++)
            {
                switch (i) {
                case 0:
                    xpathExpr2 = ".//ns:ALIGNMENT";
                    break;
                case 1:
                    xpathExpr2 = ".//ns:BYTE-ORDER";
                    break;
                case 2:
                    xpathExpr2 = ".//ns:IMPLEMENTS-LEGACY-STRING-SERIALIZATION";
                    break;
                case 3:
                    xpathExpr2 = ".//ns:IS-DYNAMIC-LENGTH-FIELD-SIZE";
                    break;
                case 4:
                    xpathExpr2 = ".//ns:SESSION-HANDLING";
                    break;
                case 5:
                    xpathExpr2 = ".//ns:SIZE-OF-ARRAY-LENGTH-FIELD";
                    break;
                case 6:
                    xpathExpr2 = ".//ns:SIZE-OF-STRING-LENGTH-FIELD";
                    break;
                case 7:
                    xpathExpr2 = ".//ns:SIZE-OF-STRUCT-LENGTH-FIELD";
                    break;
                case 8:
                    xpathExpr2 = ".//ns:SIZE-OF-UNION-LENGTH-FIELD";
                    break;
                case 9:
                    xpathExpr2 = ".//ns:SIZE-OF-UNION-TYPE-SELECTOR-FIELD";
                    break;
                case 10:
                    xpathExpr2 = ".//ns:STRING-ENCODING";
                    break;
                default:
                    xpathExpr2 = ".//ns:SHORT-NAME";
                }
                xpathObj2 = xmlXPathEvalExpression((xmlChar*)xpathExpr2.c_str(), this->xpathCtx);
                if (xpathObj2 != nullptr && xpathObj2->nodesetval != nullptr && xpathObj2->nodesetval->nodeNr!=0)
                {
                    nodes2 = xpathObj2->nodesetval;
                    node2 = nodes2->nodeTab[0];
                    if (node2->type == XML_ELEMENT_NODE)
                    {
                        xmlChar* content = xmlNodeGetContent(node2);
                        // std::cout << "content: " << content << std::endl;
                        if (content)
                        {
                            switch (i) {
                            case 0:
                                set->alignment = std::stoi((const char*)content);
                                break;
                            case 1:
                                set->byteOrder = (const char*)content;
                                break;
                            case 2:
                                s = (const char*)content;
                                if (s == "false")
                                {
                                    set->implementLengthStringSerialization = false;
                                }
                                else
                                {
                                    set->implementLengthStringSerialization = true;
                                }
                                break;
                            case 3:
                                s = (const char*)content;
                                if (s == "false")
                                {
                                    set->isDynamicLengthFieldSize = false;
                                }
                                else
                                {
                                    set->isDynamicLengthFieldSize = true;
                                }
                                break;
                            case 4:
                                set->sessionHandling = (const char*)content;
                                break;
                            case 5:
                                set->sizeOfArrayLengthField = std::stoi((const char*)content);
                                break;
                            case 6:
                                set->sizeOfStringLengthField = std::stoi((const char*)content);
                                break;
                            case 7:
                                set->sizeOfStructLengthField = std::stoi((const char*)content);
                                break;
                            case 8:
                                set->sizeOfUnionLengthField = std::stoi((const char*)content);
                                break;
                            case 9:
                                set->sizeOfUnionTypeSelectorField = std::stoi((const char*)content);
                                break;
                            case 10:
                                set->stringEncoding = (const char*)content;
                                break;
                            default:
                                shortName = (const char*)content;
                            }
                        }
                    }
                }
                xmlXPathFreeObject(xpathObj2);
            }
            transformationPropSet->insert(std::make_pair(shortName, set));
        }
    }
    xmlXPathFreeObject(xpathObj);
    return 0;
}

std::string ArxmlParse:: getFileXmlns(xmlNodePtr root)
{
    std::string xlms=" ";
    for (xmlNodePtr curNode = root; curNode; curNode = curNode->next) {
        if (curNode->type == XML_ELEMENT_NODE) {
            // 遍历节点的命名空间
            for (xmlNsPtr ns = curNode->nsDef; ns; ns = ns->next) {
                if (ns->prefix) {
//                    std::cout << "Namespace prefix: " << (const char*)ns->prefix
//                              << ", URI: " << (const char*)ns->href << std::endl;
                } else {
//                    std::cout << "Default namespace URI: " << (const char*)ns->href << std::endl;
                    xlms=(const char*)ns->href;
                }
            }
        }
    }
    return xlms;
}

