#ifndef AUTOSARARXMLPARSER_H
#define AUTOSARARXMLPARSER_H

#include <libxml/tree.h>
#include <libxml/xpath.h>

class AutosarArxmlParser
{
public:
    AutosarArxmlParser();
    bool initParser(const char* filePath);
    void parseDataTypesNode();

private:
    //
    xmlXPathContextPtr p_rootXpathPtr=nullptr;
    xmlXPathContextPtr p_curXpathPtr=nullptr;
};

#endif // AUTOSARARXMLPARSER_H
