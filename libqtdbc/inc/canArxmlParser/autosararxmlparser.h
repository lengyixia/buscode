#ifndef AUTOSARARXMLPARSER_H
#define AUTOSARARXMLPARSER_H

#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <QString>
#include <QMap>
#include <memory>
#include <string>
#include <memory>
#include <unordered_map>
#include <vector>
#include <QtMath>
struct tagPDUInfo{
    uint bitlen;
};
typedef std::shared_ptr<tagPDUInfo> PPduInfo;
struct tagPduGroup{
    QString Direction; //"IN"/"OUT"
    QList<PPduInfo> pdus;
};
typedef std::shared_ptr<tagPduGroup> PPduGroupInfo;
struct AutosarSwBaseType
{
    QString shortname;
    QString category;
    QString basetypeEncoding;
    uint8_t basetypeSize;
};
typedef std::shared_ptr<AutosarSwBaseType> AutosarSwBaseTypePtr;

struct AutosarCompuScale
{
    QString shortlabel;
    QString compuConst;
    int64_t lowerlimit;
    int64_t upperlimit;
    // 分子多项式
    std::vector<int64_t> numberList;
    // 分母多项式
    std::vector<int64_t> denominatorList;
};
typedef std::shared_ptr<AutosarCompuScale> AutosarCompuScalePtr;
struct tagSystemSignal{
    bool dyanmicLength;
    AutosarCompuScalePtr compuMethod;
};
typedef std::shared_ptr<tagSystemSignal> PSystemSignal;

struct AutosarCompuMethod
{
    QString shortname;
    QString category;
    QString unit;
    std::vector<AutosarCompuScalePtr> compuscaleVec;
    QString getTextTable(int64_t key)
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
    bool getPhysicalValue(int64_t codeValue,double &phyValue)
    {
        // 计算分子多项式值
        double numerator=0.0;
        if(compuscaleVec.size()==0)
            return false;
        for(size_t i=0;i<compuscaleVec[0]->numberList.size();++i)
        {
            numerator+=compuscaleVec[0]->numberList[i]*pow(codeValue,i);
        }
        // 计算分母多项式值
        double denominator=0.0;
        for(size_t i=0;i<compuscaleVec[0]->denominatorList.size();++i)
        {
            denominator+=compuscaleVec[0]->denominatorList[i]*pow(codeValue,i);
        }
        if(denominator==0)
            return false;
        phyValue=numerator/denominator;
        return true;
    }
};
typedef std::shared_ptr<AutosarCompuMethod> AutosarCompuMethodPtr;

struct AutosarCanFrame
{
    QString shortname;
    QString desc;
    int64_t frameLength;
    std::vector<PPduInfo> pduInfo;
    QString packingByteOrder;
    int64_t startPosition;
};

typedef std::shared_ptr<AutosarCanFrame> AutosarCanFramePtr;
struct ISignal{
    QString DataTypePolicy;
    QString ISignalType;
    uint bitleng;
    AutosarSwBaseTypePtr baseType;
    PSystemSignal systemSignal;
};
using PISignal=std::shared_ptr<ISignal>;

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
    bool parseCanFrameNode();

private:
    xmlDoc *p_arxmlDocPtr=nullptr;
    // 根节点上下文
    xmlXPathContextPtr p_rootXpathPtr=nullptr;
    // 当前位于的节点上下文
    xmlXPathContextPtr p_curXpathPtr=nullptr;

    void parsePDU();
    void parsePDUGroups();
    void parseSystemSignal();
    void parseISignal();
    void parseECUNode();
    void parseCANFrame();

    QString getXmlElementText(const QString& path,xmlXPathContextPtr ptr);

private:
    QMap<QString/*name*/,PPduInfo> PduMap;
    QMap<QString/*name*/,PPduGroupInfo> PduGroupMap;
    QMap<QString/*name*/,PSystemSignal> SystemSignalMap;
    QMap<QString/*name*/,PISignal> ISignalMap;
    // 存储解析出来的所有BaseType
    QMap<QString,AutosarSwBaseTypePtr> m_basetypeMap;
    // 存储解析出来的所有CompuMethod
    QMap<QString,AutosarCompuMethodPtr> m_compuMethodMap;
};

#endif // AUTOSARARXMLPARSER_H
