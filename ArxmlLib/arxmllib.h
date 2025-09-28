#ifndef ARXMLLIB_H
#define ARXMLLIB_H
#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <unordered_map>

#include "data_structures.h"


class ArxmlLib
{
public:
    ArxmlLib();
    ~ArxmlLib();
    int libInit(const std::string &filePath);
private:
    xmlDoc* p_doc;
    xmlXPathContext* p_curXpathctx;
    std::unordered_map<std::string,Autosar::SwBaseTypePtr> m_swBaseMap;


    int parseBaseTypes();
    std::string getXmlElementText(const std::string& path,xmlXPathContextPtr ptr);
    std::string getXmlElementText(const std::string& path,xmlXPathObjectPtr ptr);
    std::string getXmlElementTagText(const std::string& path,const std::string &target,xmlXPathContextPtr ptr);
};
#endif // ARXMLLIB_H
