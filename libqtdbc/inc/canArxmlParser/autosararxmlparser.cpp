#include "autosararxmlparser.h"
#include <iostream>
#include <libxml/xpathInternals.h>
#include <libxml/parser.h>
#include <QVariant>
#include <QDebug>

#include "Node.h"
#include "Message.h"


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
    p_curXpathPtr=xmlXPathNewContext(p_arxmlDocPtr);
    if(!p_rootXpathPtr||!p_curXpathPtr)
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

    if(xmlXPathRegisterNs(this->p_rootXpathPtr,(const xmlChar*)"ns",(const xmlChar*)xmlns.c_str()))
    {

        fprintf(stderr, "命名空间注册失败\n");
        xmlXPathFreeContext(this->p_rootXpathPtr);
        xmlFreeDoc(p_arxmlDocPtr);
        xmlCleanupParser();
        return false;
    }
    if(xmlXPathRegisterNs(this->p_curXpathPtr,(const xmlChar*)"ns",(const xmlChar*)xmlns.c_str()))
    {

        fprintf(stderr, "命名空间注册失败\n");
        xmlXPathFreeContext(this->p_rootXpathPtr);
        xmlFreeDoc(p_arxmlDocPtr);
        xmlCleanupParser();
        return false;
    }
    if(!parseDataTypesNode())
        return false;
    if(!parseCompuMethodsNode())
        return false;
    parseSystemSignal();
    parseISignal();
    parsePDU();
    parsePDUGroups();
    parseCanFrameNode();
    parseECUNode();
    return true;
}

void AutosarArxmlParser::copyParaToNetWork(Network *net)
{
    for(auto iter=CanECUMap.begin();iter!=CanECUMap.end();iter++){
        Vector::DBC::Node node;
        node.name=iter.key();
        //添加消息
        auto& txMsgs=iter.value()->TxFrames;
        for(auto &txMsg:txMsgs)
        {
            PMessage msg(new Message);
            msg->id=txMsg->id;
            msg->name=txMsg->ptr->shortname;
            msg->isExtended=txMsg->id&0x80000000;
            msg->frameSize=txMsg->ptr->frameLength;
            msg->multiplexorSignal=nullptr;
            msg->transmitter=node.name;
            msg->isCanfd=txMsg->isCanFd;
            net->addMessage(msg);
            //添加PDU
            auto& pdu=txMsg->ptr->pduInfo;
            for(auto pduIter=pdu.begin();pduIter!=pdu.end();pduIter++)
            {
                PPdu pdu(new Pdu);
                pdu->setName(pduIter->get()->shortname);
                pdu->triggeringName=pduIter->get()->shortname;
                pdu->parentMsg=WPMsg(msg);
                msg->addPdu(pdu);
            }
            auto ipud=txMsg->ptr->isigPduInfo;
            for(auto pduIter=ipud.begin();pduIter!=ipud.end();pduIter++)
            {

                PPdu pdu(new Pdu);
                pdu->setName(pduIter->get()->shortname);
                pdu->triggeringName=pduIter->get()->shortname;
                msg->addPdu(pdu);
                pdu->parentMsg=WPMsg(msg);
                Attribute attri;
                attri.name="TimeCycle";
                attri.valueType=AttributeValueType::Int;
                attri.integerValue=pduIter->get()->timeCycle*1000;
                msg->attributeValues.insert("CycleTime",attri);

                //添加信号
                auto& sigs=pduIter->get()->iSignals;
                for(auto& sig:sigs)
                {
                  PSignal signal(new Signal);
                    signal->name=sig.iSignal->shortname;
                    signal->multiplexedSignal=false;
                  signal->multiplexorSwitch=false;
                    signal->startBit=sig.startPosition;
                  signal->bitSize=sig.iSignal->bitleng;
                    signal->byteOrder=sig.byteOrder.compare("MOST-SIGNIFICANT-BYTE-LAST",Qt::CaseInsensitive)==0?ByteOrder::LittleEndian:ByteOrder::BigEndian;
                  //这里后续需要修改.mahg
                  signal->valueType=ValueType::Unsigned;
                    if(sig.iSignal->systemSignal->compuMethod->category.contains("LINEAR",Qt::CaseInsensitive))
                  {
                      if(sig.iSignal->systemSignal->compuMethod->compuscaleVec.empty())
                            continue;
                      signal->factor=sig.iSignal->systemSignal->compuMethod->compuscaleVec[0]->numberList.at(1);
                      signal->offset=sig.iSignal->systemSignal->compuMethod->compuscaleVec[0]->numberList.at(0);
                      signal->minimumPhysicalValue=sig.iSignal->systemSignal->compuMethod->compuscaleVec[0]->lowerlimit;
                      signal->maximumPhysicalValue=sig.iSignal->systemSignal->compuMethod->compuscaleVec[0]->upperlimit;
                    }
                    else
                    {
                        signal->factor=1.0;
                        signal->offset=0;
                        signal->minimumPhysicalValue=0;
                        signal->maximumPhysicalValue=LONG_MAX;
                    }

                    signal->unit=sig.iSignal->systemSignal->compuMethod->unit;
                    //还有些其他的属性赋值没添加

                    //
                    signal->parentMessage=msg.get();
                    signal->parentPdu=pdu.get();

                    pdu->addSignal(sig.iSignal->shortname,signal);
                    net->addSignalPointer(signal);
                    msg->addSignal(signal);
                }
            }
            node.messages.insert(msg->id,msg);
        }

        auto& rxMsgs=iter.value()->RxFrames;
        for(auto &rxMsg:rxMsgs)
        {
            PMessage msg(new Message);
            msg->id=rxMsg->id;
            msg->name=rxMsg->ptr->shortname;
            msg->isExtended=rxMsg->id&0x80000000;
            msg->frameSize=rxMsg->ptr->frameLength;
            msg->multiplexorSignal=nullptr;
            msg->isCanfd=rxMsg->isCanFd;
            net->addMessage(msg);
            //添加PDU
            auto& pdu=rxMsg->ptr->pduInfo;
            for(auto pduIter=pdu.begin();pduIter!=pdu.end();pduIter++)
            {
                PPdu pdu(new Pdu);
                pdu->setName(pduIter->get()->shortname);
                pdu->triggeringName=pduIter->get()->shortname;
                pdu->parentMsg=WPMsg(msg);
                msg->addPdu(pdu);
            }
            auto ipud=rxMsg->ptr->isigPduInfo;
            for(auto pduIter=ipud.begin();pduIter!=ipud.end();pduIter++)
            {

                PPdu pdu(new Pdu);
                pdu->setName(pduIter->get()->shortname);
                pdu->triggeringName=pduIter->get()->shortname;
                msg->addPdu(pdu);
                pdu->parentMsg=WPMsg(msg);
                Attribute attri;
                attri.name="TimeCycle";
                attri.valueType=AttributeValueType::Int;
                attri.integerValue=pduIter->get()->timeCycle*1000;
                msg->attributeValues.insert("CycleTime",attri);

                //添加信号
                auto& sigs=pduIter->get()->iSignals;
                for(auto& sig:sigs)
                {
                    PSignal signal(new Signal);
                    signal->name=sig.iSignal->shortname;
                    signal->multiplexedSignal=false;
                    signal->multiplexorSwitch=false;
                    signal->startBit=sig.startPosition;
                    signal->bitSize=sig.iSignal->bitleng;
                    signal->byteOrder=sig.byteOrder.compare("MOST-SIGNIFICANT-BYTE-LAST",Qt::CaseInsensitive)==0?ByteOrder::LittleEndian:ByteOrder::BigEndian;
                    //这里后续需要修改.mahg
                    signal->valueType=ValueType::Unsigned;
                    if(sig.iSignal->systemSignal->compuMethod->category.contains("LINEAR",Qt::CaseInsensitive))
                    {
                        if(sig.iSignal->systemSignal->compuMethod->compuscaleVec.empty())
                            continue;
                        signal->factor=sig.iSignal->systemSignal->compuMethod->compuscaleVec[0]->numberList.at(1);
                        signal->offset=sig.iSignal->systemSignal->compuMethod->compuscaleVec[0]->numberList.at(0);
                        signal->minimumPhysicalValue=sig.iSignal->systemSignal->compuMethod->compuscaleVec[0]->lowerlimit;
                        signal->maximumPhysicalValue=sig.iSignal->systemSignal->compuMethod->compuscaleVec[0]->upperlimit;
                    }
                    else
                    {
                        signal->factor=1.0;
                        signal->offset=0;
                        signal->minimumPhysicalValue=0;
                        signal->maximumPhysicalValue=LONG_MAX;
                    }

                    signal->unit=sig.iSignal->systemSignal->compuMethod->unit;
                    //还有些其他的属性赋值没添加

                    //
                    signal->parentMessage=msg.get();
                    signal->parentPdu=pdu.get();

                    pdu->addSignal(sig.iSignal->shortname,signal);
                    net->addSignalPointer(signal);
                    msg->addSignal(signal);
                }
            }
            node.messages.insert(msg->id,msg);
        }
        net->addNode(node);
    }
}

bool AutosarArxmlParser::parseFileXMLNNode(std::string &xmln,xmlNodePtr rootNodePtr)
{
    for (xmlNodePtr curNode = rootNodePtr; curNode; curNode = curNode->next) {
        if (curNode->type == XML_ELEMENT_NODE) {
            // 遍历节点的命名空间
            for (xmlNsPtr ns = curNode->nsDef; ns; ns = ns->next) {
                if (ns->prefix) {
                    std::cout << "Namespace prefix: " << (const char*)ns->prefix
                              << ", URI: " << (const char*)ns->href << std::endl;
                } else {
//                    std::cout << "Default namespace URI: " << (const char*)ns->href << std::endl;
                    xmln=(const char*)ns->href;
                }
            }
        }
    }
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

        // 解析SHORT-LABEL
        compuScalePtr->shortlabel=getXmlElementText(".//ns:SHORT-LABEL",p_curXpathPtr);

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
        // 解析SHORT-LABEL
        compuScalePtr->shortlabel=getXmlElementText(".//ns:SHORT-LABEL",p_curXpathPtr);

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
        // 解析SHORT-LABEL
        compuScalePtr->shortlabel=getXmlElementText(".//ns:SHORT-LABEL",p_curXpathPtr);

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

bool AutosarArxmlParser::parseDataTypesNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:SW-BASE-TYPE",p_rootXpathPtr);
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

bool AutosarArxmlParser::parseCompuMethodsNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    xmlXPathObject* xpathObj2;
    xmlNodeSet* nodes2;
    xmlNode* node2;
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:COMPU-METHOD",p_rootXpathPtr);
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

        // 解析UNIT-REF有的COMPU-METHOD可能没有
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:UNIT-REF",p_curXpathPtr);
        if(xpathObj2&&xpathObj2->nodesetval&&xpathObj2->nodesetval->nodeNr!=0)
        {
            nodes2=xpathObj2->nodesetval;
            node2=nodes2->nodeTab[0];
            xmlChar *content=xmlNodeGetContent(node2);
            if(content)
            {
                std::string refpath=(const char*)content;
                std::vector<std::string> refList=splitString(refpath,"/");
                compumethodPtr->unit=refList.back().data();
            }
            xmlXPathFreeObject(xpathObj2);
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
    xpathObj=xmlXPathEvalExpression((xmlChar*)"//ns:CAN-FRAME",p_rootXpathPtr);
    if (!xpathObj||!xpathObj->nodesetval||!xpathObj->nodesetval->nodeNr)
        return false;
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        AutosarCanFramePtr canFramePtr=std::make_shared<AutosarCanFrame>();
        // 切换上下文
        node=nodes->nodeTab[i];
        p_curXpathPtr->node=node;

        // 解析SHORT-NAME
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:SHORT-NAME",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        xmlChar* content=xmlNodeGetContent(node2);
        if(!content)
        {
            xmlXPathFreeObject(xpathObj2);
            continue;
        }
        canFramePtr->shortname=(const char*)content;
        xmlFree(content);
        xmlXPathFreeObject(xpathObj2);

        // 解析DESC
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:L-2",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        node2=nodes2->nodeTab[0];
        content=xmlNodeGetContent(node2);
        if(content)
        {
            canFramePtr->desc=(const char*)content;
            xmlFree(content);
        }
        xmlXPathFreeObject(xpathObj2);

        // 解析FRAME-LENGTH
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:FRAME-LENGTH",p_curXpathPtr);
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
        canFramePtr->frameLength=std::stoll((const char*)content);
        xmlFree(content);
        xmlXPathFreeObject(xpathObj2);

        // 解析PDU-TO-FRAME-MAPPING
        xpathObj2=xmlXPathEvalExpression((xmlChar*)".//ns:PDU-TO-FRAME-MAPPING",p_curXpathPtr);
        if (!xpathObj2||!xpathObj2->nodesetval||!xpathObj2->nodesetval->nodeNr)
            continue;
        nodes2=xpathObj2->nodesetval;
        for(int i=0;i<nodes2->nodeNr;i++)
        {
            node2=nodes2->nodeTab[i];
            p_curXpathPtr->node=node2;
            // 解析PACKING-BYTE-ORDER
            xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:PACKING-BYTE-ORDER",p_curXpathPtr);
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
            xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:START-POSITION",p_curXpathPtr);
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
            xpathObj3=xmlXPathEvalExpression((xmlChar*)".//ns:PDU-REF",p_curXpathPtr);
            if (!xpathObj3||!xpathObj3->nodesetval||!xpathObj3->nodesetval->nodeNr)
                continue;
            nodes3=xpathObj3->nodesetval;
            node3=nodes3->nodeTab[0];
            QString destAttr=(const char *)xmlGetProp(node3,(const xmlChar*)"DEST");
            content=xmlNodeGetContent(node3);
            if(content)
            {
                QString pduRef=(const char*)content;
                QStringList pduRefList=pduRef.split('/');
                QString pduKey=pduRefList.last();
                if(destAttr=="I-SIGNAL-I-PDU")
                {
                    if(PISigIPduMap.find(pduKey)!=PISigIPduMap.end())
                    {
                        auto isignalPdu=PISigIPduMap[pduKey];
                        canFramePtr->isigPduInfo.push_back(isignalPdu);
                    }
                }
                else
                {
                    if(PduMap.find(pduKey)!=PduMap.end())
                    {
                        auto pdu=PduMap[pduKey];
                        canFramePtr->pduInfo.push_back(pdu);
                    }
                }
                xmlFree(content);
            }
            xmlXPathFreeObject(xpathObj3);
        }
        xmlXPathFreeObject(xpathObj2);
        m_canFrameMap.insert(canFramePtr->shortname,canFramePtr);
    }
    xmlXPathFreeObject(xpathObj);
    return true;
}

void AutosarArxmlParser::parsePDU()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr=".//ns:DCM-I-PDU|.//ns:N-PDU|.//ns:GENERAL-PURPOSE-PDU";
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
        QString snmStr(".//ns:SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        //提取lenth
        QString lenStr(".//ns:LENGTH");
        auto lenth=getXmlElementText(lenStr,p_curXpathPtr).toUInt();
        PduMap.insert(name,std::make_shared<tagPDUInfo>(name,lenth));
    }
    xmlXPathFreeObject(xpathObj);

    //提取 I-SIGNAL-I-PDU信息
    xpathExpr=".//ns:I-SIGNAL-I-PDU";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_rootXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return;
    }
    //解析
    nodes=xpathObj->nodesetval;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        QString snmStr(".//ns:SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        //提取lenth
        QString lenStr(".//ns:LENGTH");
        auto lenth=getXmlElementText(lenStr,p_curXpathPtr).toUInt();
        //提取TIME-OFFSET
        QString str(".//ns:TIME-OFFSET");
        auto obj=xmlXPathEvalExpression((xmlChar*)str.toUtf8().data(),p_curXpathPtr);
        str=".//ns:VALUE";
        str=getXmlElementText(str,obj);
        float offset=str.toFloat();
        str=".//ns:TIME-PERIOD";
        obj=xmlXPathEvalExpression((xmlChar*)str.toUtf8().data(),p_curXpathPtr);
        str=".//ns:VALUE";
        str=getXmlElementText(str,obj);
        float cycle=str.toFloat();
        xmlXPathFreeObject(obj);
        str=".//ns:I-SIGNAL-TO-I-PDU-MAPPING";
        obj=xmlXPathEvalExpression((xmlChar*)str.toUtf8().data(),p_curXpathPtr);
        if(!obj||!obj->nodesetval)
        {
            xmlXPathFreeObject(obj);
            continue;
        }
        auto nd=obj->nodesetval;
        QList<SigToPduMapping> mp;
        for(int j=0;j<nd->nodeNr;j++)
        {
            auto hs=nd->nodeTab[j];
            if(hs->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
                continue;
            p_curXpathPtr->node=hs;
            auto sigRefStr=getXmlElementText(".//ns:I-SIGNAL-REF",p_curXpathPtr);
            auto byteOrderStr=getXmlElementText(".//ns:PACKING-BYTE-ORDER",p_curXpathPtr);
            auto startPositionStr=getXmlElementText(".//ns:START-POSITION",p_curXpathPtr);
            if(sigRefStr.isEmpty()||byteOrderStr.isEmpty()||startPositionStr.isEmpty())
            {
                qDebug()<<"Parse I-PDU-I-SIGNAL fail";
                continue;
            }
            auto refstr=sigRefStr.split("/",Qt::SkipEmptyParts).last();
            mp.append({ISignalMap.value(refstr),byteOrderStr,startPositionStr.toUInt()});
        }
        QString tmpName=name;
        PISigIPduMap.insert(name,std::make_shared<tagISigIPduInfo>(std::move(tmpName),lenth,offset,cycle,std::move(mp)));
    }
    xmlXPathFreeObject(xpathObj);
}

void AutosarArxmlParser::parsePDUGroups()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr=".//ns:I-SIGNAL-I-PDU-GROUP";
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
        QString snmStr(".//ns:SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        //提取 COMMUNICATION-DIRECTION
        QString dirStr(".//ns:COMMUNICATION-DIRECTION");
        auto dir=getXmlElementText(dirStr,p_curXpathPtr);
        //提取包含的PDU
        QString pdustrcondi(".//ns:I-SIGNAL-I-PDU-REF-CONDITIONAL");
        auto pducondiObj=xmlXPathEvalExpression((xmlChar*)pdustrcondi.toUtf8().data(),this->p_curXpathPtr);
        if(!pducondiObj)
            continue;
        auto pdunotes=pducondiObj->nodesetval;
        QList<PPduInfo> pdus;
        for(auto m=0;m<pdunotes->nodeNr;m++){
            auto n=pdunotes->nodeTab[m];
            p_curXpathPtr->node=n;
            QString pdustr(".//ns:I-SIGNAL-I-PDU-REF");
            auto PduName=getXmlElementText(pdustr,p_curXpathPtr);
            auto p=PduMap.value(PduName,nullptr);
            if(!p)
                continue;
            pdus<<p;
        }

        PduGroupMap.insert(name,std::make_shared<tagPduGroup>(std::move(dir),std::move(pdus)));
    }
}

void AutosarArxmlParser::parseSystemSignal()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr=".//ns:SYSTEM-SIGNAL";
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
        QString snmStr(".//ns:SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        //提取 DYNAMIC-LENGTH
        QString dirStr(".//ns:DYNAMIC-LENGTH");
        auto dynmic=getXmlElementText(dirStr,p_curXpathPtr);
        bool isDynamic=QVariant(dynmic).toBool();
        //提取compumethd
        QString pdustrcondi(".//ns:COMPU-METHOD-REF");
        auto compumethdstr=getXmlElementText(pdustrcondi,p_curXpathPtr);
        QStringList strlist=compumethdstr.split("/",Qt::SkipEmptyParts);
        if(strlist.isEmpty())
            continue;
        auto compu=m_compuMethodMap.value(strlist.last());
        SystemSignalMap.insert(name,std::make_shared<tagSystemSignal>(isDynamic,compu));
    }
}

void AutosarArxmlParser::parseISignal()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr=".//ns:I-SIGNAL";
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
        QString snmStr(".//ns:SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        //提取 DATA-TYPE-POLICY
        QString dirStr(".//ns:DATA-TYPE-POLICY");
        auto dataTypePolycy=getXmlElementText(dirStr,p_curXpathPtr);
        QString isigTypeStr(".//ns:I-SIGNAL-TYPE");
        auto iSigType=getXmlElementText(isigTypeStr,p_curXpathPtr);
        QString sigLenStr(".//ns:LENGTH");
        auto sigLen=getXmlElementText(sigLenStr,p_curXpathPtr).toUInt();
        QString sigBaseTypeStr(".//ns:BASE-TYPE-REF");
        //解析信号的初始值
        uint64_t initVlaue=0;
        QString initValStr(".//ns:INIT-VALUE");
        auto pth=xmlXPathEvalExpression((xmlChar*)initValStr.toUtf8().data(),p_curXpathPtr);
        if(pth&&pth->nodesetval&&pth->nodesetval->nodeNr!=0)//包含 initvalue 模块
        {
            auto node=p_curXpathPtr->node;
            p_curXpathPtr->node=pth->nodesetval->nodeTab[0];
            QString initValStr(".//ns:VALUE");
            QString valueStr=getXmlElementText(initValStr,p_curXpathPtr);
            initVlaue=  valueStr.toULongLong();
            p_curXpathPtr->node=node;
        }
        QString baseTypeStr=getXmlElementText(sigBaseTypeStr,p_curXpathPtr);
        auto list=baseTypeStr.split("/",Qt::SkipEmptyParts);
        AutosarSwBaseTypePtr pbase=nullptr;
        if(!list.isEmpty())
            pbase=m_basetypeMap.value(list.last());

        //提取systemsignal
        QString pdustrcondi(".//ns:SYSTEM-SIGNAL-REF");
        auto compumethdstr=getXmlElementText(pdustrcondi,p_curXpathPtr);
        QStringList strlist=compumethdstr.split("/",Qt::SkipEmptyParts);
        if(strlist.isEmpty())
            continue;
        auto compu=m_compuMethodMap[strlist.last()];
        PSystemSignal sysSignal=nullptr;
        if(!strlist.isEmpty())
            sysSignal=SystemSignalMap.value(strlist.last());
        QString tmpName=name;
        ISignalMap.insert(name,std::make_shared<ISignal>
                          (std::move(dataTypePolycy),std::move(iSigType),sigLen,initVlaue,pbase,sysSignal,std::move(tmpName)));
    }
    //此部分还有 SignalGroup 未解析
}

void AutosarArxmlParser::parseECUNode()
{
    xmlXPathObject* xpathObj;
    xmlNodeSet* nodes;
    xmlNode* node;
    std::string xpathExpr=".//ns:ECU-INSTANCE";
    xpathObj = xmlXPathEvalExpression((xmlChar*)xpathExpr.c_str(),this->p_rootXpathPtr);
    if(!xpathObj||!xpathObj->nodesetval)
    {
        xmlXPathFreeObject(xpathObj);
        return;
    }

    nodes=xpathObj->nodesetval;
    QMap<QString,PFramePort> FramPortMap;
    for(int i=0;i<nodes->nodeNr;i++)
    {
        node=nodes->nodeTab[i];
        if(node->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
            continue;
        this->p_curXpathPtr->node=node;

        // 提取SHORT-NAME
        QString snmStr(".//ns:SHORT-NAME");
        auto name=getXmlElementText(snmStr,p_curXpathPtr);
        PCanEcu ecu(new CanEcu);
        CanECUMap.insert(name,ecu);
        auto conn=xmlXPathEvalExpression((xmlChar*)".//ns:FRAME-PORT",this->p_curXpathPtr);
        if(!conn)
            continue;
        auto ns=conn->nodesetval;
        for(int j=0;j<ns->nodeNr;j++)
        {
            auto nss=ns->nodeTab[j];
            if(nss->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
                continue;
            this->p_curXpathPtr->node=nss;
            auto nms=getXmlElementText(snmStr,p_curXpathPtr);
            auto dir=getXmlElementText(".//ns:COMMUNICATION-DIRECTION",p_curXpathPtr).compare("IN",Qt::CaseInsensitive)?true:false;
            FramPortMap.insert(nms,std::make_shared<FramePort>(dir,ecu));
        }
        xmlXPathFreeObject(conn);
    }
    xmlXPathFreeObject(xpathObj);

//从 CLUSTER中解析实际的帧
    xpathExpr=".//ns:CAN-CLUSTER";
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
        auto conn=xmlXPathEvalExpression((xmlChar*)".//ns:CAN-FRAME-TRIGGERING",this->p_curXpathPtr);
        if(!conn)
            continue;
        auto ns=conn->nodesetval;
        for(int j=0;j<ns->nodeNr;j++)
        {
            auto nss=ns->nodeTab[j];
            if(nss->type!=XML_ELEMENT_NODE)  // 跳过非元素节点
                continue;
            this->p_curXpathPtr->node=nss;
            auto fp=getXmlElementText(".//ns:FRAME-PORT-REF",p_curXpathPtr);
            auto fr=getXmlElementText(".//ns:FRAME-REF",p_curXpathPtr);
            auto isCanFdStr=getXmlElementText(".//ns:CAN-FD-FRAME-SUPPORT",p_curXpathPtr);
            bool isCanFd=QVariant(isCanFdStr).toBool();
            auto Id=getXmlElementText(".//ns:IDENTIFIER",p_curXpathPtr).toUInt();
            if(fp.isEmpty()||fr.isEmpty())
                continue;
            auto fpStr=fp.split("/",Qt::SkipEmptyParts).last();
            auto frStr=fr.split("/",Qt::SkipEmptyParts).last();
            auto& pfr=FramPortMap.value(fpStr);
            if(pfr){
                auto pf=m_canFrameMap.value(frStr);
                PFrameInfo fi(new FrameInfo{isCanFd,false,Id,pf});
                if(pfr->isTx)
                {
                    pfr->myEcu->TxFrames.append(fi);
                }
                else
                    pfr->myEcu->RxFrames.append(fi);
            }
        }
        xmlXPathFreeObject(conn);
    }
    xmlXPathFreeObject(xpathObj);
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
