#include "autosararxmlparser.h"

#include <iostream>
#include <libxml/xpathInternals.h>
#include <libxml/parser.h>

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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//COMPU-SCALE",p_curXpathPtr);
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
        compuScalePtr->lowerlimit=std::stoll((const char*)content);
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析VT
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//UPPER-LIMIT",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//COMPU-SCALE",p_curXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<xpathObj->nodesetval->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        p_curXpathPtr->node=node;
        AutosarCompuScalePtr compuScalePtr=std::make_shared<AutosarCompuScale>();
        // 解析SHORT-LABEL
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//SHORT-LABEL",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        xmlChar *content=xmlNodeGetContent(node2);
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
        compuScalePtr->lowerlimit=std::stoll((const char*)content);
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析VT
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//UPPER-LIMIT",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        compuScalePtr->upperlimit=std::stoll((const char*)content);
        xmlXPathFreeObject(xpathObj2);
        xmlFree(content);

        // 解析COMPU-NUMERATOR
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//COMPU-NUMERATOR",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        for(int j=0;j<xpathObj2->nodesetval->nodeNr;j++)
        {
            node2=nodes2->nodeTab[j];
            xmlXPathObject* xpathObj3=xmlXPathEvalExpression((xmlChar*)".//V",p_curXpathPtr);;
            if(!xpathObj3)
                return false;
            xmlNodeSet* nodes3=xpathObj3->nodesetval;

        }
    }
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
        m_basetypeMap.insert({swBasetypePtr->shortname,swBasetypePtr});
    }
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
        m_compuMethodMap.insert({compumethodPtr->shortname,compumethodPtr});

        // 解析UNIT-REF有的COMPU-METHOD可能没有
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//UNIT-REF",p_curXpathPtr);
        if(xpathObj)
        {
            nodes2=xpathObj2->nodesetval;
            node2=nodes2->nodeTab[0];
            std::string refpath=(const char*)xmlNodeGetContent(node2);
            std::vector<std::string> refList=splitString(refpath,".");
            compumethodPtr->unit=refList.back();
        }
    }
    return true;
}
