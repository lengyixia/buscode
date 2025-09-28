#include "arxmllib.h"

#include <libxml/xpathInternals.h>
#include <libxml/parser.h>
#include "return_value_defs.h"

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
    return ArxmlLibReturnType::ArxmlLib_SUCCESS;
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
        swBasetypePtr->absoluteSize=std::stoull(getXmlElementText(".//ns:BASE-TYPE-SIZE",p_curXpathctx));
        m_swBaseMap.insert({swBasetypePtr->shortName,swBasetypePtr});
    }
    xmlXPathFreeObject(xpathObj);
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
