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
