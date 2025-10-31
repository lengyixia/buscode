#include "autosararxmlparser.h"

#include <libxml/xpathInternals.h>
#include <libxml/parser.h>
#include <QVariant>
#include <QDebug>

AutosarArxmlParser::AutosarArxmlParser()
{

}

bool AutosarArxmlParser::initParser(const QString &filePath)
{
    // 打开一个Arxml文件
    p_arxmlDocPtr=xmlReadFile(filePath.toUtf8().data(),nullptr,0);
    if(!p_arxmlDocPtr)
    {
        xmlCleanupParser();
        return false;
    }

    p_curXpathPtr=xmlXPathNewContext(p_arxmlDocPtr);
    if(!p_curXpathPtr)
    {
        xmlFreeDoc(p_arxmlDocPtr);
        p_arxmlDocPtr=nullptr;
        return false;
    }

    xmlNodePtr rootPtr=xmlDocGetRootElement(p_arxmlDocPtr);
    if(!rootPtr)
    {
        xmlFreeDoc(p_arxmlDocPtr);
        p_arxmlDocPtr=nullptr;
        return false;
    }

    QString xmlns;
    if(!parseFileXMLNNode(xmlns,rootPtr))
    {
        xmlFreeDoc(p_arxmlDocPtr);
        p_arxmlDocPtr=nullptr;
        xmlFreeNode(rootPtr);
        return false;
    }

    if(xmlXPathRegisterNs(this->p_curXpathPtr,(const xmlChar*)"ns",(const xmlChar*)xmlns.toLatin1().data()))
    {

        fprintf(stderr, "命名空间注册失败\n");
        xmlXPathFreeContext(this->p_curXpathPtr);
        xmlFreeDoc(p_arxmlDocPtr);
        xmlCleanupParser();
        return false;
    }
    if(!parseDataTypesNode())
        return false;
    if(!parseUnitNode())
        return false;
    if(!parseCompuMethodsNode())
        return false;
    if(!parseSystemSignalsNode())
        return false;
    if(!parseISignal())
        return false;
    if(!parseISignalGroupsNode())
        return false;
    if(!parseIsignalIPduNode())
        return false;
    if(!parsePduNode())
        return false;
    if(!parseFlexrayFrameNode())
        return false;
    if(!parseFlexrayCommunicationConnector())
        return false;
    if(!parseFlexrayCluster())
        return false;
    return true;
}

bool AutosarArxmlParser::parseFileXMLNNode(QString &xmln, xmlNodePtr rootNodePtr)
{
    for (xmlNodePtr curNode=rootNodePtr;curNode;curNode=curNode->next)
    {
        if (curNode->type==XML_ELEMENT_NODE)
        {
            // 遍历节点的命名空间
            for (xmlNsPtr ns=curNode->nsDef;ns;ns=ns->next) {
                if (!ns->prefix)
                {
                    xmln=(const char*)ns->href;
                }
            }
        }
    }
    return true;
}

bool AutosarArxmlParser::parseDataTypesNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:SW-BASE-TYPE",p_curXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        AutosarSwBaseTypePtr swBasetypePtr=std::make_shared<AutosarSwBaseType>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        // 切换上下文环境置SW-BASE-TYPE标签
        p_curXpathPtr->node=node;
        // 解析SHORT-NAME
        swBasetypePtr->shortname=getXmlElementText(".//ns:SHORT-NAME",p_curXpathPtr);
        // 解析CATEGORY
        swBasetypePtr->category=getXmlElementText(".//ns:CATEGORY",p_curXpathPtr);
        // 解析BASE-TYPE-ENCODING
        swBasetypePtr->basetypeEncoding=getXmlElementText(".//ns:BASE-TYPE-ENCODING",p_curXpathPtr);
        // 解析BASE-TYPE-SIZE
        swBasetypePtr->basetypeSize=getXmlElementText(".//ns:BASE-TYPE-SIZE",p_curXpathPtr).toUInt();
        m_basetypeMap.insert(swBasetypePtr->shortname,swBasetypePtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseUnitNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:UNIT",p_curXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        AutosarUnitPtr unitPtr=std::make_shared<AutosarUnit>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        // 切换上下文环境置SW-BASE-TYPE标签
        p_curXpathPtr->node=node;
        // 解析SHORT-NAME
        unitPtr->shortname=getXmlElementText(".//ns:SHORT-NAME",p_curXpathPtr);
        // 解析CATEGORY
        unitPtr->displayname=getXmlElementText(".//ns:DISPLAY-NAME",p_curXpathPtr);
        m_unitMap.insert(unitPtr->shortname,unitPtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseCompuMethodsNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:COMPU-METHOD",p_curXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        AutosarCompuMethodPtr compumethodPtr=std::make_shared<AutosarCompuMethod>();
        // 切换上下文环境置COMPU-METHOD标签
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathPtr->node=node;
        // 解析SHORT-NAME
        compumethodPtr->shortname=getXmlElementText(".//ns:SHORT-NAME",p_curXpathPtr);
        // 解析CATEGORY
        compumethodPtr->category=getXmlElementText(".//ns:CATEGORY",p_curXpathPtr);
        // COMPU-SCALE
        if(compumethodPtr->category=="TEXTTABLE")
        {
            fillTextTableCompuScales(compumethodPtr->compuscaleVec);
        }
        else if(compumethodPtr->category=="LINEAR"||compumethodPtr->category=="SCALE_LINEAR")
        {
            fillLinearCompuScales(compumethodPtr->compuscaleVec);
        }
        else if(compumethodPtr->category=="SCALE_LINEAR_AND_TEXTTABLE")
        {
            fillScaleLinearAndTextTable(compumethodPtr->compuscaleVec);
        }
        p_curXpathPtr->node=node;
        // 解析UNIT-REF有的COMPU-METHOD可能没有
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:UNIT-REF",p_curXpathPtr);
        if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2=xpathObj2->nodesetval;
            node2=nodes2->nodeTab[0];
            xmlChar *content=xmlNodeGetContent(node2);
            if(content)
            {
                QString refpath=(const char*)content;
                QStringList refList=refpath.split("/");
                if(m_unitMap.contains(refList.last()))
                {
                    compumethodPtr->unit=m_unitMap[refList.last()]->displayname;
                }
            }
            xmlXPathFreeObject(xpathObj2);
        }
        m_compuMethodMap.insert(compumethodPtr->shortname,compumethodPtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseSystemSignalsNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr="//ns:SYSTEM-SIGNAL";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_curXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return false;
    }

    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        AutosarSystemSignalPtr systemSignalPtr=std::make_shared<AutosarSystemSignal>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        QString snmStr(".//ns:SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        // 提取CATEGORY
        QString ctgStr(".//ns:CATEGORY");
        systemSignalPtr->category=getXmlElementText(ctgStr,p_curXpathPtr);
        //提取 DYNAMIC-LENGTH
        QString dirStr(".//ns:DYNAMIC-LENGTH");
        auto dynmic=getXmlElementText(dirStr,p_curXpathPtr);
        systemSignalPtr->dyanmicLength=QVariant(dynmic).toBool();
        m_systemMap.insert(name,systemSignalPtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseISignal()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr="//ns:I-SIGNAL";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_curXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return false;
    }

    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        AutosarIsignalPtr isignalPtr=std::make_shared<AutosarIsignal>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        isignalPtr->shortname=getXmlElementText(".//ns:SHORT-NAME",p_curXpathPtr);
        //提取 DATA-TYPE-POLICY
        isignalPtr->dataTypePolicy=getXmlElementText(".//ns:DATA-TYPE-POLICY",p_curXpathPtr);
        // 提取INIT-VALUE
        xmlXPathObject* xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:INIT-VALUE",p_curXpathPtr);
        if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
        {
            xmlNode *node2=xpathObj2->nodesetval->nodeTab[0];
            this->p_curXpathPtr->node=node2;
            isignalPtr->initValue=getXmlElementText(".//ns:VALUE",p_curXpathPtr).toDouble();
        }
        this->p_curXpathPtr->node=node;
        // 解析LENGTH
        isignalPtr->length=getXmlElementText(".//ns:LENGTH",this->p_curXpathPtr).toUInt();
        // 提取对应的DataType
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:SW-DATA-DEF-PROPS-CONDITIONAL",p_curXpathPtr);
        if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
        {
            xmlNode *node2=xpathObj2->nodesetval->nodeTab[0];
            this->p_curXpathPtr->node=node2;
            QString typerefPath=getXmlElementText(".//ns:BASE-TYPE-REF",p_curXpathPtr);
            QString typeName=typerefPath.split("/").last();
            if(m_basetypeMap.contains(typeName))
            {
                isignalPtr->baseType=m_basetypeMap[typeName];
            }
            QString compumethodPath=getXmlElementText(".//ns:COMPU-METHOD-REF",p_curXpathPtr);
            QString compumethodName=compumethodPath.split("/").last();
            if(m_compuMethodMap.contains(compumethodName))
            {
                isignalPtr->compuMethod=m_compuMethodMap[compumethodName];
            }
            xmlXPathFreeObject(xpathObj2);
        }
        this->p_curXpathPtr->node=node;
        // 匹配SYSTEM-SIGNAL
        QString systemPath=getXmlElementText(".//ns:SYSTEM-SIGNAL-REF",p_curXpathPtr).split("/").last();
        if(m_systemMap.contains(systemPath))
        {
            isignalPtr->systemSignal=m_systemMap[systemPath];
        }
        m_isignalMap.insert(isignalPtr->shortname,isignalPtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseISignalGroupsNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:I-SIGNAL-GROUP",this->p_curXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return false;
    }
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        AutosarIsignalGroupPtr isignalGroupPtr=std::make_shared<AutosarIsignalGroup>();
        node=nodes->nodeTab[i];
        this->p_curXpathPtr->node=node;
        // 解析shortname
        isignalGroupPtr->shortname=getXmlElementText(".//ns:SHORT-NAME",this->p_curXpathPtr);
        // 解析包含的所有isignal，如果signalGroup中没有signal则返回
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:I-SIGNAL-REF",this->p_curXpathPtr);
        if(!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
        {
            xmlXPathFreeObject(xpathObj);
            continue;
        }
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<nodes2->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            QString isignalRef=QString((char *)xmlNodeGetContent(node2)).split("/").last();
            if(m_isignalMap.contains(isignalRef))
            {
                isignalGroupPtr->signalList.append(m_isignalMap[isignalRef]);
            }
        }
        xmlXPathFreeObject(xpathObj2);
        m_iSigGroupMap.insert(isignalGroupPtr->shortname,isignalGroupPtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseIsignalIPduNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    //提取 I-SIGNAL-I-PDU信息
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:I-SIGNAL-I-PDU",this->p_curXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return false;
    }
    //解析
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        AutosarISigIPduInfoPtr isignalIpduInfo=std::make_shared<AutosarISigIPduInfo>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        QString snmStr(".//ns:SHORT-NAME");
        isignalIpduInfo->shortname=getXmlElementText(snmStr,p_curXpathPtr);
        //提取lenth
        QString lenStr(".//ns:LENGTH");
        isignalIpduInfo->length=getXmlElementText(lenStr,p_curXpathPtr).toUInt();
        //提取TIME-OFFSET
        QString str(".//ns:TIME-OFFSET");
        auto obj=xmlXPathEvalExpression((xmlChar*)str.toUtf8().data(),p_curXpathPtr);
        str=".//ns:VALUE";
        str=getXmlElementText(str,obj);
        isignalIpduInfo->timeOffset=str.toFloat();
        str=".//ns:TIME-PERIOD";
        obj=xmlXPathEvalExpression((xmlChar*)str.toUtf8().data(),p_curXpathPtr);
        str=".//ns:VALUE";
        str=getXmlElementText(str,obj);
        isignalIpduInfo->timeCycle=str.toFloat();
        xmlXPathFreeObject(obj);
        str=".//ns:I-SIGNAL-TO-I-PDU-MAPPING";
        obj=xmlXPathEvalExpression((xmlChar*)str.toUtf8().data(),p_curXpathPtr);
        if(!obj||!obj->nodesetval)
        {
            continue;
        }
        auto nd=obj->nodesetval;
        for(int j=0;j<nd->nodeNr;j++)
        {
            AutosarSigToPduMapping sigToPduMappingPtr;
            auto hs=nd->nodeTab[j];
            if(hs->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
                continue;
            p_curXpathPtr->node=hs;
            auto sigRefStr=getXmlElementText(".//ns:I-SIGNAL-REF",p_curXpathPtr);
            if(!sigRefStr.isEmpty())
            {
                auto refstr=sigRefStr.split("/",Qt::SkipEmptyParts).last();
                if(m_isignalMap.contains(refstr))
                {
                    sigToPduMappingPtr.iSignal=m_isignalMap[refstr];
                }
            }
            sigRefStr=getXmlElementText(".//ns:I-SIGNAL-GROUP-REF",p_curXpathPtr);
            if(!sigRefStr.isEmpty())
            {
                auto refstr=sigRefStr.split("/",Qt::SkipEmptyParts).last();
                if(m_iSigGroupMap.contains(refstr))
                {
                    sigToPduMappingPtr.iSignalGroup=m_iSigGroupMap[refstr];
                }
            }
            sigToPduMappingPtr.startPosition=getXmlElementText(".//ns:START-POSITION",this->p_curXpathPtr).toUInt();
            sigToPduMappingPtr.byteOrder=getXmlElementText(".//ns:PACKING-BYTE-ORDER",this->p_curXpathPtr);
            // 解析Transfer-Property如果有的话
            sigToPduMappingPtr.transferProperty=getXmlElementText(".//ns:TRANSFER-PROPERTY",this->p_curXpathPtr);
            sigToPduMappingPtr.ubBitPosition=getXmlElementText(".//ns:UPDATE-INDICATION-BIT-POSITION",this->p_curXpathPtr).toUInt();
            isignalIpduInfo->signalToPduMappings.append(sigToPduMappingPtr);
        }
        xmlXPathFreeObject(obj);
        m_iSigIPduInfoMap.insert(isignalIpduInfo->shortname,isignalIpduInfo);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parsePduNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr="//ns:DCM-I-PDU|//ns:N-PDU|//ns:GENERAL-PURPOSE-PDU";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_curXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return false;
    }
    //解析PDU
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        AutosarPDUInfoPtr pduInfoPtr=std::make_shared<AutosarPDUInfo>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        // 这里对COMPU-METHOD的UUID属性没有进行存储，后续如果该属性需要再进行存储
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        QString snmStr(".//ns:SHORT-NAME");
        pduInfoPtr->shortname=getXmlElementText(snmStr,p_curXpathPtr);
        //提取lenth
        QString lenStr(".//ns:LENGTH");
        pduInfoPtr->bitlen=getXmlElementText(lenStr,p_curXpathPtr).toUInt();
        m_pduInfoMap.insert(pduInfoPtr->shortname,pduInfoPtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseFlexrayFrameNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    std::string xpathExpr="//ns:FLEXRAY-FRAME";
    xpathObj=xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_curXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return false;
    }
    //解析PDU
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        AutosarFlexrayFramePtr flexrayFramePtr=std::make_shared<AutosarFlexrayFrame>();
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        // 这里对COMPU-METHOD的UUID属性没有进行存储，后续如果该属性需要再进行存储
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        flexrayFramePtr->shortname=getXmlElementText(".//ns:SHORT-NAME",p_curXpathPtr);
        // 提取lenth
        flexrayFramePtr->framelength=getXmlElementText(".//ns:FRAME-LENGTH",p_curXpathPtr).toUInt();
        // 提取PDU-TO-FRAME-MAPPINGS
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:PDU-TO-FRAME-MAPPING",this->p_curXpathPtr);
        if(!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
        {
            continue;
        }
        // 一个Frame中可能会有多个pdu
        nodes2=xpathObj2->nodesetval;
        for(int i=0;i<nodes2->nodeNr;i++)
        {
            AutosarPduToFrameMappingPtr pduToFrameMappingPtr=std::make_shared<AutosarPduToFrameMapping>();
            node2=nodes2->nodeTab[i];
            this->p_curXpathPtr->node=node2;
            // 解析PACKING-BYTE-ORDER
            pduToFrameMappingPtr->shortname=getXmlElementText(".//ns:PACKING-BYTE-ORDER",this->p_curXpathPtr);
            // START-POSITION
            pduToFrameMappingPtr->startPosition=getXmlElementText(".//ns:START-POSITION",this->p_curXpathPtr).toUInt();
            // 解析PDU
            QString pduRef=getXmlElementText(".//ns:PDU-REF",this->p_curXpathPtr).split("/").last();
            QString pduType=getXmlElementTagText(".//ns:PDU-REF","DEST",this->p_curXpathPtr).split("/").last();
            if(pduType=="I-SIGNAL-I-PDU")
            {
                if(m_iSigIPduInfoMap.contains(pduRef))
                {
                    pduToFrameMappingPtr->isigIPduMapping=m_iSigIPduInfoMap[pduRef];
                }
            }
            else
            {
                if(m_pduInfoMap.contains(pduRef))
                {
                    pduToFrameMappingPtr->pduInfoMapping=m_pduInfoMap[pduRef];
                }
            }
            flexrayFramePtr->pduToFrameMapping.append(pduToFrameMappingPtr);
        }
        xmlXPathFreeObject(xpathObj2);
        m_frameMap.insert(flexrayFramePtr->shortname,flexrayFramePtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseFlexrayCommunicationConnector()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:FLEXRAY-COMMUNICATION-CONNECTOR",this->p_curXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return false;
    }
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        AutosarFlexrayCommunicationConnectorPtr flexrayCommunicationConnectorPtr=std::make_shared<AutosarFlexrayCommunicationConnector>();
        node=nodes->nodeTab[i];
        this->p_curXpathPtr->node=node;
        // 解析SHORT-NAME
        flexrayCommunicationConnectorPtr->shortname=getXmlElementText(".//ns:SHORT-NAME",this->p_curXpathPtr);
        AutosarFlexrayEcuPtr flexrayEcuPtr=std::make_shared<AutosarFlexrayEcu>();
        m_flexrayEcuMap.insert(flexrayCommunicationConnectorPtr->shortname,flexrayEcuPtr);
        // 解析Frame-Port
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:FRAME-PORT",this->p_curXpathPtr);
        if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
        {
            nodes2=xpathObj2->nodesetval;
            for(int j=0;j<nodes2->nodeNr;j++)
            {
                node2=nodes2->nodeTab[j];
                this->p_curXpathPtr->node=node2;
                // 解析SHORT-NAME
                QString shortname=getXmlElementText(".//ns:SHORT-NAME",this->p_curXpathPtr);
                // 解析COMMUNICATION-DIRECTION
                bool direction=getXmlElementText(".//ns:COMMUNICATION-DIRECTION",this->p_curXpathPtr)=="OUT"?true:false;
                flexrayCommunicationConnectorPtr->m_framePortMap.insert(shortname,direction);
            }
            xmlXPathFreeObject(xpathObj2);
            this->p_curXpathPtr->node=node;
        }
        m_flexrayCommunicationMap.insert(flexrayCommunicationConnectorPtr->shortname,flexrayCommunicationConnectorPtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseFlexrayCluster()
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:FLEXRAY-CLUSTER",this->p_curXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return false;
    }
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        this->p_curXpathPtr->node=node;
        // 解析FrameTriggerings
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:FLEXRAY-FRAME-TRIGGERING",this->p_curXpathPtr);
        if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
        {
            nodes2=xpathObj2->nodesetval;
            for(int j=0;j<nodes2->nodeNr;j++)
            {
                node2=nodes2->nodeTab[j];
                this->p_curXpathPtr->node=node2;
                // 解析FRAME-REF
                QString frameRef=getXmlElementText(".//ns:FRAME-REF",this->p_curXpathPtr).split("/").last();
                if(frameRef.isEmpty()||!m_frameMap.contains(frameRef))
                    continue;
                AutosarFlexrayFramePtr framePtr=m_frameMap[frameRef];
                if(!framePtr)
                    continue;
                // 解析BASE-CYCLE
                uint baseCycle=getXmlElementText(".//ns:BASE-CYCLE",this->p_curXpathPtr).toUInt();
                // 解析CYCLE-REPETITION
                QString cycleRepetition=getXmlElementText(".//ns:CYCLE-REPETITION",this->p_curXpathPtr);
                // 解析SLOT-ID
                uint slotid=getXmlElementText(".//ns:SLOT-ID",this->p_curXpathPtr).toUInt();
                // 解析Frame-Port-Ref
                xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:FRAME-PORT-REF",this->p_curXpathPtr);
                if(xpathObj3&&xpathObj3->nodesetval&&xpathObj3->nodesetval->nodeNr)
                {
                    nodes3=xpathObj3->nodesetval;
                    for(int k=0;k<nodes3->nodeNr;k++)
                    {
                        FrameInfoPtr frameInfoPtr=std::make_shared<FrameInfo>();
                        frameInfoPtr->slotid=slotid;
                        frameInfoPtr->framePtr=framePtr;
                        frameInfoPtr->baseCycle=baseCycle;
                        frameInfoPtr->cycleRepetition=cycleRepetition;
                        node3=nodes3->nodeTab[k];
                        QStringList framePortRefList=QString((char*)xmlNodeGetContent(node3)).split("/");
                        if(framePortRefList.size()<2)
                            continue;
                        QString framePortName=framePortRefList.last();
                        framePortRefList.pop_back();
                        QString ecuName=framePortRefList.last();
                        if(!m_flexrayEcuMap.contains(ecuName)||!m_flexrayCommunicationMap.contains(ecuName))
                            continue;
                        auto &framePortMap=m_flexrayCommunicationMap[ecuName]->m_framePortMap;
                        if(!framePortMap.contains(framePortName))
                            continue;
                        auto direction=framePortMap[framePortName];
                        if(direction)
                        {
                            m_flexrayEcuMap[ecuName]->txFrames.append(frameInfoPtr);
                        }
                        else
                        {
                            m_flexrayEcuMap[ecuName]->rxFrames.append(frameInfoPtr);
                        }
                    }
                    xmlXPathFreeObject(xpathObj3);
                }
            }
            xmlXPathFreeObject(xpathObj2);
        }
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::fillTextTableCompuScales(std::vector<AutosarCompuScalePtr> &compuscaleVec)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xpathObj=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-SCALE",p_curXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        AutosarCompuScalePtr compuScalePtr=std::make_shared<AutosarCompuScale>();
        // 切换上下文环境置COMPU-SCALE标签
        node=nodes->nodeTab[i];
        p_curXpathPtr->node=node;
        // 解析VT
        compuScalePtr->compuConst=getXmlElementText(".//ns:VT",p_curXpathPtr);
        // 解析LOWER-LIMIT
        compuScalePtr->lowerlimit=getXmlElementText(".//ns:LOWER-LIMIT",p_curXpathPtr).toLongLong();
        // 解析UPPER-LIMIT
        compuScalePtr->upperlimit=getXmlElementText(".//ns:UPPER-LIMIT",p_curXpathPtr).toLongLong();
        compuscaleVec.push_back(compuScalePtr);
    }
    return true;
}

bool AutosarArxmlParser::fillLinearCompuScales(std::vector<AutosarCompuScalePtr> &compuscaleVec)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-SCALE",p_curXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathPtr->node=node;
        AutosarCompuScalePtr compuScalePtr=std::make_shared<AutosarCompuScale>();
        // 解析LOWER-LIMIT
        compuScalePtr->lowerlimit=getXmlElementText(".//ns:LOWER-LIMIT",p_curXpathPtr).toLongLong();
        // 解析UPPER-LIMIT
        compuScalePtr->upperlimit=getXmlElementText(".//ns:UPPER-LIMIT",p_curXpathPtr).toLongLong();
        // 解析COMPU-NUMERATOR
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-NUMERATOR",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<xpathObj2->nodesetval->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            // 切换上下文环境至COMPU-NUMERATOR，准备解析分子多项式
            p_curXpathPtr->node=node2;
            xmlXPathObject* xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:V",p_curXpathPtr);;
            if(!xpathObj3)
                continue;
            xmlNodeSet* nodes3=xpathObj3->nodesetval;
            for(int k=0;k<xpathObj3->nodesetval->nodeNr;k++)
            {
                xmlNode *node3=nodes3->nodeTab[k];
                xmlChar* content=xmlNodeGetContent(node3);
                if(content)
                {
                    double value=std::stod((const char*)xmlNodeGetContent(node3));
                    compuScalePtr->numberList.push_back(value);
                    xmlFree(content);
                }
            }
        }
        p_curXpathPtr->node=node;
        // 解析COMPU-DENOMINATOR
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-DENOMINATOR",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<xpathObj2->nodesetval->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            // 切换上下文环境至COMPU-DENOMINATOR，准备解析分子多项式
            p_curXpathPtr->node=node2;
            xmlXPathObject* xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:V",p_curXpathPtr);;
            if(!xpathObj3)
                continue;
            xmlNodeSet* nodes3=xpathObj3->nodesetval;
            for(int k=0;k<xpathObj3->nodesetval->nodeNr;k++)
            {
                xmlNode *node3=nodes3->nodeTab[k];
                xmlChar* content=xmlNodeGetContent(node3);
                if(content)
                {
                    double value=std::stod((const char*)xmlNodeGetContent(node3));
                    compuScalePtr->denominatorList.push_back(value);
                    xmlFree(content);
                }
            }
        }
        compuscaleVec.push_back(compuScalePtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::fillScaleLinearAndTextTable(std::vector<AutosarCompuScalePtr> &compuscaleVec)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-SCALE",p_curXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathPtr->node=node;
        AutosarCompuScalePtr compuScalePtr=std::make_shared<AutosarCompuScale>();
        // 解析LOWER-LIMIT
        compuScalePtr->lowerlimit=getXmlElementText(".//ns:LOWER-LIMIT",p_curXpathPtr).toLongLong();
        // 解析UPPER-LIMIT
        compuScalePtr->upperlimit=getXmlElementText(".//ns:UPPER-LIMIT",p_curXpathPtr).toLongLong();
        // 解析COMPU-NUMERATOR
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-NUMERATOR",p_curXpathPtr);
        if (xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
        {
            nodes2=xpathObj2->nodesetval;
            for(int j=0;j<xpathObj2->nodesetval->nodeNr;j++)
            {
                node2=nodes2->nodeTab[j];
                // 切换上下文环境至COMPU-NUMERATOR，准备解析分子多项式
                p_curXpathPtr->node=node2;
                xmlXPathObject* xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:V",p_curXpathPtr);;
                if(!xpathObj3)
                    continue;
                xmlNodeSet* nodes3=xpathObj3->nodesetval;
                for(int k=0;k<xpathObj3->nodesetval->nodeNr;k++)
                {
                    xmlNode *node3=nodes3->nodeTab[k];
                    xmlChar* content=xmlNodeGetContent(node3);
                    if(content)
                    {
                        double value=std::stod((const char*)xmlNodeGetContent(node3));
                        compuScalePtr->numberList.push_back(value);
                        xmlFree(content);
                    }
                }
            }
        }
        p_curXpathPtr->node=node;
        // 解析COMPU-DENOMINATOR
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:COMPU-DENOMINATOR",p_curXpathPtr);
        if (xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
        {
            nodes2=xpathObj2->nodesetval;
            for(int j=0;j<xpathObj2->nodesetval->nodeNr;j++)
            {
                node2=nodes2->nodeTab[j];
                // 切换上下文环境至COMPU-DENOMINATOR，准备解析分子多项式
                p_curXpathPtr->node=node2;
                xmlXPathObject* xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:V",p_curXpathPtr);;
                if(!xpathObj3)
                    continue;
                xmlNodeSet* nodes3=xpathObj3->nodesetval;
                for(int k=0;k<xpathObj3->nodesetval->nodeNr;k++)
                {
                    xmlNode *node3=nodes3->nodeTab[k];
                    xmlChar* content=xmlNodeGetContent(node3);
                    if(content)
                    {
                        double value=std::stod((const char*)xmlNodeGetContent(node3));
                        compuScalePtr->denominatorList.push_back(value);
                        xmlFree(content);
                    }
                }
            }
        }

        compuScalePtr->compuConst=getXmlElementText(".//ns:VT",p_curXpathPtr);
        compuscaleVec.push_back(compuScalePtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

QString AutosarArxmlParser::getXmlElementText(const QString &path, xmlXPathContextPtr ptr)
{
    xmlXPathObject* xpathObjSn=xmlXPathEvalExpression((const xmlChar*)path.toUtf8().data(),ptr);
    if(!xpathObjSn||!xpathObjSn->nodesetval||!xpathObjSn->nodesetval->nodeNr)
        return "";
    xmlNodeSet* nodesSn=xpathObjSn->nodesetval;
    xmlNode* nodeSn=nodesSn->nodeTab[0];
    if(nodeSn->type!=XML_ELEMENT_NODE)
        return "";
    xmlChar* contentSn=xmlNodeGetContent(nodeSn);
    if(!contentSn)
        return "";
    QString text((const char*)contentSn);
    xmlFree(contentSn);
    xmlXPathFreeObject(xpathObjSn);
    return text;
}

QString AutosarArxmlParser::getXmlElementText(const QString &path, xmlXPathObjectPtr ptr)
{
    if(!ptr||!ptr->nodesetval||ptr->nodesetval->nodeNr==0)
        return "";
    auto node=p_curXpathPtr->node;
    p_curXpathPtr->node=ptr->nodesetval->nodeTab[0];
    QString valueStr=getXmlElementText(path,p_curXpathPtr);
    p_curXpathPtr->node=node;
    return  valueStr;
}

QString AutosarArxmlParser::getXmlElementTagText(const QString &path, const QString &target, xmlXPathContextPtr ptr)
{
    xmlXPathObject* xpathObjSn=xmlXPathEvalExpression((const xmlChar*)path.toUtf8().data(),ptr);
    if(!xpathObjSn||!xpathObjSn->nodesetval||!xpathObjSn->nodesetval->nodeNr)
        return "";
    xmlNodeSet* nodesSn=xpathObjSn->nodesetval;
    xmlNode* nodeSn=nodesSn->nodeTab[0];
    if(nodeSn->type!=XML_ELEMENT_NODE)
        return "";
    xmlChar* contentSn=xmlGetProp(nodeSn, BAD_CAST target.toLatin1().data());
    if(!contentSn)
        return "";
    QString text((const char*)contentSn);
    xmlFree(contentSn);
    xmlXPathFreeObject(xpathObjSn);
    return text;
}


