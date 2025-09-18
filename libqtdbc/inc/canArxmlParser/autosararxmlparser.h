#ifndef AUTOSARARXMLPARSER_H
#define AUTOSARARXMLPARSER_H

#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <string>
#include <memory>
#include <unordered_map>
#include <vector>

struct AutosarSwBaseType
{
    std::string shortname;
    std::string category;
    std::string basetypeEncoding;
    uint8_t basetypeSize;
};
typedef std::shared_ptr<AutosarSwBaseType> AutosarSwBaseTypePtr;

struct AutosarCompuScale
{
    std::string shortlabel;
    std::string compuConst;
    int64_t lowerlimit;
    int64_t upperlimit;
    // 分子多项式
    std::vector<int64_t> numberList;
    // 分母多项式
    std::vector<int64_t> denominatorList;
};
typedef std::shared_ptr<AutosarCompuScale> AutosarCompuScalePtr;

struct AutosarCompuMethod
{
    std::string shortname;
    std::string category;
    std::string unit;
    std::vector<AutosarCompuScalePtr> compuscaleVec;
    std::string getTextTable(int64_t key)
    {
        for(auto &compuscale:compuscaleVec)
        {
            if(key>=compuscale->lowerlimit&&key<=compuscale->upperlimit)
            {
                return compuscale->compuConst;
            }
        }
        return "";
    }
};
typedef std::shared_ptr<AutosarCompuMethod> AutosarCompuMethodPtr;


class AutosarArxmlParser
{
public:
    AutosarArxmlParser();
    ~AutosarArxmlParser();
    bool initParser(const char* filePath);

private:
    bool parseFileXMLNNode(std::string &xmln,xmlNodePtr rootNodePtr);
    bool fillTextTableCompuScales(std::vector<AutosarCompuScalePtr> &compuscaleVec);
    bool fillLinearCompuScales(std::vector<AutosarCompuScalePtr> &compuscaleVec);
    bool parseDataTypesNode();
    bool parseCompuMethodsNode();

private:
    xmlDoc *p_arxmlDocPtr=nullptr;
    // 根节点上下文
    xmlXPathContextPtr p_rootXpathPtr=nullptr;
    // 当前位于的节点上下文
    xmlXPathContextPtr p_curXpathPtr=nullptr;
    // 存储解析出来的所有BaseType
    std::unordered_map<std::string,AutosarSwBaseTypePtr> m_basetypeMap;
    // 存储解析出来的所有CompuMethod
    std::unordered_map<std::string,AutosarCompuMethodPtr> m_compuMethodMap;
};

#endif // AUTOSARARXMLPARSER_H
