#ifndef AUTOSARARXMLPARSER_H
#define AUTOSARARXMLPARSER_H

#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <QString>
#include <QMap>
#include <memory>
struct tagPDUInfo{
    uint bitlen;
};
typedef std::shared_ptr<tagPDUInfo> PPduInfo;
struct tagPduGroup{
    QString Direction; //"IN"/"OUT"
    QList<PPduInfo> pdus;
};
typedef std::shared_ptr<tagPduGroup> PPduGroupInfo;

struct tagSystemSignal{
    bool dyanmicLength;
    void* compuMethod;
};
typedef std::shared_ptr<tagSystemSignal> PSystemSignal;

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

    void parsePDU();
    void parsePDUGroups();
    void parseSignal();
    void parseISignal();
    void parseECUNode();
    void parseCANFrame();

    QString getXmlElementText(const QString& path,xmlXPathContextPtr ptr);

private:
    QMap<QString/*name*/,PPduInfo> PduMap;
    QMap<QString/*name*/,PPduGroupInfo> PduGroupMap;
    QMap<QString/*name*/,PSystemSignal> SystemSignalMap;
};

#endif // AUTOSARARXMLPARSER_H
