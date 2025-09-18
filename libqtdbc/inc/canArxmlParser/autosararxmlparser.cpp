#include "autosararxmlparser.h"
#include <iostream>
#include <libxml/xpathInternals.h>
#include <libxml/parser.h>
#include <QVariant>

//字符串分割函数
std::vector<std::string> splitString(std::string str, std::string delimiter)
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

AutosarArxmlParser::AutosarArxmlParser()
{

}

AutosarArxmlParser::~AutosarArxmlParser()
{
    if(!p_arxmlDocPtr)
    {
        delete p_arxmlDocPtr;
        p_arxmlDocPtr=nullptr;
    }
}

bool AutosarArxmlParser::initParser(const char *filePath)
{
    // 打开一个Arxml文件
    p_arxmlDocPtr=xmlReadFile(filePath,nullptr,0);
    if(!p_arxmlDocPtr)
    {
        std::cerr<<"Failed to parse XML file."<<std::endl;
        xmlCleanupParser();
        return false;
    }

    p_rootXpathPtr=xmlXPathNewContext(p_arxmlDocPtr);
    if(!p_rootXpathPtr)
    {
        std::cerr<<"Failed to parse XML file."<<std::endl;
        xmlFreeDoc(p_arxmlDocPtr);
        p_arxmlDocPtr=nullptr;
        return false;
    }

    xmlNodePtr rootPtr=xmlDocGetRootElement(p_arxmlDocPtr);
    if(!rootPtr)
    {
        std::cerr<<"Failed to get Root Node."<<std::endl;
        xmlFreeDoc(p_arxmlDocPtr);
        p_arxmlDocPtr=nullptr;
        return false;
    }

    std::string xmlns;
    if(!parseFileXMLNNode(xmlns,rootPtr))
    {
        std::cerr<<"Failed to get Root Node."<<std::endl;
        xmlFreeDoc(p_arxmlDocPtr);
        p_arxmlDocPtr=nullptr;
        xmlFreeNode(rootPtr);
        return false;
    }
    if(!xmlXPathRegisterNs(this->p_rootXpathPtr,(const xmlChar*)"ns",(const xmlChar*)xmlns.c_str()))
    {

        fprintf(stderr, "命名空间注册失败\n");
        xmlXPathFreeContext(this->p_rootXpathPtr);
        xmlFreeDoc(p_arxmlDocPtr);
        xmlCleanupParser();
        return false;
    }
    return true;

}

bool AutosarArxmlParser::parseFileXMLNNode(std::string &xmln,xmlNodePtr rootNodePtr)
{
    if(rootNodePtr)
    {
        xmlChar* nsAttr = xmlGetProp(rootNodePtr,(const xmlChar*)"xmlns");
        if (nsAttr!=nullptr)
        {
            xmln=reinterpret_cast<const char*>(nsAttr);
            xmlFree(nsAttr); // 使用完后需要释放内存
            return true;
        }
    }
    std::cout<<"xmln"<<xmln<<std::endl;
    return false;
}

bool AutosarArxmlParser::fillTextTableCompuScales(std::vector<AutosarCompuScalePtr> &compuscaleVec)
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)".//COMPU-SCALE",p_curXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        AutosarCompuScalePtr compuScalePtr=std::make_shared<AutosarCompuScale>();
        // 切换上下文环境置COMPU-SCALE标签
        node=nodes->nodeTab[i];
        p_curXpathPtr->node=node;

        // 解析SHORT-LABEL
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//SHORT-LABEL",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        xmlChar *content=xmlNodeGetContent(node2);
        if(!content)
        {
            xmlXPathFreeObject(xpathObj2);
            continue;
        }
        compuScalePtr->shortlabel=(const char*)content;
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析VT
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//VT",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(!content)
        {
            xmlXPathFreeObject(xpathObj2);
            continue;
        }
        compuScalePtr->compuConst=(const char*)content;
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析LOWER-LIMIT
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//LOWER-LIMIT",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(!content)
        {
            xmlXPathFreeObject(xpathObj2);
            continue;
        }
        compuScalePtr->lowerlimit=std::stoll((const char*)content);
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析UPPER-LIMIT
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//UPPER-LIMIT",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(!content)
        {
            xmlXPathFreeObject(xpathObj2);
            continue;
        }
        compuScalePtr->upperlimit=std::stoll((const char*)content);
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)".//COMPU-SCALE",p_curXpathPtr);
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
        // 解析SHORT-LABEL
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//SHORT-LABEL",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        xmlChar *content=xmlNodeGetContent(node2);
        if(!content)
        {
            xmlXPathFreeObject(xpathObj2);
            continue;
        }
        compuScalePtr->shortlabel=(const char*)content;
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析LOWER-LIMIT
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//LOWER-LIMIT",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(content)
        {
            compuScalePtr->lowerlimit=std::stoll((const char*)content);
            xmlFree(content);
        }
        xmlXPathFreeObject(xpathObj2);

        // 解析UPPER-LIMIT
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//UPPER-LIMIT",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(content)
        {
            compuScalePtr->upperlimit=std::stoll((const char*)content);
            xmlFree(content);
        }
        xmlXPathFreeObject(xpathObj2);

        // 解析COMPU-NUMERATOR
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//COMPU-NUMERATOR",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<xpathObj2->nodesetval->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            // 切换上下文环境至COMPU-NUMERATOR，准备解析分子多项式
            p_curXpathPtr->node=node2;
            xmlXPathObject* xpathObj3=xmlXPathEvalExpression((xmlChar*)".//V",p_curXpathPtr);;
            if(!xpathObj3)
                return false;
            xmlNodeSet* nodes3=xpathObj3->nodesetval;
            for(int k=0;k<xpathObj3->nodesetval->nodeNr;k++)
            {
                xmlNode *node3=nodes3->nodeTab[k];
                content=xmlNodeGetContent(node3);
                if(content)
                {
                    int64_t value=std::stoll((const char*)xmlNodeGetContent(node3));
                    compuScalePtr->numberList.push_back(value);
                    xmlFree(content);
                }
            }
        }
        p_curXpathPtr->node=node;

        // 解析COMPU-DENOMINATOR
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//COMPU-DENOMINATOR",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<xpathObj2->nodesetval->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            // 切换上下文环境至COMPU-DENOMINATOR，准备解析分子多项式
            p_curXpathPtr->node=node2;
            xmlXPathObject* xpathObj3=xmlXPathEvalExpression((xmlChar*)".//V",p_curXpathPtr);;
            if(!xpathObj3)
                return false;
            xmlNodeSet* nodes3=xpathObj3->nodesetval;
            for(int k=0;k<xpathObj3->nodesetval->nodeNr;k++)
            {
                xmlNode *node3=nodes3->nodeTab[k];
                content=xmlNodeGetContent(node3);
                if(content)
                {
                    int64_t value=std::stoll((const char*)xmlNodeGetContent(node3));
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

bool AutosarArxmlParser::parseDataTypesNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//SW-BASE-TYPE",p_rootXpathPtr);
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
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//SHORT-NAME",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        xmlChar *content=xmlNodeGetContent(node2);
        if(!content)
            continue;
        swBasetypePtr->shortname=(const char*)content;
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析CATEGORY
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//CATEGORY",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(!content)
            continue;
        swBasetypePtr->category=(const char*)content;
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析BASE-TYPE-ENCODING
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//BASE-TYPE-ENCODING",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(!content)
            continue;
        swBasetypePtr->basetypeEncoding=(const char*)content;
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析BASE-TYPE-SIZE
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//BASE-TYPE-ENCODING",p_curXpathPtr);
        if (xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr)
        {
            nodes2=xpathObj2->nodesetval;
            node2=nodes2->nodeTab[0];
            content=xmlNodeGetContent(node2);
            if(content)
            {
                swBasetypePtr->basetypeSize=std::stoi((const char*)content);
            }
            xmlXPathFreeObject(xpathObj2);
            xmlFree(content);
        }
        m_basetypeMap.insert(swBasetypePtr->shortname,swBasetypePtr);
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//COMPU-METHOD",p_rootXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        AutosarCompuMethodPtr compumethodPtr;
        // 切换上下文环境置COMPU-METHOD标签
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)
            continue;
        p_curXpathPtr->node=node;

        // 解析SHORT-NAME
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//SHORT-NAME",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        xmlChar *content=xmlNodeGetContent(node2);
        if(!content)
            continue;
        compumethodPtr->shortname=(const char*)content;
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析CATEGORY
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//CATEGORY",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(!content)
            continue;
        compumethodPtr->category=(const char*)content;
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // COMPU-SCALE
        if(compumethodPtr->category=="TEXTTABLE")
        {
            fillTextTableCompuScales(compumethodPtr->compuscaleVec);
        }
        else if(compumethodPtr->category=="LINEAR")
        {
            fillLinearCompuScales(compumethodPtr->compuscaleVec);
        }

        // 解析UNIT-REF有的COMPU-METHOD可能没有
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//UNIT-REF",p_curXpathPtr);
        if(xpathObj2)
        {
            nodes2=xpathObj2->nodesetval;
            node2=nodes2->nodeTab[0];
            xmlChar *content=xmlNodeGetContent(node2);
            if(content)
            {
                std::string refpath=(const char*)content;
                std::vector<std::string> refList=splitString(refpath,".");
                compumethodPtr->unit=refList.back().data();
            }
        }
        m_compuMethodMap.insert(compumethodPtr->shortname,compumethodPtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

bool AutosarArxmlParser::parseCanFrameNode()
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//CAN-FRAME",p_rootXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        AutosarCanFramePtr canFramePtr;
        // 切换上下文
        node=nodes->nodeTab[i];
        p_curXpathPtr->node=node;

        // 解析SHORT-NAME
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//SHORT-NAME",p_rootXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            return false;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        xmlChar* content=xmlNodeGetContent(node2);
        if(!content)
            continue;
        canFramePtr->shortname=(const char*)content;
        xmlFree(content);
        xmlXPathFreeObject(xpathObj2);

        // 解析DESC
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//L-2",p_rootXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            return false;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(content)
        {
            canFramePtr->shortname=(const char*)content;
            xmlFree(content);
        }
        xmlXPathFreeObject(xpathObj2);

        // 解析FRAME-LENGTH
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//FRAME-LENGTH",p_rootXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            return false;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(!content)
            continue;
        canFramePtr->frameLength=std::stoll((const char*)content);
        xmlFree(content);
        xmlXPathFreeObject(xpathObj2);

        // 解析PDU-TO-FRAME-MAPPING
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//PDU-TO-FRAME-MAPPING",p_rootXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        for(int i=0;i<nodes2->nodeNr;i++)
        {
            node2=nodes2->nodeTab[i];
            p_curXpathPtr->node=node2;
            // 解析PACKING-BYTE-ORDER
            xpathObj3=xmlXPathEvalExpression((xmlChar*)".//PACKING-BYTE-ORDER",p_rootXpathPtr);
            if (!xpathObj3||!xpathObj3->nodesetval||!xpathObj3->nodesetval->nodeNr)
                continue;
            nodes3=xpathObj3->nodesetval;
            node3=nodes3->nodeTab[0];
            content=xmlNodeGetContent(node3);
            if(content)
            {
                canFramePtr->packingByteOrder=(const char*)content;
                xmlFree(content);
            }
            xmlXPathFreeObject(xpathObj3);

            // 解析START-POSITION
            xpathObj3=xmlXPathEvalExpression((xmlChar*)".//START-POSITION",p_rootXpathPtr);
            if (!xpathObj3||!xpathObj3->nodesetval||!xpathObj3->nodesetval->nodeNr)
                continue;
            nodes3=xpathObj3->nodesetval;
            node3=nodes3->nodeTab[0];
            content=xmlNodeGetContent(node3);
            if(content)
            {
                canFramePtr->startPosition=std::stoll((const char*)content);
                xmlFree(content);
            }
            xmlXPathFreeObject(xpathObj3);

            // 解析PDU-REF
            xpathObj3=xmlXPathEvalExpression((xmlChar*)".//PDU-REF",p_rootXpathPtr);
            if (!xpathObj3||!xpathObj3->nodesetval||!xpathObj3->nodesetval->nodeNr)
                continue;
            nodes3=xpathObj3->nodesetval;
            node3=nodes3->nodeTab[0];
            content=xmlNodeGetContent(node3);
            if(content)
            {
                QString pduRef=(const char*)content;
                QStringList pduRefList=pduRef.split('.');
                QString pduKey=pduRefList.last();
                if(PduMap.find(pduKey)!=PduMap.end())
                {
                    auto pdu=PduMap[pduKey];
                    canFramePtr->pduInfo.push_back(pdu);
                }
                xmlFree(content);
            }
        }
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

void AutosarArxmlParser::parsePDU()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr=".//DCM-I-PDU|.//N-PUD";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_rootXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return;
    }
    //解析PDU
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        // 这里对COMPU-METHOD的UUID属性没有进行存储，后续如果该属性需要再进行存储
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        QString snmStr(".//SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        //提取lenth
        QString lenStr(".//LENGTH");
        auto lenth=getXmlElementText(lenStr,p_curXpathPtr);
        PduMap.insert(name,std::make_shared<tagPDUInfo>(lenth));
    }
}

void AutosarArxmlParser::parsePDUGroups()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr=".//I-SIGNAL-I-PDU-GROUP";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_rootXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return;
    }
    //解析PDU Groups
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        // 这里对COMPU-METHOD的UUID属性没有进行存储，后续如果该属性需要再进行存储
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        QString snmStr(".//SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        //提取 COMMUNICATION-DIRECTION
        QString dirStr(".//COMMUNICATION-DIRECTION");
        auto dir=getXmlElementText(dirStr,p_curXpathPtr);
        //提取包含的PDU
        QString pdustrcondi(".//I-SIGNAL-I-PDU-REF-CONDITIONAL");
        auto pducondiObj=xmlXPathEvalExpression((xmlChar*)pdustrcondi.toUtf8().data(),this->p_curXpathPtr);
        if(!pducondiObj)
            continue;
        auto pdunotes=pducondiObj->nodesetval;
        QList<PPduInfo> pdus;
        for(auto m=0;m<pdunotes->nodeNr;m++){
            auto n=pdunotes->nodeTab[m];
            p_curXpathPtr->node=n;
            QString pdustr(".//I-SIGNAL-I-PDU-REF");
            auto PduName=getXmlElementText(pdustr,p_curXpathPtr);
            auto p=PduMap.value(PduName,nullptr);
            if(!p)
                continue;
            pdus<<p;
        }

        PduGroupMap.insert(name,std::make_shared<tagPduGroup>(dir,pdus));
    }
}

void AutosarArxmlParser::parseSystemSignal()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr=".//SYSTEM-SIGNAL";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_rootXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return;
    }

    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        QString snmStr(".//SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        //提取 DYNAMIC-LENGTH
        QString dirStr(".//DYNAMIC-LENGTH");
        auto dynmic=getXmlElementText(dirStr,p_curXpathPtr);
        bool isDynamic=QVariant(dynmic).toBool();
        //提取compumethd
        QString pdustrcondi(".//COMPU-METHOD-REF");
        auto compumethdstr=getXmlElementText(pdustrcondi,p_curXpathPtr);
        QStringList strlist=compumethdstr.split("/",Qt::SkipEmptyParts);
        if(strlist.isEmpty())
            continue;
        auto compu=m_compuMethodMap[strlist.last()];
        SystemSignalMap.insert(name,std::make_shared<tagSystemSignal>(isDynamic,compu));
    }
}

void AutosarArxmlParser::parseISignal()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr=".//I-SIGNAL";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_rootXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return;
    }

    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        QString snmStr(".//SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        //提取 DATA-TYPE-POLICY
        QString dirStr(".//DATA-TYPE-POLICY");
        auto dataTypePolycy=getXmlElementText(dirStr,p_curXpathPtr);
        QString isigTypeStr(".//I-SIGNAL-TYPE");
        auto iSigType=getXmlElementText(isigTypeStr,p_curXpathPtr);
        QString sigLenStr(".//LENGTH");
        auto sigLen=getXmlElementText(sigLenStr,p_curXpathPtr).toUInt();
        QString sigBaseTypeStr(".//BASE-TYPE-REF");
        QString baseTypeStr=getXmlElementText(sigBaseTypeStr,p_curXpathPtr);
        auto list=baseTypeStr.split("/",Qt::SkipEmptyParts);

        //提取compumethd
        QString pdustrcondi(".//COMPU-METHOD-REF");
        auto compumethdstr=getXmlElementText(pdustrcondi,p_curXpathPtr);
        QStringList strlist=compumethdstr.split("/",Qt::SkipEmptyParts);
        if(strlist.isEmpty())
            continue;
        auto compu=m_compuMethodMap[strlist.last()];
    }
}

void AutosarArxmlParser::parseECUNode()
{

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
