#include "autosararxmlparser.h"
#include <iostream>

AutosarArxmlParser::AutosarArxmlParser()
{

}

bool AutosarArxmlParser::initParser(const char *filePath)
{
    // 打开一个Arxml文件
    xmlDoc *arxmlDoc=xmlReadFile(filePath,nullptr,0);
    if(!arxmlDoc)
    {
        std::cerr<<"Failed to parse XML file."<<std::endl;
        xmlCleanupParser();
        return false;
    }

}

void AutosarArxmlParser::parseDataTypesNode()
{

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

void AutosarArxmlParser::parseSignal()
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
