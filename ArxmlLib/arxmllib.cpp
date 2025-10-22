#include "arxmllib.h"

#include <libxml/xpathInternals.h>
#include <libxml/parser.h>
#include "return_value_defs.h"
#include "public_functions.h"
#include "arxmlhandle.h"

std::string getFileXmlns(xmlNodePtr root)
{
    std::string xlms=" ";
    for (xmlNodePtr curNode = root; curNode; curNode = curNode->next) {
        if (curNode->type == XML_ELEMENT_NODE) {
            // 遍历节点的命名空间
            for (xmlNsPtr ns = curNode->nsDef; ns; ns = ns->next) {
                if (!ns->prefix) {
                    xlms=(const char*)ns->href;
                }
            }
        }
    }
    return xlms;
}

ArxmlLib::ArxmlLib()
{}

ArxmlLib::~ArxmlLib()
{
    delete p_arxmlHandle;
}

int ArxmlLib::libInit(const std::string &filePath)
{
    xmlDoc* doc=xmlReadFile(filePath.data(), nullptr, 0);
    if (doc==nullptr) {
        xmlCleanupParser();
        return ArxmlLibReturnType::ArxmlLib_ReadFile_Failed;
    }
    this->p_doc=doc;

    xmlXPathContextPtr xpathCtx=xmlXPathNewContext(this->p_doc);
    if (xpathCtx == nullptr) {
        xmlFreeDoc(doc);
        xmlCleanupParser();
        return ArxmlLibReturnType::ArxmlLib_XPathNewContext_LoadFailed;
    }

    this->p_curXpathctx=xpathCtx;

    xmlNodePtr root=xmlDocGetRootElement(doc);
    std::string xmlns=getFileXmlns(root);

    // 注册命名空间
    if (xmlXPathRegisterNs(this->p_curXpathctx,(const xmlChar*)"ns",(const xmlChar*)xmlns.c_str()) != 0) {

        xmlXPathFreeContext(xpathCtx);
        xmlFreeDoc(doc);
        xmlCleanupParser();
        return ArxmlLibReturnType::ArxmlLib_XPathRegister_Failed;
    }
    int ret=parseBaseTypes();
    if(ret)
    {
        xmlXPathFreeContext(xpathCtx);
        xmlFreeDoc(doc);
        xmlCleanupParser();
        return ret;
    }
    parseUnit();
    ret=parseCompuMethods();

    parseSystemSignal();
    parseISignal();
    parseISignalGroup();
    parseISignalIPdu();
    parsePdu();
    parseCanFrame();
    parseFlexrayFrame();
    parseLinFrame();
    parseEcuInstance();
    parseFlexrayCluster();
    parseCanCluster();
    parseLinCluster();
    p_arxmlHandle=new ArxmlHandle;
    p_arxmlHandle->arxmlHandleInit(this);
    return ArxmlLibReturnType::ArxmlLib_SUCCESS;
}

ArxmlHandle *ArxmlLib::getArxmlHandle()
{
    return p_arxmlHandle;
}

std::vector<Autosar::FramePtr> ArxmlLib::getCanFrame()
{
    std::vector<Autosar::FramePtr> result;
    for(auto it=m_canFrameMap.begin();it!=m_canFrameMap.end();it++)
    {
        result.push_back(it->second);
    }
    return result;
}

std::vector<Autosar::CanFrameTriggeringPtr> ArxmlLib::getCanFrameTriggerings()
{
    std::vector<Autosar::CanFrameTriggeringPtr> result;
    for(auto it=m_canClusterMap.begin();it!=m_canClusterMap.end();it++)
    {
        for(auto physicalChannel:it->second->physicalChannels)
        {
            for(auto frameTriggering:physicalChannel->frameTriggerings)
            {
                result.push_back(frameTriggering);
            }
        }
    }
    return result;
}

std::vector<Autosar::CanClusterPtr> ArxmlLib::getCanCluster()
{
    std::vector<Autosar::CanClusterPtr> result;
    for(auto it=m_canClusterMap.begin();it!=m_canClusterMap.end();it++)
    {
        result.push_back(it->second);
    }
    return result;
}

std::vector<Autosar::LinClusterPtr> ArxmlLib::getLinCluster()
{
    std::vector<Autosar::LinClusterPtr> result;
    for(auto it=m_linClusterMap.begin();it!=m_linClusterMap.end();it++)
    {
        result.push_back(it->second);
    }
    return result;
}

std::vector<Autosar::FlexrayClusterPtr> ArxmlLib::getFlexrayCluster()
{
    std::vector<Autosar::FlexrayClusterPtr> result;
    for(auto it=m_flexrayClusterMap.begin();it!=m_flexrayClusterMap.end();it++)
    {
        result.push_back(it->second);
    }
    return result;
}

std::vector<Autosar::EcuInstancePtr> ArxmlLib::getEcuInstance()
{
    std::vector<Autosar::EcuInstancePtr> result;
    for(auto it=m_ecuMap.begin();it!=m_ecuMap.end();it++)
    {
        result.push_back(it->second);
    }
    return result;
}

int ArxmlLib::parseBaseTypes()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:SW-BASE-TYPE",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_Parse_DataType_Failed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        Autosar::SwBaseTypePtr swBasetypePtr=std::make_shared<Autosar::SwBaseType>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        // 切换上下文环境置SW-BASE-TYPE标签
        p_curXpathctx->node=node;
        // 解析SHORT-NAME
        swBasetypePtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        // 解析BASE-TYPE-ENCODING
        swBasetypePtr->encodingType=Autosar::encodeingTypeFromStringToEnum(getXmlElementText(".//ns:BASE-TYPE-ENCODING",p_curXpathctx));
        // 解析BASE-TYPE-SIZE
        try {
            swBasetypePtr->absoluteSize=std::stoull(getXmlElementText(".//ns:BASE-TYPE-SIZE",p_curXpathctx));
        } catch (std::exception &e) {
            swBasetypePtr->absoluteSize=0;
        }
        m_swBaseMap.insert({swBasetypePtr->shortName,swBasetypePtr});
    }
    xmlXPathFreeObject(xpathObj);
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseUnit()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:UNIT",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_Parse_DataType_Failed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        Autosar::UnitPtr unitPtr=std::make_shared<Autosar::Unit>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        unitPtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        unitPtr->displayName=getXmlElementText(".//ns:DISPLAY-NAME",p_curXpathctx);
        unitPtr->longName=getXmlElementText(".//ns:LONG-NAME",p_curXpathctx);
        m_unitMap.insert({unitPtr->shortName,unitPtr});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseCompuMethods()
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:COMPU-METHOD",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        Autosar::CompuMethodPtr compumethodPtr=std::make_shared<Autosar::CompuMethod>();
        // 切换上下文环境置COMPU-METHOD标签
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        // 解析SHORT-NAME
        compumethodPtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        // 解析CATEGORY
        compumethodPtr->category=Autosar::compuMethodCategoryFromStringToEnum(getXmlElementText(".//ns:CATEGORY",p_curXpathctx));
        // UNIT-REF
        try {
            std::string unitRef=Autosar::Stringsplit(getXmlElementText(".//ns:UNIT-REF",p_curXpathctx),"/").back();
            if(m_unitMap.find(unitRef)!=m_unitMap.end())
            {
                compumethodPtr->unit=m_unitMap[unitRef]->displayName;
            }
        } catch (std::exception &e) {
            compumethodPtr->unit="";
        }


        // COMPU-SCALE
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-SCALE",p_curXpathctx);
        if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
        {
            nodes2=xpathObj2->nodesetval;
            for(int j=0;j<nodes2->nodeNr;j++)
            {
                Autosar::CompuScalePtr compuScale=std::make_shared<Autosar::CompuScale>();
                node2=nodes2->nodeTab[j];
                this->p_curXpathctx->node=node2;
                compuScale->shortLabel=getXmlElementText(".//ns:SHORT-LABEL",p_curXpathctx);
                compuScale->maximum=std::stod(getXmlElementText(".//ns:UPPER-LIMIT",p_curXpathctx));
                compuScale->minimum=std::stod(getXmlElementText(".//ns:LOWER-LIMIT",p_curXpathctx));
                compuScale->compuConst=getXmlElementText(".//ns:VT",p_curXpathctx);
                xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-NUMERATOR",p_curXpathctx);
                if(xpathObj3&&xpathObj3->nodesetval&&xpathObj3->nodesetval->nodeNr)
                {
                    nodes3=xpathObj3->nodesetval;
                    node3=nodes3->nodeTab[0];
                    this->p_curXpathctx->node=node3;
                    std::vector<double> compuNumerator=getVValueContents(".//ns:V",p_curXpathctx);
                    if(compuNumerator.size()==2)
                    {
                        compuScale->offset=compuNumerator[0];
                        compuScale->factor=compuNumerator[1];
                    }
                }
                xmlXPathFreeObject(xpathObj3);
                this->p_curXpathctx->node=node2;
                xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-DENOMINATOR",p_curXpathctx);
                if(xpathObj3&&xpathObj3->nodesetval&&xpathObj3->nodesetval->nodeNr)
                {
                    nodes3=xpathObj3->nodesetval;
                    node3=nodes3->nodeTab[0];
                    this->p_curXpathctx->node=node3;
                    std::vector<double> compuDenominator=getVValueContents(".//ns:V",p_curXpathctx);
                    if(compuDenominator.size()==1)
                    {
                        compuScale->denominator=compuDenominator[0];
                    }
                }
                compumethodPtr->compuscales.push_back(compuScale);
            }
        }
        xmlXPathFreeObject(xpathObj2);
        m_compuMethodMap.insert({compumethodPtr->shortName,compumethodPtr});
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

int ArxmlLib::parseSystemSignal()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:SYSTEM-SIGNAL",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        Autosar::SystemSignalPtr systemSignalPtr=std::make_shared<Autosar::SystemSignal>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        std::string shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        // 解析CompuMethod
        std::vector<std::string> compuMethodPathList=Autosar::Stringsplit(getXmlElementText(".//ns:COMPU-METHOD-REF",p_curXpathctx),"/");
        std::string compuMethodPath;
        if(compuMethodPathList.size()!=0)
            compuMethodPath=compuMethodPathList.back();
        if(m_compuMethodMap.find(compuMethodPath)!=m_compuMethodMap.end())
        {
            systemSignalPtr->compuMethod=m_compuMethodMap[compuMethodPath];
        }
        m_systemSignalMap.insert({shortName,systemSignalPtr});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseISignal()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:I-SIGNAL",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        Autosar::ISignalPtr iSignalPtr=std::make_shared<Autosar::ISignal>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        // 解析shortName
        iSignalPtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        // 解析DATA-TYPE-POLICY
        iSignalPtr->dataType=Autosar::dataTypeFromStringToEnum(getXmlElementText(".//ns:DATA-TYPE-POLICY",p_curXpathctx));
        // 解析length
        try {
            iSignalPtr->length=std::stoll(getXmlElementText(".//ns:LENGTH",p_curXpathctx));
        } catch (std::exception &e) {
            iSignalPtr->length=0;
        }
        // 解析BASE-TYPE-REF
        std::string baseTypeRef;
        try {
            baseTypeRef=Autosar::Stringsplit(getXmlElementText(".//ns:BASE-TYPE-REF",p_curXpathctx),"/").back();
        } catch (std::exception &e) {
            baseTypeRef="";
        }
        if(m_swBaseMap.find(baseTypeRef)!=m_swBaseMap.end())
        {
            iSignalPtr->baseType=m_swBaseMap[baseTypeRef];
        }
        // 解析SYSTEM-SIGNAL-REF
        std::string systemSignalRef;
        try {
            systemSignalRef=Autosar::Stringsplit(getXmlElementText(".//ns:SYSTEM-SIGNAL-REF",p_curXpathctx),"/").back();
        } catch (std::exception &e) {
            systemSignalRef="";
        }
        if(m_systemSignalMap.find(systemSignalRef)!=m_systemSignalMap.end())
        {
            iSignalPtr->systemSignal=m_systemSignalMap[systemSignalRef];
        }
        try {
            iSignalPtr->initValue=std::stod(getXmlElementText(".//ns:VALUE",p_curXpathctx));
        } catch (std::exception &e) {
            if(iSignalPtr->systemSignal)
            {
                if(iSignalPtr->systemSignal->compuMethod)
                {
                    iSignalPtr->initValue=iSignalPtr->systemSignal->compuMethod->compuscales.size()==0?0:iSignalPtr->systemSignal->compuMethod->compuscales[0]->minimum;
                }
            }
        }
        std::string compuMethodRef;
        try {
            compuMethodRef=Autosar::Stringsplit(getXmlElementText(".//ns:COMPU-METHOD-REF",p_curXpathctx),"/").back();
        } catch (std::exception &e) {
            compuMethodRef="";
        }
        if(m_compuMethodMap.find(compuMethodRef)!=m_compuMethodMap.end())
        {
            iSignalPtr->compuMethod=m_compuMethodMap[compuMethodRef];
        }
        else
        {
            iSignalPtr->compuMethod=nullptr;
        }
        m_isignalMap.insert({iSignalPtr->shortName,iSignalPtr});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseISignalGroup()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:I-SIGNAL-GROUP",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        Autosar::ISignalGroupPtr isignalGroupPtr=std::make_shared<Autosar::ISignalGroup>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        isignalGroupPtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:I-SIGNAL-REF",p_curXpathctx);
        if(!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<nodes2->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            this->p_curXpathctx->node=node2;
            std::string signalRef;
            try {
                signalRef=Autosar::Stringsplit((char*)xmlNodeGetContent(node2),"/").back();
            } catch (std::exception &e) {
                signalRef="";
            }
            if(signalRef!="")
                isignalGroupPtr->isignalstrs.push_back(signalRef);
        }
        m_isignalGroupMap.insert({isignalGroupPtr->shortName.data(),isignalGroupPtr});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseISignalIPdu()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:I-SIGNAL-I-PDU",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        Autosar::ISignalIPduPtr iSignalIPduPtr=std::make_shared<Autosar::ISignalIPdu>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        iSignalIPduPtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        try {
            iSignalIPduPtr->length=std::stoll(getXmlElementText(".//ns:LENGTH",p_curXpathctx));
        } catch (std::exception &e) {
            iSignalIPduPtr->length=0;
        }
        try {
            iSignalIPduPtr->offset=std::stod(getXmlElementText(".//ns:TIME-OFFSET",p_curXpathctx));
        } catch (std::exception &e) {
            iSignalIPduPtr->offset=0;
        }
        try {
            iSignalIPduPtr->period=std::stod(getXmlElementText(".//ns:TIME-PERIOD",p_curXpathctx));
        } catch (std::exception &e) {
            iSignalIPduPtr->period=0;
        }
        // 解析I-SIGNAL-TO-PDU-MAPPINGS
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:I-SIGNAL-TO-I-PDU-MAPPING",p_curXpathctx);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<nodes2->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            if(node2->type!=XML_ELEMENT_NODE)
                continue;
            p_curXpathctx->node=node2;
            Autosar::SignalToPduMappingPtr signalToPduMappingPtr=std::make_shared<Autosar::SignalToPduMapping>();
            signalToPduMappingPtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
            std::vector<std::string> isignalRefList=Autosar::Stringsplit(getXmlElementText(".//ns:I-SIGNAL-REF",p_curXpathctx),"/");
            std::string isignalRef;
            if(isignalRefList.size()!=0)
                isignalRef=isignalRefList.back();
            if(m_isignalMap.find(isignalRef)!=m_isignalMap.end())
            {
                signalToPduMappingPtr->isignal=m_isignalMap[isignalRef];
            }
            std::vector<std::string> isignalGroupRefList=Autosar::Stringsplit(getXmlElementText(".//ns:I-SIGNAL-GROUP-REF",p_curXpathctx),"/");
            std::string isignalGroupRef;
            if(isignalGroupRefList.size()!=0)
                isignalGroupRef=isignalGroupRefList.back();
            if(m_isignalGroupMap.find(isignalGroupRef)!=m_isignalGroupMap.end())
            {
                signalToPduMappingPtr->isignalGroup=m_isignalGroupMap[isignalGroupRef];
                for(auto &signame:signalToPduMappingPtr->isignalGroup->isignalstrs)
                {
                    if(m_signalToPduMappingMap.find(signame)!=m_signalToPduMappingMap.end())
                        signalToPduMappingPtr->isignalGroup->isignals.push_back(m_signalToPduMappingMap[signame]);
                }
            }

            signalToPduMappingPtr->packingByteOrder=Autosar::byteOrderFromStringToEnum(getXmlElementText(".//ns:PACKING-BYTE-ORDER",p_curXpathctx));
            try {
                signalToPduMappingPtr->startPosition=std::stoi(getXmlElementText(".//ns:START-POSITION",p_curXpathctx));
            } catch (std::exception &e) {
                signalToPduMappingPtr->startPosition=0;
            }
            try {
                signalToPduMappingPtr->ubPosition=std::stoul(getXmlElementText(".//ns:UPDATE-INDICATION-BIT-POSITION",p_curXpathctx));
                signalToPduMappingPtr->hasUB=true;
            } catch (std::exception &e) {
                signalToPduMappingPtr->startPosition=0;
                signalToPduMappingPtr->hasUB=false;
            }
            iSignalIPduPtr->isignalIpduMappings.push_back(signalToPduMappingPtr);
            if(signalToPduMappingPtr->isignal)
            {
                m_signalToPduMappingMap.insert({signalToPduMappingPtr->isignal->shortName,signalToPduMappingPtr});
            }

        }
        m_isignalIPduMap.insert({iSignalIPduPtr->shortName,iSignalIPduPtr});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parsePdu()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:DCM-I-PDU|.//ns:N-PDU|.//ns:GENERAL-PURPOSE-PDU",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        Autosar::PDUPtr pduPtr=std::make_shared<Autosar::PDU>();
        pduPtr->shortname=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        try {
            pduPtr->bitlen=std::stoi(getXmlElementText(".//ns:LENGTH",p_curXpathctx));
        } catch (std::exception &e) {
            pduPtr->bitlen=0;
        }
        m_pduMap.insert({pduPtr->shortname,pduPtr});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseCanFrame()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:CAN-FRAME",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        Autosar::FramePtr framePtr=std::make_shared<Autosar::Frame>();
        framePtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        try {
            framePtr->frameLength=std::stoi(getXmlElementText(".//ns:FRAME-LENGTH",p_curXpathctx));
        } catch (std::exception &e) {
            framePtr->frameLength=0;
        }
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:PDU-TO-FRAME-MAPPING",p_curXpathctx);
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<nodes2->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            if(node2->type!=XML_ELEMENT_NODE)
                continue;
            p_curXpathctx->node=node2;
            Autosar::PduToFrameMappingPtr pduToFrameMapping=std::make_shared<Autosar::PduToFrameMapping>();
            pduToFrameMapping->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
            pduToFrameMapping->packingByteOrder=getXmlElementText(".//ns:PACKING-BYTE-ORDER",p_curXpathctx);
            try {
                pduToFrameMapping->startPosition=std::stoi(getXmlElementText(".//ns:START-POSITION",p_curXpathctx));
            } catch (std::exception &e) {
                pduToFrameMapping->startPosition=0;
            }
            try {
                pduToFrameMapping->updateBitPosition=std::stoi(getXmlElementText(".//ns:UPDATE-INDICATION-BIT-POSITION",p_curXpathctx));
            } catch (std::exception &e) {
                pduToFrameMapping->updateBitPosition=0;
            }
            std::string restStr=getXmlElementTagText(".//ns:PDU-REF","DEST",p_curXpathctx);
            std::string pduRef;
            try {
                pduRef=Autosar::Stringsplit(getXmlElementText(".//ns:PDU-REF",p_curXpathctx),"/").back();
            } catch (std::exception &e) {
                pduRef="";
            }
            if(restStr=="I-SIGNAL-I-PDU")
            {
                if(m_isignalIPduMap.find(pduRef)!=m_isignalIPduMap.end())
                {
                    pduToFrameMapping->isignalIpduPtr=m_isignalIPduMap[pduRef];
                    framePtr->offset=pduToFrameMapping->isignalIpduPtr->offset;
                    framePtr->period=pduToFrameMapping->isignalIpduPtr->period;
                }
            }
            else
            {
                if(m_pduMap.find(pduRef)!=m_pduMap.end())
                {
                    pduToFrameMapping->pdu=m_pduMap[pduRef];
                }
            }
            framePtr->pduToFrameMappings.push_back(pduToFrameMapping);
        }
        m_canFrameMap.insert({framePtr->shortName,framePtr});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseFlexrayFrame()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:FLEXRAY-FRAME",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        Autosar::FramePtr framePtr=std::make_shared<Autosar::Frame>();
        framePtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        try {
            framePtr->frameLength=std::stoi(getXmlElementText(".//ns:FRAME-LENGTH",p_curXpathctx));
        } catch (std::exception &e) {
            framePtr->frameLength=0;
        }
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:PDU-TO-FRAME-MAPPING",p_curXpathctx);
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<nodes2->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            if(node2->type!=XML_ELEMENT_NODE)
                continue;
            p_curXpathctx->node=node2;
            Autosar::PduToFrameMappingPtr pduToFrameMapping=std::make_shared<Autosar::PduToFrameMapping>();
            pduToFrameMapping->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
            pduToFrameMapping->packingByteOrder=getXmlElementText(".//ns:PACKING-BYTE-ORDER",p_curXpathctx);
            try {
                pduToFrameMapping->startPosition=std::stoi(getXmlElementText(".//ns:START-POSITION",p_curXpathctx));
            } catch (std::exception &e) {
                pduToFrameMapping->startPosition=0;
            }
            try {
                pduToFrameMapping->updateBitPosition=std::stoi(getXmlElementText(".//ns:UPDATE-INDICATION-BIT-POSITION",p_curXpathctx));
            } catch (std::exception &e) {
                pduToFrameMapping->updateBitPosition=0;
            }
            std::string restStr=getXmlElementTagText(".//ns:PDU-REF","DEST",p_curXpathctx);
            std::string pduRef;
            try {
                pduRef=Autosar::Stringsplit(getXmlElementText(".//ns:PDU-REF",p_curXpathctx),"/").back();
            } catch (std::exception &e) {
                pduRef="";
            }
            if(restStr=="I-SIGNAL-I-PDU")
            {
                if(m_isignalIPduMap.find(pduRef)!=m_isignalIPduMap.end())
                {
                    pduToFrameMapping->isignalIpduPtr=m_isignalIPduMap[pduRef];
                }
            }
            else
            {
                if(m_pduMap.find(pduRef)!=m_pduMap.end())
                {
                    pduToFrameMapping->pdu=m_pduMap[pduRef];
                }
            }
            framePtr->pduToFrameMappings.push_back(pduToFrameMapping);
        }
        m_flexrayFrameMap.insert({framePtr->shortName,framePtr});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseLinFrame()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:LIN-UNCONDITIONAL-FRAME",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        Autosar::FramePtr framePtr=std::make_shared<Autosar::Frame>();
        framePtr->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        try {
            framePtr->frameLength=std::stoi(getXmlElementText(".//ns:FRAME-LENGTH",p_curXpathctx));
        } catch (std::exception &e) {
            framePtr->frameLength=0;
        }
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:PDU-TO-FRAME-MAPPING",p_curXpathctx);
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<nodes2->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            if(node2->type!=XML_ELEMENT_NODE)
                continue;
            p_curXpathctx->node=node2;
            Autosar::PduToFrameMappingPtr pduToFrameMapping=std::make_shared<Autosar::PduToFrameMapping>();
            pduToFrameMapping->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
            pduToFrameMapping->packingByteOrder=getXmlElementText(".//ns:PACKING-BYTE-ORDER",p_curXpathctx);
            try {
                pduToFrameMapping->startPosition=std::stoi(getXmlElementText(".//ns:START-POSITION",p_curXpathctx));
            } catch (std::exception &e) {
                pduToFrameMapping->startPosition=0;
            }
            try {
                pduToFrameMapping->updateBitPosition=std::stoi(getXmlElementText(".//ns:UPDATE-INDICATION-BIT-POSITION",p_curXpathctx));
            } catch (std::exception &e) {
                pduToFrameMapping->updateBitPosition=0;
            }
            std::string restStr=getXmlElementTagText(".//ns:PDU-REF","DEST",p_curXpathctx);
            std::string pduRef;
            try {
                pduRef=Autosar::Stringsplit(getXmlElementText(".//ns:PDU-REF",p_curXpathctx),"/").back();
            } catch (std::exception &e) {
                pduRef="";
            }
            if(restStr=="I-SIGNAL-I-PDU")
            {
                if(m_isignalIPduMap.find(pduRef)!=m_isignalIPduMap.end())
                {
                    pduToFrameMapping->isignalIpduPtr=m_isignalIPduMap[pduRef];
                }
            }
            else
            {
                if(m_pduMap.find(pduRef)!=m_pduMap.end())
                {
                    pduToFrameMapping->pdu=m_pduMap[pduRef];
                }
            }
            framePtr->pduToFrameMappings.push_back(pduToFrameMapping);
        }
        m_linFrameMap.insert({framePtr->shortName,framePtr});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseEcuInstance()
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:ECU-INSTANCE",p_curXpathctx);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return ArxmlLib_CompuMethod_LoadFailed;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathctx->node=node;
        Autosar::EcuInstancePtr ecuInstance=std::make_shared<Autosar::EcuInstance>();
        ecuInstance->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
        try {
            ecuInstance->sleepSupported=getXmlElementText(".//ns:SLEEP-MODE-SUPPORTED",p_curXpathctx)=="false"?false:true;
        } catch (std::exception &e) {
            ecuInstance->sleepSupported=false;
        }
        try {
            ecuInstance->diagnosticAddress=std::stoi(getXmlElementText(".//ns:DIAGNOSTIC-ADDRESS",p_curXpathctx));
        } catch (std::exception &e) {
            ecuInstance->diagnosticAddress=0;
        }
        try {
            ecuInstance->wakeUpOverBusSusport=getXmlElementText(".//ns:WAKE-UP-OVER-BUS-SUPPORTED",p_curXpathctx)=="false"?false:true;
        } catch (std::exception &e) {
            ecuInstance->wakeUpOverBusSusport=false;
        }

        // 解析所有的CONNECTOR中的FramePort，用于确定帧流向
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:CAN-COMMUNICATION-CONNECTOR|.//ns:LIN-COMMUNICATION-CONNECTOR|.//ns:FLEXRAY-COMMUNICATION-CONNECTOR",p_curXpathctx);
        if (xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
        {
            nodes2=xpathObj2->nodesetval;
            for(int j=0;j<nodes2->nodeNr;j++)
            {
                node2=nodes2->nodeTab[j];
                if(node2->type!=XML_ELEMENT_NODE)
                    continue;
                p_curXpathctx->node=node2;
                Autosar::CommunicationConnectorPtr connector=std::make_shared<Autosar::CommunicationConnector>();
                connector->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
                xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:FRAME-PORT",p_curXpathctx);
                if(xpathObj3&&xpathObj3->nodesetval&&xpathObj3->nodesetval->nodeNr)
                {
                    nodes3=xpathObj3->nodesetval;
                    for(int k=0;k<nodes3->nodeNr;k++)
                    {
                        node3=nodes3->nodeTab[k];
                        if(node3->type!=XML_ELEMENT_NODE)
                            continue;
                        p_curXpathctx->node=node3;
                        Autosar::FramePortPtr framePort=std::make_shared<Autosar::FramePort>();
                        framePort->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
                        framePort->direction=getXmlElementText(".//ns:COMMUNICATION-DIRECTION",p_curXpathctx);
                        connector->portInstances.insert({framePort->shortName,framePort});
                    }
                }
                ecuInstance->connectors.insert({connector->shortName,connector});
            }
        }
        m_ecuMap.insert({ecuInstance->shortName,ecuInstance});
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseFlexrayCluster()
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:FLEXRAY-CLUSTER",p_curXpathctx);
    if(xpathObj&&xpathObj->nodesetval&&xpathObj->nodesetval->nodeNr)
    {
        nodes=xpathObj->nodesetval;
        for(int i=0;i<nodes->nodeNr;i++)
        {
            node=nodes->nodeTab[i];
            if(node->type!=XML_ELEMENT_NODE)
                continue;
            p_curXpathctx->node=node;
            Autosar::FlexrayClusterPtr flexrayCluster=std::make_shared<Autosar::FlexrayCluster>();
            flexrayCluster->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
            flexrayCluster->baudRate=std::stoul(getXmlElementText(".//ns:BAUDRATE",p_curXpathctx));
            flexrayCluster->protocolName=getXmlElementText(".//ns:PROTOCOL-NAME",p_curXpathctx);
            flexrayCluster->protocolVersion=getXmlElementText(".//ns:PROTOCOL-VERSION",p_curXpathctx);
            xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:FLEXRAY-PHYSICAL-CHANNEL",p_curXpathctx);
            if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
            {
                nodes2=xpathObj2->nodesetval;
                for(int j=0;j<nodes2->nodeNr;j++)
                {
                    node2=nodes2->nodeTab[j];
                    if(node2->type!=XML_ELEMENT_NODE)
                        continue;
                    p_curXpathctx->node=node2;
                    Autosar::FlexrayChannelPtr flexrayChannel=std::make_shared<Autosar::FlexrayChannel>();
                    flexrayChannel->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
                    xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:FLEXRAY-FRAME-TRIGGERING",p_curXpathctx);
                    if(xpathObj3&&xpathObj3->nodesetval&&xpathObj3->nodesetval->nodeNr)
                    {
                        nodes3=xpathObj3->nodesetval;
                        for(int k=0;k<nodes3->nodeNr;k++)
                        {
                            node3=nodes3->nodeTab[k];
                            if(node3->type!=XML_ELEMENT_NODE)
                                continue;
                            p_curXpathctx->node=node3;
                            Autosar::FlexrayFrameTriggeringPtr flexrayFrameTriggering=std::make_shared<Autosar::FlexrayFrameTriggering>();
                            flexrayFrameTriggering->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
                            flexrayFrameTriggering->baseCycle=std::stoi(getXmlElementText(".//ns:BASE-CYCLE",p_curXpathctx));
                            flexrayFrameTriggering->cycleRepetition=getXmlElementText(".//ns:CYCLE-REPETITION",p_curXpathctx);
                            flexrayFrameTriggering->slotId=std::stoi(getXmlElementText(".//ns:SLOT-ID",p_curXpathctx));
                            // 关联Frame
                            std::string frameRef;
                            try {
                                frameRef=Autosar::Stringsplit(getXmlElementText(".//ns:FRAME-REF",p_curXpathctx),"/").back();
                            } catch (std::exception &e) {
                                frameRef="";
                            }
                            if(m_flexrayFrameMap.find(frameRef)!=m_flexrayFrameMap.end())
                            {
                                flexrayFrameTriggering->frame=m_flexrayFrameMap[frameRef];
                            }
                            // 关联FramePort
                            xpathObj4=xmlXPathEvalExpression((xmlChar*)".//ns:FRAME-PORT-REF",p_curXpathctx);
                            if(xpathObj4&&xpathObj4->nodesetval&&xpathObj4->nodesetval->nodeNr)
                            {
                                nodes4=xpathObj4->nodesetval;
                                for(int l=0;l<nodes4->nodeNr;l++)
                                {
                                    node4=nodes4->nodeTab[l];
                                    std::string framePortRef;
                                    std::string connectorRef;
                                    std::string ecuRef;
                                    try {
                                        std::vector<std::string> tmpStrList=Autosar::Stringsplit((char*)xmlNodeGetContent(node4),"/");
                                        ecuRef=tmpStrList.at(tmpStrList.size()-3);
                                        connectorRef=tmpStrList.at(tmpStrList.size()-2);
                                        framePortRef=tmpStrList.back();
                                    } catch (std::exception &e) {
                                        ecuRef="";
                                        framePortRef="";
                                        connectorRef="";
                                    }
                                    Autosar::FramePortPtr framePort=nullptr;
                                    try {
                                        Autosar::EcuInstancePtr ecu=m_ecuMap[ecuRef];
                                        if(ecu!=nullptr)
                                        {
                                            Autosar::CommunicationConnectorPtr connector=ecu->connectors[connectorRef];
                                            if(connector!=nullptr)
                                            {
                                                framePort=connector->portInstances[framePortRef];
                                            }
                                        }
                                    } catch (std::exception &e) {
                                        framePort=nullptr;
                                    }
                                    if(framePort!=nullptr)
                                    {
                                        flexrayFrameTriggering->framePort.push_back(framePort);
                                        framePort->belongEcu=ecuRef;
                                    }
                                }
                            }
                            flexrayChannel->frameTriggerings.push_back(flexrayFrameTriggering);
                        }
                    }
                    flexrayCluster->physicalChannels.push_back(flexrayChannel);
                }
            }
            m_flexrayClusterMap.insert({flexrayCluster->shortName,flexrayCluster});
        }
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseCanCluster()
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:CAN-CLUSTER",p_curXpathctx);
    if(xpathObj&&xpathObj->nodesetval&&xpathObj->nodesetval->nodeNr)
    {
        nodes=xpathObj->nodesetval;
        for(int i=0;i<nodes->nodeNr;i++)
        {
            node=nodes->nodeTab[i];
            if(node->type!=XML_ELEMENT_NODE)
                continue;
            p_curXpathctx->node=node;
            Autosar::CanClusterPtr canCluster=std::make_shared<Autosar::CanCluster>();
            canCluster->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
            canCluster->baudRate=std::stoul(getXmlElementText(".//ns:BAUDRATE",p_curXpathctx));
            canCluster->protocolName=getXmlElementText(".//ns:PROTOCOL-NAME",p_curXpathctx);
            canCluster->protocolVersion=getXmlElementText(".//ns:PROTOCOL-VERSION",p_curXpathctx);
            xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:CAN-PHYSICAL-CHANNEL",p_curXpathctx);
            if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
            {
                nodes2=xpathObj2->nodesetval;
                for(int j=0;j<nodes2->nodeNr;j++)
                {
                    node2=nodes2->nodeTab[j];
                    if(node2->type!=XML_ELEMENT_NODE)
                        continue;
                    p_curXpathctx->node=node2;
                    Autosar::CanChannelPtr canChannel=std::make_shared<Autosar::CanChannel>();
                    canChannel->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
                    xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:CAN-FRAME-TRIGGERING",p_curXpathctx);
                    if(xpathObj3&&xpathObj3->nodesetval&&xpathObj3->nodesetval->nodeNr)
                    {
                        nodes3=xpathObj3->nodesetval;
                        for(int k=0;k<nodes3->nodeNr;k++)
                        {
                            node3=nodes3->nodeTab[k];
                            if(node3->type!=XML_ELEMENT_NODE)
                                continue;
                            p_curXpathctx->node=node3;
                            Autosar::CanFrameTriggeringPtr canFrameTriggering=std::make_shared<Autosar::CanFrameTriggering>();
                            canFrameTriggering->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
                            canFrameTriggering->addressingMode=getXmlElementText(".//ns:CAN-ADDRESSING-MODE",p_curXpathctx);
                            canFrameTriggering->fdFrameSupport=getXmlElementText(".//ns:CAN-FD-FRAME-SUPPORT",p_curXpathctx)=="false"?false:true;
                            canFrameTriggering->frameTxBeHavior=getXmlElementText(".//ns:CAN-FRAME-TX-BEHAVIOR",p_curXpathctx);
                            try {
                                canFrameTriggering->identifier=std::stoul(getXmlElementText(".//ns:IDENTIFIER",p_curXpathctx));
                            } catch (std::exception &e) {
                                canFrameTriggering->identifier=0;
                            }
                            // 关联Frame
                            std::string frameRef;
                            try {
                                frameRef=Autosar::Stringsplit(getXmlElementText(".//ns:FRAME-REF",p_curXpathctx),"/").back();
                            } catch (std::exception &e) {
                                frameRef="";
                            }
                            if(m_canFrameMap.find(frameRef)!=m_canFrameMap.end())
                            {
                                canFrameTriggering->frame=m_canFrameMap[frameRef];
                            }
                            // 关联FramePort
                            xpathObj4=xmlXPathEvalExpression((xmlChar*)".//ns:FRAME-PORT-REF",p_curXpathctx);
                            if(xpathObj4&&xpathObj4->nodesetval&&xpathObj4->nodesetval->nodeNr)
                            {
                                nodes4=xpathObj4->nodesetval;
                                for(int l=0;l<nodes4->nodeNr;l++)
                                {
                                    node4=nodes4->nodeTab[l];
                                    std::string framePortRef;
                                    std::string connectorRef;
                                    std::string ecuRef;
                                    try {
                                        std::vector<std::string> tmpStrList=Autosar::Stringsplit((char*)xmlNodeGetContent(node4),"/");
                                        ecuRef=tmpStrList.at(tmpStrList.size()-3);
                                        connectorRef=tmpStrList.at(tmpStrList.size()-2);
                                        framePortRef=tmpStrList.back();
                                    } catch (std::exception &e) {
                                        ecuRef="";
                                        framePortRef="";
                                        connectorRef="";
                                    }
                                    Autosar::FramePortPtr framePort=nullptr;
                                    try {
                                        Autosar::EcuInstancePtr ecu=m_ecuMap[ecuRef];
                                        if(ecu!=nullptr)
                                        {
                                            Autosar::CommunicationConnectorPtr connector=ecu->connectors[connectorRef];
                                            if(connector!=nullptr)
                                            {
                                                framePort=connector->portInstances[framePortRef];
                                            }
                                        }
                                    } catch (std::exception &e) {
                                        framePort=nullptr;
                                    }
                                    if(framePort!=nullptr)
                                    {
                                        framePort->belongEcu=ecuRef;
                                        canFrameTriggering->framePort.push_back(framePort);
                                    }
                                }
                            }
                            canChannel->frameTriggerings.push_back(canFrameTriggering);
                        }
                    }
                    canCluster->physicalChannels.push_back(canChannel);
                }
            }
            m_canClusterMap.insert({canCluster->shortName,canCluster});
        }
    }
    return ArxmlLib_SUCCESS;
}

int ArxmlLib::parseLinCluster()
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:LIN-CLUSTER",p_curXpathctx);
    if(xpathObj&&xpathObj->nodesetval&&xpathObj->nodesetval->nodeNr)
    {
        nodes=xpathObj->nodesetval;
        for(int i=0;i<nodes->nodeNr;i++)
        {
            node=nodes->nodeTab[i];
            if(node->type!=XML_ELEMENT_NODE)
                continue;
            p_curXpathctx->node=node;
            Autosar::LinClusterPtr linCluster=std::make_shared<Autosar::LinCluster>();
            linCluster->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
            linCluster->baudRate=std::stoul(getXmlElementText(".//ns:BAUDRATE",p_curXpathctx));
            linCluster->protocolName=getXmlElementText(".//ns:PROTOCOL-NAME",p_curXpathctx);
            linCluster->protocolVersion=getXmlElementText(".//ns:PROTOCOL-VERSION",p_curXpathctx);
            xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:LIN-PHYSICAL-CHANNEL",p_curXpathctx);
            if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
            {
                nodes2=xpathObj2->nodesetval;
                for(int j=0;j<nodes2->nodeNr;j++)
                {
                    node2=nodes2->nodeTab[j];
                    if(node2->type!=XML_ELEMENT_NODE)
                        continue;
                    p_curXpathctx->node=node2;
                    Autosar::LinChannelPtr linChannel=std::make_shared<Autosar::LinChannel>();
                    linChannel->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
                    xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:LIN-FRAME-TRIGGERING",p_curXpathctx);
                    if(xpathObj3&&xpathObj3->nodesetval&&xpathObj3->nodesetval->nodeNr)
                    {
                        nodes3=xpathObj3->nodesetval;
                        for(int k=0;k<nodes3->nodeNr;k++)
                        {
                            node3=nodes3->nodeTab[k];
                            if(node3->type!=XML_ELEMENT_NODE)
                                continue;
                            p_curXpathctx->node=node3;
                            Autosar::LinFrameTriggeringPtr linFrameTriggering=std::make_shared<Autosar::LinFrameTriggering>();
                            linFrameTriggering->shortName=getXmlElementText(".//ns:SHORT-NAME",p_curXpathctx);
                            linFrameTriggering->checkSum=getXmlElementText(".//ns:LIN-CHECKSUM",p_curXpathctx);
                            try {
                                linFrameTriggering->indentifier=std::stoul(getXmlElementText(".//ns:IDENTIFIER",p_curXpathctx));
                            } catch (std::exception &e) {
                                linFrameTriggering->indentifier=0;
                            }
                            // 关联Frame
                            std::string frameRef;
                            try {
                                frameRef=Autosar::Stringsplit(getXmlElementText(".//ns:FRAME-REF",p_curXpathctx),"/").back();
                            } catch (std::exception &e) {
                                frameRef="";
                            }
                            if(m_linFrameMap.find(frameRef)!=m_linFrameMap.end())
                            {
                                linFrameTriggering->frame=m_linFrameMap[frameRef];
                            }
                            // 关联FramePort
                            xpathObj4=xmlXPathEvalExpression((xmlChar*)".//ns:FRAME-PORT-REF",p_curXpathctx);
                            if(xpathObj4&&xpathObj4->nodesetval&&xpathObj4->nodesetval->nodeNr)
                            {
                                nodes4=xpathObj4->nodesetval;
                                for(int l=0;l<nodes4->nodeNr;l++)
                                {
                                    node4=nodes4->nodeTab[l];
                                    std::string framePortRef;
                                    std::string connectorRef;
                                    std::string ecuRef;
                                    try {
                                        std::vector<std::string> tmpStrList=Autosar::Stringsplit((char*)xmlNodeGetContent(node4),"/");
                                        ecuRef=tmpStrList.at(tmpStrList.size()-3);
                                        connectorRef=tmpStrList.at(tmpStrList.size()-2);
                                        framePortRef=tmpStrList.back();
                                    } catch (std::exception &e) {
                                        ecuRef="";
                                        framePortRef="";
                                        connectorRef="";
                                    }
                                    Autosar::FramePortPtr framePort=nullptr;
                                    try {
                                        Autosar::EcuInstancePtr ecu=m_ecuMap[ecuRef];
                                        if(ecu!=nullptr)
                                        {
                                            Autosar::CommunicationConnectorPtr connector=ecu->connectors[connectorRef];
                                            if(connector!=nullptr)
                                            {
                                                framePort=connector->portInstances[framePortRef];
                                            }
                                        }
                                    } catch (std::exception &e) {
                                        framePort=nullptr;
                                    }
                                    if(framePort!=nullptr)
                                    {
                                        framePort->belongEcu=ecuRef;
                                        linFrameTriggering->framePort.push_back(framePort);
                                    }
                                }
                            }
                            linChannel->frameTriggerings.push_back(linFrameTriggering);
                        }
                    }
                    linCluster->physicalChannels.push_back(linChannel);
                }
            }
            m_linClusterMap.insert({linCluster->shortName,linCluster});
        }
    }
    return ArxmlLib_SUCCESS;
}

std::string ArxmlLib::getXmlElementText(const std::string &path, xmlXPathContextPtr ptr)
{
    xmlXPathObject* xpathObjSn=xmlXPathEvalExpression((const xmlChar*)path.data(),ptr);
    if(!xpathObjSn||!xpathObjSn->nodesetval||!xpathObjSn->nodesetval->nodeNr)
        return "";
    xmlNodeSet* nodesSn=xpathObjSn->nodesetval;
    xmlNode* nodeSn=nodesSn->nodeTab[0];
    if(nodeSn->type!=XML_ELEMENT_NODE)
        return "";
    xmlChar* contentSn=xmlNodeGetContent(nodeSn);
    if(!contentSn)
        return "";
    std::string text((const char*)contentSn);
    xmlFree(contentSn);
    xmlXPathFreeObject(xpathObjSn);
    return text;
}

std::string ArxmlLib::getXmlElementText(const std::string &path, xmlXPathObjectPtr ptr)
{
    if(!ptr||!ptr->nodesetval||ptr->nodesetval->nodeNr==0)
        return "";
    auto node=p_curXpathctx->node;
    p_curXpathctx->node=ptr->nodesetval->nodeTab[0];
    std::string valueStr=getXmlElementText(path,p_curXpathctx);
    p_curXpathctx->node=node;
    return  valueStr;
}

std::string ArxmlLib::getXmlElementTagText(const std::string &path, const std::string &target, xmlXPathContextPtr ptr)
{
    xmlXPathObject* xpathObjSn=xmlXPathEvalExpression((const xmlChar*)path.data(),ptr);
    if(!xpathObjSn||!xpathObjSn->nodesetval||!xpathObjSn->nodesetval->nodeNr)
        return "";
    xmlNodeSet* nodesSn=xpathObjSn->nodesetval;
    xmlNode* nodeSn=nodesSn->nodeTab[0];
    if(nodeSn->type!=XML_ELEMENT_NODE)
        return "";
    xmlChar* contentSn=xmlGetProp(nodeSn, BAD_CAST target.data());
    if(!contentSn)
        return "";
    std::string text((const char*)contentSn);
    xmlFree(contentSn);
    xmlXPathFreeObject(xpathObjSn);
    return text;
}

std::vector<double> ArxmlLib::getVValueContents(const std::string &path, xmlXPathContextPtr ptr)
{
    std::vector<double> results;
    xmlXPathObject* xpathObjSn=xmlXPathEvalExpression((const xmlChar*)path.data(),ptr);
    if(!xpathObjSn||!xpathObjSn->nodesetval||!xpathObjSn->nodesetval->nodeNr)
        return results;
    xmlNodeSet* nodesSn=xpathObjSn->nodesetval;
    for(int i=0;i<nodesSn->nodeNr;i++)
    {
        xmlNode* node=nodesSn->nodeTab[i];
        xmlChar *content=xmlNodeGetContent(node);
        if(!content)
            continue;
        double v=std::stod(std::string((const char*)content));
        results.push_back(v);
    }
    return results;
}
